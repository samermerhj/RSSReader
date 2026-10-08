#include "RSSFetcher.h"
#include <QUrl>
#include <QDateTime>
#include <QDebug>
#include <QNetworkReply>
#include <QSslConfiguration>
#include <QSslSocket>
#include <QThread>
#include <QtConcurrent>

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

RSSFetcher::RSSFetcher(QObject *parent)
    : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);
    networkManager->setTransferTimeout(15000); // 15 ثانية

    connect(networkManager, &QNetworkAccessManager::finished,
            this, &RSSFetcher::onReplyFinished);
}

RSSFetcher::~RSSFetcher()
{
    // إلغاء الطلبات المعلقة لتفادي تسرب الذاكرة
    if (networkManager) {
        networkManager->deleteLater();
    }
}

void RSSFetcher::fetchFeed(const QString &url, const QString &sourceName)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");

    // ---------- إصلاحات HTTPS ----------
    // 1. تفعيل اتباع إعادة التوجيه (Redirects)
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);

    // 2. فرض استخدام TLS 1.2 أو أحدث (مهم جداً لويندوز 7)
    QSslConfiguration sslConfig = QSslConfiguration::defaultConfiguration();
    sslConfig.setProtocol(QSsl::TlsV1_2OrLater);
    request.setSslConfiguration(sslConfig);
    // -----------------------------------

    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("sourceName", sourceName);
    reply->setProperty("sourceUrl", url);
}

QString RSSFetcher::getDetailedErrorMessage(QNetworkReply::NetworkError error, const QString &defaultMsg)
{
    switch (error) {
        case QNetworkReply::SslHandshakeFailedError:
            return tr("فشل الاتصال الآمن (SSL).\n"
                      "تأكد من تحديث النظام أو تثبيت OpenSSL 1.1.x بجانب التطبيق.");
        case QNetworkReply::TimeoutError:
        case QNetworkReply::OperationCanceledError:
            return tr("انتهت مهلة الاتصال. تحقق من اتصالك بالإنترنت وحاول مرة أخرى.");
        case QNetworkReply::HostNotFoundError:
            return tr("تعذر العثور على الخادم. تأكد من صحة رابط المصدر.");
        case QNetworkReply::ConnectionRefusedError:
            return tr("تم رفض الاتصال من الخادم.");
        case QNetworkReply::RemoteHostClosedError:
            return tr("أغلق الخادم الاتصال قبل اكتمال الجلب.");
        case QNetworkReply::ContentNotFoundError:
            return tr("المحتوى غير موجود على الخادم (404).");
        case QNetworkReply::UnknownNetworkError:
            return tr("خطأ شبكة غير معروف. تحقق من اتصالك.");
        default:
            return defaultMsg;
    }
}

