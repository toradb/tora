-- TOra - Enhanced Execution Plan using DBMS_XPLAN
-- Display formatted execution plans with statistics
-- Compatible with Oracle 10g+

-- Execution plan from cursor cache
SELECT *
FROM TABLE(
    DBMS_XPLAN.DISPLAY_CURSOR(
        sql_id => :sql_id,
        cursor_child_no => :child_number,
        format => 'ALLSTATS LAST ADVANCED +OUTLINE +ALIAS +PROJECTION'
    )
);

-- Execution plan from AWR (historical)
-- SELECT *
-- FROM TABLE(
--     DBMS_XPLAN.DISPLAY_AWR(
--         sql_id => :sql_id,
--         plan_hash_value => :plan_hash,
--         format => 'ALL +OUTLINE'
--     )
-- );

-- SQL Plan Baselines
-- SELECT *
-- FROM TABLE(
--     DBMS_XPLAN.DISPLAY_SQL_PLAN_BASELINE(
--         sql_handle => :sql_handle,
--         plan_name => :plan_name,
--         format => 'ALL'
--     )
-- );
