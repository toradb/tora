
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

#include "tools/toashviewer.h"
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
#include <QSpinBox>

#include "icons/refresh.xpm"
#include "icons/clock.xpm"

// ==================== SQL Queries for ASH ====================

// Recent ASH samples - last N minutes
static toSQL SQLASHRecent(
    "toASHViewer:RecentASH",
    "SELECT sample_time \"Sample Time\",\n"
    "       session_id \"SID\",\n"
    "       session_serial# \"Serial#\",\n"
    "       user_id \"User ID\",\n"
    "       sql_id \"SQL ID\",\n"
    "       sql_child_number \"Child#\",\n"
    "       sql_plan_hash_value \"Plan Hash\",\n"
    "       session_state \"State\",\n"
    "       event \"Event\",\n"
    "       wait_class \"Wait Class\",\n"
    "       wait_time \"Wait Time\",\n"
    "       time_waited \"Time Waited\",\n"
    "       program \"Program\",\n"
    "       module \"Module\",\n"
    "       action \"Action\",\n"
    "       machine \"Machine\",\n"
    "       blocking_session \"Blocking SID\",\n"
    "       blocking_session_serial# \"Blocking Serial#\"\n"
    "  FROM v$active_session_history\n"
    " WHERE sample_time > SYSDATE - INTERVAL '15' MINUTE\n"
    " ORDER BY sample_time DESC",
    "Recent ASH samples (last 15 minutes)",
    "1100",
    "Oracle");

// Oracle 19c+ ASH with additional columns
static toSQL SQLASHRecent19c(
    "toASHViewer:RecentASH",
    "SELECT sample_time \"Sample Time\",\n"
    "       session_id \"SID\",\n"
    "       session_serial# \"Serial#\",\n"
    "       user_id \"User ID\",\n"
    "       sql_id \"SQL ID\",\n"
    "       sql_child_number \"Child#\",\n"
    "       sql_plan_hash_value \"Plan Hash\",\n"
    "       session_state \"State\",\n"
    "       event \"Event\",\n"
    "       wait_class \"Wait Class\",\n"
    "       wait_time \"Wait Time\",\n"
    "       time_waited \"Time Waited\",\n"
    "       program \"Program\",\n"
    "       module \"Module\",\n"
    "       action \"Action\",\n"
    "       machine \"Machine\",\n"
    "       blocking_session \"Blocking SID\",\n"
    "       blocking_session_serial# \"Blocking Serial#\",\n"
    "       con_id \"Container ID\",\n"
    "       in_parse \"In Parse\",\n"
    "       in_hard_parse \"In Hard Parse\",\n"
    "       in_sql_execution \"In SQL Exec\",\n"
    "       in_plsql_execution \"In PL/SQL\",\n"
    "       in_java_execution \"In Java\",\n"
    "       in_bind \"In Bind\",\n"
    "       in_cursor_close \"In Cursor Close\",\n"
    "       in_sequence_load \"In Seq Load\",\n"
    "       is_sqlid_current \"Is Current SQL\",\n"
    "       top_level_sql_id \"Top Level SQL ID\",\n"
    "       pga_allocated \"PGA Allocated\",\n"
    "       temp_space_allocated \"Temp Space\"\n"
    "  FROM v$active_session_history\n"
    " WHERE sample_time > SYSDATE - INTERVAL '15' MINUTE\n"
    " ORDER BY sample_time DESC",
    "",
    "1900",
    "Oracle");

// Top SQL by ASH activity
static toSQL SQLASHTopSQL(
    "toASHViewer:TopSQL",
    "SELECT sql_id \"SQL ID\",\n"
    "       COUNT(*) \"ASH Samples\",\n"
    "       COUNT(DISTINCT session_id) \"Sessions\",\n"
    "       ROUND(COUNT(*) * 100 / SUM(COUNT(*)) OVER(), 1) \"% Activity\",\n"
    "       SUM(CASE WHEN session_state = 'ON CPU' THEN 1 ELSE 0 END) \"CPU Samples\",\n"
    "       SUM(CASE WHEN wait_class = 'User I/O' THEN 1 ELSE 0 END) \"I/O Samples\",\n"
    "       SUM(CASE WHEN wait_class = 'Concurrency' THEN 1 ELSE 0 END) \"Lock Samples\",\n"
    "       SUM(CASE WHEN wait_class NOT IN ('User I/O','Concurrency','Idle') AND session_state != 'ON CPU' THEN 1 ELSE 0 END) \"Other Samples\",\n"
    "       MIN(sample_time) \"First Seen\",\n"
    "       MAX(sample_time) \"Last Seen\",\n"
    "       (SELECT SUBSTR(sql_text, 1, 200) FROM v$sql sq WHERE sq.sql_id = ash.sql_id AND ROWNUM = 1) \"SQL Text\"\n"
    "  FROM v$active_session_history ash\n"
    " WHERE sample_time > SYSDATE - INTERVAL '15' MINUTE\n"
    "   AND sql_id IS NOT NULL\n"
    " GROUP BY sql_id\n"
    " ORDER BY COUNT(*) DESC",
    "Top SQL by ASH activity",
    "1100",
    "Oracle");

