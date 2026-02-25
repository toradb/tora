# TOra - Toolkit for Oracle

[![Build](https://github.com/toradb/tora/actions/workflows/ci.yml/badge.svg)](https://github.com/toradb/tora/actions/workflows/ci.yml)
[![License: GPL v2](https://img.shields.io/badge/License-GPL_v2-blue.svg)](https://www.gnu.org/licenses/old-licenses/gpl-2.0.html)
[![GitHub Issues](https://img.shields.io/github/issues/toradb/tora)](https://github.com/toradb/tora/issues)
[![GitHub Stars](https://img.shields.io/github/stars/toradb/tora)](https://github.com/toradb/tora/stargazers)

**TOra** is a powerful, open-source database toolkit designed for **Oracle Database** administrators and developers. It also provides support for **PostgreSQL** and **MySQL** databases.

---

## Features

### SQL Worksheet
- Explain plan visualization
- PL/SQL auto-indentation
- Statement statistics and comparison
- Error location indication
- SQL syntax highlighting with code completion
- Result visualization and PL/SQL block parsing

### Schema Browser
- Table and view editing
- References and dependencies
- Reverse engineering of objects
- Tab and tree-based browsing with object/data filtering

### PL/SQL Editor & Debugger
- Breakpoints and watches
- Line stepping
- SQL output viewing
- Structure tree parsing

### Server Tuning
- Server overview and tuning charts
- Wait state analyzer
- I/O by tablespace and file
- Performance indicators and server statistics
- Parameter editor (P-file editor)

### Oracle RAC Monitoring (New)
- Multi-instance monitoring via GV$ global views
- Cluster interconnect performance tracking
- Cache Fusion and Global Cache statistics
- Service status and load balancing across nodes
- GES (Global Enqueue Service) lock analysis

### Performance Analytics (New)
- **ASH (Active Session History)** - Top SQL, wait class analysis, session activity timeline
- **AWR (Automatic Workload Repository)** - Snapshot browser, top events, report generation
- **Real-Time SQL Monitor** - Active SQL monitoring (Oracle 11g+)
- **DBMS_XPLAN** - Enhanced execution plan visualization

### Storage & Security (New)
- **ASM Monitoring** - Disk group and disk detail monitoring
- **Tablespace Analytics** - Usage trends and space prediction
- **Unified Auditing** - Audit trail viewer (Oracle 12c+)
- **TDE Status** - Encryption wallet and tablespace encryption monitoring

### Administration Tools
- **Security Manager** - User and role management
- **Storage Manager** - Object and extent viewer
- **Session Manager** - Active session monitoring
- **Rollback Manager** - Snapshot-too-old detection
- **SGA Trace** - Long operations monitoring
- **PL/SQL Profiler** - Performance profiling
- **Statistics Manager** - Database statistics
- **DBMS Alert Tool** - Database alerts monitoring
- **Database Comparison** - Schema comparison and search
- **Schema Extraction** - Export schema objects to SQL scripts

---

## Supported Databases

| Database | Version | Status |
|----------|---------|--------|
| Oracle Database | 12c, 18c, 19c (LTS), 21c, 23ai | Full support |
| Oracle RAC | 12c+ | Multi-instance monitoring |
| Oracle Autonomous DB | 19c+ | Cloud connectivity |
| PostgreSQL | 12+ | Supported |
| MySQL | 5.7+ / 8.0+ | Supported |

---

## Prerequisites

Before building TOra, ensure you have the following dependencies installed:

- **CMake** >= 3.16
- **C++17** compatible compiler (GCC 9+, Clang 10+, MSVC 2019+)
- **Qt 6** (Core, Gui, Widgets, Network, Sql, Xml, PrintSupport, Test)
  - Qt 5.15+ is also supported as a fallback
- **Boost** >= 1.71.0
- **QScintilla2** (Qt6 version recommended, or use internal copy)
- **Oracle Instant Client** (optional, for Oracle support)
- **PostgreSQL** development libraries (optional, for PostgreSQL support)

### Installing Dependencies

#### Ubuntu / Debian
```bash
sudo apt-get update
sudo apt-get install -y \
  build-essential cmake git \
  qt6-base-dev qt6-tools-dev libqt6sql6-mysql libqt6sql6-psql \
  libqscintilla2-qt6-dev \
  libboost-all-dev \
  libloki-dev \
  libpq-dev
```

#### Fedora / RHEL
```bash
sudo dnf install -y \
  gcc-c++ cmake git \
  qt6-qtbase-devel qt6-qttools-devel \
  qscintilla-qt6-devel \
  boost-devel \
  loki-lib-devel \
  libpq-devel
```

#### macOS (Homebrew)
```bash
brew install cmake qt@6 boost qscintilla2 libpq
```

---

## Building from Source

### Linux / macOS

```bash
# Clone the repository
git clone https://github.com/toradb/tora.git
cd tora

# Create build directory
mkdir build && cd build

# Configure (Release build)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build
make -j$(nproc)

# Install (optional)
sudo make install
```

### Debug Build

```bash
mkdir build-debug && cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
make -j$(nproc)
```

### Windows (MSVC)

```powershell
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

### CMake Options

| Option | Default | Description |
|--------|---------|-------------|
| `ENABLE_ORACLE` | `ON` | Enable Oracle database support |
| `ENABLE_PGSQL` | `ON` | Enable PostgreSQL support |
| `ENABLE_DB2` | `OFF` | Enable DB2 support |
| `ENABLE_TERADATA` | `OFF` | Enable Teradata support |
| `WANT_INTERNAL_QSCINTILLA` | `OFF` | Use bundled QScintilla2 |
| `WANT_INTERNAL_LOKI` | `OFF` | Use bundled Loki library |
| `USE_PCH` | `OFF` | Use precompiled headers |
| `USE_EXPERIMENTAL` | `OFF` | Enable experimental features |

### Oracle Client Configuration

If Oracle Instant Client is not auto-detected:

```bash
cmake -DORACLE_PATH_INCLUDES=/usr/include/oracle/19.0/client64 \
      -DORACLE_PATH_LIB=/usr/lib/oracle/19.0/client64/lib \
      ..
```

Or set `ORACLE_HOME` before running CMake:

```bash
export ORACLE_HOME=/opt/oracle/instantclient_19_22
cmake ..
```

---

## Usage

After installation, launch TOra:

```bash
tora
```

### Quick Start

1. **Connect to a Database**: Use the connection dialog (File > New Connection) to connect to your Oracle, PostgreSQL, or MySQL database.
2. **SQL Worksheet**: Open the SQL Worksheet to write and execute SQL queries.
3. **Schema Browser**: Browse database objects, view table structures, and edit data.
4. **Server Tuning**: Monitor server performance metrics in real-time.

---

## Docker

Run TOra using Docker:

```bash
# Build the Docker image
docker build -t tora .

# Run with X11 forwarding (Linux)
docker run -it --rm -e DISPLAY=$DISPLAY -v /tmp/.X11-unix:/tmp/.X11-unix tora

# Start TOra with Oracle XE and PostgreSQL for development
docker compose up -d
```

---

## Project Structure

```
tora/
  +-- cmake/modules/       # CMake find modules
  +-- doc/                  # Documentation
  |    +-- help/            # User help files
  +-- extlibs/              # Bundled external libraries
  |    +-- loki/            # Loki library
  |    +-- trotl/           # Oracle OCI wrapper
  |    +-- parsing/         # SQL parser
  +-- src/                  # Source code
  |    +-- core/            # Core classes (ToConnection)
  |    +-- editor/          # Editor components
  |    +-- tools/           # TOra tools
  |    +-- connection/      # DB connection providers
  |    |    +-- oracle/     # Oracle OCI + RAC support
  |    |    +-- postgresql/ # PostgreSQL provider
  |    |    +-- mysql/      # MySQL provider
  |    +-- result/          # Result display widgets
  |    +-- tests/           # Unit tests
  +-- sql/                  # SQL query templates
  |    +-- oracle/rac/      # RAC monitoring queries
  |    +-- oracle/ash/      # ASH analysis queries
  |    +-- oracle/awr/      # AWR report queries
  |    +-- oracle/monitor/  # SQL Monitor queries
  |    +-- oracle/security/ # Audit & encryption queries
  |    +-- oracle/storage/  # Tablespace & ASM queries
  +-- docker/               # Docker support
  +-- rpm/                  # RPM packaging
```

---

## Contributing

We welcome contributions! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

### How to Contribute

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m 'Add new feature'`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

---

## Security

For security-related issues, please see [SECURITY.md](SECURITY.md).

---

## License

TOra is licensed under the **GNU General Public License v2.0** with a special exception for Oracle Client libraries. See [COPYING](COPYING) for the full license text.

**Special Exception**: You have permission to link this program with the Oracle Client libraries and distribute executables, as long as you follow the requirements of the GNU GPL in regard to all of the software in the executable aside from Oracle client libraries.

---

## Acknowledgements

TOra was originally developed by Henrik Johnson of Quest Software, Inc. (pre 1.3.15). It is now maintained and developed by the open-source community.

### Copyright

- Portions Copyright (C) 2000-2001 Underscore AB
- Portions Copyright (C) 2003-2005 Quest Software, Inc.
- Portions Copyright (C) 2004-2024 Numerous Other Contributors

---

## Roadmap

See [ROADMAP.md](ROADMAP.md) for the full revitalization plan, including:
- Oracle 19c/21c/23ai version support
- RAC multi-instance monitoring
- ASH/AWR performance analytics
- Cloud/Autonomous DB connectivity
- Qt6 migration

---

## Links

- **Homepage**: [https://github.com/toradb/tora](https://github.com/toradb/tora)
- **Bug Reports**: [GitHub Issues](https://github.com/toradb/tora/issues)
- **Roadmap**: [ROADMAP.md](ROADMAP.md)
- **Mailing List**: tora-develop@lists.sourceforge.net

All trademarks belong to their respective owners.
