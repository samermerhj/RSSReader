#ifndef SEARCHDIALOG_H
#define SEARCHDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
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
class SearchDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SearchDialog(DatabaseManager *dbManager, QWidget *parent = nullptr);

    QList<NewsItem> getResults() const { return m_results; }

private slots:
    void onSearch();
    void onItemDoubleClicked(QListWidgetItem *item);

private:
    DatabaseManager *m_dbManager;
    QLineEdit *m_searchEdit;
    QListWidget *m_resultsList;
    QList<NewsItem> m_results;
};

#endif // SEARCHDIALOG_H
