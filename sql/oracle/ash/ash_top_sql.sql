-- TOra - Active Session History (ASH) - Top SQL
-- Identify top SQL statements by various metrics
-- Compatible with Oracle 10g+ (requires Diagnostics Pack license)

-- Top SQL by CPU time in the last N minutes
SELECT
    sql_id,
    sql_plan_hash_value AS plan_hash,
    COUNT(*) AS sample_count,
    ROUND(COUNT(*) * 100 / SUM(COUNT(*)) OVER(), 2) AS pct_activity,
    COUNT(DISTINCT session_id) AS distinct_sessions,
    SUM(CASE WHEN session_state = 'ON CPU' THEN 1 ELSE 0 END) AS cpu_samples,
    SUM(CASE WHEN session_state = 'WAITING' THEN 1 ELSE 0 END) AS wait_samples,
    MIN(sample_time) AS first_seen,
    MAX(sample_time) AS last_seen,
    NVL(
        (SELECT sql_text FROM v$sql s WHERE s.sql_id = a.sql_id AND ROWNUM = 1),
        'N/A'
    ) AS sql_text_snippet
FROM
    v$active_session_history a
WHERE
    sample_time > SYSDATE - INTERVAL ':minutes' MINUTE
    AND sql_id IS NOT NULL
GROUP BY
    sql_id, sql_plan_hash_value
ORDER BY
    sample_count DESC
FETCH FIRST 20 ROWS ONLY;
