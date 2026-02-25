-- TOra - RAC Node Information
-- Query all RAC instances and their status
-- Compatible with Oracle 10g+ RAC

SELECT
    i.inst_id AS instance_id,
    i.instance_name,
    i.host_name,
    i.status AS instance_status,
    i.database_status,
    i.active_state,
    i.version AS oracle_version,
    i.startup_time,
    i.logins AS login_status,
    ROUND(s.value / 100, 2) AS cpu_seconds,
    ROUND(p.value / 1024 / 1024, 2) AS pga_used_mb,
    ROUND(g.value / 1024 / 1024, 2) AS sga_size_mb
FROM
    gv$instance i
LEFT JOIN gv$sysstat s ON i.inst_id = s.inst_id AND s.name = 'CPU used by this session'
LEFT JOIN gv$sysstat p ON i.inst_id = p.inst_id AND p.name = 'session pga memory'
LEFT JOIN gv$sga_dynamic_components g ON i.inst_id = g.inst_id AND g.component = 'shared pool'
ORDER BY
    i.inst_id;
