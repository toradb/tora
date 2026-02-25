-- TOra - ASM (Automatic Storage Management) Disk Groups
-- Monitor ASM storage allocation and usage
-- Compatible with Oracle 10g+ (requires ASM instance or V$ASM_ views)

-- ASM Disk Group Summary
SELECT
    name AS diskgroup_name,
    state,
    type AS redundancy_type,
    ROUND(total_mb / 1024, 2) AS total_gb,
    ROUND(free_mb / 1024, 2) AS free_gb,
    ROUND((total_mb - free_mb) / 1024, 2) AS used_gb,
    ROUND((total_mb - free_mb) * 100 / NULLIF(total_mb, 0), 2) AS pct_used,
    sector_size,
    allocation_unit_size / 1024 / 1024 AS au_size_mb
FROM
    v$asm_diskgroup
ORDER BY
    name;

-- ASM Disk Details
SELECT
    dg.name AS diskgroup_name,
    d.name AS disk_name,
    d.path,
    d.failgroup AS failure_group,
    d.state AS disk_state,
    d.mode_status,
    ROUND(d.total_mb / 1024, 2) AS total_gb,
    ROUND(d.free_mb / 1024, 2) AS free_gb,
    ROUND((d.total_mb - d.free_mb) * 100 / NULLIF(d.total_mb, 0), 2) AS pct_used,
    d.reads AS total_reads,
    d.writes AS total_writes,
    d.read_errs AS read_errors,
    d.write_errs AS write_errors
FROM
    v$asm_disk d
JOIN v$asm_diskgroup dg ON d.group_number = dg.group_number
ORDER BY
    dg.name, d.name;
