# XNULoader

XNULoader is HakiApple's planned ARM64 bootloader.

## Current status

This directory currently contains only a portable C validation core and a proposed handoff data structure. It is **not** a firmware application and cannot load or start XNU yet.

The actual firmware interface (UEFI or another boot protocol), image format, memory map source, device-tree handoff, and CPU entry requirements must be established by researching the Moto G60 boot chain first.

## Design rules

- Keep the portable core independent of Android and firmware headers.
- Keep firmware-specific code in a future platform backend.
- Validate all externally supplied lengths, counts, addresses, and versions.
- Do not write to device storage in early prototypes.
- Host tests first; emulator tests next; phone tests only after a documented recovery plan.
