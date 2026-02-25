# TOra Revitalization Roadmap

This document outlines the plan to modernize and expand TOra into a comprehensive Oracle Database monitoring and administration toolkit.

---

## Phase 1: Foundation & Modernization (2-3 weeks)

### Build System & Infrastructure
- [x] Migrate CI from Travis CI to GitHub Actions
- [x] Update CMakeLists.txt: CMake 3.16+, C++17
- [x] Add Docker and docker-compose support
- [x] Modernize project documentation (README, CONTRIBUTING, SECURITY)
- [ ] Migrate to Qt6 as primary framework (Qt5 fallback)
- [ ] Set up AppImage packaging for Linux
- [ ] Set up MSI/NSIS installer for Windows
- [ ] Add code formatting with clang-format
- [ ] Add static analysis with clang-tidy

### Core Architecture
- [x] Design connection abstraction layer (`ToConnection`)
- [x] Implement Oracle-specific connection class (`ToOracleConnection`)
- [ ] Implement PostgreSQL connection class
- [ ] Implement MySQL connection class
- [ ] Plugin architecture for database providers
- [ ] Modern signal/slot based event system

---

## Phase 2: Oracle Version Support (3-4 weeks)

### Oracle 12c+ Support
- [ ] Container Database (CDB) / Pluggable Database (PDB) support
- [ ] Unified Auditing integration
- [ ] In-Memory Column Store monitoring
- [ ] JSON document support

### Oracle 19c Support (LTS)
- [ ] Updated data dictionary queries for 19c views
- [ ] Automatic Indexing monitoring
- [ ] Real-Time Statistics support
- [ ] Active Data Guard enhancements

### Oracle 21c Support
- [ ] Blockchain Tables monitoring
- [ ] Native JSON data type support
- [ ] In-Memory Hybrid Columnar Scans
- [ ] Persistent Memory (PMEM) support

### Oracle 23ai Support
- [ ] AI Vector Search monitoring
- [ ] JSON Relational Duality views
- [ ] JavaScript stored procedures
- [ ] Schema-level privileges
- [ ] True Cache monitoring
- [ ] Property Graph support

### Backward Compatibility
- [ ] Maintain support for Oracle 12c Release 2+
- [ ] Graceful degradation for missing features in older versions
- [ ] Version-aware SQL query selection

---

## Phase 3: RAC Support (4-6 weeks)

### Multi-Instance Monitoring
- [x] RAC node detection and status monitoring
- [x] GV$ (Global View) query framework
- [x] Cluster interconnect monitoring
- [x] Cache Fusion statistics
- [x] Service status and load balancing
- [ ] Node-level drill-down dashboards
- [ ] Cross-instance session tracking
- [ ] Cluster wait event analysis

### RAC-Specific Views
```sql
-- Key RAC views to integrate
GV$INSTANCE          -- Instance status across all nodes
GV$SESSION           -- Sessions across all nodes
GV$SQL               -- SQL across all nodes
GV$LOCK              -- Locks across all nodes
GV$GES_ENQUEUE       -- Global Enqueue Service
GV$GC_ELEMENT        -- Global Cache elements
GV$CLUSTER_INTERCONNECTS  -- Interconnect info
GV$DLM_MISC          -- Distributed Lock Manager
```

### Cache Fusion Monitoring
- [ ] Global cache transfer statistics visualization
- [ ] Block transfer latency analysis
- [ ] Hot block detection
- [ ] GCS/GES performance tracking

---

## Phase 4: Advanced Features (3-4 weeks)

### A. Performance Monitoring

#### ASH (Active Session History)
- [x] ASH top SQL analysis queries
- [x] Wait class distribution analysis
- [x] Session activity timeline
- [ ] Interactive ASH chart (time-series)
- [ ] Top SQL drill-down
- [ ] Session blocking chain visualization

#### AWR (Automatic Workload Repository)
- [x] AWR snapshot browser
- [x] Top wait events analysis
- [ ] AWR report generation (HTML/TEXT)
- [ ] AWR comparison reports
- [ ] SQL statistics trending

#### Real-Time SQL Monitoring
- [x] Active SQL monitor queries
- [x] DBMS_XPLAN execution plan display
- [ ] SQL Monitor report viewer (HTML)
- [ ] Parallel execution monitoring
- [ ] SQL Plan Management integration

### B. Storage Management

#### ASM (Automatic Storage Management)
- [x] ASM disk group monitoring
- [x] ASM disk detail queries
- [ ] Visual disk group layout
- [ ] Rebalance operation monitoring
- [ ] Disk failure prediction

#### Tablespace Management
- [x] Enhanced tablespace usage with trends
- [ ] Space usage prediction charts
- [ ] Automatic space alerts
- [ ] Segment advisor integration
- [ ] UNDO/TEMP monitoring dashboards

### C. Security & Auditing

