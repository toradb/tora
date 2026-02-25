# Contributing to TOra

Thank you for your interest in contributing to TOra! This document provides guidelines and information about contributing to this project.

## Table of Contents

- [Code of Conduct](#code-of-conduct)
- [Getting Started](#getting-started)
- [Development Setup](#development-setup)
- [How to Contribute](#how-to-contribute)
- [Pull Request Process](#pull-request-process)
- [Coding Standards](#coding-standards)
- [Reporting Bugs](#reporting-bugs)
- [Requesting Features](#requesting-features)

---

## Code of Conduct

By participating in this project, you agree to maintain a respectful and inclusive environment. Please be considerate of others and constructive in discussions.

---

## Getting Started

1. **Fork** the repository on GitHub
2. **Clone** your fork locally:
   ```bash
   git clone https://github.com/YOUR_USERNAME/tora.git
   cd tora
   ```
3. **Add upstream** remote:
   ```bash
   git remote add upstream https://github.com/toradb/tora.git
   ```
4. **Create a branch** for your changes:
   ```bash
   git checkout -b feature/your-feature-name
   ```

---

## Development Setup

### Prerequisites

- CMake >= 3.16
- C++17 compatible compiler
- Qt 6 (or Qt 5.15+)
- Boost >= 1.71.0
- QScintilla2

See [README.md](README.md) for detailed dependency installation instructions for your platform.

### Building for Development

```bash
mkdir build-debug && cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug \
      -DWANT_INTERNAL_QSCINTILLA=ON \
      -DWANT_INTERNAL_LOKI=ON \
      ..
make -j$(nproc)
```

### Running Tests

```bash
cd build-debug
ctest --output-on-failure
```

---

## How to Contribute

### Types of Contributions

- **Bug fixes**: Fix reported issues
- **New features**: Add new functionality
- **Documentation**: Improve or add documentation
- **Tests**: Add or improve test coverage
- **Performance**: Optimize existing code
- **Translations**: Help translate the interface

### First Time Contributors

Look for issues labeled with `good first issue` or `help wanted` to find suitable tasks for getting started.

---

## Pull Request Process

1. **Update your fork** with the latest upstream changes:
   ```bash
   git fetch upstream
   git rebase upstream/main
   ```

2. **Make your changes** in a feature branch

3. **Test your changes** thoroughly:
   - Ensure the project builds without errors
   - Run existing tests
   - Add tests for new functionality

4. **Commit your changes** with clear, descriptive messages:
   ```bash
   git commit -m "Add feature: brief description of what was added"
   ```

5. **Push to your fork**:
   ```bash
   git push origin feature/your-feature-name
   ```

6. **Create a Pull Request** on GitHub:
   - Provide a clear title and description
   - Reference any related issues
   - Include screenshots for UI changes

7. **Respond to review feedback** promptly

---

## Coding Standards

### C++ Style

- Use **C++17** features where appropriate
- Follow the existing code style in the file you're modifying
- Use meaningful variable and function names
- Add comments for complex logic
- Keep functions focused and reasonably sized

### File Organization

- **Headers**: Use `.h` extension
- **Source files**: Use `.cpp` extension
- **Include guards**: Use `#pragma once` for new files
- **Includes**: Group includes (system, Qt, project) with blank lines between groups

### Naming Conventions

- **Classes**: `PascalCase` (e.g., `toSQLEditor`)
- **Functions**: `camelCase` (e.g., `executeQuery`)
- **Variables**: `camelCase` (e.g., `connectionString`)
- **Constants**: `UPPER_SNAKE_CASE` (e.g., `MAX_CONNECTIONS`)
- **Files**: lowercase with appropriate prefix (e.g., `tosqleditor.cpp`)

### Qt-Specific Guidelines

- Use `QString` instead of `std::string` for UI-related strings
- Use Qt's signal/slot mechanism for event handling
- Follow Qt's memory management patterns (parent-child ownership)
- Use `Q_OBJECT` macro in classes that use signals/slots

---

## Reporting Bugs

When reporting a bug, please include:

1. **TOra version** and how you installed it
2. **Operating system** and version
3. **Database type** and version you're connecting to
4. **Steps to reproduce** the issue
5. **Expected behavior** vs. **actual behavior**
6. **Screenshots** if applicable
7. **Error messages** or log output

Use the [GitHub Issues](https://github.com/toradb/tora/issues) page to file bug reports.

---

## Requesting Features

Feature requests are welcome! When submitting a feature request:

1. **Check existing issues** to avoid duplicates
2. **Describe the feature** clearly
3. **Explain the use case** - why is this feature needed?
4. **Provide examples** if possible

---

## Questions?

If you have questions about contributing, you can:

- Open a [GitHub Discussion](https://github.com/toradb/tora/discussions)
- Email the mailing list: tora-develop@lists.sourceforge.net

Thank you for contributing to TOra!
