#ifndef NEWSTICKER_H
#define NEWSTICKER_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QStringList>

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
class NewsTicker : public QWidget
{
    Q_OBJECT
public:
    explicit NewsTicker(QWidget *parent = nullptr);

    // تحديث كامل (يستبدل القائمة الحالية)
    void updateTicker(const QStringList &titles,
                      const QStringList &sources,
                      const QStringList &pubDates);

    // 🔥 إضافة خبر واحد (للتحميل التدريجي)
    void addNews(const QString &title, const QString &source, const QString &pubDate);

    // تحديد المصدر الحالي
    void setCurrentSource(const QString &sourceName);

    // بدء/إيقاف التشغيل التلقائي
    void startAutoPlay();
    void stopAutoPlay();

signals:
    void newsChanged(const QString &title);
    void sourceChanged(const QString &source);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void nextNewsAuto();
    void onAnimationFinished();

private:
    void initUI();
    void updateContent(const QString &title, const QString &source, const QString &pubDate);
    void nextNews();
    void prevNews();
    void switchToNextSource();
    bool isNewsRepeated(const QString &title) const;
    QString extractMainSource(const QString &sourceList) const;
    QString getUniqueSource(const QString &currentTitle) const;

    QLabel *titleLabel;
    QLabel *sourceLabel;
    QWidget *contentWidget;

    QStringList titles;
    QStringList sources;
    QStringList pubDates;

    int currentIndex;
    QString currentSource;
    bool isAnimating;
    int autoPlayInterval;

    QTimer *autoPlayTimer;
    QPropertyAnimation *fadeOutAnim;
    QPropertyAnimation *fadeInAnim;
    QParallelAnimationGroup *animationGroup;
};

#endif // NEWSTICKER_H
