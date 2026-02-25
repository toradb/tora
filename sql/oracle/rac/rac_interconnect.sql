-- TOra - RAC Interconnect Statistics
-- Monitor cluster interconnect performance
-- Compatible with Oracle 10g+ RAC

-- Interconnect interfaces
SELECT
    inst_id AS instance_id,
    name AS interface_name,
    ip_address,
    is_public,
    source
FROM
    gv$cluster_interconnects
ORDER BY
    inst_id, name;

-- Global Cache (Cache Fusion) Transfer Statistics
SELECT
    inst_id AS instance_id,
    ROUND(value, 2) AS value,
    name AS stat_name
FROM
    gv$sysstat
WHERE
    name IN (
        'gc cr blocks received',
        'gc cr blocks served',
        'gc current blocks received',
        'gc current blocks served',
        'gc cr block receive time',
        'gc current block receive time',
        'gc cr block send time',
        'gc current block send time'
    )
ORDER BY
    inst_id, name;
