-- TOra - Unified Audit Trail
-- Query unified audit data (Oracle 12c+)
-- Replaces traditional audit trail (AUD$, FGA_LOG$)

-- Recent audit events
SELECT
    event_timestamp,
    dbusername AS username,
    action_name,
    object_schema,
    object_name,
    sql_text,
    return_code,
    os_username,
    userhost,
    terminal,
    authentication_type,
    dbproxy_username,
    unified_audit_policies
FROM
    unified_audit_trail
WHERE
    event_timestamp > SYSDATE - INTERVAL ':hours' HOUR
ORDER BY
    event_timestamp DESC
FETCH FIRST 500 ROWS ONLY;

-- Audit policy summary
SELECT
    policy_name,
    enabled_option AS enabled_for,
    entity_name,
    entity_type,
    success,
    failure
FROM
    audit_unified_enabled_policies
ORDER BY
    policy_name;

-- Failed login attempts
SELECT
    event_timestamp,
    dbusername AS username,
    os_username,
    userhost,
    terminal,
    return_code,
    action_name
FROM
    unified_audit_trail
WHERE
    action_name = 'LOGON'
    AND return_code != 0
    AND event_timestamp > SYSDATE - INTERVAL ':hours' HOUR
ORDER BY
    event_timestamp DESC;
