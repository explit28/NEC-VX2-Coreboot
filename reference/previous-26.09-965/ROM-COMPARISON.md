# ROM comparison: stable 26.09-965 against previous stable 26.09-953

The promoted 26.09-965 ROM is 16,777,216 bytes with SHA-256 `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6`. The previous stable 26.09-953 ROM is 16,777,216 bytes with SHA-256 `0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9`. The 26.09-965 file is an exact copy of the image that passed physical hardware testing on 2026-12-05. The ROM files remain in the local archive and are not distributed here.

## Flash layout and embedded regions

IFD region boundaries and FMAP layouts are unchanged. Flash Descriptor `0x00000000–0x00000fff` (4 KiB), GbE `0x00001000–0x00002fff` (8 KiB), Intel ME `0x00003000–0x007fffff` (8,376,320 bytes), and BIOS `0x00800000–0x00ffffff` (8 MiB). The Flash Descriptor, Intel ME and GbE regions are byte-identical. The full `fmap.fmd` and `fmap.fmap` files are byte-identical between the two builds. Region hashes are in [IFD-REGION-COMPARISON.tsv](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/IFD-REGION-COMPARISON.tsv).

The original NEC VBT extracted from the old and new ROMs is byte-identical: SHA-256 `407ceb6c1a3eafafc9aa441207bc23d69728465ebc046997d300b7052da2ad33`. The EDK2 payload is byte-identical: SHA-256 `60679ac55cfabd7e37e97871d0d0f40c1a474dabdea8d972ab19c5d6bd1aee30`. The DSDT AML and board-specific device configuration are unchanged apart from the documented review corrections; webcam support remains at HS07, USB2 entry `[6]`, `USB2_PORT_MID(OC_SKIP)`. The existing EDK2 revision, boot logo, ESC Boot Manager, LVGL, Shell, iPXE, Secure Boot, SMMSTORE and TPM settings remain preserved.

## Graphics changes

The 26.09-953 ROM contained a ThinkPad T480 Build 1063 Legacy VBIOS (`pci8086,0406.rom`). The 26.09-965 ROM contains neither `pci8086,0406.rom` nor `pci8086,5917.rom`; `CONFIG_VGA_BIOS` is disabled. It uses native libgfxinit and the original NEC VBT. No proprietary Intel GOP driver was added, and the existing standard EDK2 payload is unchanged. The physical Intel UHD 620 ID is `8086:5917`; it is not spoofed.

Windows graphics acceleration passed without Code 43 and without an embedded Legacy VBIOS; Linux graphics works. Previously supported hardware remains functional. This result does not isolate the historical Code 43 root cause. HDMI remains unresolved because no successful video output was confirmed.

## Version and source

Firmware reports `COREBOOT_VERSION=26.09-965`, derived from tag `26.09`, official coreboot main `aeaf118229d6906c208412150b240ab6e8576a1f`, and two local commits. The tested ROM build provenance is documented in [upstream-and-history.txt](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/upstream-and-history.txt). #97821 is already merged upstream and is not an additional local patch.
