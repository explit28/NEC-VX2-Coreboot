# NEC VersaPro VX-2 — coreboot 26.09

This source package describes the owner-tested NEC VersaPro VX-2 / Compal LA-C423P reference, Coreboot version `26.09-913`. It pins an upstream Coreboot base commit and supplies the complete ordered patch series needed to reproduce the source changes, including the NEC port, CardBus handling, COM1 ACPI, generic Intel IGD `_ROM`, and EDK2 bootsplash dependency fix.

The package contains no complete firmware ROM or proprietary firmware binaries. It includes the tested ROM SHA-256, build input checksums, the public configuration, the minimal defconfig, source patches, and build and extraction instructions. Obtain each firmware input from a source you are authorized to use.

## Tested reference

The owner reports that the final `26.09-913` build boots Windows without the former Intel UHD 620 Code 43, displays the coreboot logo and supports the ESC boot menu. It uses native libgfxinit with the original NEC VBT, the common 64 MiB DVMT default, the non-executed ThinkPad T480 legacy VBIOS (build 1063), and a standard MrChromebox EDK2 payload with iPXE. The exact cause of the previous graphics error has not been isolated.

![NEC VersaPro VX-2 displaying the coreboot logo](docs/images/NEC_VersaPro_VX-2_Coreboot.jpg)

![NEC VersaPro VX-2 EDK2 boot manager](docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg)

The tested hardware is a Compal LA-C423P with an Intel Core i5-8250U, UHD 620 (`8086:5917`) and 16 MiB SPI flash. NVMe boot with a direct-plug M.2 2280 adapter marked `AM1SS000100` was reported during development. The owner confirmed the listed VX-2 hardware and functional tests, except HDMI video output, on stable firmware `26.09-913` on 2026-11-30. See the [hardware compatibility matrix](Documentation/HARDWARE-COMPATIBILITY.md) for exact test scope.

![Direct-plug NVMe caddy installed in the VX-2 drive bay](docs/images/vx2-nvme-installed.jpg)

## Hardware test matrix

**Tested firmware:** coreboot `26.09-913` · **Tested system:** NEC VersaPro VX-2 / Compal LA-C423P · **Confirmation:** 2026-11-30.

✅ Working (owner-confirmed) · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

The owner confirmed the previously listed VX-2 hardware and functional tests on the stable build, except HDMI video output, which requires further investigation. For hardware previously reported without an OS-specific split, the two checkmarks reflect that broad confirmation rather than separately archived Linux and Windows test logs. TPM and imaging-driver results retain their narrower documented scope.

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
| mSATA | ✅ | ✅ | Previously tested Kingston drive |
| SATA optical drive | ✅ | ✅ | Built-in CD/DVD drive |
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

## Patch series validation

The 2026-11-30 patch cleanup moves the removal of the experimental 128 MiB DVMT override into patch 0001; the common 64 MiB default is retained without a board-specific override. [Patch 0005](patches/0005-intel-igd-acpi-rom.patch) now contains only the generic IGD ACPI `_ROM` integration. Local validation reported the identical stable source tree `1ffcdf6987c77aa560d82709696b34584cf39190`, with unchanged configuration and reference ROM hashes. The in-tree board documentation embedded in patch 0001 is historical (OEM-GOP and Code 43 notes); use this repository's current build guide and hardware matrix instead.

## Contents

- `patches/`: six ordered patches on the pinned public Coreboot base.
- `src/mainboard/nec/versapro_vx2/`: stable board source snapshot for reference; patch 0001 adds this source when applied.
- `configs/`: anonymized full configuration and Kconfig-generated minimal defconfig.
- `Documentation/`: English build instructions, blob extraction, compatibility matrix, release notes, stable problem resolutions, and the Coreboot logo BMP.
- `reference/`: source revisions, dependency versions, patch/source comparison, module list, CBFS inventory, and SHA-256 checksums.

## Documentation

- [Build instructions](Documentation/BUILD.md)
- [Firmware input extraction](Documentation/BLOB-EXTRACTION.md)
- [Hardware compatibility](Documentation/HARDWARE-COMPATIBILITY.md)
- [Problems and solutions](Documentation/PROBLEMS-AND-SOLUTIONS.md)
- [Release notes](Documentation/RELEASE-NOTES.md)
- [Tested ROM checksum](reference/ROM-SHA256.txt)

The pinned [upstream base commit](https://github.com/coreboot/coreboot/commit/096fd34d9ca95a267802c25ce697498d41243378) was retrieved successfully from the public GitHub mirror on 2026-11-30. The patch application and source comparison were performed locally by the release preparer; no independent rebuild is claimed.

## Upstream status

The board port is not yet a merged upstream coreboot release. The public review changes are [NEC VersaPro VX-2 port (#97759)](https://review.coreboot.org/c/coreboot/+/97759) and [generic CardBus support (#97774)](https://review.coreboot.org/c/coreboot/+/97774). The stable snapshot is prepared for a separate upstream review; publishing this repository does not update Gerrit.

Keep a verified original firmware backup and a recovery plan. No ready-to-flash ROM or proprietary firmware is distributed. `SHA256SUMS.txt` covers the published package files; the three existing repository photographs are preserved separately. Earlier development history remains in Git history and the existing archive branch.
