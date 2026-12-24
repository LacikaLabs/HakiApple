# HakiApple architecture (initial proposal)

This is a research architecture, not a claim that the phone already supports these interfaces.

## Intended stages

1. **Android/firmware boot chain research** — identify the actual boot stages and handoff available on hanoip.
2. **XNULoader** — implement a small ARM64 loader appropriate to the verified boot environment. Do not assume a generic PC UEFI environment.
3. **Platform handoff** — collect and validate memory information, device description, framebuffer details (if available), and boot arguments.
4. **XNU adaptation** — determine the required architecture, platform, interrupt, timer, memory-management, and driver work from upstream XNU.
5. **Drivers and userland** — add support incrementally and document which parts are original, adapted, or unavailable.

## Important design constraint

HakiOS describes its loader as a UEFI application but explicitly notes that it does not use EDK2. That is a useful reference, not proof that the Moto G60 exposes the same firmware environment as the reference phone. HakiApple must inspect hanoip's real boot chain before selecting a loader ABI or copying any implementation details.

## Current code boundary

The current `xnuloader_core` library is portable host-side validation code only. It defines a versioned handoff structure and rejects malformed inputs. It does not initialize hardware, parse a device tree, load an XNU kernel, switch exception levels, or boot the phone.

## Future platform modules

Platform-specific work should be isolated behind interfaces, for example:

- boot environment and image loading;
- memory map and reserved regions;
- device-tree or equivalent platform description;
- serial/debug output;
- framebuffer discovery;
- cache and CPU state preparation;
- kernel entry and handoff.

Each interface must be based on verified hanoip behavior and documented evidence.
