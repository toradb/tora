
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

#include "tools/toracmonitor.h"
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
#include <QSplitter>

#include "icons/refresh.xpm"
#include "icons/tosession.xpm"

// ==================== SQL Queries for RAC Monitoring ====================

// GV$INSTANCE - Overview of all RAC instances
static toSQL SQLRACInstances(
    "toRACMonitor:Instances",
    "SELECT inst_id \"Inst ID\",\n"
    "       instance_number \"Instance#\",\n"
    "       instance_name \"Instance Name\",\n"
    "       host_name \"Host Name\",\n"
    "       version \"Version\",\n"
    "       startup_time \"Startup Time\",\n"
    "       status \"Status\",\n"
    "       parallel \"Parallel\",\n"
    "       thread# \"Thread#\",\n"
    "       archiver \"Archiver\",\n"
    "       log_switch_wait \"Log Switch Wait\",\n"
    "       logins \"Logins\",\n"
    "       shutdown_pending \"Shutdown Pending\",\n"
    "       database_status \"DB Status\",\n"
    "       instance_role \"Instance Role\",\n"
    "       active_state \"Active State\",\n"
    "       blocked \"Blocked\"\n"
    "  FROM gv$instance\n"
    " ORDER BY inst_id",
    "List all RAC instances",
    "1000",
    "Oracle");

// Oracle 19c+ version with additional columns
static toSQL SQLRACInstances19c(
    "toRACMonitor:Instances",
    "SELECT inst_id \"Inst ID\",\n"
    "       instance_number \"Instance#\",\n"
    "       instance_name \"Instance Name\",\n"
    "       host_name \"Host Name\",\n"
    "       version_full \"Full Version\",\n"
    "       startup_time \"Startup Time\",\n"
    "       status \"Status\",\n"
    "       parallel \"Parallel\",\n"
    "       thread# \"Thread#\",\n"
    "       archiver \"Archiver\",\n"
    "       log_switch_wait \"Log Switch Wait\",\n"
    "       logins \"Logins\",\n"
    "       shutdown_pending \"Shutdown Pending\",\n"
    "       database_status \"DB Status\",\n"
    "       instance_role \"Instance Role\",\n"
    "       active_state \"Active State\",\n"
    "       blocked \"Blocked\",\n"
    "       con_id \"Container ID\",\n"
    "       instance_mode \"Instance Mode\",\n"
    "       edition \"Edition\"\n"
    "  FROM gv$instance\n"
    " ORDER BY inst_id",
    "",
    "1900",
    "Oracle");

// GV$SESSION - Global sessions across all RAC nodes
static toSQL SQLRACSessions(
    "toRACMonitor:GlobalSessions",
    "SELECT a.inst_id \"Inst ID\",\n"
    "       a.sid \"SID\",\n"
    "       a.serial# \"Serial#\",\n"
    "       a.username \"Username\",\n"
    "       a.status \"Status\",\n"
    "       a.osuser \"OS User\",\n"
    "       a.machine \"Machine\",\n"
    "       a.program \"Program\",\n"
    "       a.module \"Module\",\n"
    "       a.action \"Action\",\n"
    "       a.sql_id \"SQL ID\",\n"
    "       a.event \"Wait Event\",\n"
    "       a.wait_class \"Wait Class\",\n"
    "       a.seconds_in_wait \"Seconds in Wait\",\n"
    "       a.state \"State\",\n"
    "       a.service_name \"Service\",\n"
    "       a.last_call_et \"Last Call (s)\",\n"
    "       a.logon_time \"Logon Time\",\n"
    "       a.blocking_session \"Blocking SID\",\n"
    "       a.blocking_instance \"Blocking Inst\"\n"
    "  FROM gv$session a\n"
    " WHERE a.type = 'USER'\n"
    " ORDER BY a.inst_id, a.sid",
    "List all sessions across RAC instances",
    "1000",
    "Oracle");

// GV$CLUSTER_INTERCONNECTS - Interconnect information
static toSQL SQLRACInterconnects(
    "toRACMonitor:Interconnects",
    "SELECT inst_id \"Inst ID\",\n"
    "       name \"Interface Name\",\n"
    "       ip_address \"IP Address\",\n"
    "       is_public \"Is Public\",\n"
    "       source \"Source\"\n"
    "  FROM gv$cluster_interconnects\n"
    " ORDER BY inst_id, name",
    "List RAC interconnect interfaces",
    "1000",
    "Oracle");

