# Security Policy

## Supported Versions

| Version | Supported          |
|---------|--------------------|
| 3.x     | Yes                |
| 2.x     | No                 |
| < 2.0   | No                 |

## Reporting a Vulnerability

If you discover a security vulnerability in TOra, please report it responsibly.

### How to Report

1. **Do NOT** open a public GitHub issue for security vulnerabilities
2. Send an email to: **tora-develop@lists.sourceforge.net** with the subject line: `[SECURITY] Brief description`
3. Include the following information:
   - Description of the vulnerability
   - Steps to reproduce
   - Potential impact
   - Suggested fix (if any)

### What to Expect

- **Acknowledgment**: We will acknowledge receipt of your report within 48 hours
- **Assessment**: We will assess the vulnerability and determine its severity
- **Fix**: We will work on a fix and coordinate disclosure
- **Credit**: We will credit you in the security advisory (unless you prefer to remain anonymous)

### Scope

Security issues that are in scope include:

- SQL injection vulnerabilities in TOra's own code
- Credential exposure or insecure storage of database passwords
- Buffer overflows or memory corruption issues
- Authentication bypass
- Privilege escalation

### Out of Scope

- Vulnerabilities in third-party dependencies (report these to the respective projects)
- Issues that require physical access to the machine
- Social engineering attacks

## Security Best Practices for Users

- Always use the latest version of TOra
- Use encrypted connections (SSL/TLS) when connecting to databases
- Do not store database passwords in plain text configuration files
- Use Oracle Wallet or similar credential management tools when possible
- Run TOra with the minimum required database privileges
