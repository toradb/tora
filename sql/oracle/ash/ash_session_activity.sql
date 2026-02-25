-- TOra - ASH Session Activity
-- Track individual session activity over time
-- Compatible with Oracle 10g+ (requires Diagnostics Pack license)

-- Active sessions over time (for activity chart)
SELECT
    TRUNC(sample_time, 'MI') AS sample_minute,
    NVL(wait_class, 'ON CPU') AS wait_class,
    COUNT(*) AS active_sessions
FROM
    v$active_session_history
WHERE
    sample_time > SYSDATE - INTERVAL ':minutes' MINUTE
GROUP BY
    TRUNC(sample_time, 'MI'),
    wait_class
ORDER BY
    sample_minute, wait_class;

-- Session details for a specific time range
SELECT
    session_id AS sid,
    session_serial# AS serial,
    user_id,
    sql_id,
    sql_plan_hash_value AS plan_hash,
    session_state,
    NVL(wait_class, 'ON CPU') AS wait_class,
    NVL(event, 'CPU') AS event_name,
    program,
    module,
    action,
    machine,
    blocking_session,
    blocking_session_serial#,
    sample_time
FROM
    v$active_session_history
WHERE
    sample_time BETWEEN TO_TIMESTAMP(:begin_time, 'YYYY-MM-DD HH24:MI:SS')
                    AND TO_TIMESTAMP(:end_time, 'YYYY-MM-DD HH24:MI:SS')
ORDER BY
    sample_time DESC;
