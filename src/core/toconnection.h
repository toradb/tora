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

#include <QString>
#include <QVariant>
#include <QSqlDatabase>
#include <QVector>
#include <QMap>

#include <memory>
#include <string>
#include <vector>
#include <optional>

namespace tora {

/**
 * @brief Supported database providers
 */
enum class DatabaseProvider {
    Oracle,
    PostgreSQL,
    MySQL,
    Unknown
};

/**
 * @brief Oracle version information
 */
struct OracleVersion {
    int major = 0;      // e.g., 19, 21, 23
    int minor = 0;
    int patch = 0;
    QString fullVersion;
    QString edition;     // Enterprise, Standard, Express, etc.

    bool isAtLeast(int maj, int min = 0) const {
        return (major > maj) || (major == maj && minor >= min);
    }

    bool supportsRAC() const { return isAtLeast(10); }
    bool supportsASH() const { return isAtLeast(10); }
    bool supportsAWR() const { return isAtLeast(10); }
    bool supportsSQLMonitor() const { return isAtLeast(11); }
    bool supportsUnifiedAudit() const { return isAtLeast(12); }
    bool supportsMultitenant() const { return isAtLeast(12); }
    bool supportsJSONType() const { return isAtLeast(21); }
    bool supportsAIVectorSearch() const { return isAtLeast(23); }
};

/**
 * @brief RAC node information
 */
struct RACNode {
    int instanceNumber = 0;
    QString instanceName;
    QString hostName;
    QString status;         // OPEN, MOUNTED, etc.
    bool isActive = false;
    double cpuUsage = 0.0;
    double memoryUsage = 0.0;
};

/**
 * @brief Connection configuration
 */
struct ConnectionConfig {
    DatabaseProvider provider = DatabaseProvider::Unknown;
    QString host;
    int port = 1521;
    QString serviceName;     // Oracle service name or SID
    QString username;
    QString password;
    QString schema;
    bool useSID = false;     // Use SID instead of service name
    bool useSSL = false;
    bool useWallet = false;  // Oracle Wallet authentication
    QString walletPath;
    QString tnsName;         // TNS alias
    int connectionTimeout = 30;
    int queryTimeout = 0;    // 0 = no timeout

    // Oracle Cloud / Autonomous DB
    bool isAutonomous = false;
    QString walletZipPath;
    QString cloudRegion;
};

/**
 * @brief Abstract database connection class
 *
 * Provides a unified interface for connecting to different database
 * backends (Oracle, PostgreSQL, MySQL). Supports Oracle RAC detection
 * and multi-instance operations via GV$ views.
 */
class ToConnection {
public:
    explicit ToConnection(const ConnectionConfig& config);
    virtual ~ToConnection();

    // Connection lifecycle
    virtual bool open() = 0;
    virtual void close() = 0;
    virtual bool isOpen() const = 0;
    virtual bool reconnect() = 0;
    virtual bool ping() = 0;

    // Connection info
    DatabaseProvider provider() const { return m_config.provider; }
    QString host() const { return m_config.host; }
    int port() const { return m_config.port; }
    QString username() const { return m_config.username; }
    QString schema() const { return m_config.schema; }
    QString description() const;

    // Version info
    virtual QString serverVersion() const = 0;

    // Query execution
    virtual QVector<QMap<QString, QVariant>> executeQuery(
        const QString& sql,
        const QVector<QVariant>& params = {}) = 0;

    virtual int executeNonQuery(
        const QString& sql,
        const QVector<QVariant>& params = {}) = 0;

    virtual QString explainPlan(const QString& sql) = 0;

    // Schema operations
    virtual QStringList schemas() const = 0;
    virtual QStringList tables(const QString& schema = QString()) const = 0;
    virtual QStringList views(const QString& schema = QString()) const = 0;

    // Error handling
    QString lastError() const { return m_lastError; }
    int lastErrorCode() const { return m_lastErrorCode; }

protected:
    ConnectionConfig m_config;
    QString m_lastError;
    int m_lastErrorCode = 0;
};

} // namespace tora
