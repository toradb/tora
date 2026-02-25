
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
class toConnection;
class toResultTableView;
class toRefreshCombo;

/**
 * Unified Auditing Viewer (Oracle 12c+)
 *
 * Provides viewing of Oracle Unified Audit data including:
 * - Recent audit trail entries (UNIFIED_AUDIT_TRAIL)
 * - Audit policies (AUDIT_UNIFIED_POLICIES)
 * - Enabled audit policies (AUDIT_UNIFIED_ENABLED_POLICIES)
 * - Privilege and role analysis
 * - TDE (Transparent Data Encryption) status
 */
class toUnifiedAudit : public toToolWidget
{
    Q_OBJECT;

    typedef toToolWidget super;

public:
    toUnifiedAudit(QWidget *parent, toConnection &connection);
    virtual ~toUnifiedAudit();

public slots:
    void slotRefresh(void);
    void slotChangeTab(int index);
    virtual void slotWindowActivated(toToolWidget *widget);

private:
    QTabWidget        *Tabs;
    toRefreshCombo    *Refresh;
    QMenu             *ToolMenu;
    QAction           *refreshAct;

    toResultTableView *AuditTrailView;
    toResultTableView *PoliciesView;
    toResultTableView *EnabledPoliciesView;
    toResultTableView *PrivilegesView;
    toResultTableView *TDEView;
};
