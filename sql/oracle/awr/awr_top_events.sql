-- TOra - AWR Top Wait Events
-- Analyze top wait events between two AWR snapshots
-- Compatible with Oracle 10g+ (requires Diagnostics Pack license)

SELECT
    e.event_name,
    e.wait_class,
    e.total_waits,
    ROUND(e.time_waited_micro / 1000000, 2) AS time_waited_sec,
    ROUND(e.time_waited_micro / NULLIF(e.total_waits, 0) / 1000, 2) AS avg_wait_ms,
    ROUND(e.time_waited_micro * 100 /
        SUM(e.time_waited_micro) OVER(), 2) AS pct_total_wait
FROM (
    SELECT
        en.event_name,
        en.wait_class,
        en.total_waits - NVL(eb.total_waits, 0) AS total_waits,
        en.time_waited_micro - NVL(eb.time_waited_micro, 0) AS time_waited_micro
    FROM
        dba_hist_system_event en
    LEFT JOIN dba_hist_system_event eb
        ON en.event_name = eb.event_name
        AND en.dbid = eb.dbid
        AND en.instance_number = eb.instance_number
        AND eb.snap_id = :begin_snap_id
    WHERE
        en.snap_id = :end_snap_id
        AND en.dbid = (SELECT dbid FROM v$database)
        AND en.wait_class != 'Idle'
) e
WHERE
    e.total_waits > 0
ORDER BY
    e.time_waited_micro DESC
FETCH FIRST 20 ROWS ONLY;
