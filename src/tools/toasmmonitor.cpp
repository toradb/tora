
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

#include "tools/toasmmonitor.h"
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
#include "icons/tostorage.xpm"

// ==================== SQL Queries for ASM and UNDO/TEMP ====================

// V$ASM_DISKGROUP - Disk group overview
static toSQL SQLASMDiskGroups(
    "toASMMonitor:DiskGroups",
    "SELECT group_number \"Group#\",\n"
    "       name \"Name\",\n"
    "       state \"State\",\n"
    "       type \"Redundancy\",\n"
    "       total_mb \"Total (MB)\",\n"
    "       free_mb \"Free (MB)\",\n"
    "       ROUND((total_mb - free_mb) * 100 / NULLIF(total_mb, 0), 1) \"Used %\",\n"
    "       required_mirror_free_mb \"Mirror Free (MB)\",\n"
    "       usable_file_mb \"Usable File (MB)\",\n"
    "       offline_disks \"Offline Disks\",\n"
    "       sector_size \"Sector Size\",\n"
    "       block_size \"Block Size\",\n"
    "       allocation_unit_size \"AU Size\",\n"
    "       compatibility \"Compatibility\",\n"
    "       database_compatibility \"DB Compatibility\"\n"
    "  FROM v$asm_diskgroup\n"
    " ORDER BY name",
    "ASM Disk Group overview",
    "1100",
    "Oracle");

// V$ASM_DISK - Individual disk status
static toSQL SQLASMDisks(
    "toASMMonitor:Disks",
    "SELECT d.group_number \"Group#\",\n"
    "       g.name \"DG Name\",\n"
    "       d.disk_number \"Disk#\",\n"
    "       d.name \"Disk Name\",\n"
    "       d.path \"Path\",\n"
    "       d.mount_status \"Mount Status\",\n"
    "       d.header_status \"Header Status\",\n"
    "       d.mode_status \"Mode\",\n"
    "       d.state \"State\",\n"
    "       d.total_mb \"Total (MB)\",\n"
    "       d.free_mb \"Free (MB)\",\n"
    "       ROUND((d.total_mb - d.free_mb) * 100 / NULLIF(d.total_mb, 0), 1) \"Used %\",\n"
    "       d.os_mb \"OS (MB)\",\n"
    "       d.reads \"Reads\",\n"
    "       d.writes \"Writes\",\n"
    "       d.read_errs \"Read Errors\",\n"
    "       d.write_errs \"Write Errors\",\n"
    "       d.read_time \"Read Time\",\n"
    "       d.write_time \"Write Time\",\n"
    "       d.bytes_read \"Bytes Read\",\n"
    "       d.bytes_written \"Bytes Written\"\n"
    "  FROM v$asm_disk d\n"
    "       LEFT JOIN v$asm_diskgroup g ON (d.group_number = g.group_number)\n"
    " ORDER BY g.name, d.disk_number",
    "ASM individual disk status",
    "1100",
    "Oracle");

// V$ASM_OPERATION - Current ASM operations
static toSQL SQLASMOperations(
    "toASMMonitor:Operations",
    "SELECT group_number \"Group#\",\n"
    "       operation \"Operation\",\n"
    "       state \"State\",\n"
    "       power \"Power\",\n"
    "       actual \"Actual\",\n"
    "       sofar \"So Far\",\n"
    "       est_work \"Estimated Work\",\n"
    "       est_rate \"Estimated Rate\",\n"
    "       est_minutes \"Est. Minutes\"\n"
    "  FROM v$asm_operation\n"
    " ORDER BY group_number",
    "ASM operations in progress",
    "1100",
    "Oracle");

