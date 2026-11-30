# NEC VersaPro VX-2 — coreboot 26.09

This source package describes the owner-tested NEC VersaPro VX-2 / Compal LA-C423P reference, Coreboot version `26.09-913`. It pins an upstream Coreboot base commit and supplies the complete ordered patch series needed to reproduce the source changes, including the NEC port, CardBus handling, COM1 ACPI, generic Intel IGD `_ROM`, and EDK2 bootsplash dependency fix.

The package contains no complete firmware ROM or proprietary firmware binaries. It includes the tested ROM SHA-256, build input checksums, the public configuration, the minimal defconfig, source patches, and build and extraction instructions. Obtain each firmware input from a source you are authorized to use.

## Tested reference

The owner reports that the final `26.09-913` build boots Windows without the former Intel UHD 620 Code 43, displays the coreboot logo and supports the ESC boot menu. It uses native libgfxinit with the original NEC VBT, the common 64 MiB DVMT default, the non-executed ThinkPad T480 legacy VBIOS (build 1063), and a standard MrChromebox EDK2 payload with iPXE. The exact cause of the previous graphics error has not been isolated.

![NEC VersaPro VX-2 displaying the coreboot logo](docs/images/NEC_VersaPro_VX-2_Coreboot.jpg)

![NEC VersaPro VX-2 EDK2 boot manager](docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg)

The tested hardware is a Compal LA-C423P with an Intel Core i5-8250U, UHD 620 (`8086:5917`) and 16 MiB SPI flash. NVMe boot with a direct-plug M.2 2280 adapter marked `AM1SS000100` was reported during development. The owner confirmed all listed VX-2 hardware and functional tests on stable firmware `26.09-913` on 2026-11-30. See the [hardware compatibility matrix](Documentation/HARDWARE-COMPATIBILITY.md) for exact test scope.

![Direct-plug NVMe caddy installed in the VX-2 drive bay](docs/images/vx2-nvme-installed.jpg)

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
