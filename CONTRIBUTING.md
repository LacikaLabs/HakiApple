# Contributing to HakiApple

Thanks for your interest in HakiApple. This project is experimental systems software; correctness, traceability, and device safety matter more than claiming progress quickly.

## Before contributing

1. Read the root README and relevant documents in `docs/`.
2. Check existing issues and pull requests before starting large work.
3. Keep changes focused and explain the hardware or source-code evidence behind them.
4. Do not submit proprietary firmware, personal device dumps, signing keys, or credentials.

## Code guidelines

- Prefer portable C11 for the loader core and C++17 for host-side tools.
- Keep hardware-specific code under the relevant device or platform directory.
- Document assumptions and mark unverified hardware values as TODOs.
- Avoid unexplained magic numbers; name constants and cite their source in comments or documentation.
- Check integer overflow, alignment, buffer lengths, and address ranges at trust boundaries.
- Do not add code that writes to device partitions unless the design, recovery path, and safety review are documented.

## Tests

Run:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/manifest-checker devices/motorola/hanoip/device.conf
```

Include tests for new parsing, validation, and memory-layout logic.

## Pull requests

Describe the problem, design, test commands and results, hardware tested (if any), and known limitations. Never describe a host-side test as a successful phone boot.
