#ifndef VOICEREADER_H
#define VOICEREADER_H

#include <QObject>
#include <QString>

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
 * @brief الواجهة المجردة لأي قارئ صوتي.
 *
 * أي تقنية TTS جديدة (espeak، Piper، Google TTS، ...) ترث من هذا الكلاس.
 * MainWindow لا يعرف أي تقنية تحته، فيمكن استبداله دون لمس أي كود آخر.
 */
class VoiceReader : public QObject
{
    Q_OBJECT
public:
    explicit VoiceReader(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~VoiceReader() {}

    // ===== الدوال الأساسية =====
    virtual void speak(const QString &text) = 0;
    virtual void stop() = 0;
    virtual bool isSpeaking() const = 0;
    virtual bool isAvailable() const = 0;

    // ===== الإعدادات (اختيارية) =====
    virtual void setSpeed(int wordsPerMinute) { Q_UNUSED(wordsPerMinute); }
    virtual void setPitch(int pitch) { Q_UNUSED(pitch); }
    virtual void setVolume(int volume) { Q_UNUSED(volume); }
    virtual void setVoiceType(const QString &voiceType) { Q_UNUSED(voiceType); }

signals:
    /// تُرسل عند انتهاء القراءة (طبيعياً أو بالإيقاف).
    void finished();
};

#endif // VOICEREADER_H
