-- TOra - Tablespace Usage with Trends
-- Comprehensive tablespace monitoring with autoextend info
-- Compatible with Oracle 10g+

SELECT
    t.tablespace_name,
    t.status,
    t.contents AS type,
    t.extent_management,
    t.segment_space_management,
    t.bigfile,
    ROUND(NVL(a.total_bytes, 0) / 1024 / 1024, 2) AS total_mb,
    ROUND(NVL(a.total_bytes, 0) / 1024 / 1024 -
          NVL(f.free_bytes, 0) / 1024 / 1024, 2) AS used_mb,
    ROUND(NVL(f.free_bytes, 0) / 1024 / 1024, 2) AS free_mb,
    ROUND((NVL(a.total_bytes, 0) - NVL(f.free_bytes, 0)) * 100 /
          NULLIF(NVL(a.total_bytes, 0), 0), 2) AS pct_used,
    ROUND(NVL(a.max_bytes, 0) / 1024 / 1024, 2) AS max_size_mb,
    ROUND((NVL(a.total_bytes, 0) - NVL(f.free_bytes, 0)) * 100 /
          NULLIF(NVL(a.max_bytes, 0), 0), 2) AS pct_used_max,
    a.datafile_count
FROM
    dba_tablespaces t
LEFT JOIN (
    SELECT
        tablespace_name,
        SUM(bytes) AS total_bytes,
        SUM(GREATEST(bytes, maxbytes)) AS max_bytes,
        COUNT(*) AS datafile_count
    FROM dba_data_files
    GROUP BY tablespace_name
    UNION ALL
    SELECT
        tablespace_name,
        SUM(bytes) AS total_bytes,
        SUM(GREATEST(bytes, maxbytes)) AS max_bytes,
        COUNT(*) AS datafile_count
    FROM dba_temp_files
    GROUP BY tablespace_name
) a ON t.tablespace_name = a.tablespace_name
LEFT JOIN (
    SELECT
        tablespace_name,
        SUM(bytes) AS free_bytes
    FROM dba_free_space
    GROUP BY tablespace_name
) f ON t.tablespace_name = f.tablespace_name
ORDER BY
    pct_used DESC NULLS LAST;
