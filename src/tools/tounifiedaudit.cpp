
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

#include "tools/tounifiedaudit.h"
#include "core/utils.h"
#include "core/tochangeconnection.h"
#include "core/totool.h"
#include "core/tosql.h"
#include "core/toglobalevent.h"
#include "widgets/torefreshcombo.h"
#include "tools/toresulttableview.h"

#include <QLayout>
#include <QToolBar>
#include <QTabWidget>

#include "icons/refresh.xpm"
#include "icons/tosecurity.xpm"

// ==================== SQL Queries for Unified Auditing ====================

// Recent Unified Audit Trail entries (Oracle 12c+)
static toSQL SQLUnifiedAuditTrail(
    "toUnifiedAudit:AuditTrail",
    "SELECT event_timestamp \"Timestamp\",\n"
    "       dbusername \"DB User\",\n"
    "       action_name \"Action\",\n"
    "       object_schema \"Schema\",\n"
    "       object_name \"Object\",\n"
    "       sql_text \"SQL Text\",\n"
    "       return_code \"Return Code\",\n"
    "       os_username \"OS User\",\n"
    "       userhost \"Host\",\n"
    "       authentication_type \"Auth Type\",\n"
    "       dbproxy_username \"Proxy User\",\n"
    "       global_userid \"Global User\",\n"
    "       client_program_name \"Client Program\",\n"
    "       unified_audit_policies \"Policies\",\n"
    "       audit_type \"Audit Type\"\n"
    "  FROM unified_audit_trail\n"
    " WHERE event_timestamp > SYSDATE - 1\n"
    " ORDER BY event_timestamp DESC\n"
    " FETCH FIRST 500 ROWS ONLY",
    "Recent unified audit trail entries (last 24 hours)",
    "1201",
    "Oracle");

// Audit Policies
static toSQL SQLAuditPolicies(
    "toUnifiedAudit:Policies",
    "SELECT policy_name \"Policy Name\",\n"
    "       audit_condition \"Condition\",\n"
    "       condition_eval_opt \"Eval Option\",\n"
    "       audit_option \"Audit Option\",\n"
    "       audit_option_type \"Option Type\",\n"
    "       object_schema \"Schema\",\n"
    "       object_name \"Object\",\n"
    "       object_type \"Object Type\",\n"
    "       common \"Common\",\n"
    "       inherited \"Inherited\"\n"
    "  FROM audit_unified_policies\n"
    " ORDER BY policy_name, audit_option",
    "Unified audit policies",
    "1201",
    "Oracle");

// Enabled Audit Policies
static toSQL SQLEnabledAuditPolicies(
    "toUnifiedAudit:EnabledPolicies",
    "SELECT policy_name \"Policy Name\",\n"
    "       enabled_option \"Enabled For\",\n"
    "       entity_name \"Entity\",\n"
    "       entity_type \"Entity Type\",\n"
    "       success \"Success\",\n"
    "       failure \"Failure\"\n"
    "  FROM audit_unified_enabled_policies\n"
    " ORDER BY policy_name, entity_name",
    "Enabled unified audit policies",
    "1201",
    "Oracle");

// Privilege and Role Analysis
static toSQL SQLPrivilegeRoles(
    "toUnifiedAudit:Privileges",
    "SELECT grantee \"Grantee\",\n"
    "       granted_role \"Role\",\n"
    "       admin_option \"Admin Option\",\n"
    "       delegate_option \"Delegate Option\",\n"
    "       default_role \"Default Role\",\n"
    "       common \"Common\",\n"
    "       inherited \"Inherited\"\n"
    "  FROM dba_role_privs\n"
    " WHERE grantee NOT IN ('SYS','SYSTEM','PUBLIC','OUTLN','DBSNMP','DBA','CONNECT','RESOURCE')\n"
    " ORDER BY grantee, granted_role",
    "Role privileges for non-system users (Oracle 12c+)",
    "1201",
    "Oracle");

// Pre-12c fallback for role privileges
static toSQL SQLPrivilegeRolesOld(
    "toUnifiedAudit:Privileges",
    "SELECT grantee \"Grantee\",\n"
    "       granted_role \"Role\",\n"
    "       admin_option \"Admin Option\",\n"
    "       default_role \"Default Role\"\n"
    "  FROM dba_role_privs\n"
    " WHERE grantee NOT IN ('SYS','SYSTEM','PUBLIC','OUTLN','DBSNMP','DBA','CONNECT','RESOURCE')\n"
    " ORDER BY grantee, granted_role",
    "",
    "0900",
    "Oracle");

// TDE (Transparent Data Encryption) Status
static toSQL SQLTDEStatus(
    "toUnifiedAudit:TDEStatus",
    "SELECT t.name \"Tablespace\",\n"
    "       NVL(e.encryptionalg, 'NONE') \"Algorithm\",\n"
    "       NVL(e.encryptedts, 'NO') \"Encrypted\",\n"
    "       e.status \"Status\",\n"
    "       k.key_id \"Key ID\",\n"
    "       k.creator \"Creator\",\n"
    "       k.creation_time \"Created\",\n"
    "       k.activation_time \"Activated\"\n"
    "  FROM v$tablespace t\n"
    "       LEFT JOIN v$encrypted_tablespaces e ON (t.ts# = e.ts#)\n"
    "       LEFT JOIN v$encryption_keys k ON (e.masterkeyid = RAWTOHEX(k.key_id))\n"
    " ORDER BY t.name",
    "TDE encryption status by tablespace",
    "1201",
    "Oracle");

