-- TOra - RAC Cache Fusion Statistics
-- Monitor Global Cache and GES (Global Enqueue Service)
-- Compatible with Oracle 10g+ RAC

-- Global Cache Element Statistics
SELECT
    inst_id AS instance_id,
    gc_element_name,
    gc_element_addr,
    ROUND(gc_cr_blocks_received, 2) AS cr_blocks_received,
    ROUND(gc_current_blocks_received, 2) AS current_blocks_received,
    ROUND(gc_cr_blocks_served, 2) AS cr_blocks_served,
    ROUND(gc_current_blocks_served, 2) AS current_blocks_served
FROM
    gv$gc_element
WHERE
    gc_cr_blocks_received > 0
    OR gc_current_blocks_received > 0
ORDER BY
    gc_cr_blocks_received + gc_current_blocks_received DESC
FETCH FIRST 50 ROWS ONLY;

-- GES Enqueue Statistics (Lock Manager)
SELECT
    inst_id AS instance_id,
    resource_name1 AS resource_name,
    grant_level,
    request_level,
    state,
    blocked,
    blocker
FROM
    gv$ges_enqueue
WHERE
    blocked = 1
ORDER BY
    inst_id;

-- DLM (Distributed Lock Manager) Statistics
SELECT
    inst_id AS instance_id,
    name AS stat_name,
    value
FROM
    gv$dlm_misc
WHERE
    value > 0
ORDER BY
    inst_id, name;
