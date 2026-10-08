#ifndef RSSFETCHER_H
#define RSSFETCHER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QXmlStreamReader>
#include <QList>
#include <QPair>
#include <QMap>
#include <QDateTime>
#include "DatabaseManager.h"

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
class RSSFetcher : public QObject
{
    Q_OBJECT
public:
    explicit RSSFetcher(QObject *parent = nullptr);
    ~RSSFetcher();

    // جلب مصدر واحد
    void fetchFeed(const QString &url, const QString &sourceName);

signals:
    // يُرسل لكل خبر فور تحليله (التحميل التدريجي)
    void articleReady(const NewsItem &item);

    // يُرسل بعد انتهاء تحليل المصدر بالكامل
    void feedFetched(const QString &sourceName, const QList<NewsItem> &articles);

    // يُرسل عند حدوث خطأ (مع رسالة محددة)
    void fetchError(const QString &sourceName, const QString &error);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *networkManager;

    // التخزين المؤقت: آخر وقت جلب لكل مصدر
    QMap<QString, QDateTime> lastFetchTime;

    // دوال مساعدة
    QList<NewsItem> parseFeed(QXmlStreamReader &xml, const QString &sourceName);
    QString getDetailedErrorMessage(QNetworkReply::NetworkError error, const QString &defaultMsg);
};

#endif // RSSFETCHER_H
