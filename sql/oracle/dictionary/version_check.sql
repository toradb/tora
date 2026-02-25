-- TOra - Oracle Version Detection
-- Detect Oracle version, edition, and available features
-- Compatible with Oracle 10g+

-- Basic version info
SELECT
    version_full AS full_version,
    version,
    banner,
    banner_full,
    banner_legacy,
    con_id
FROM
    v$version
WHERE
    ROWNUM = 1;

-- Database info
SELECT
    dbid,
    name AS db_name,
    db_unique_name,
    created,
    open_mode,
    database_role,
    log_mode,
    platform_name,
    cdb AS is_cdb
FROM
    v$database;

-- Instance info
SELECT
    instance_number,
    instance_name,
    host_name,
    version,
    startup_time,
    status,
    parallel AS is_rac,
    database_status,
    instance_role,
    active_state,
    edition
FROM
    v$instance;

-- Check for specific features
SELECT
    comp_name AS component,
    version,
    status
FROM
    dba_registry
ORDER BY
    comp_name;

-- Check for RAC
SELECT
    DECODE(parallel, 'YES', 1, 0) AS is_rac
FROM
    v$instance;

-- Check for Multitenant (12c+)
SELECT
    DECODE(cdb, 'YES', 1, 0) AS is_cdb,
    con_id,
    name AS con_name
FROM
    v$database;

-- Check licensed options
SELECT
    parameter AS feature_name,
    value AS is_enabled
FROM
    v$option
WHERE
    parameter IN (
        'Real Application Clusters',
        'Partitioning',
        'OLAP',
        'Data Mining',
        'Oracle Database Vault',
        'Oracle Label Security',
        'Active Data Guard',
        'Advanced Compression',
        'Advanced Security',
        'Diagnostics Pack',
        'Tuning Pack',
        'Real Application Testing',
        'Spatial and Graph',
        'Database In-Memory'
    )
ORDER BY
    parameter;