// UNDO Tablespace Monitoring
static toSQL SQLUndoMonitor(
    "toASMMonitor:UndoMonitor",
    "SELECT ts.tablespace_name \"Tablespace\",\n"
    "       ts.status \"Status\",\n"
    "       ROUND(df.total_mb, 2) \"Total (MB)\",\n"
    "       ROUND(df.total_mb - NVL(fs.free_mb, 0), 2) \"Used (MB)\",\n"
    "       ROUND(NVL(fs.free_mb, 0), 2) \"Free (MB)\",\n"
    "       ROUND((df.total_mb - NVL(fs.free_mb, 0)) * 100 / NULLIF(df.total_mb, 0), 1) \"Used %\",\n"
    "       NVL(us.active_blocks, 0) * p.value / 1048576 \"Active (MB)\",\n"
    "       NVL(us.unexpired_blocks, 0) * p.value / 1048576 \"Unexpired (MB)\",\n"
    "       NVL(us.expired_blocks, 0) * p.value / 1048576 \"Expired (MB)\",\n"
    "       p2.value \"Undo Retention (s)\"\n"
    "  FROM dba_tablespaces ts\n"
    "       JOIN (SELECT tablespace_name, SUM(bytes)/1048576 total_mb\n"
    "               FROM dba_data_files\n"
    "              GROUP BY tablespace_name) df ON (ts.tablespace_name = df.tablespace_name)\n"
    "       LEFT JOIN (SELECT tablespace_name, SUM(bytes)/1048576 free_mb\n"
    "                    FROM dba_free_space\n"
    "                   GROUP BY tablespace_name) fs ON (ts.tablespace_name = fs.tablespace_name)\n"
    "       LEFT JOIN (SELECT tablespace_name,\n"
    "                         SUM(CASE WHEN status = 'ACTIVE' THEN blocks ELSE 0 END) active_blocks,\n"
    "                         SUM(CASE WHEN status = 'UNEXPIRED' THEN blocks ELSE 0 END) unexpired_blocks,\n"
    "                         SUM(CASE WHEN status = 'EXPIRED' THEN blocks ELSE 0 END) expired_blocks\n"
    "                    FROM dba_undo_extents\n"
    "                   GROUP BY tablespace_name) us ON (ts.tablespace_name = us.tablespace_name)\n"
    "       CROSS JOIN (SELECT value FROM v$parameter WHERE name = 'db_block_size') p\n"
    "       CROSS JOIN (SELECT value FROM v$parameter WHERE name = 'undo_retention') p2\n"
    " WHERE ts.contents = 'UNDO'\n"
    " ORDER BY ts.tablespace_name",
    "UNDO tablespace monitoring with extent breakdown",
    "0900",
    "Oracle");

// TEMP Tablespace Monitoring
static toSQL SQLTempMonitor(
    "toASMMonitor:TempMonitor",
    "SELECT ts.tablespace_name \"Tablespace\",\n"
    "       ts.status \"Status\",\n"
    "       ROUND(tf.total_mb, 2) \"Total (MB)\",\n"
    "       ROUND(NVL(tu.used_mb, 0), 2) \"Used (MB)\",\n"
    "       ROUND(tf.total_mb - NVL(tu.used_mb, 0), 2) \"Free (MB)\",\n"
    "       ROUND(NVL(tu.used_mb, 0) * 100 / NULLIF(tf.total_mb, 0), 1) \"Used %\",\n"
    "       NVL(ss.sorts, 0) \"Active Sorts\",\n"
    "       NVL(ss.sessions, 0) \"Sessions Using\"\n"
    "  FROM dba_tablespaces ts\n"
    "       JOIN (SELECT tablespace_name, SUM(bytes)/1048576 total_mb\n"
    "               FROM dba_temp_files\n"
    "              GROUP BY tablespace_name) tf ON (ts.tablespace_name = tf.tablespace_name)\n"
    "       LEFT JOIN (SELECT tablespace_name, SUM(blocks_used * block_size)/1048576 used_mb\n"
    "                    FROM gv$sort_segment\n"
    "                   GROUP BY tablespace_name) tu ON (ts.tablespace_name = tu.tablespace_name)\n"
    "       LEFT JOIN (SELECT tablespace, COUNT(*) sorts, COUNT(DISTINCT session_addr) sessions\n"
    "                    FROM gv$sort_usage\n"
    "                   GROUP BY tablespace) ss ON (ts.tablespace_name = ss.tablespace)\n"
    " WHERE ts.contents = 'TEMPORARY'\n"
    " ORDER BY ts.tablespace_name",
    "TEMP tablespace monitoring with sort segment usage",
    "0900",
    "Oracle");