// Cache Fusion / Global Cache statistics
static toSQL SQLRACCacheFusion(
    "toRACMonitor:CacheFusion",
    "SELECT inst_id \"Inst ID\",\n"
    "       name \"Statistic\",\n"
    "       value \"Value\"\n"
    "  FROM gv$sysstat\n"
    " WHERE name LIKE 'gc%'\n"
    "    OR name LIKE 'global cache%'\n"
    "    OR name LIKE 'gcs%'\n"
    " ORDER BY inst_id, name",
    "Global Cache / Cache Fusion statistics",
    "1000",
    "Oracle");

// GV$GES_ENQUEUE - Global Enqueue Services
static toSQL SQLRACGES(
    "toRACMonitor:GESEnqueue",
    "SELECT inst_id \"Inst ID\",\n"
    "       handle \"Handle\",\n"
    "       grant_level \"Grant Level\",\n"
    "       request_level \"Request Level\",\n"
    "       resource_name1 \"Resource Name1\",\n"
    "       resource_name2 \"Resource Name2\",\n"
    "       pid \"PID\",\n"
    "       transaction_id0 \"TXN ID0\",\n"
    "       transaction_id1 \"TXN ID1\",\n"
    "       group_id \"Group ID\",\n"
    "       open_opt_deadlock \"Deadlock\",\n"
    "       open_opt_persistent \"Persistent\",\n"
    "       blocked \"Blocked\",\n"
    "       blocker \"Blocker\",\n"
    "       state \"State\"\n"
    "  FROM gv$ges_enqueue\n"
    " WHERE blocked = 1 OR blocker = 1\n"
    " ORDER BY inst_id",
    "GES enqueues with blocking or blocked status",
    "1000",
    "Oracle");

// Service monitoring across RAC nodes
static toSQL SQLRACServices(
    "toRACMonitor:Services",
    "SELECT inst_id \"Inst ID\",\n"
    "       service_id \"Service ID\",\n"
    "       name \"Service Name\",\n"
    "       network_name \"Network Name\",\n"
    "       creation_date \"Created\",\n"
    "       pdb \"PDB\",\n"
    "       con_id \"Container ID\"\n"
    "  FROM gv$services\n"
    " ORDER BY inst_id, name",
    "Services running across RAC nodes",
    "1201",
    "Oracle");

// Fallback for pre-12c
static toSQL SQLRACServicesOld(
    "toRACMonitor:Services",
    "SELECT inst_id \"Inst ID\",\n"
    "       service_id \"Service ID\",\n"
    "       name \"Service Name\",\n"
    "       network_name \"Network Name\",\n"
    "       creation_date \"Created\"\n"
    "  FROM gv$services\n"
    " ORDER BY inst_id, name",
    "",
    "1000",
    "Oracle");

// GV$LOCK - Global lock monitoring
static toSQL SQLRACGlobalLocks(
    "toRACMonitor:GlobalLocks",
    "SELECT l.inst_id \"Inst ID\",\n"
    "       l.sid \"SID\",\n"
    "       s.serial# \"Serial#\",\n"
    "       s.username \"Username\",\n"
    "       l.type \"Lock Type\",\n"
    "       l.id1 \"ID1\",\n"
    "       l.id2 \"ID2\",\n"
    "       DECODE(l.lmode,\n"
    "              0,'None',1,'Null',2,'Row-S',\n"
    "              3,'Row-X',4,'Share',5,'S/Row-X',\n"
    "              6,'Exclusive',l.lmode) \"Lock Mode\",\n"
    "       DECODE(l.request,\n"
    "              0,'None',1,'Null',2,'Row-S',\n"
    "              3,'Row-X',4,'Share',5,'S/Row-X',\n"
    "              6,'Exclusive',l.request) \"Request\",\n"
    "       l.ctime \"Hold Time (s)\",\n"
    "       l.block \"Blocking\",\n"
    "       s.program \"Program\",\n"
    "       s.machine \"Machine\"\n"
    "  FROM gv$lock l\n"
    "       JOIN gv$session s ON (l.inst_id = s.inst_id AND l.sid = s.sid)\n"
    " WHERE l.request > 0 OR l.block > 0\n"
    " ORDER BY l.inst_id, l.sid",
    "Global locks with blocking or waiting status",
    "1000",
    "Oracle");

