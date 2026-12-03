# NEC VersaPro VX-2 — coreboot 26.09-953 stable

The current hardware-tested stable project firmware for the NEC VersaPro VX-2 / Compal LA-C423P is **coreboot 26.09-953**. The exact 16 MiB image passed physical webcam testing on 2026-12-03 under Linux and Windows. Its SHA-256 is `0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9`. The previous stable 26.09-928 ROM remains the recovery and comparison baseline; its SHA-256 is `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`.

The coreboot port was developed and tested on physical NEC VersaPro VX-2 hardware by [ExPLIT](https://github.com/explit28). The webcam is an optional retrofit, not standard equipment on every VX-2.

This repository contains no complete firmware ROM or proprietary firmware binaries. It includes source patches, the effective configuration, minimal defconfig, input checksums, comparison reports and build instructions. Before flashing, create and verify a complete 16 MiB SPI backup from the target notebook. Extract the descriptor, Intel ME, GbE region and NEC VBT from that same notebook; do not use another machine's board-specific inputs.

Use the original NEC VX-2 Legacy VBIOS as the standard input. The optional ThinkPad T480 Legacy VBIOS Build 1063 is used by the tested image. Intel FSP and microcode come from the pinned coreboot submodules. See [firmware input extraction](Documentation/BLOB-EXTRACTION.md) before building.

## Stable release

The tested ROM reports `COREBOOT_VERSION=26.09-953`. It was built from official coreboot main `a53565387f6354252a7fa3d52e7e9ae3a1d1fb3c` with four project commits, then hardware-tested on 2026-12-03. The current Gerrit preparation folds the webcam port change into the existing mainboard commit, so the three-commit source series derives `26.09-952` on the same base. That future build version reflects the actual shorter history; it does not change the tested `26.09-953` binary or its checksum. The project release is not represented as a merged official coreboot release. HDMI video output remains unresolved.

The tested graphics profile uses native libgfxinit, the original NEC VBT, the common 64 MiB DVMT default, an embedded and non-executed Legacy VBIOS, and the existing MrChromebox EDK2 payload with iPXE. It retains the coreboot logo, ESC boot manager behavior, UEFI Shell, Secure Boot, SMMSTORE, TPM 2.0 and the existing flash configuration.

## Tested system and compatibility

The tested system is a Compal LA-C423P with an Intel Core i5-8250U, UHD 620 (`8086:5917`) and 16 MiB SPI flash. NVMe boot was tested with a direct-plug M.2 2280 adapter marked `AM1SS000100`. The matrix combines the earlier stable firmware's established hardware support with the newly tested webcam result. The non-webcam functions were not all retested on 26.09-953.

✅ Working · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

| Hardware / function | Linux | Windows | Notes |
|---|:---:|:---:|---|
| Operating system boot | ✅ | ✅ | Linux and Windows 11; previously tested on stable 26.09-928 |
| Intel UHD Graphics 620 (`8086:5917`) | ✅ | ✅ | Hardware acceleration; Windows Code 43 resolved on earlier stable firmware |
| Internal eDP display | ✅ | ✅ | Native libgfxinit; earlier stable validation |
| External VGA | ✅ | ✅ | Earlier stable validation |
| External HDMI | ❓ | ❓ | EDID is read, but no image is displayed; unresolved |
| USB 2.0 | ✅ | ✅ | Existing external ports; earlier stable validation |
| USB SuperSpeed | ✅ | ✅ | Earlier stable validation |
| **Integrated USB webcam (`04f2:b5ab`)** | ✅ | ✅ | Optional ThinkPad L570 Chicony webcam retrofit; USB2 HS07; tested on 26.09-953 |
| NVMe SSD | ✅ | ✅ | M.2 2280 drive-bay adapter `AM1SS000100`; earlier stable validation |
| SATA SSD/HDD | ✅ | ✅ | Internal drive bay; earlier stable validation |
| M.2 SATA SSD | ✅ | ✅ | Previously tested Kingston drive |
| SATA DVD-R/RW drive | ✅ | ✅ | Built-in optical drive; earlier stable validation |
| SD/MMC card reader (`1217:8621`) | ✅ | ✅ | Dynamic PCI bus allocation; earlier stable validation |
| 32-bit CardBus (`1217:8134`) | ✅ | ✅ | FireWire and USB 2.0 cards; earlier stable validation |
| 16-bit PCMCIA | ✅ | ✅ | Card reader; earlier stable validation |
| COM1 / DB9 serial port | ✅ | ✅ | ACPI PNP0501, I/O `0x3f8`, IRQ 4; earlier stable validation |
| Internal WLAN | ✅ | ✅ | Retrofitted Intel AX200; earlier stable validation |
| WLAN after resume | ✅ | ✅ | Earlier stable validation |
| Bluetooth | ✅ | ✅ | Earlier stable validation |
| Audio | ✅ | ✅ | Playback; earlier stable validation |
| RJ45 Ethernet | ✅ | ✅ | Earlier stable validation |
| Internal keyboard / touchpad | ✅ | ✅ | Earlier stable validation |
| Suspend / resume | ✅ | ✅ | Earlier stable validation |
| Battery operation | ✅ | ✅ | Earlier stable validation |
| Battery charging | ✅ | ✅ | Earlier stable validation |
| TPM 2.0 | ✅ | — | Linux detection via `tpm_tis`; earlier stable validation |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | — | ✅ | Separate from the USB webcam; Windows device recognition only |
| UEFI Secure Boot | ✅ | ✅ | Earlier stable validation |

### Optional ThinkPad L570 webcam retrofit

The webcam assembly replaces the original microphone PCB above the internal display. The Lenovo ThinkPad L570 Chicony Electronics PCB keeps the same two-microphone arrangement and adds an integrated USB camera. It enumerates as **Integrated Camera**, VID:PID `04f2:b5ab`; Windows hardware ID: `USB\VID_04F2&PID_B5AB&MI_00`. This retrofit is optional and is not fitted to every VX-2.

The OEM ACPI camera object `WCAM` is under xHCI `HS07`. The tested firmware enables USB2 entry `[6]` with `USB2_PORT_MID(OC_SKIP)`. This is the only USB port-map change for the webcam. Camera enumeration and video operation were confirmed on physical hardware under Linux and Windows on 2026-12-03. No camera-specific coreboot driver or proprietary firmware was required. The Intel Imaging Signal Processor 2500 (`8086:1919`) is a separate PCI device and is not the retrofit webcam.

![NEC VersaPro VX-2 displaying the coreboot logo](docs/images/NEC_VersaPro_VX-2_Coreboot.jpg)

![NEC VersaPro VX-2 EDK2 boot manager](docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg)

![Direct-plug NVMe caddy installed in the VX-2 drive bay](docs/images/vx2-nvme-installed.jpg)

See [hardware compatibility](Documentation/HARDWARE-COMPATIBILITY.md) for the test scope, including earlier stable firmware results. HDMI remains unresolved.

## Source series and build information

The public source package contains exactly three ordered patches on official coreboot main `a53565387f6354252a7fa3d52e7e9ae3a1d1fb3c`:

1. Generic CardBus bridge window programming.
2. NEC VersaPro VX-2 board support, including the optional webcam port and updated board documentation.
3. Generic Intel IGD ACPI `_ROM` support.

The existing Gerrit Change-IDs and order are preserved. The tested build's original four-commit source list is archived separately from the consolidated three-commit series. The changes remain open on Gerrit; this project-stable release does not claim upstream merge. The current official coreboot main checked on 2026-12-03 is the same base commit, so no separate rebase is needed.

- [Full effective configuration](configs/NEC-VX2-26.09.config) and [minimal defconfig](configs/defconfig).
- [Build instructions](Documentation/BUILD.md), [firmware input extraction](Documentation/BLOB-EXTRACTION.md), [release notes](Documentation/RELEASE-NOTES.md), [problems and solutions](Documentation/PROBLEMS-AND-SOLUTIONS.md).
- [Tested ROM checksum and release history](reference/ROM-SHA256.txt), [USB port map comparison](reference/USB-PORT-COMPARISON.md), and [effective configuration comparison](reference/configuration-comparison.md).
- [Gerrit commit list](reference/gerrit-commit-list.txt), [upstream and version history](reference/upstream-and-history.txt), and [ROM comparison](reference/ROM-COMPARISON.md).

The public patches and checksums do not include the tested ROM, OEM SPI dumps, proprietary firmware blobs, device-specific serial numbers or MAC addresses. Use a verified backup and a recovery plan before any controlled flash operation.
