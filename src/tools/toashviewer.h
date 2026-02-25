
/* BEGIN_COMMON_COPYRIGHT_HEADER
 *
 * TOra - An Oracle Toolkit for DBA's and developers
 *
 * Shared/mixed copyright is held throughout files in this product
 *
 * Portions Copyright (C) 2000-2001 Underscore AB
 * Portions Copyright (C) 2003-2005 Quest Software, Inc.
 * Portions Copyright (C) 2004-2013 Numerous Other Contributors
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation;  only version 2 of
 * the License is valid for this program.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program as the file COPYING.txt; if not, please see
 * http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt.
 *
 *      As a special exception, you have permission to link this program
 *      with the Oracle Client libraries and distribute executables, as long
 *      as you follow the requirements of the GNU GPL in regard to all of the
 *      software in the executable aside from Oracle client libraries.
 *
 * All trademarks belong to their respective owners.
 *
 * END_COMMON_COPYRIGHT_HEADER */

#pragma once

#include "widgets/totoolwidget.h"

#include <QLabel>
#include <QMenu>
#include <QAction>

class QTabWidget;
class QSplitter;
class QSpinBox;
class QDateTimeEdit;

class toConnection;
class toResultTableView;
class toRefreshCombo;

/**
 * Active Session History (ASH) Viewer
 *
 * Provides analysis of Oracle Active Session History data including:
 * - Recent ASH samples with wait event breakdown
 * - Top SQL by ASH activity
 * - Top wait events summary
 * - ASH by session/user
 * - Real-Time SQL Monitoring (V$SQL_MONITOR) for Oracle 11g+
 */
class toASHViewer : public toToolWidget
{
    Q_OBJECT;

    typedef toToolWidget super;

public:
    toASHViewer(QWidget *parent, toConnection &connection);
    virtual ~toASHViewer();

public slots:
    void slotRefresh(void);
    void slotChangeTab(int index);
    virtual void slotWindowActivated(toToolWidget *widget);

private:
    QTabWidget        *Tabs;
    toRefreshCombo    *Refresh;
    QSpinBox          *MinutesSpin;
    QMenu             *ToolMenu;
    QAction           *refreshAct;

    // Tabs
    toResultTableView *ASHRecentView;
    toResultTableView *TopSQLView;
    toResultTableView *TopEventsView;
    toResultTableView *TopSessionsView;
    toResultTableView *SQLMonitorView;
};
