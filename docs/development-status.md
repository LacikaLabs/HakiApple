# Development status

**Overall: Phase 0 — repository and host-side scaffolding.**

| Area | Status | Notes |
|---|---|---|
| Repository foundation | Started | README, contribution and safety docs |
| Moto G60 profile | Preliminary | Public device-tree references collected |
| XNULoader core | Initial scaffold | Portable handoff validation only |
| Host build | Initial scaffold | CMake, C11 and C++17 |
| Loader firmware interface | Not started | Must be selected after boot-chain research |
| XNU integration | Not started | No XNU source vendored or patched |
| Phone boot | Not tested | No bootable image exists |
| Drivers / Darwin userland | Not started | Future work |

## Milestones

- [x] Establish repository layout and development policy.
- [x] Add portable handoff validation interface.
- [x] Add host-side manifest checker.
- [ ] Verify a clean build and test run in CI.
- [ ] Collect a sanitized hanoip hardware/boot report.
- [ ] Choose and document the actual loader execution environment.
- [ ] Implement a non-destructive loader prototype.
- [ ] Research XNU platform prerequisites and licensing.
- [ ] Plan controlled emulator and device bring-up.

A milestone is complete only when its test evidence is recorded. Host-side tests do not count as a phone boot.
