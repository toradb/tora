-- TOra - ASH Wait Class Analysis
-- Analyze wait events distribution over time
-- Compatible with Oracle 10g+ (requires Diagnostics Pack license)

-- Wait class distribution in the last N minutes
SELECT
    NVL(wait_class, 'ON CPU') AS wait_class,
    COUNT(*) AS sample_count,
    ROUND(COUNT(*) * 100 / SUM(COUNT(*)) OVER(), 2) AS pct_total,
    COUNT(DISTINCT session_id) AS sessions_affected
FROM
    v$active_session_history
WHERE
    sample_time > SYSDATE - INTERVAL ':minutes' MINUTE
GROUP BY
    wait_class
ORDER BY
    sample_count DESC;

-- Wait event detail breakdown
SELECT
    NVL(wait_class, 'ON CPU') AS wait_class,
    NVL(event, 'CPU') AS event_name,
    COUNT(*) AS sample_count,
    ROUND(COUNT(*) * 100 / SUM(COUNT(*)) OVER(), 2) AS pct_total,
    ROUND(AVG(time_waited) / 1000, 2) AS avg_wait_ms
FROM
    v$active_session_history
WHERE
    sample_time > SYSDATE - INTERVAL ':minutes' MINUTE
GROUP BY
    wait_class, event
ORDER BY
    sample_count DESC
FETCH FIRST 30 ROWS ONLY;
