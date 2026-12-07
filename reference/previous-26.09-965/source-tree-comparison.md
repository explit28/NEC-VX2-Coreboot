# Source tree comparison

The tested build and the prepared Gerrit series both use official coreboot main `a53565387f6354252a7fa3d52e7e9ae3a1d1fb3c`. The tested build contains four local commits; the prepared series consolidates those changes into three ordered commits.

The prepared series tree was compared with tested source HEAD `841679033af1147ee72f77dbedf834eaaa85d4f3`. The only source-tree difference is `Documentation/mainboard/nec/versapro_vx2.md`, updated to document the webcam retrofit and the 2026-12-03 Linux/Windows test. All functional source files match the tested tree exactly, including `src/mainboard/nec/versapro_vx2/devicetree.cb` and its USB2 entry `[6] = USB2_PORT_MID(OC_SKIP)`.

In particular, the integrated webcam line is the exact line from the tested build. The existing USB2 entries, all USB3 entries, GPIO, EC, ACPI implementation, CardBus code and generic Intel IGD `_ROM` code are unchanged. No Kconfig feature, firmware input or payload revision was added for the webcam.

The commit order is generic CardBus, NEC mainboard, then generic Intel IGD ACPI `_ROM`. Existing Change-IDs are retained. The webcam code and updated board documentation are part of the mainboard patch; the public series has exactly three patches.
