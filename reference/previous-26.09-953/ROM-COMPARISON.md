# ROM comparison: stable 26.09-953 against previous stable 26.09-928

The 26.09-953 image is the exact hardware-tested 16 MiB stable ROM. Its SHA-256 is `0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9`. The 26.09-928 comparison baseline is also 16 MiB and has SHA-256 `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`. The ROMs differ; 159,816 byte positions are different. This is not a byte-identical firmware update.

## Flash layout

The IFD region boundaries are unchanged: descriptor `0x00000000–0x00000fff` (4 KiB), GbE `0x00001000–0x00002fff` (8 KiB), Intel ME `0x00003000–0x007fffff` (8,376,320 bytes), and BIOS `0x00800000–0x00ffffff` (8 MiB). The Flash Descriptor, Intel ME and GbE regions have identical hashes in both images. The BIOS region differs as expected from rebuilding on updated upstream and enabling one webcam USB2 port.

FMAP names, offsets and sizes match, including the 7,794,688-byte COREBOOT region. Detailed IFD region hashes are in [IFD-REGION-COMPARISON.tsv](IFD-REGION-COMPARISON.tsv); CBFS entry hashes are in [CBFS-COMPARISON.txt](CBFS-COMPARISON.txt).

## Embedded content and configuration

The extracted CPU microcode, FSP-M, FSP-S, Intel FIT, fallback DSDT, NEC VBT and T480 Build 1063 Legacy VBIOS are identical between the images. The DSDT is unchanged; no camera ACPI device or camera-specific driver was added. The entire EDK2 fallback payload matches the stable input hash `191a9132bc71292e0c7076fe4e15571ac11109cfb62946d1211da366d1b8314a`.

The effective configurations contain the same 752 Kconfig symbols and values except for six file-path relocations from the protected stable source to archived build inputs. Public configuration paths are sanitized to the repository layout. These path changes do not alter selected features. Native libgfxinit, NEC VBT, common 64 MiB DVMT, disabled Legacy VBIOS execution, VBIOS mapping `8086:0406`, Intel IGD ACPI `_ROM`, EDK2 payload, logo, LVGL renderer, ESC Boot Manager, Shell, iPXE, Secure Boot, SMMSTORE, TPM 2.0, ME/HAP, flash layout and existing hardware configuration are retained.

The only webcam-specific firmware change is USB2 entry `[6]` in the NEC board devicetree, using `USB2_PORT_MID(OC_SKIP)` for the optional internal camera under OEM ACPI `HS07/WCAM`. See the [port-map comparison](USB-PORT-COMPARISON.md). The public source snapshot matches this tested configuration. Other hardware features were not all retested on 26.09-953; the physical Linux and Windows test specifically confirmed webcam detection and operation.

## Version and source history

The tested image reports `COREBOOT_VERSION=26.09-953`, derived from the 26.09 tag plus the tested upstream base and four local commits. In the 2026-12-03 archive, the prepared three-commit Gerrit series on that earlier base was expected to derive `26.09-952`; that historical count does not apply to the current source series. The current 26.09-965 base and two-commit series are documented in the current release references. The tested 26.09-953 ROM remains unchanged.

The prior 26.09-928 comparison against its earlier baseline is preserved under `reference/previous-26.09-928/`.
