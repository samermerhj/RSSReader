#include "EspeakVoiceReader.h"
#include <QStandardPaths>
#include <QRegularExpression>
#include <QDebug>

/**
 * Copyright (C) 2026 Samer Merhj <mjosak7@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

EspeakVoiceReader::EspeakVoiceReader(QObject *parent)
    : VoiceReader(parent)
    , m_process(nullptr)
    , m_speed(150)       // سرعة القراءة الافتراضية
    , m_pitch(50)        // حدة الصوت الافتراضية
    , m_volume(100)      // مستوى الصوت الافتراضي
    , m_voiceType("ar+m3")   // رجل بصوت متعب هادئ
{
}

EspeakVoiceReader::~EspeakVoiceReader()
{
    stop();
}

bool EspeakVoiceReader::isAvailable() const
{
    return !QStandardPaths::findExecutable("espeak-ng").isEmpty();
}

void EspeakVoiceReader::speak(const QString &text)
{
    if (text.trimmed().isEmpty()) {
        emit finished();
        return;
    }

    if (!isAvailable()) {
        qWarning() << "⚠️ EspeakVoiceReader: espeak-ng غير متوفر على النظام";
        emit finished();
        return;
    }

    // إيقاف أي قراءة سابقة
    stop();

    // ========== 1. تنظيف النص ==========
    QString cleanText = text;
    cleanText.remove(QRegularExpression("[\\x{1F300}-\\x{1F9FF}]"));
    cleanText.remove(QRegularExpression("[\\x{2600}-\\x{27BF}]"));
    cleanText.remove(QRegularExpression("[\\x{1F000}-\\x{1F2FF}]"));
    cleanText.remove(QRegularExpression("[\\x{2190}-\\x{21FF}]"));
    cleanText.replace(QRegularExpression("[#*_~`|]+"), " ");
    cleanText.replace(QRegularExpression("\\s+"), " ");
    cleanText = cleanText.trimmed();

    if (cleanText.isEmpty()) {
        emit finished();
        return;
    }

    // ========== 2. اكتشاف اللغة ==========
    bool isArabic = false;
    for (const QChar &ch : cleanText) {
        if (ch.unicode() >= 0x0600 && ch.unicode() <= 0x06FF) {
            isArabic = true;
            break;
        }
    }

    // ========== 3. اختيار الصوت ==========
    QString voiceTag;
    if (isArabic) {
        voiceTag = m_voiceType;                 // "ar+m3"
    } else {
        if (m_voiceType.startsWith("ar")) {
            voiceTag = "en" + m_voiceType.mid(2);   // "ar+m3" → "en+m3"
        } else {
            voiceTag = m_voiceType;
        }
    }

    // ========== 4. تشغيل espeak-ng ==========
    m_process = new QProcess(this);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &EspeakVoiceReader::onProcessFinished);

    QStringList args;
    args << "-v" << voiceTag
         << "-s" << QString::number(m_speed)
         << "-p" << QString::number(m_pitch)
         << "-a" << QString::number(m_volume)
         << "--"                    // فاصل: لا تفسّر النص كخيار
         << cleanText;

    qDebug() << "🔊 EspeakVoiceReader: قراءة" << cleanText.left(60);
    m_process->start("espeak-ng", args);
}

void EspeakVoiceReader::stop()
{
    if (m_process && m_process->state() != QProcess::NotRunning) {
        m_process->kill();
        m_process->waitForFinished(500);
    }
    if (m_process) {
        m_process->deleteLater();
        m_process = nullptr;
    }
}

bool EspeakVoiceReader::isSpeaking() const
{
    return m_process && m_process->state() == QProcess::Running;
}

void EspeakVoiceReader::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitCode);
    Q_UNUSED(exitStatus);

    if (m_process) {
        m_process->deleteLater();
        m_process = nullptr;
    }
    emit finished();
}

void EspeakVoiceReader::setSpeed(int wordsPerMinute)
{
    m_speed = qBound(80, wordsPerMinute, 450);
}

void EspeakVoiceReader::setPitch(int pitch)
{
    m_pitch = qBound(0, pitch, 99);
}

void EspeakVoiceReader::setVolume(int volume)
{
    m_volume = qBound(0, volume, 200);
}

void EspeakVoiceReader::setVoiceType(const QString &voiceType)
{
    m_voiceType = voiceType;
}
