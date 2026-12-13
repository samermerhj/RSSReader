#include "SearchDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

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

SearchDialog::SearchDialog(DatabaseManager *dbManager, QWidget *parent)
    : QDialog(parent)
    , m_dbManager(dbManager)
{
    setWindowTitle(tr("🔍 البحث في الأرشيف"));
    setMinimumSize(650, 500);

    QVBoxLayout *layout = new QVBoxLayout(this);

    // حقل البحث
    QHBoxLayout *searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("أدخل كلمة للبحث في العناوين والوصف..."));
    m_searchEdit->setStyleSheet("QLineEdit { padding: 8px; font-size: 14px; }");
    searchLayout->addWidget(m_searchEdit);

    QPushButton *searchBtn = new QPushButton(tr("🔍 بحث"), this);
    searchBtn->setStyleSheet(R"(
        QPushButton {
            padding: 8px 20px;
            font-weight: bold;
            background-color: #3498db;
            color: white;
            border-radius: 4px;
            border: none;
            font-size: 13px;
        }
        QPushButton:hover { background-color: #2980b9; }
    )");
    connect(searchBtn, &QPushButton::clicked, this, &SearchDialog::onSearch);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &SearchDialog::onSearch);
    searchLayout->addWidget(searchBtn);

    layout->addLayout(searchLayout);

    // قائمة النتائج
    m_resultsList = new QListWidget(this);
    m_resultsList->setStyleSheet("QListWidget { font-size: 13px; }");
    connect(m_resultsList, &QListWidget::itemDoubleClicked,
            this, &SearchDialog::onItemDoubleClicked);
    layout->addWidget(m_resultsList);

    // زر الإغلاق
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    QPushButton *closeBtn = new QPushButton(tr("إغلاق"), this);
    closeBtn->setStyleSheet("QPushButton { padding: 6px 16px; font-size: 13px; }");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnLayout->addWidget(closeBtn);
    layout->addLayout(btnLayout);
}

void SearchDialog::onSearch()
{
    QString query = m_searchEdit->text().trimmed();
    if (query.isEmpty()) {
        QMessageBox::information(this, tr("تنبيه"), tr("أدخل كلمة للبحث"));
        return;
    }

    m_results = m_dbManager->searchNews(query);
    m_resultsList->clear();

    if (m_results.isEmpty()) {
        m_resultsList->addItem(tr("❌ لا توجد نتائج مطابقة"));
        return;
    }

    for (const NewsItem &item : m_results) {
        QString displayText = QString("📰 %1\n📌 %2 | 🕒 %3")
                              .arg(item.title)
                              .arg(item.source)
                              .arg(item.pubDate);
        m_resultsList->addItem(displayText);
    }
}

void SearchDialog::onItemDoubleClicked(QListWidgetItem *item)
{
    if (!item || m_results.isEmpty()) return;
    int row = m_resultsList->row(item);
    if (row >= 0 && row < m_results.size()) {
        accept();
    }
}
