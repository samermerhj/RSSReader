#include "ResourceManager.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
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

// ============================================================
// المسارات الأساسية
// ============================================================

QString ResourceManager::getBasePath()
{
    return QDir::homePath() + "/rsss";
}

QString ResourceManager::getResourcesPath()
{
    return getBasePath() + "/resources";
}

QString ResourceManager::getWritableResourcesPath()
{
    return getResourcesPath();
}

QString ResourceManager::getTranslationsPath()
{
    return getBasePath() + "/translations";
}

QString ResourceManager::getCachePath()
{
    return getBasePath() + "/cache";
}

QString ResourceManager::getDataPath()
{
    return getBasePath();
}

// ============================================================
// مسارات الصوت
// ============================================================

QString ResourceManager::getVoicesPath()
{
    return getBasePath() + "/voices";
}

QString ResourceManager::getPiperExecutable()
{
#ifdef Q_OS_WIN
    const QString exeName = "piper.exe";
#else
    const QString exeName = "piper";
#endif

    // 1. بجانب التطبيق (Windows bundle / AppImage / portable)
    QString appPiper = QCoreApplication::applicationDirPath()
                       + "/voices/piper/" + exeName;
    if (QFileInfo::exists(appPiper))
        return appPiper;

    // 2. في ~/rsss/voices/piper (postinst Linux / نسخة المستخدم)
    QString userPiper = getVoicesPath() + "/piper/" + exeName;
    if (QFileInfo::exists(userPiper))
        return userPiper;

    // 3. مسار النظام (Linux DEB install)
#ifndef Q_OS_WIN
    QString sysPiper = "/usr/share/RSSReader/voices/piper/piper";
    if (QFileInfo::exists(sysPiper))
        return sysPiper;
#endif

    // 4. من PATH (apt install piper-tts / pip install piper)
    return QStandardPaths::findExecutable("piper");
}

QString ResourceManager::getDefaultVoiceModel()
{
    // ابحث في مجلد التطبيق أولاً (Windows bundle)، ثم ~/rsss
    const QStringList dirs = {
        QCoreApplication::applicationDirPath() + "/voices",
        getVoicesPath()
    };

    for (const QString &dir : dirs) {
        QDir d(dir);
        if (!d.exists()) continue;

        QStringList models = d.entryList({"*.onnx"}, QDir::Files, QDir::Name);
        for (const QString &m : models) {
            QString full = d.absoluteFilePath(m);
            // يجب أن يوجد .onnx.json بجانبه
            if (QFileInfo::exists(full + ".json"))
                return full;
        }
    }
    return QString();
}

// ============================================================
// bootstrap عند الإقلاع
// ============================================================

static void copyDirIfEmpty(const QString &src, const QString &dst)
{
    QDir srcDir(src);
    if (!srcDir.exists()) return;

    QDir dstDir(dst);
    if (!dstDir.exists()) QDir().mkpath(dst);

    // اعتبره فارغاً إذا لم يحتوِ شيئاً
    if (!dstDir.entryList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot).isEmpty())
        return;

    const QStringList entries = srcDir.entryList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QString &e : entries) {
        QString from = srcDir.absoluteFilePath(e);
        QString to   = dstDir.absoluteFilePath(e);

        if (QFileInfo(from).isDir()) {
            QDir().mkpath(to);
            QDir fromDir(from);
            const QStringList files = fromDir.entryList(QDir::Files);
            for (const QString &f : files)
                QFile::copy(fromDir.absoluteFilePath(f), to + "/" + f);
        } else {
            QFile::copy(from, to);
        }
    }
    qDebug() << "📦 ResourceManager: copied" << src << "→" << dst;
}

void ResourceManager::ensureUserDirs()
{
    const QString base = getBasePath();

    // 1. إنشاء البنية الكاملة
    const QStringList subdirs = {
        "/resources/images/news_icons",
        "/resources/images/backgrounds",
        "/translations",
        "/cache/images",
        "/voices"
    };

    QDir().mkpath(base);
    for (const QString &sub : subdirs)
        QDir().mkpath(base + sub);

    // 2. النسخ من مجلد التطبيق (Windows bundle / AppImage)
    const QString appDir = QCoreApplication::applicationDirPath();
    if (QDir(appDir + "/resources").exists())
        copyDirIfEmpty(appDir + "/resources",    base + "/resources");
    if (QDir(appDir + "/translations").exists())
        copyDirIfEmpty(appDir + "/translations", base + "/translations");
    // لا ننسخ voices من appdir — Piper يقرأها مباشرة من هناك

    // 3. النسخ من النظام (Linux DEB install)
#ifndef Q_OS_WIN
    const QString sysRoot = "/usr/share/RSSReader";
    if (QDir(sysRoot).exists()) {
        if (QDir(sysRoot + "/resources").exists())
            copyDirIfEmpty(sysRoot + "/resources",    base + "/resources");
        if (QDir(sysRoot + "/translations").exists())
            copyDirIfEmpty(sysRoot + "/translations", base + "/translations");
        // لا ننسخ voices — piper والملفات في مكانها
    }
#endif

    // 4. صلاحية piper (Linux فقط — Windows لا يحتاجها)
#ifndef Q_OS_WIN
    QString piper = base + "/voices/piper/piper";
    if (QFileInfo::exists(piper)) {
        QFile::setPermissions(piper,
            QFile::ReadOwner  | QFile::WriteOwner | QFile::ExeOwner |
            QFile::ReadGroup  | QFile::ExeGroup   |
            QFile::ReadOther  | QFile::ExeOther);
    }
#endif
}
