# Motorola Moto G60 (hanoip) research baseline

## Identifiers found in public device trees

- Device: Motorola Moto G60
- Codename: `hanoip`
- SoC: Qualcomm SM6150 / Snapdragon 732G
- GPU: Adreno 618
- CPU: octa-core Kryo 470 family
- Shipped Android generation: Android 11

Sources:
- [Motorola-SM6150 hanoip TWRP device tree](https://github.com/Motorola-SM6150/android_device_motorola_hanoip-TWRP)
- [LineageOS SM6150 common device tree](https://github.com/LineageOS/android_device_motorola_sm6150-common)

## Not yet established

The public Android device trees are useful leads, but they do not establish a Darwin-compatible platform. The following must be collected and checked on the actual handset before loader or kernel work depends on them:

- exact model/board revision and bootloader version;
- boot chain stages, image formats, signatures, and permitted boot paths;
- RAM base, size, reserved regions, and runtime memory map;
- device-tree contents and handoff convention;
- CPU exception level and required CPU initialization;
- interrupt controller, timer, and power-controller details;
- display controller and safe framebuffer access;
- storage controller and read-only access strategy;
- USB/serial debugging and recovery method.

## Safe data collection

Prefer read-only Android properties, existing public device trees, and host-side inspection of user-provided firmware metadata. Never publish unique identifiers, serial numbers, IMEI, private keys, or full personal partition dumps.

No device flashing is authorized by this research document.
