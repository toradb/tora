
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
#include "core/tosettingtab.h"

#include <QLabel>
#include <QMenu>
#include <QAction>

class QComboBox;
class QSplitter;
class QTabWidget;
class QTreeWidget;
class QTreeWidgetItem;
class QTableWidget;

class toConnection;
class toResultTableView;
class toRefreshCombo;
class toResultItem;

/**
 * RAC (Real Application Clusters) Monitor Tool
 *
 * Provides comprehensive monitoring of Oracle RAC environments including:
 * - Instance overview (GV$INSTANCE)
 * - Global sessions (GV$SESSION)
 * - Interconnect statistics (GV$CLUSTER_INTERCONNECTS)
 * - Global Cache / Cache Fusion statistics (GV$GC_ELEMENT)
 * - Global Enqueue Services (GV$GES_ENQUEUE)
 * - Service monitoring across nodes
 * - Global lock monitoring (GV$LOCK)
 * - Global SQL statistics (GV$SQL)
 */
class toRACMonitor : public toToolWidget
{
    Q_OBJECT;

    typedef toToolWidget super;

public:
    toRACMonitor(QWidget *parent, toConnection &connection);
    virtual ~toRACMonitor();

public slots:
    void slotRefresh(void);
    void slotChangeTab(int index);
    virtual void slotWindowActivated(toToolWidget *widget);

private:
    void setupInstanceTab();
    void setupSessionTab();
    void setupInterconnectTab();
    void setupCacheFusionTab();
    void setupGESTab();
    void setupServiceTab();
    void setupGlobalLockTab();
    void setupGlobalSQLTab();

    QTabWidget        *Tabs;
    toRefreshCombo    *Refresh;
    QMenu             *ToolMenu;
    QAction           *refreshAct;

    // Tabs
    toResultTableView *InstanceView;
    toResultTableView *GlobalSessionView;
    toResultTableView *InterconnectView;
    toResultTableView *CacheFusionView;
    toResultTableView *GESView;
    toResultTableView *ServiceView;
    toResultTableView *GlobalLockView;
    toResultTableView *GlobalSQLView;
};
