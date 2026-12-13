#ifndef ESPEAKVOICEREADER_H
#define ESPEAKVOICEREADER_H

#include "VoiceReader.h"
#include <QProcess>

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

/**
 * @brief تنفيذ VoiceReader باستخدام espeak-ng.
 *
 * يستدعي "espeak-ng" عبر QProcess.
 * يكتشف اللغة تلقائياً (عربي / إنجليزي) ويضبط النبرة المناسبة.
 */
class EspeakVoiceReader : public VoiceReader
{
    Q_OBJECT
public:
    explicit EspeakVoiceReader(QObject *parent = nullptr);
    ~EspeakVoiceReader() override;

    void speak(const QString &text) override;
    void stop() override;
    bool isSpeaking() const override;
    bool isAvailable() const override;

    void setSpeed(int wordsPerMinute) override;
    void setPitch(int pitch) override;
    void setVolume(int volume) override;
    void setVoiceType(const QString &voiceType) override;

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);

private:
    QProcess *m_process;
    int m_speed;
    int m_pitch;
    int m_volume;
    QString m_voiceType;    // مثل "ar+m3" (رجل متعب هادئ)
};

#endif // ESPEAKVOICEREADER_H