// GV$SQL - Top SQL across all instances
static toSQL SQLRACGlobalSQL(
    "toRACMonitor:GlobalSQL",
    "SELECT inst_id \"Inst ID\",\n"
    "       sql_id \"SQL ID\",\n"
    "       plan_hash_value \"Plan Hash\",\n"
    "       executions \"Executions\",\n"
    "       buffer_gets \"Buffer Gets\",\n"
    "       disk_reads \"Disk Reads\",\n"
    "       rows_processed \"Rows\",\n"
    "       elapsed_time/1000000 \"Elapsed (s)\",\n"
    "       cpu_time/1000000 \"CPU (s)\",\n"
    "       CASE WHEN executions > 0 THEN buffer_gets/executions ELSE 0 END \"Gets/Exec\",\n"
    "       CASE WHEN executions > 0 THEN elapsed_time/executions/1000 ELSE 0 END \"Elapsed/Exec (ms)\",\n"
    "       parsing_schema_name \"Schema\",\n"
    "       module \"Module\",\n"
    "       SUBSTR(sql_text, 1, 200) \"SQL Text\"\n"
    "  FROM gv$sql\n"
    " WHERE executions > 0\n"
    " ORDER BY elapsed_time DESC\n"
    " FETCH FIRST 100 ROWS ONLY",
    "Top SQL statements across all RAC instances (Oracle 12c+)",
    "1201",
    "Oracle");

// Pre-12c version without FETCH FIRST
static toSQL SQLRACGlobalSQLOld(
    "toRACMonitor:GlobalSQL",
    "SELECT * FROM (\n"
    "SELECT inst_id \"Inst ID\",\n"
    "       sql_id \"SQL ID\",\n"
    "       plan_hash_value \"Plan Hash\",\n"
    "       executions \"Executions\",\n"
    "       buffer_gets \"Buffer Gets\",\n"
    "       disk_reads \"Disk Reads\",\n"
    "       rows_processed \"Rows\",\n"
    "       elapsed_time/1000000 \"Elapsed (s)\",\n"
    "       cpu_time/1000000 \"CPU (s)\",\n"
    "       CASE WHEN executions > 0 THEN buffer_gets/executions ELSE 0 END \"Gets/Exec\",\n"
    "       CASE WHEN executions > 0 THEN elapsed_time/executions/1000 ELSE 0 END \"Elapsed/Exec (ms)\",\n"
    "       parsing_schema_name \"Schema\",\n"
    "       module \"Module\",\n"
    "       SUBSTR(sql_text, 1, 200) \"SQL Text\"\n"
    "  FROM gv$sql\n"
    " WHERE executions > 0\n"
    " ORDER BY elapsed_time DESC\n"
    ") WHERE ROWNUM <= 100",
    "",
    "1000",
    "Oracle");

// ==================== Tool Registration ====================

class toRACMonitorTool : public toTool
{
protected:
    const char **pictureXPM(void) override
    {
        return const_cast<const char**>(tosession_xpm);
    }
public:
    toRACMonitorTool() : toTool(211, "RAC Monitor")
    { }

    const char *menuItem() override
    {
        return "RAC Monitor";
    }

    toToolWidget* toolWindow(QWidget *parent, toConnection &connection) override
    {
        if (connection.providerIs("Oracle"))
            return new toRACMonitor(parent, connection);
        return NULL;
    }

    bool canHandle(const toConnection &conn) override
    {
        return conn.providerIs("Oracle");
    }

    void closeWindow(toConnection &connection) override {};
};

static toRACMonitorTool RACMonitorTool;

// ==================== Implementation ====================