// ==================== Tool Registration ====================

class toASMMonitorTool : public toTool
{
protected:
    const char **pictureXPM(void) override
    {
        return const_cast<const char**>(tostorage_xpm);
    }
public:
    toASMMonitorTool() : toTool(10005, "ASM Monitor")
    { }

    const char *menuItem() override
    {
        return "ASM Monitor";
    }

    toToolWidget* toolWindow(QWidget *parent, toConnection &connection) override
    {
        if (connection.providerIs("Oracle"))
            return new toASMMonitor(parent, connection);
        return NULL;
    }

    bool canHandle(const toConnection &conn) override
    {
        return conn.providerIs("Oracle");
    }

    void closeWindow(toConnection &connection) override {};
};

static toASMMonitorTool ASMMonitorTool;

// ==================== Implementation ====================

toASMMonitor::toASMMonitor(QWidget *parent, toConnection &connection)
    : toToolWidget(ASMMonitorTool, "asmmonitor.html", parent, connection, "toASMMonitor")
    , DiskGroupView(NULL)
    , DiskView(NULL)
    , OperationView(NULL)
    , UndoView(NULL)
    , TempView(NULL)
{
    QToolBar *toolbar = Utils::toAllocBar(this, tr("ASM Monitor"));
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

    // Disk Groups tab
    DiskGroupView = new toResultTableView(true, false, Tabs);
    DiskGroupView->setObjectName("DiskGroupView");
    DiskGroupView->setSQL(SQLASMDiskGroups);
    Tabs->addTab(DiskGroupView, tr("Disk Groups"));

    // Disks tab
    DiskView = new toResultTableView(true, false, Tabs);
    DiskView->setObjectName("DiskView");
    DiskView->setSQL(SQLASMDisks);
    Tabs->addTab(DiskView, tr("Disks"));

    // Operations tab
    OperationView = new toResultTableView(true, false, Tabs);
    OperationView->setObjectName("OperationView");
    OperationView->setSQL(SQLASMOperations);
    Tabs->addTab(OperationView, tr("Operations"));

    // UNDO tab
    UndoView = new toResultTableView(true, false, Tabs);
    UndoView->setObjectName("UndoView");
    UndoView->setSQL(SQLUndoMonitor);
    Tabs->addTab(UndoView, tr("UNDO"));

    // TEMP tab
    TempView = new toResultTableView(true, false, Tabs);
    TempView->setObjectName("TempView");
    TempView->setSQL(SQLTempMonitor);
    Tabs->addTab(TempView, tr("TEMP"));

    connect(Tabs, SIGNAL(currentChanged(int)), this, SLOT(slotChangeTab(int)));

    slotRefresh();
}

toASMMonitor::~toASMMonitor()
{
}

void toASMMonitor::slotRefresh(void)
{
    int currentTab = Tabs->currentIndex();

    try
    {
        switch (currentTab)
        {
        case 0:
            if (DiskGroupView) DiskGroupView->refreshWithParams(toQueryParams());
            break;
        case 1:
            if (DiskView) DiskView->refreshWithParams(toQueryParams());
            break;
        case 2:
            if (OperationView) OperationView->refreshWithParams(toQueryParams());
            break;
        case 3:
            if (UndoView) UndoView->refreshWithParams(toQueryParams());
            break;
        case 4:
            if (TempView) TempView->refreshWithParams(toQueryParams());
            break;
        }
    }
    TOCATCH;
}

void toASMMonitor::slotChangeTab(int index)
{
    slotRefresh();
}

void toASMMonitor::slotWindowActivated(toToolWidget *widget)
{
    if (widget == this)
    {
        if (!ToolMenu)
        {
            ToolMenu = new QMenu(tr("AS&M Monitor"), this);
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
