# HakiApple 🍎

**Experimental Darwin/XNU port for Motorola Moto G60, featuring our own ARM64 bootloader, XNULoader.**

HakiApple is an experimental operating-system development project investigating whether Apple's open-source Darwin/XNU kernel can be brought up on the Motorola Moto G60 (**hanoip**, Qualcomm Snapdragon 732G / SM6150).

The project is focused on engineering and reproducible research: boot-chain analysis, a custom loader, kernel adaptation, device-specific platform work, and eventually a minimal Darwin userland.

> **Development status: early research and scaffolding.** Nothing in this repository currently boots Darwin on the Moto G60. XNULoader is at an initial host-testable interface stage; it is not yet a phone bootloader.

## Project goals

- Research the Moto G60 boot chain, memory layout, firmware interfaces, and device tree.
- Develop **XNULoader**, our own ARM64 loader, with a small portable core and clearly separated platform-specific code.
- Establish repeatable host-side builds and tests before attempting device boot.
- Investigate the XNU source, required patches, kernel configuration, and licensing.
- Bring up hardware support incrementally, starting with safe diagnostics and display output.
- Work toward a minimal, independently built Darwin userland.

## Target hardware

| Item | Current research target |
|---|---|
| Device | Motorola Moto G60 |
| Device codename | `hanoip` |
| SoC | Qualcomm Snapdragon 732G / SM6150 |
| CPU architecture | ARM64 |
| GPU | Qualcomm Adreno 618 |

These identifiers are an initial research profile, not a complete hardware description. Exact board revision, RAM layout, bootloader behavior, display controller, storage, and peripheral details must be verified on the target device.

## Repository layout

- `xnuloader/` — loader interfaces and portable core.
- `devices/motorola/hanoip/` — Moto G60 research profile.
- `tools/manifest-checker/` — host-side configuration validation utility.
- `docs/` — architecture, research notes, and development status.
- `tests/` — host-side tests.

## Build the current host-side code

Requirements: CMake 3.20+, a C11 compiler, and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Validate the example device manifest:

```sh
./build/manifest-checker devices/motorola/hanoip/device.conf
```

On Windows, run the same CMake commands from a Developer PowerShell or a configured CMake environment.

## Safety policy

- Initial development and tests are host-side.
- No flashing, repartitioning, boot-image replacement, or writes to Android partitions are part of the current milestone.
- Do not test an unverified loader on the phone.
- Any future device test must have a documented recovery path and explicit user approval.

## Licensing

Original HakiApple code is offered under the Apache License 2.0 unless a file or subdirectory says otherwise. Third-party components retain their own licenses. In particular, Apple's XNU sources are distributed under Apple's licensing terms; see [Apple's XNU repository](https://github.com/apple-oss-distributions/xnu) before importing or modifying any of that code.

## Project references

- [HakiOS XNU kernel project](https://github.com/oosexgang/hakios-xnu-kernel) — a reference implementation to study, not a source of assumed-compatible binaries.
- [Motorola hanoip device tree](https://github.com/Motorola-SM6150/android_device_motorola_hanoip-TWRP) — public device-specific Android recovery sources useful for hardware research.
- [Apple Open Source](https://github.com/apple-oss-distributions) — upstream Apple source distributions.

HakiApple is an independent community project and is not affiliated with Motorola or Apple Inc.
