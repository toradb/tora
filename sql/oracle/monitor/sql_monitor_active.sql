-- TOra - Real-Time SQL Monitoring
-- Monitor currently executing SQL statements
-- Compatible with Oracle 11g+ (requires Tuning Pack license)

-- Active monitored SQL statements
SELECT
    sql_id,
    sql_exec_id,
    sql_exec_start,
    sql_plan_hash_value AS plan_hash,
    status,
    username,
    module,
    program,
    sid,
    session_serial# AS serial,
    inst_id AS instance_id,
    elapsed_time / 1000000 AS elapsed_sec,
    cpu_time / 1000000 AS cpu_sec,
    buffer_gets,
    disk_reads,
    physical_read_bytes / 1024 / 1024 AS phys_read_mb,
    physical_write_bytes / 1024 / 1024 AS phys_write_mb,
    fetches,
    rows_processed,
    ROUND(elapsed_time / NULLIF(rows_processed, 0) / 1000, 2) AS ms_per_row,
    sql_text
FROM
    gv$sql_monitor
WHERE
    status IN ('EXECUTING', 'QUEUED')
    AND sql_text IS NOT NULL
ORDER BY
    elapsed_time DESC;

-- SQL Monitor report for a specific SQL ID
-- Use DBMS_SQLTUNE.REPORT_SQL_MONITOR for detailed report
-- SELECT DBMS_SQLTUNE.REPORT_SQL_MONITOR(
--     sql_id => :sql_id,
--     type => 'HTML',
--     report_level => 'ALL'
-- ) AS report FROM dual;
