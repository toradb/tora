-- TOra - Transparent Data Encryption (TDE) Status
-- Monitor encryption status of tablespaces and columns
-- Compatible with Oracle 11g+

-- Encryption wallet status
SELECT
    wrl_type AS wallet_type,
    wrl_parameter AS wallet_location,
    status AS wallet_status,
    wallet_type AS wallet_mode
FROM
    v$encryption_wallet;

-- Encrypted tablespaces
SELECT
    t.tablespace_name,
    e.encryptionalg AS encryption_algorithm,
    e.encryptedts AS is_encrypted,
    t.status AS tablespace_status,
    ROUND(t.max_size * t.block_size / 1024 / 1024, 2) AS max_size_mb
FROM
    dba_tablespaces t
LEFT JOIN v$encrypted_tablespaces e ON t.tablespace_name = e.name
ORDER BY
    t.tablespace_name;

-- Encrypted columns
SELECT
    owner,
    table_name,
    column_name,
    encryption_alg AS algorithm,
    salt
FROM
    dba_encrypted_columns
ORDER BY
    owner, table_name, column_name;
