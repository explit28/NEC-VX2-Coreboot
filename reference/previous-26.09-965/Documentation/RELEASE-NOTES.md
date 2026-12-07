# Stable release 26.09-965 — 2026-12-05

coreboot 26.09-965 is the current stable project release for the NEC VersaPro VX-2 / Compal LA-C423P. The 16 MiB VBIOS-free ROM has SHA-256 `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6` and passed physical hardware testing under Windows and Linux on 2026-12-05. Windows Intel UHD 620 acceleration works without Code 43; Linux graphics works. Previously supported hardware remains functional.

The embedded Legacy VBIOS is removed. The firmware uses native libgfxinit and the original NEC VBT. It retains the common 64 MiB DVMT default, existing MrChromebox EDK2 revision, coreboot logo, ESC Boot Manager, LVGL renderer, UEFI Shell, iPXE, Secure Boot, SMMSTORE, TPM 2.0, Intel ME/HAP and flash configuration. The physical GPU remains `8086:5917`. HDMI output remains unresolved; no successful HDMI video output was reported.

The optional ThinkPad L570 Chicony webcam retrofit remains supported: `04f2:b5ab`, HS07, USB2 entry `[6]`, `USB2_PORT_MID(OC_SKIP)`. The detailed compatibility matrix is in [HARDWARE-COMPATIBILITY.md](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/HARDWARE-COMPATIBILITY.md).

Previous stable 26.09-953 and 26.09-928 images remain preserved locally for recovery. This GitHub repository contains no ROM, SPI dump, Legacy VBIOS or NEC VBT binary. VBT rights remain unconfirmed; build users must perform the documented local extraction and placement procedure.
