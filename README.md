# NEC VersaPro VX-2 — Coreboot 26.09-928 (stable)

The current hardware-tested stable firmware for the NEC VersaPro VX-2 / Compal LA-C423P is **Coreboot 26.09-928**, confirmed on 2026-11-30 after flashing and hardware testing. It is based on official upstream `54d8aa82a1963837c9c46e033f2995633604e428` with three ordered local commits. The previous stable 26.09-913 image remains the protected comparison and recovery reference.

The Coreboot port was developed and tested on physical NEC VersaPro VX-2 hardware by [ExPLIT](https://github.com/explit28).

The package contains no complete firmware ROM or proprietary firmware binaries. It includes checksums, the public configuration, minimal defconfig, source patches, screenshots, and build and extraction instructions. 

**Mandatory: Before flashing Coreboot, create and verify a complete 16 MiB SPI flash dump of the original NEC firmware from your own target VX-2 mainboard. The Intel Flash Descriptor, Intel ME region, GbE region and original NEC VBT must be extracted from this dump. Never substitute these board-specific blobs with files or a full ROM dump from another notebook or testboard. Keep the original dump as your recovery backup.**

Use the original NEC VX-2 Legacy VBIOS extracted from your own full SPI dump as the standard input. A slightly newer Lenovo ThinkPad T480 Legacy VBIOS (Build 1063) is an optional alternative, not a requirement. Intel FSP and microcode are obtained through the pinned Coreboot submodules.

See the [Legacy VBIOS comparison](Documentation/BLOB-EXTRACTION.md#legacy-vbios-options) for versions, PCI IDs and SHA-256 checksums.

See the [firmware input extraction guide](Documentation/BLOB-EXTRACTION.md) before building.



## Current stable release

The tested 16 MiB ROM is derived from the 26.09 tag, upstream distance 925, and three local commits. Its SHA-256 is `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`. ExPLIT successfully flashed and tested this exact ROM on physical hardware on 2026-11-30. This is the stable **project** release, not a merged official Coreboot release. The known HDMI no-image issue remains open. Static comparison reports are included.

## Tested firmware and hardware

Hardware testing confirmed that both the previous `26.09-913` reference and the new `26.09-928` stable build boot Windows without the former Intel UHD 620 Code 43, display the coreboot logo and support the ESC boot menu. The stable profile uses native libgfxinit with the original NEC VBT, the common 64 MiB DVMT default, an embedded, non-executed Legacy VBIOS (the optional T480 Build 1063 in the exact reference image), and a standard MrChromebox EDK2 payload with iPXE. The exact cause of the previous graphics error has not been isolated.

![NEC VersaPro VX-2 displaying the coreboot logo](docs/images/NEC_VersaPro_VX-2_Coreboot.jpg)

![NEC VersaPro VX-2 EDK2 boot manager](docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg)

The tested hardware is a Compal LA-C423P with an Intel Core i5-8250U, UHD 620 (`8086:5917`) and 16 MiB SPI flash. NVMe boot was tested with a direct-plug M.2 2280 adapter marked `AM1SS000100`. Hardware testing of stable firmware `26.09-928` passed on 2026-11-30, retaining the tested functionality of 26.09-913; HDMI video output remains an open issue. See the [hardware compatibility matrix](Documentation/HARDWARE-COMPATIBILITY.md) for exact test scope.

![Direct-plug NVMe caddy installed in the VX-2 drive bay](docs/images/vx2-nvme-installed.jpg)

## Hardware test matrix

**Tested firmware:** coreboot `26.09-928` · **Tested system:** NEC VersaPro VX-2 / Compal LA-C423P · **Test date:** 2026-11-30.

✅ Working (hardware-tested) · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

Firmware 26.09-928 passed hardware testing after flashing; the previously documented HDMI no-image issue remains open. The matrix retains the previously documented test scope. Separate per-test logs for the new build are not included in this repository. For functions tested without separate OS-specific records, the two checkmarks indicate overall functional validation rather than distinct Linux and Windows test logs. TPM and imaging-driver results retain their narrower documented scope.

| Hardware / function | Linux | Windows | Notes |
|---|:---:|:---:|---|
| Operating system boot | ✅ | ✅ | Linux and Windows 11 |
| Intel UHD Graphics 620 (`8086:5917`) | ✅ | ✅ | Hardware acceleration; Windows Code 43 resolved |
| Internal eDP display | ✅ | ✅ | Native libgfxinit |
| External VGA | ✅ | ✅ | Video output |
| External HDMI | ❓ | ❓ | EDID is read under Linux and Windows, but no image is displayed. Further testing required. HDMI is on a separate daughterboard; a poor connector contact is suspected. |
| USB 2.0 | ✅ | ✅ | All five physical ports |
| USB SuperSpeed | ✅ | ✅ | SuperSpeed operation |
| NVMe SSD | ✅ | ✅ | M.2 2280 drive-bay adapter `AM1SS000100` |
| SATA SSD/HDD | ✅ | ✅ | Internal drive bay |
| M.2 SATA SSD | ✅ | ✅ | Previously tested Kingston drive |
| SATA DVD-R/RW drive | ✅ | ✅ | Built-in optical drive; hardware-tested |
| SD/MMC card reader (`1217:8621`) | ✅ | ✅ | Dynamic PCI bus allocation; data transfer |
| 32-bit CardBus (`1217:8134`) | ✅ | ✅ | FireWire and USB 2.0 cards; data transfer |
| 16-bit PCMCIA | ✅ | ✅ | Card reader; data transfer |
| COM1 / DB9 serial port | ✅ | ✅ | ACPI PNP0501, I/O 0x3F8, IRQ 4 |
| Internal WLAN | ✅ | ✅ | Retrofitted Intel AX200 |
| WLAN after resume | ✅ | ✅ | Intel AX200 |
| Bluetooth | ✅ | ✅ | Functional support |
| Audio | ✅ | ✅ | Playback |
| RJ45 Ethernet | ✅ | ✅ | Wired network |
| Internal keyboard / touchpad | ✅ | ✅ | Internal input |
| Suspend / resume | ✅ | ✅ | Functional support |
| Battery operation | ✅ | ✅ | Battery power |
| Battery charging | ✅ | ✅ | Charging |
| TPM 2.0 | ✅ | — | Linux detection via `tpm_tis`; Windows-specific result not separately recorded |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | — | ✅ | Windows driver installation and recognition only; imaging functionality not established |
| UEFI Secure Boot | ✅ | ✅ | OS boot with Secure Boot enabled |

See [hardware compatibility](Documentation/HARDWARE-COMPATIBILITY.md) for firmware tests and scope limitations.

## Upstream validation and minimized patches

The stable source uses three commits: generic CardBus window programming, the NEC board port with COM1 ACPI, and generic Intel IGD ACPI _ROM. The old forced SD bus number and 128 MiB DVMT override are absent. COM1 and the reference IGD _DSM remain in the board port. The generic IGD _ROM implementation remains a separate change.

A fresh build and static comparison completed locally. The protected 26.09-913 reference ROM remains the baseline; critical flash regions, FMAP, FSP-M/S, VBT, legacy VBIOS and generated DSDT were byte-identical. The new image was subsequently flashed and hardware-tested on 2026-11-30. The original source patches and commit metadata are preserved byte-for-byte; the historical in-tree board documentation and commit messages predate that hardware test. The current release status and test scope are recorded here and in the public hardware matrix. The separate Roda RK9 build remains unverified because its isolated x86_32 toolchain and matching iASL were unavailable.

## Contents

- `patches/`: three ordered final patches on the pinned official Coreboot main commit.
- `src/mainboard/nec/versapro_vx2/`: final board source snapshot corresponding to the minimized series.
- [`configs/NEC-VX2-26.09.config`](configs/NEC-VX2-26.09.config): full configuration for the hardware-tested 26.09-928 reference build, with local identifiers and paths sanitized.
- [`configs/defconfig`](configs/defconfig): minimal Kconfig configuration for the same stable reference build.
- `Documentation/`: English build instructions, blob extraction, compatibility matrix, release notes, stable problem resolutions, and the Coreboot logo BMP.
- `reference/`: upstream/submodule pins, source comparison, EDK2 module inventory, Gerrit commit list and input/ROM SHA-256 checksums.

## Documentation

- [Build instructions](Documentation/BUILD.md)
- [Firmware input extraction](Documentation/BLOB-EXTRACTION.md)
- [Hardware compatibility](Documentation/HARDWARE-COMPATIBILITY.md)
- [Problems and solutions](Documentation/PROBLEMS-AND-SOLUTIONS.md)
- [Release notes](Documentation/RELEASE-NOTES.md)
- [Tested ROM checksum](reference/ROM-SHA256.txt)

The pinned [upstream base commit](https://github.com/coreboot/coreboot/commit/54d8aa82a1963837c9c46e033f2995633604e428) was confirmed as official main on 2026-11-30. A clean local Coreboot and EDK2 build was completed, followed by successful hardware testing.

## Upstream status

The board port is not yet a merged upstream Coreboot release. The submitted series retains the existing Change-Ids for [NEC VersaPro VX-2 port (#97759)](https://review.coreboot.org/c/coreboot/+/97759) and [generic CardBus support (#97774)](https://review.coreboot.org/c/coreboot/+/97774), plus [Intel IGD ACPI _ROM (#97821)](https://review.coreboot.org/c/coreboot/+/97821). All three changes were submitted to Gerrit on 2026-11-30. The three validated source commits are listed in `reference/gerrit-commit-list.txt`. Their Gerrit submission status is separate from the hardware-tested stable release and should be checked on the review server; this release does not claim that the changes have merged.

Keep a verified original firmware backup and a recovery plan. No ready-to-flash ROM or proprietary firmware is distributed. `SHA256SUMS.txt` covers the published package files, including the three existing repository photographs. Earlier development history remains in Git history and the existing archive branch.
