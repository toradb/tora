/*
 * TOra - Toolkit for Oracle
 *
 * Copyright (C) 2000-2024 TOra Contributors
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; only version 2 of the License is valid
 * for this program.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#pragma once

#include "src/core/toconnection.h"

#include <QString>
#include <QVector>
#include <QMap>

#include <memory>
#include <vector>
#include <optional>

namespace tora {

/**
 * @brief Oracle-specific database connection
 *
 * Extends ToConnection with Oracle-specific features including:
 * - RAC (Real Application Clusters) support
 * - Oracle version detection (12c through 23ai)
 * - GV$ global views for multi-instance monitoring
 * - ASH/AWR report generation
 * - SQL Monitor integration
 * - Multitenant/PDB support
 * - Oracle Wallet and Cloud authentication
 */
class ToOracleConnection : public ToConnection {
public:
    explicit ToOracleConnection(const ConnectionConfig& config);
    ~ToOracleConnection() override;

    // Connection lifecycle
    bool open() override;
    void close() override;
    bool isOpen() const override;
    bool reconnect() override;
    bool ping() override;

    // Version info
    QString serverVersion() const override;
    OracleVersion oracleVersion() const { return m_version; }

    // Query execution
    QVector<QMap<QString, QVariant>> executeQuery(
        const QString& sql,
        const QVector<QVariant>& params = {}) override;

    int executeNonQuery(
        const QString& sql,
        const QVector<QVariant>& params = {}) override;

    QString explainPlan(const QString& sql) override;

    // Schema operations
    QStringList schemas() const override;
    QStringList tables(const QString& schema = QString()) const override;
    QStringList views(const QString& schema = QString()) const override;

    // =========================================================================
    // Oracle-specific: RAC Support
    // =========================================================================

    /**
     * @brief Detect if connected to a RAC cluster
     * @return true if the database is running in RAC mode
     */
    bool detectRAC();

    /**
     * @brief Check if the current connection is to a RAC database
     */
    bool isRAC() const { return m_isRAC; }

    /**
     * @brief Get all RAC nodes/instances
     * @return Vector of RACNode information
     */
    QVector<RACNode> getRACNodes() const;

    /**
     * @brief Execute a query against all RAC instances using GV$ views
     * @param viewName The V$ view name (will be converted to GV$)
     * @param whereClause Optional WHERE clause
     * @return Results from all instances
     */
    QVector<QMap<QString, QVariant>> queryGlobalView(
        const QString& viewName,
        const QString& whereClause = QString()) const;

    /**
     * @brief Get cluster interconnect statistics
     */
    QVector<QMap<QString, QVariant>> getInterconnectStats() const;

    /**
     * @brief Get Global Cache (Cache Fusion) statistics
     */
    QVector<QMap<QString, QVariant>> getCacheFusionStats() const;

    /**
     * @brief Get RAC service status and load balancing info
     */
    QVector<QMap<QString, QVariant>> getServiceStatus() const;

    // =========================================================================
    // Oracle-specific: Performance Monitoring
    // =========================================================================

    /**
     * @brief Get Active Session History (ASH) data
     * @param minutes Number of minutes to look back
     * @param instanceId Optional instance filter for RAC
     * @return ASH data rows
     */
    QVector<QMap<QString, QVariant>> getASHData(
        int minutes = 15,
        std::optional<int> instanceId = std::nullopt) const;

    /**
     * @brief Generate AWR report
     * @param beginSnapId Start snapshot ID
     * @param endSnapId End snapshot ID
     * @param reportType "HTML" or "TEXT"
     * @return AWR report content
     */
    QString generateAWRReport(
        int beginSnapId,
        int endSnapId,
        const QString& reportType = "HTML") const;

    /**
     * @brief Get AWR snapshot list
     * @param days Number of days to look back
     * @return List of available snapshots
     */
    QVector<QMap<QString, QVariant>> getAWRSnapshots(int days = 7) const;

    /**
     * @brief Get real-time SQL monitoring data (Oracle 11g+)
     * @param sqlId Optional SQL ID filter
     * @return SQL monitoring data
     */
    QVector<QMap<QString, QVariant>> getSQLMonitorData(
        const QString& sqlId = QString()) const;

    /**
     * @brief Get execution plan using DBMS_XPLAN
     * @param sqlId SQL ID
     * @param childNumber Child cursor number
     * @return Formatted execution plan
     */
    QString getExecutionPlan(
        const QString& sqlId,
        int childNumber = 0) const;

    // =========================================================================
    // Oracle-specific: Storage Management
    // =========================================================================

    /**
     * @brief Get ASM (Automatic Storage Management) disk group info
     */
    QVector<QMap<QString, QVariant>> getASMDiskGroups() const;

    /**
     * @brief Get tablespace usage with trends
     */
    QVector<QMap<QString, QVariant>> getTablespaceUsage() const;

    /**
     * @brief Get UNDO tablespace statistics
     */
    QVector<QMap<QString, QVariant>> getUndoStats() const;

    /**
     * @brief Get TEMP tablespace usage
     */
    QVector<QMap<QString, QVariant>> getTempUsage() const;

    // =========================================================================
    // Oracle-specific: Security & Auditing
    // =========================================================================

    /**
     * @brief Get Unified Audit trail data (12c+)
     * @param hours Number of hours to look back
     * @return Audit trail records
     */
    QVector<QMap<QString, QVariant>> getUnifiedAuditTrail(int hours = 24) const;

    /**
     * @brief Get TDE (Transparent Data Encryption) status
     */
    QVector<QMap<QString, QVariant>> getTDEStatus() const;

    /**
     * @brief Get privilege and role information for a user
     * @param username The Oracle user
     */
    QVector<QMap<QString, QVariant>> getUserPrivileges(
        const QString& username) const;

    // =========================================================================
    // Oracle-specific: Multitenant / PDB
    // =========================================================================

    /**
     * @brief Check if connected to a CDB (Container Database)
     */
    bool isMultitenant() const { return m_isMultitenant; }

    /**
     * @brief Get list of PDBs (Pluggable Databases)
     */
    QVector<QMap<QString, QVariant>> getPDBList() const;

    /**
     * @brief Switch to a different PDB
     * @param pdbName Name of the PDB to switch to
     */
    bool switchPDB(const QString& pdbName);

    // =========================================================================
    // Oracle-specific: Cloud / Autonomous DB
    // =========================================================================

    /**
     * @brief Check if connected to Oracle Autonomous Database
     */
    bool isAutonomous() const { return m_config.isAutonomous; }

    /**
     * @brief Get Autonomous DB workload type (OLTP, DW, JSON, APEX)
     */
    QString getAutonomousWorkloadType() const;

private:
    OracleVersion m_version;
    bool m_isRAC = false;
    bool m_isMultitenant = false;
    bool m_isConnected = false;
    QString m_currentPDB;

    void detectOracleVersion();
    void detectMultitenant();
};

} // namespace tora