// Pre-12c fallback - simplified TDE view
static toSQL SQLTDEStatusOld(
    "toUnifiedAudit:TDEStatus",
    "SELECT t.name \"Tablespace\",\n"
    "       NVL(e.encryptionalg, 'NONE') \"Algorithm\",\n"
    "       NVL(e.encryptedts, 'NO') \"Encrypted\"\n"
    "  FROM v$tablespace t\n"
    "       LEFT JOIN v$encrypted_tablespaces e ON (t.ts# = e.ts#)\n"
    " ORDER BY t.name",
    "",
    "1100",
    "Oracle");

// ==================== Tool Registration ====================

class toUnifiedAuditTool : public toTool
{
protected:
    const char **pictureXPM(void) override
    {
        return const_cast<const char**>(tosecurity_xpm);
    }
public:
    toUnifiedAuditTool() : toTool(10006, "Unified Audit")
    { }

    const char *menuItem() override
    {
        return "Unified Audit";
    }

    toToolWidget* toolWindow(QWidget *parent, toConnection &connection) override
    {
        if (connection.providerIs("Oracle"))
            return new toUnifiedAudit(parent, connection);
        return NULL;
    }

    bool canHandle(const toConnection &conn) override
    {
        return conn.providerIs("Oracle");
    }

    void closeWindow(toConnection &connection) override {};
};

static toUnifiedAuditTool UnifiedAuditTool;

// ==================== Implementation ====================

toUnifiedAudit::toUnifiedAudit(QWidget *parent, toConnection &connection)
    : toToolWidget(UnifiedAuditTool, "unifiedaudit.html", parent, connection, "toUnifiedAudit")
    , AuditTrailView(NULL)
    , PoliciesView(NULL)
    , EnabledPoliciesView(NULL)
    , PrivilegesView(NULL)
    , TDEView(NULL)
{
    QToolBar *toolbar = Utils::toAllocBar(this, tr("Unified Audit"));
    layout()->addWidget(toolbar);

    refreshAct = toolbar->addAction(
        QIcon(QPixmap(const_cast<const char**>(refresh_xpm))),
        tr("Refresh"),
        this,
        SLOT(slotRefresh()));
    refreshAct->setShortcut(QKeySequence::Refresh);

    toolbar->addSeparator();

    toolbar->addWidget(new QLabel(tr("Refresh") + " ", toolbar));
    Refresh = new toRefreshCombo(toolbar);
    toolbar->addWidget(Refresh);
    connect(Refresh, SIGNAL(activated(const QString &)), this, SLOT(slotRefresh()));

    toolbar->addWidget(new Utils::toSpacer());

    new toChangeConnection(toolbar);

    // Create tabs
    Tabs = new QTabWidget(this);
    layout()->addWidget(Tabs);

    // Audit Trail tab
    AuditTrailView = new toResultTableView(true, false, Tabs);
    AuditTrailView->setObjectName("AuditTrailView");
    AuditTrailView->setSQL(SQLUnifiedAuditTrail);
    Tabs->addTab(AuditTrailView, tr("Audit Trail"));

    // Policies tab
    PoliciesView = new toResultTableView(true, false, Tabs);
    PoliciesView->setObjectName("PoliciesView");
    PoliciesView->setSQL(SQLAuditPolicies);
    Tabs->addTab(PoliciesView, tr("Policies"));

    // Enabled Policies tab
    EnabledPoliciesView = new toResultTableView(true, false, Tabs);
    EnabledPoliciesView->setObjectName("EnabledPoliciesView");
    EnabledPoliciesView->setSQL(SQLEnabledAuditPolicies);
    Tabs->addTab(EnabledPoliciesView, tr("Enabled Policies"));

    // Privileges & Roles tab
    PrivilegesView = new toResultTableView(true, false, Tabs);
    PrivilegesView->setObjectName("PrivilegesView");
    PrivilegesView->setSQL(SQLPrivilegeRoles);
    Tabs->addTab(PrivilegesView, tr("Privileges & Roles"));

    // TDE Status tab
    TDEView = new toResultTableView(true, false, Tabs);
    TDEView->setObjectName("TDEView");
    TDEView->setSQL(SQLTDEStatus);
    Tabs->addTab(TDEView, tr("TDE Status"));

    connect(Tabs, SIGNAL(currentChanged(int)), this, SLOT(slotChangeTab(int)));

    slotRefresh();
}

toUnifiedAudit::~toUnifiedAudit()
{
}

void toUnifiedAudit::slotRefresh(void)
{
    int currentTab = Tabs->currentIndex();

    try
    {
        switch (currentTab)
        {
        case 0:
            if (AuditTrailView) AuditTrailView->refreshWithParams(toQueryParams());
            break;
        case 1:
            if (PoliciesView) PoliciesView->refreshWithParams(toQueryParams());
            break;
        case 2:
            if (EnabledPoliciesView) EnabledPoliciesView->refreshWithParams(toQueryParams());
            break;
        case 3:
            if (PrivilegesView) PrivilegesView->refreshWithParams(toQueryParams());
            break;
        case 4:
            if (TDEView) TDEView->refreshWithParams(toQueryParams());
            break;
        }
    }
    TOCATCH;
}

void toUnifiedAudit::slotChangeTab(int index)
{
    slotRefresh();
}

void toUnifiedAudit::slotWindowActivated(toToolWidget *widget)
{
    if (widget == this)
    {
        if (!ToolMenu)
        {
            ToolMenu = new QMenu(tr("&Unified Audit"), this);
            ToolMenu->addAction(refreshAct);
        }
        toGlobalEventSingle::Instance().addCustomMenu(ToolMenu);
    }
    else
    {
        delete ToolMenu;
        ToolMenu = NULL;
    }
}