// Top Wait Events from ASH
static toSQL SQLASHTopEvents(
    "toASHViewer:TopEvents",
    "SELECT NVL(event, 'ON CPU') \"Event\",\n"
    "       NVL(wait_class, 'CPU') \"Wait Class\",\n"
    "       COUNT(*) \"Samples\",\n"
    "       ROUND(COUNT(*) * 100 / SUM(COUNT(*)) OVER(), 1) \"% Activity\",\n"
    "       COUNT(DISTINCT session_id) \"Sessions\",\n"
    "       COUNT(DISTINCT sql_id) \"SQL IDs\"\n"
    "  FROM v$active_session_history\n"
    " WHERE sample_time > SYSDATE - INTERVAL '15' MINUTE\n"
    " GROUP BY event, wait_class\n"
    " ORDER BY COUNT(*) DESC",
    "Top wait events from ASH",
    "1100",
    "Oracle");

// Top Sessions from ASH
static toSQL SQLASHTopSessions(
    "toASHViewer:TopSessions",
    "SELECT session_id \"SID\",\n"
    "       session_serial# \"Serial#\",\n"
    "       user_id \"User ID\",\n"
    "       COUNT(*) \"Samples\",\n"
    "       ROUND(COUNT(*) * 100 / SUM(COUNT(*)) OVER(), 1) \"% Activity\",\n"
    "       SUM(CASE WHEN session_state = 'ON CPU' THEN 1 ELSE 0 END) \"CPU\",\n"
    "       SUM(CASE WHEN session_state = 'WAITING' THEN 1 ELSE 0 END) \"Waiting\",\n"
    "       MAX(program) \"Program\",\n"
    "       MAX(module) \"Module\",\n"
    "       MAX(machine) \"Machine\",\n"
    "       COUNT(DISTINCT sql_id) \"SQL IDs\"\n"
    "  FROM v$active_session_history\n"
    " WHERE sample_time > SYSDATE - INTERVAL '15' MINUTE\n"
    " GROUP BY session_id, session_serial#, user_id\n"
    " ORDER BY COUNT(*) DESC",
    "Top sessions from ASH",
    "1100",
    "Oracle");

// Real-Time SQL Monitoring (V$SQL_MONITOR) - Oracle 11g+
static toSQL SQLSQLMonitor(
    "toASHViewer:SQLMonitor",
    "SELECT sql_id \"SQL ID\",\n"
    "       sql_exec_id \"Exec ID\",\n"
    "       sql_exec_start \"Exec Start\",\n"
    "       status \"Status\",\n"
    "       username \"Username\",\n"
    "       module \"Module\",\n"
    "       service_name \"Service\",\n"
    "       ROUND(elapsed_time/1000000, 2) \"Elapsed (s)\",\n"
    "       ROUND(cpu_time/1000000, 2) \"CPU (s)\",\n"
    "       buffer_gets \"Buffer Gets\",\n"
    "       disk_reads \"Disk Reads\",\n"
    "       ROUND(physical_read_bytes/1048576, 2) \"Phys Read (MB)\",\n"
    "       ROUND(physical_write_bytes/1048576, 2) \"Phys Write (MB)\",\n"
    "       fetches \"Fetches\",\n"
    "       SUBSTR(sql_text, 1, 200) \"SQL Text\"\n"
    "  FROM v$sql_monitor\n"
    " WHERE status IN ('EXECUTING', 'DONE (ALL ROWS)', 'DONE (ERROR)', 'DONE (FIRST N ROWS)', 'DONE')\n"
    "   AND sql_exec_start > SYSDATE - INTERVAL '60' MINUTE\n"
    " ORDER BY elapsed_time DESC",
    "Real-Time SQL Monitoring (requires MONITOR hint or >5s CPU/IO)",
    "1100",
    "Oracle");

// Oracle 19c+ SQL Monitor with additional columns
static toSQL SQLSQLMonitor19c(
    "toASHViewer:SQLMonitor",
    "SELECT sql_id \"SQL ID\",\n"
    "       sql_exec_id \"Exec ID\",\n"
    "       sql_exec_start \"Exec Start\",\n"
    "       status \"Status\",\n"
    "       username \"Username\",\n"
    "       module \"Module\",\n"
    "       service_name \"Service\",\n"
    "       ROUND(elapsed_time/1000000, 2) \"Elapsed (s)\",\n"
    "       ROUND(cpu_time/1000000, 2) \"CPU (s)\",\n"
    "       buffer_gets \"Buffer Gets\",\n"
    "       disk_reads \"Disk Reads\",\n"
    "       ROUND(physical_read_bytes/1048576, 2) \"Phys Read (MB)\",\n"
    "       ROUND(physical_write_bytes/1048576, 2) \"Phys Write (MB)\",\n"
    "       fetches \"Fetches\",\n"
    "       con_id \"Container ID\",\n"
    "       sql_plan_hash_value \"Plan Hash\",\n"
    "       SUBSTR(sql_text, 1, 200) \"SQL Text\"\n"
    "  FROM v$sql_monitor\n"
    " WHERE status IN ('EXECUTING', 'DONE (ALL ROWS)', 'DONE (ERROR)', 'DONE (FIRST N ROWS)', 'DONE')\n"
    "   AND sql_exec_start > SYSDATE - INTERVAL '60' MINUTE\n"
    " ORDER BY elapsed_time DESC",
    "",
    "1900",
    "Oracle");

