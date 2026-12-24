# Security Policy

HakiApple is experimental low-level software. Do not run unreviewed binaries or loader builds on a primary device.

## Reporting

Please do not publish exploitable vulnerabilities, private keys, credentials, or sensitive device dumps in public issues. Until a private security contact is configured for this repository, report only non-sensitive reproducible problems in GitHub Issues and clearly mark them as security-sensitive; do not include exploit payloads or secrets.

## Safe testing

- Prefer QEMU and host-side tests.
- Do not overwrite boot, recovery, userdata, or other Android partitions during current development.
- Preserve a verified stock firmware and recovery procedure before any future device experiments.
