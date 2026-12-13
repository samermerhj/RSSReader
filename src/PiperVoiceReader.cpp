#include "PiperVoiceReader.h"
#include "ResourceManager.h"

#include <QAudioOutput>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcessEnvironment>
#include <QTimer>

/**
 * Copyright (C) 2026 Samer Merhj <mjosak7@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

// ============================================================
// البناء والتدمير
// ============================================================

PiperVoiceReader::PiperVoiceReader(QObject *parent)
    : VoiceReader(parent)
    , m_process(nullptr)
    , m_sampleRate(22050)
    , m_busy(false)
    , m_piperDone(false)
    , m_audioDone(false)
    , m_tashkeelEnabled(true)
    , m_idleTimer(nullptr)
    , m_flushTimer(nullptr)
    , m_audioOutput(nullptr)
    , m_audioDevice(nullptr)
{
    QString def = ResourceManager::getDefaultVoiceModel();
    m_modelPath = def.isEmpty()
        ? ResourceManager::getVoicesPath() + "/ar_JO-kareem-medium.onnx"
        : def;

    loadVoiceConfig(m_modelPath);

    // مؤقت الخمول: نهاية الجملة بعد 700ms بدون stdout
    m_idleTimer = new QTimer(this);
    m_idleTimer->setSingleShot(true);
    m_idleTimer->setInterval(700);
    connect(m_idleTimer, &QTimer::timeout,
            this, &PiperVoiceReader::onIdleTimeout);

    // مؤقت إفراغ المخزن المؤقت
    m_flushTimer = new QTimer(this);
    m_flushTimer->setInterval(50);
    connect(m_flushTimer, &QTimer::timeout,
            this, &PiperVoiceReader::onFlushTimer);
}

PiperVoiceReader::~PiperVoiceReader()
{
    killProcess();
}

// ============================================================
// التوفر
// ============================================================

bool PiperVoiceReader::isAvailable() const
{
    if (ResourceManager::getPiperExecutable().isEmpty()) {
        qWarning() << "PiperVoiceReader: piper executable not found";
        return false;
    }
    if (!QFileInfo::exists(m_modelPath)) {
        qWarning() << "PiperVoiceReader: model not found:" << m_modelPath;
        return false;
    }
    if (!QFileInfo::exists(m_modelPath + ".json")) {
        qWarning() << "PiperVoiceReader: config missing:" << m_modelPath + ".json";
        return false;
    }
    return true;
}

bool PiperVoiceReader::loadVoiceConfig(const QString &modelPath)
{
    QFile f(modelPath + ".json");
    if (!f.open(QIODevice::ReadOnly)) return false;

    QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    f.close();
    if (!doc.isObject()) return false;

    QJsonObject root = doc.object();
    int sr = root.value("audio").toObject().value("sample_rate").toInt(22050);
    if (sr > 0) m_sampleRate = sr;
    return true;
}

// ============================================================
// تشغيل Piper مرة واحدة (دائم)
// ============================================================

bool PiperVoiceReader::ensureProcessStarted()
{
    if (m_process && m_process->state() == QProcess::Running)
        return true;

    cleanupInternal();

    m_process = new QProcess(this);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &PiperVoiceReader::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred,
            this, &PiperVoiceReader::onProcessError);
    connect(m_process, &QProcess::readyReadStandardOutput,
            this, &PiperVoiceReader::onReadyReadStdout);
    connect(m_process, &QProcess::readyReadStandardError,
            this, &PiperVoiceReader::onReadyReadStderr);

    QString exe = ResourceManager::getPiperExecutable();
    QFileInfo exeInfo(exe);
    QString piperDir = exeInfo.dir().absolutePath();

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();

#if defined(Q_OS_WIN)
    // Windows: DLLs تُبحث تلقائياً بجانب piper.exe — لا LD_LIBRARY_PATH
#else
    // Linux/macOS: أضف piperDir لـ LD_LIBRARY_PATH كطبقة أمان
    QString old = env.value("LD_LIBRARY_PATH");
    if (old.isEmpty())
        env.insert("LD_LIBRARY_PATH", piperDir);
    else if (!old.contains(piperDir))
        env.insert("LD_LIBRARY_PATH", piperDir + ":" + old);
#endif

    // 🔥 تقليل الأنوية — يعمل على Windows و Linux
    env.insert("OMP_NUM_THREADS",      "1");
    env.insert("OPENBLAS_NUM_THREADS", "1");
    env.insert("MKL_NUM_THREADS",      "1");
    env.insert("ORT_NUM_THREADS",      "1");

    m_process->setProcessEnvironment(env);
    m_process->setWorkingDirectory(piperDir);

    QStringList args;
    args << "--model"       << m_modelPath
         << "--output-raw"
         << "--quiet";

    // ✨ التشكيل التلقائي (إن وُجد النموذج)
    QString tashkeelPath = piperDir + "/libtashkeel_model.ort";
    if (m_tashkeelEnabled && QFileInfo::exists(tashkeelPath)) {
        args << "--tashkeel_model" << tashkeelPath;
        qDebug() << "🧠 PiperVoiceReader: tashkeel enabled";
    } else if (m_tashkeelEnabled) {
        qDebug() << "ℹ️ PiperVoiceReader: tashkeel requested but model missing";
    } else {
        qDebug() << "ℹ️ PiperVoiceReader: tashkeel disabled by user";
    }

    qDebug() << "🔊 PiperVoiceReader: starting" << exe;
    m_process->start(exe, args);

    if (!m_process->waitForStarted(5000)) {
        qWarning() << "PiperVoiceReader: failed to start";
        killProcess();
        return false;
    }
    return true;
}

void PiperVoiceReader::cleanupInternal()
{
    m_idleTimer->stop();
    m_flushTimer->stop();

    if (m_process) {
        if (m_process->state() != QProcess::NotRunning) {
            m_process->closeWriteChannel();
            if (!m_process->waitForFinished(500))
                m_process->kill();
        }
        m_process->deleteLater();
        m_process = nullptr;
    }
    resetAudioPipeline();
    m_audioBuffer.clear();
    m_busy      = false;
    m_piperDone = false;
    m_audioDone = false;
}

void PiperVoiceReader::killProcess()
{
    bool wasBusy = m_busy;
    cleanupInternal();
    if (wasBusy) emit finished();
}

void PiperVoiceReader::resetAudioPipeline()
{
    if (m_audioOutput) {
        m_audioOutput->stop();
        m_audioOutput->deleteLater();
        m_audioOutput = nullptr;
    }
    m_audioDevice = nullptr;
}

// ============================================================
// speak / stop
// ============================================================

void PiperVoiceReader::speak(const QString &text)
{
    if (text.trimmed().isEmpty()) { emit finished(); return; }
    if (!isAvailable())           { emit finished(); return; }

    if (m_busy) cleanupInternal();   // لا نرسل finished() — سنبدأ جملة جديدة

    if (!ensureProcessStarted()) { emit finished(); return; }

    m_busy      = true;
    m_piperDone = false;
    m_audioDone = false;

    m_process->write(text.toUtf8());
    m_process->write("\n");

    m_idleTimer->start();

    qDebug() << "🔊 PiperVoiceReader: queued" << text.left(60);
}

void PiperVoiceReader::stop()
{
    killProcess();
}

bool PiperVoiceReader::isSpeaking() const
{
    return m_busy;
}

// ============================================================
// قراءة مخرجات Piper
// ============================================================

void PiperVoiceReader::onReadyReadStdout()
{
    if (!m_process) return;
    QByteArray data = m_process->readAllStandardOutput();
    if (data.isEmpty()) return;

    if (!m_audioOutput) {
        m_format.setSampleRate(m_sampleRate);
        m_format.setChannelCount(1);
        m_format.setSampleSize(16);
        m_format.setSampleType(QAudioFormat::SignedInt);
        m_format.setByteOrder(QAudioFormat::LittleEndian);
        m_format.setCodec("audio/pcm");

        m_audioOutput = new QAudioOutput(m_format, this);
        connect(m_audioOutput, &QAudioOutput::stateChanged,
                this, &PiperVoiceReader::onAudioStateChanged);
        m_audioDevice = m_audioOutput->start();
    }

    if (m_audioDevice) {
        qint64 written = m_audioDevice->write(data);
        if (written < data.size())
            m_audioBuffer.append(data.mid(written));
    } else {
        m_audioBuffer.append(data);
    }

    if (!m_audioBuffer.isEmpty() && !m_flushTimer->isActive())
        m_flushTimer->start();

    m_idleTimer->start();
}

void PiperVoiceReader::onFlushTimer()
{
    if (!m_audioDevice || m_audioBuffer.isEmpty()) {
        m_flushTimer->stop();
        return;
    }
    qint64 written = m_audioDevice->write(m_audioBuffer);
    if (written > 0)
        m_audioBuffer.remove(0, static_cast<int>(written));

    if (m_audioBuffer.isEmpty())
        m_flushTimer->stop();
}

void PiperVoiceReader::onReadyReadStderr()
{
    if (!m_process) return;
    QByteArray err = m_process->readAllStandardError().trimmed();
    if (!err.isEmpty())
        qWarning() << "Piper stderr:" << err;
}

// ============================================================
// نهاية الجملة
// ============================================================

void PiperVoiceReader::onIdleTimeout()
{
    m_piperDone = true;
    checkFinished();
}

void PiperVoiceReader::onAudioStateChanged(QAudio::State state)
{
    if (state == QAudio::IdleState)
        m_audioDone = true;
    else if (state == QAudio::ActiveState)
        m_audioDone = false;

    checkFinished();
}

void PiperVoiceReader::checkFinished()
{
    if (!m_busy) return;
    if (!m_piperDone || !m_audioDone) return;

    m_busy = false;
    qDebug() << "🔊 PiperVoiceReader: utterance finished";
    emit finished();
}

// ============================================================
// أحداث العملية
// ============================================================

void PiperVoiceReader::onProcessFinished(int, QProcess::ExitStatus status)
{
    if (status == QProcess::CrashExit)
        qWarning() << "PiperVoiceReader: piper crashed";

    if (m_process) {
        m_process->deleteLater();
        m_process = nullptr;
    }

    if (m_busy) {
        m_piperDone = true;
        m_audioDone = true;
        checkFinished();
    }
}

void PiperVoiceReader::onProcessError(QProcess::ProcessError err)
{
    qWarning() << "PiperVoiceReader: QProcess error" << err;
    killProcess();
}

// ============================================================
// الإعدادات
// ============================================================

void PiperVoiceReader::setSpeed(int)  {}
void PiperVoiceReader::setPitch(int)  {}

void PiperVoiceReader::setVolume(int volume)
{
    if (m_audioOutput)
        m_audioOutput->setVolume(qBound(0, volume, 200) / 100.0);
}

void PiperVoiceReader::setVoiceType(const QString &voiceType)
{
    if (voiceType.isEmpty()) return;

    QString candidate = QFileInfo::exists(voiceType)
        ? voiceType
        : ResourceManager::getVoicesPath() + "/" + voiceType;

    if (!QFileInfo::exists(candidate)) {
        qWarning() << "PiperVoiceReader: model not found:" << candidate;
        return;
    }

    if (candidate != m_modelPath) {
        cleanupInternal();
        m_modelPath = candidate;
        loadVoiceConfig(m_modelPath);
    }
}

void PiperVoiceReader::setTashkeelEnabled(bool enabled)
{
    if (m_tashkeelEnabled == enabled) return;
    m_tashkeelEnabled = enabled;
    cleanupInternal();  // إعادة التشغيل لتطبيق التغيير عند القراءة التالية
    qDebug() << "🧠 PiperVoiceReader: tashkeel set to" << enabled;
}