// ==================== Tool Registration ====================

class toASHViewerTool : public toTool
{
protected:
    const char **pictureXPM(void) override
    {
        return const_cast<const char**>(clock_xpm);
    }
public:
    toASHViewerTool() : toTool(10004, "ASH Viewer")
    { }

    const char *menuItem() override
    {
        return "ASH Viewer";
    }

    toToolWidget* toolWindow(QWidget *parent, toConnection &connection) override
    {
        if (connection.providerIs("Oracle"))
            return new toASHViewer(parent, connection);
        return NULL;
    }

    bool canHandle(const toConnection &conn) override
    {
        return conn.providerIs("Oracle");
    }

    void closeWindow(toConnection &connection) override {};
};

static toASHViewerTool ASHViewerTool;

// ==================== Implementation ====================

toASHViewer::toASHViewer(QWidget *parent, toConnection &connection)
    : toToolWidget(ASHViewerTool, "ashviewer.html", parent, connection, "toASHViewer")
    , ASHRecentView(NULL)
    , TopSQLView(NULL)
    , TopEventsView(NULL)
    , TopSessionsView(NULL)
    , SQLMonitorView(NULL)
{
    QToolBar *toolbar = Utils::toAllocBar(this, tr("ASH Viewer"));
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

    toolbar->addSeparator();

    toolbar->addWidget(new QLabel(tr("Minutes") + " ", toolbar));
    MinutesSpin = new QSpinBox(toolbar);
    MinutesSpin->setRange(1, 1440);
    MinutesSpin->setValue(15);
    MinutesSpin->setToolTip(tr("Number of minutes to look back in ASH"));
    toolbar->addWidget(MinutesSpin);

    toolbar->addWidget(new Utils::toSpacer());

    new toChangeConnection(toolbar);

    // Create tabs
    Tabs = new QTabWidget(this);
    layout()->addWidget(Tabs);

    // Recent ASH samples tab
    ASHRecentView = new toResultTableView(true, false, Tabs);
    ASHRecentView->setObjectName("ASHRecentView");
    ASHRecentView->setSQL(SQLASHRecent);
    Tabs->addTab(ASHRecentView, tr("Recent ASH"));

    // Top SQL tab
    TopSQLView = new toResultTableView(true, false, Tabs);
    TopSQLView->setObjectName("TopSQLView");
    TopSQLView->setSQL(SQLASHTopSQL);
    Tabs->addTab(TopSQLView, tr("Top SQL"));

    // Top Events tab
    TopEventsView = new toResultTableView(true, false, Tabs);
    TopEventsView->setObjectName("TopEventsView");
    TopEventsView->setSQL(SQLASHTopEvents);
    Tabs->addTab(TopEventsView, tr("Top Events"));

    // Top Sessions tab
    TopSessionsView = new toResultTableView(true, false, Tabs);
    TopSessionsView->setObjectName("TopSessionsView");
    TopSessionsView->setSQL(SQLASHTopSessions);
    Tabs->addTab(TopSessionsView, tr("Top Sessions"));

    // SQL Monitor tab
    SQLMonitorView = new toResultTableView(true, false, Tabs);
    SQLMonitorView->setObjectName("SQLMonitorView");
    SQLMonitorView->setSQL(SQLSQLMonitor);
    Tabs->addTab(SQLMonitorView, tr("SQL Monitor"));

    connect(Tabs, SIGNAL(currentChanged(int)), this, SLOT(slotChangeTab(int)));

    slotRefresh();
}

toASHViewer::~toASHViewer()
{
}

void toASHViewer::slotRefresh(void)
{
    int currentTab = Tabs->currentIndex();

    try
    {
        switch (currentTab)
        {
        case 0:
            if (ASHRecentView)
                ASHRecentView->refreshWithParams(toQueryParams());
            break;
        case 1:
            if (TopSQLView)
                TopSQLView->refreshWithParams(toQueryParams());
            break;
        case 2:
            if (TopEventsView)
                TopEventsView->refreshWithParams(toQueryParams());
            break;
        case 3:
            if (TopSessionsView)
                TopSessionsView->refreshWithParams(toQueryParams());
            break;
        case 4:
            if (SQLMonitorView)
                SQLMonitorView->refreshWithParams(toQueryParams());
            break;
        }
    }
    TOCATCH;
}

void toASHViewer::slotChangeTab(int index)
{
    slotRefresh();
}

void toASHViewer::slotWindowActivated(toToolWidget *widget)
{
    if (widget == this)
    {
        if (!ToolMenu)
        {
            ToolMenu = new QMenu(tr("&ASH Viewer"), this);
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
