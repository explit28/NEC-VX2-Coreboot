# NEC VersaPro VX-2 — coreboot 26.09-965 stable

The current stable project firmware for the NEC VersaPro VX-2 / Compal LA-C423P is coreboot 26.09-965. The exact 16 MiB ROM passed physical testing under Windows and Linux on 2026-12-05. Its SHA-256 is `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6`. The Windows Intel UHD 620 (`8086:5917`) supports graphics acceleration without Code 43 and without an embedded Legacy VBIOS; Linux graphics works as well. Previously supported hardware remains functional.

HDMI remains unresolved: the operating systems read the monitor EDID, but no image is displayed. Do not interpret the current graphics result as identifying the root cause of historical Code 43 behavior; the development history does not isolate one cause.

The tested configuration retains native libgfxinit, the original NEC VBT, the common 64 MiB DVMT default, the existing MrChromebox EDK2 revision and payload settings, coreboot boot logo, ESC Boot Manager behavior, LVGL renderer, UEFI Shell, iPXE, Secure Boot, SMMSTORE, TPM 2.0, Intel ME/HAP and existing flash settings. The physical GPU remains `8086:5917`. No Legacy VBIOS is required. The existing standard EDK2 payload remains unchanged; no proprietary Intel GOP driver was added.

The optional ThinkPad L570 Chicony webcam retrofit is supported at HS07, USB2 entry `[6]`, using `USB2_PORT_MID(OC_SKIP)`. The camera is `04f2:b5ab`. See [the hardware compatibility matrix](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/HARDWARE-COMPATIBILITY.md) for detailed results and scope.

## Build inputs and VBT rights

The source package contains no ROM, Legacy VBIOS or VBT binary. Build from the two local source patches on official coreboot `main` `aeaf118229d6906c208412150b240ab6e8576a1f`; #97821 is already merged upstream. Extract the NEC VBT locally from your own original VX-2 firmware, verify SHA-256 `407ceb6c1a3eafafc9aa441207bc23d69728465ebc046997d300b7052da2ad33`, and place it at `src/mainboard/nec/versapro_vx2/vbt.bin`. No redistribution grant has been established, so this repository does not upload that binary. See [VBT extraction and placement](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/BLOB-EXTRACTION.md#nec-vbt-local-extraction-and-rights).

The project keeps firmware binaries and board-specific SPI dumps out of this repository. The stable ROM and previous recovery images remain in the local development archive. The earlier stable releases 26.09-953 and 26.09-928 are documented under `reference/previous-26.09-953/` and `reference/previous-26.09-928/`.

## Source series

The current package contains only the two remaining changes: #97774 (CardBus) and #97759 (NEC VX-2). Their Change-IDs are preserved. The generic Intel IGD ACPI `_ROM` change #97821 is merged as `ebe7d19c7481e53b6b699dfcce72f19b436fdfbb` and is not a local patch.

See the [source series and version validation](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/source-series-validation.md) for the base, commit provenance and clean-application result.

- [Build instructions](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/BUILD.md)
- [Firmware input extraction](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/BLOB-EXTRACTION.md)
- [VBT distribution review](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/VBT-RIGHTS-REVIEW.md)
- [Problems and Code 43 history](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/PROBLEMS-AND-SOLUTIONS.md)
- [Release notes](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/RELEASE-NOTES.md)
- [Effective 26.09-965 configuration](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/configs/NEC-VX2-26.09-965.config) and [minimal defconfig](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/configs/defconfig)
- [ROM checksum](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/ROM-SHA256.txt), [ROM comparison](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/ROM-COMPARISON.md), and [configuration comparison](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/configuration-comparison.md)
