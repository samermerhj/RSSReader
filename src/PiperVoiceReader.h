#ifndef PIPERVOICEREADER_H
#define PIPERVOICEREADER_H

#include "VoiceReader.h"
#include <QProcess>
#include <QAudioFormat>
#include <QAudio>

/**
 * Copyright (C) 2026 Samer Merhj <mjosak7@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

class QAudioOutput;
class QIODevice;
class QTimer;

class PiperVoiceReader : public VoiceReader
{
    Q_OBJECT
public:
    explicit PiperVoiceReader(QObject *parent = nullptr);
    ~PiperVoiceReader() override;

    void speak(const QString &text) override;
    void stop() override;
    bool isSpeaking() const override;
    bool isAvailable() const override;

    void setSpeed(int wordsPerMinute) override;
    void setPitch(int pitch) override;
    void setVolume(int volume) override;
    void setVoiceType(const QString &voiceType) override;

    // خيارات إضافية
    void setTashkeelEnabled(bool enabled);
    bool isTashkeelEnabled() const { return m_tashkeelEnabled; }

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus status);
    void onProcessError(QProcess::ProcessError err);
    void onReadyReadStdout();
    void onReadyReadStderr();
    void onAudioStateChanged(QAudio::State state);
    void onIdleTimeout();
    void onFlushTimer();

private:
    bool loadVoiceConfig(const QString &modelPath);
    bool ensureProcessStarted();
    void killProcess();
    void cleanupInternal();
    void resetAudioPipeline();
    void checkFinished();

    QProcess     *m_process;
    QString       m_modelPath;
    int           m_sampleRate;

    // حالة الجملة الحالية
    bool          m_busy;
    bool          m_piperDone;
    bool          m_audioDone;

    // خيارات
    bool          m_tashkeelEnabled;

    // المؤقتات
    QTimer       *m_idleTimer;
    QTimer       *m_flushTimer;

    // حلقة الصوت
    QAudioFormat  m_format;
    QAudioOutput *m_audioOutput;
    QIODevice    *m_audioDevice;
    QByteArray    m_audioBuffer;
};

#endif // PIPERVOICEREADER_H