toRACMonitor::toRACMonitor(QWidget *parent, toConnection &connection)
    : toToolWidget(RACMonitorTool, "racmonitor.html", parent, connection, "toRACMonitor")
    , InstanceView(NULL)
    , GlobalSessionView(NULL)
    , InterconnectView(NULL)
    , CacheFusionView(NULL)
    , GESView(NULL)
    , ServiceView(NULL)
    , GlobalLockView(NULL)
    , GlobalSQLView(NULL)
{
    QToolBar *toolbar = Utils::toAllocBar(this, tr("RAC Monitor"));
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

    // Instance Overview tab
    InstanceView = new toResultTableView(true, false, Tabs);
    InstanceView->setObjectName("InstanceView");
    InstanceView->setSQL(SQLRACInstances);
    Tabs->addTab(InstanceView, tr("Instances"));

    // Global Sessions tab
    GlobalSessionView = new toResultTableView(true, false, Tabs);
    GlobalSessionView->setObjectName("GlobalSessionView");
    GlobalSessionView->setSQL(SQLRACSessions);
    Tabs->addTab(GlobalSessionView, tr("Global Sessions"));

    // Interconnect tab
    InterconnectView = new toResultTableView(true, false, Tabs);
    InterconnectView->setObjectName("InterconnectView");
    InterconnectView->setSQL(SQLRACInterconnects);
    Tabs->addTab(InterconnectView, tr("Interconnects"));

    // Cache Fusion tab
    CacheFusionView = new toResultTableView(true, false, Tabs);
    CacheFusionView->setObjectName("CacheFusionView");
    CacheFusionView->setSQL(SQLRACCacheFusion);
    Tabs->addTab(CacheFusionView, tr("Cache Fusion"));

    // GES Enqueue tab
    GESView = new toResultTableView(true, false, Tabs);
    GESView->setObjectName("GESView");
    GESView->setSQL(SQLRACGES);
    Tabs->addTab(GESView, tr("GES Enqueues"));

    // Services tab
    ServiceView = new toResultTableView(true, false, Tabs);
    ServiceView->setObjectName("ServiceView");
    ServiceView->setSQL(SQLRACServices);
    Tabs->addTab(ServiceView, tr("Services"));

    // Global Locks tab
    GlobalLockView = new toResultTableView(true, false, Tabs);
    GlobalLockView->setObjectName("GlobalLockView");
    GlobalLockView->setSQL(SQLRACGlobalLocks);
    Tabs->addTab(GlobalLockView, tr("Global Locks"));

    // Global SQL tab
    GlobalSQLView = new toResultTableView(true, false, Tabs);
    GlobalSQLView->setObjectName("GlobalSQLView");
    GlobalSQLView->setSQL(SQLRACGlobalSQL);
    Tabs->addTab(GlobalSQLView, tr("Global SQL"));

    connect(Tabs, SIGNAL(currentChanged(int)), this, SLOT(slotChangeTab(int)));

    slotRefresh();
}

toRACMonitor::~toRACMonitor()
{
}

void toRACMonitor::slotRefresh(void)
{
    int currentTab = Tabs->currentIndex();

    try
    {
        switch (currentTab)
        {
        case 0:
            if (InstanceView)
                InstanceView->refreshWithParams(toQueryParams());
            break;
        case 1:
            if (GlobalSessionView)
                GlobalSessionView->refreshWithParams(toQueryParams());
            break;
        case 2:
            if (InterconnectView)
                InterconnectView->refreshWithParams(toQueryParams());
            break;
        case 3:
            if (CacheFusionView)
                CacheFusionView->refreshWithParams(toQueryParams());
            break;
        case 4:
            if (GESView)
                GESView->refreshWithParams(toQueryParams());
            break;
        case 5:
            if (ServiceView)
                ServiceView->refreshWithParams(toQueryParams());
            break;
        case 6:
            if (GlobalLockView)
                GlobalLockView->refreshWithParams(toQueryParams());
            break;
        case 7:
            if (GlobalSQLView)
                GlobalSQLView->refreshWithParams(toQueryParams());
            break;
        }
    }
    TOCATCH;
}

void toRACMonitor::slotChangeTab(int index)
{
    slotRefresh();
}

void toRACMonitor::slotWindowActivated(toToolWidget *widget)
{
    if (widget == this)
    {
        if (!ToolMenu)
        {
            ToolMenu = new QMenu(tr("RAC &Monitor"), this);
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