#### Unified Auditing (12c+)
- [x] Unified audit trail queries
- [x] Failed login monitoring
- [ ] Audit policy management UI
- [ ] Compliance reporting
- [ ] Real-time alert on suspicious activity

#### Encryption (TDE)
- [x] TDE status monitoring queries
- [ ] Wallet management interface
- [ ] Tablespace encryption wizard
- [ ] Column-level encryption viewer

### D. Development Tools
- [ ] Enhanced SQL editor with modern autocompletion
- [ ] PL/SQL debugging with breakpoints
- [ ] SQL formatter/beautifier
- [ ] Schema comparison tool
- [ ] Data migration wizard
- [ ] ERD (Entity Relationship Diagram) generator

### E. Cloud Support
- [ ] Oracle Autonomous Database connectivity
- [ ] Oracle Cloud Infrastructure (OCI) integration
- [ ] Cloud wallet management
- [ ] Autonomous scaling monitoring

---

## Phase 5: Testing & Release (2-3 weeks)

### Testing
- [ ] Unit tests for all core classes
- [ ] Integration tests with Oracle XE (Docker)
- [ ] Integration tests with PostgreSQL (Docker)
- [ ] UI tests with Qt Test framework
- [ ] Performance benchmarks

### Documentation
- [ ] User guide with screenshots
- [ ] API documentation (Doxygen)
- [ ] Database-specific feature guides
- [ ] RAC monitoring tutorial
- [ ] Video tutorials

### Release
- [ ] Binary packages for Linux (AppImage, DEB, RPM)
- [ ] macOS DMG package
- [ ] Windows MSI installer
- [ ] Docker Hub image
- [ ] Release notes and changelog

---

## Architecture Overview

```
TOra Architecture (Modernized)

+------------------------------------------------------------+
|                       TOra Application                       |
|  +-------------------------+  +---------------------------+  |
|  |      UI Layer (Qt6)     |  |    Tool Plugins           |  |
|  |  - SQL Worksheet        |  |  - Schema Browser         |  |
|  |  - Editor (QScintilla)  |  |  - Session Manager        |  |
|  |  - Charts & Graphs      |  |  - Storage Manager        |  |
|  |  - RAC Dashboard        |  |  - Security Manager       |  |
|  |  - ASH/AWR Viewer       |  |  - SQL Monitor            |  |
|  +-------------------------+  +---------------------------+  |
|                           |                                  |
|  +-------------------------------------------------------+  |
|  |               Core Framework (C++17)                   |  |
|  |  - ToConnection (abstract)                             |  |
|  |  - Query Engine                                        |  |
|  |  - SQL Parser                                          |  |
|  |  - Configuration Manager                               |  |
|  +-------------------------------------------------------+  |
|                           |                                  |
|  +-------------------------------------------------------+  |
|  |            Connection Providers (Plugins)              |  |
|  |  +---------------+ +-------------+ +--------------+   |  |
|  |  | Oracle        | | PostgreSQL  | | MySQL        |   |  |
|  |  | - OCI driver  | | - libpq     | | - Qt SQL     |   |  |
|  |  | - RAC support | | - native    | | - native     |   |  |
|  |  | - ASH/AWR     | |             | |              |   |  |
|  |  | - Cloud/ADB   | |             | |              |   |  |
|  |  +---------------+ +-------------+ +--------------+   |  |
|  +-------------------------------------------------------+  |
+------------------------------------------------------------+
```

---

## SQL Query Organization

```
sql/
  oracle/
    rac/                    # RAC monitoring queries
      rac_nodes.sql         # Instance status
      rac_interconnect.sql  # Interconnect stats
      rac_services.sql      # Service monitoring
      rac_cache_fusion.sql  # Cache Fusion stats
    ash/                    # Active Session History
      ash_top_sql.sql       # Top SQL analysis
      ash_wait_classes.sql  # Wait class analysis
      ash_session_activity.sql  # Session timeline
    awr/                    # AWR reports
      awr_snapshots.sql     # Snapshot browser
      awr_top_events.sql    # Top events
    monitor/                # SQL Monitoring
      sql_monitor_active.sql   # Active monitors
      execution_plan.sql       # DBMS_XPLAN
    security/               # Security & Audit
      unified_audit.sql     # Unified audit trail
      tde_status.sql        # Encryption status
    storage/                # Storage management
      tablespace_usage.sql  # Tablespace stats
      asm_diskgroups.sql    # ASM monitoring
    dictionary/             # Data dictionary
      version_check.sql     # Version detection
```

---

## Contributing to the Roadmap

We welcome contributions at any phase! See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines. Priority areas where help is most needed:

1. **Oracle 23ai support** - Testing with the latest Oracle version
2. **RAC testing** - Access to RAC environments for testing
3. **Qt6 migration** - UI modernization
4. **Documentation** - User guides and tutorials

Open an [issue](https://github.com/toradb/tora/issues) to discuss new features or propose changes to this roadmap.
