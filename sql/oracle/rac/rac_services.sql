-- TOra - RAC Service Status
-- Monitor database services across RAC nodes
-- Compatible with Oracle 10g+ RAC

SELECT
    s.inst_id AS instance_id,
    s.name AS service_name,
    s.network_name,
    DECODE(s.goal,
        0, 'NONE',
        1, 'SERVICE_TIME',
        2, 'THROUGHPUT',
        s.goal) AS goal,
    DECODE(s.clb_goal,
        1, 'SHORT',
        2, 'LONG',
        s.clb_goal) AS clb_goal,
    NVL(a.total_sessions, 0) AS active_sessions,
    NVL(a.total_cpu, 0) AS cpu_usage
FROM
    gv$services s
LEFT JOIN (
    SELECT
        inst_id,
        service_name,
        COUNT(*) AS total_sessions,
        SUM(CASE WHEN status = 'ACTIVE' THEN 1 ELSE 0 END) AS total_cpu
    FROM
        gv$session
    GROUP BY
        inst_id, service_name
) a ON s.inst_id = a.inst_id AND s.name = a.service_name
ORDER BY
    s.name, s.inst_id;