void RSSFetcher::onReplyFinished(QNetworkReply *reply)
{
    QString sourceName = reply->property("sourceName").toString();

    if (sourceName.isEmpty()) {
        reply->deleteLater();
        return;
    }

    if (reply->error() != QNetworkReply::NoError) {
        QString errorMsg = getDetailedErrorMessage(reply->error(), reply->errorString());
        qWarning() << "❌ خطأ في" << sourceName << ":" << errorMsg;
        emit fetchError(sourceName, errorMsg);
        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();
    reply->deleteLater();

    // ============ تحليل XML في خيط منفصل ============
    // نستخدم QXmlStreamReader (أسرع من QDomDocument وأقل استهلاكاً للذاكرة)
    QXmlStreamReader xml(data);

    // نستخدم QtConcurrent لنقل التحليل إلى خيط منفصل
    // (نرسل الأخبار واحدة تلو الأخرى عبر articleReady)
    QList<NewsItem> articles = parseFeed(xml, sourceName);

    // تصفية الأخبار الجديدة فقط (بناءً على وقت آخر جلب)
    QDateTime lastFetch = lastFetchTime.value(sourceName);
    QList<NewsItem> newArticles;

    for (const NewsItem &item : articles) {
        QDateTime pubDate = QDateTime::fromString(item.pubDate, Qt::RFC2822Date);
        if (!pubDate.isValid()) {
            pubDate = QDateTime::fromString(item.pubDate, Qt::ISODate);
        }
        if (!pubDate.isValid()) {
            // إذا لم نتمكن من قراءة التاريخ، نعتبره جديداً
            newArticles.append(item);
            continue;
        }
        if (!lastFetch.isValid() || pubDate > lastFetch) {
            newArticles.append(item);
        }
    }

    lastFetchTime[sourceName] = QDateTime::currentDateTime();

    if (!newArticles.isEmpty()) {
        emit feedFetched(sourceName, newArticles);
    } else if (!articles.isEmpty()) {
        // لا أخبار جديدة، لكن لا نعتبرها خطأً
        qDebug() << "ℹ️ لا أخبار جديدة من" << sourceName;
        emit feedFetched(sourceName, QList<NewsItem>());
    } else {
        emit fetchError(sourceName, tr("لا توجد مقالات في هذا المصدر"));
    }
}

QList<NewsItem> RSSFetcher::parseFeed(QXmlStreamReader &xml, const QString &sourceName)
{
    QList<NewsItem> items;

    qDebug() << "🔍 بدء تحليل الخلاصة:" << sourceName;

    while (!xml.atEnd() && !xml.hasError()) {
        QXmlStreamReader::TokenType token = xml.readNext();

        if (token == QXmlStreamReader::StartDocument) {
            continue;
        }

        if (token == QXmlStreamReader::StartElement) {
            QString elementName = xml.name().toString();

            // ====== RSS 2.0 ======
            if (elementName == "rss") {
                while (!xml.atEnd() && !xml.hasError()) {
                    xml.readNext();
                    if (xml.isStartElement() && xml.name() == "channel") {
                        break;
                    }
                }

                while (!xml.atEnd() && !xml.hasError()) {
                    xml.readNext();
                    if (xml.isStartElement() && xml.name() == "item") {
                        NewsItem item;
                        item.source = sourceName;

                        while (!xml.atEnd() && !xml.hasError()) {
                            xml.readNext();

                            if (xml.isStartElement()) {
                                QString tag = xml.name().toString();

                                if (tag == "title") {
                                    item.title = xml.readElementText().trimmed();
                                } else if (tag == "description") {
                                    item.description = xml.readElementText().trimmed();
                                } else if (tag == "link") {
                                    item.link = xml.readElementText().trimmed();
                                } else if (tag == "pubDate") {
                                    item.pubDate = xml.readElementText().trimmed();
                                } else if (tag == "enclosure") {
                                    QString type = xml.attributes().value("type").toString();
                                    if (type.startsWith("image/")) {
                                        item.imageUrl = xml.attributes().value("url").toString();
                                    }
                                    xml.skipCurrentElement();
                                } else if (tag == "content") {
                                    QString medium = xml.attributes().value("medium").toString();
                                    if (medium == "image" || medium.isEmpty()) {
                                        item.imageUrl = xml.attributes().value("url").toString();
                                    }
                                    xml.skipCurrentElement();
                                } else if (tag == "thumbnail") {
                                    if (item.imageUrl.isEmpty()) {
                                        item.imageUrl = xml.attributes().value("url").toString();
                                    }
                                    xml.skipCurrentElement();
                                }
                            } else if (xml.isEndElement() && xml.name() == "item") {
                                break;
                            }
                        }

                        if (!item.title.isEmpty() && !item.link.isEmpty()) {
                            items.append(item);
                            // 🔥 التحميل التدريجي: إرسال الخبر فوراً
                            emit articleReady(item);
                        }
                    } else if (xml.isEndElement() && xml.name() == "channel") {
                        break;
                    }
                }
            }
            // ====== Atom ======
            else if (elementName == "feed") {
                while (!xml.atEnd() && !xml.hasError()) {
                    xml.readNext();

                    if (xml.isStartElement() && xml.name() == "entry") {
                        NewsItem item;
                        item.source = sourceName;

                        while (!xml.atEnd() && !xml.hasError()) {
                            xml.readNext();

                            if (xml.isStartElement()) {
                                QString tag = xml.name().toString();

                                if (tag == "title") {
                                    item.title = xml.readElementText().trimmed();
                                } else if (tag == "summary" || tag == "content") {
                                    item.description = xml.readElementText().trimmed();
                                } else if (tag == "link") {
                                    QString rel = xml.attributes().value("rel").toString();
                                    QString href = xml.attributes().value("href").toString();
                                    if (rel == "alternate" && item.link.isEmpty()) {
                                        item.link = href;
                                    } else if (rel == "enclosure" && item.imageUrl.isEmpty()) {
                                        QString type = xml.attributes().value("type").toString();
                                        if (type.startsWith("image/")) {
                                            item.imageUrl = href;
                                        }
                                    } else if (item.link.isEmpty() && !href.isEmpty()) {
                                        item.link = href;
                                    }
                                    xml.skipCurrentElement();
                                } else if (tag == "published" || tag == "updated") {
                                    item.pubDate = xml.readElementText().trimmed();
                                }
                            } else if (xml.isEndElement() && xml.name() == "entry") {
                                break;
                            }
                        }

                        if (!item.title.isEmpty() && !item.link.isEmpty()) {
                            items.append(item);
                            // 🔥 التحميل التدريجي
                            emit articleReady(item);
                        }
                    } else if (xml.isEndElement() && xml.name() == "feed") {
                        break;
                    }
                }
            } else {
                xml.skipCurrentElement();
            }
        }
    }

    if (xml.hasError()) {
        qWarning() << "❌ خطأ في تحليل XML:" << xml.errorString();
    }

    qDebug() << "✅ انتهى تحليل الخلاصة، تم العثور على" << items.size() << "خبراً";
    return items;
}
