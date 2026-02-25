-- TOra - AWR Snapshot List
-- List available AWR snapshots for report generation
-- Compatible with Oracle 10g+ (requires Diagnostics Pack license)

SELECT
    snap_id,
    dbid,
    instance_number,
    TO_CHAR(begin_interval_time, 'YYYY-MM-DD HH24:MI:SS') AS begin_time,
    TO_CHAR(end_interval_time, 'YYYY-MM-DD HH24:MI:SS') AS end_time,
    ROUND(EXTRACT(MINUTE FROM (end_interval_time - begin_interval_time)) +
          EXTRACT(HOUR FROM (end_interval_time - begin_interval_time)) * 60, 1) AS duration_min,
    snap_level,
    error_count
FROM
    dba_hist_snapshot
WHERE
    begin_interval_time > SYSDATE - :days
ORDER BY
    snap_id DESC;
