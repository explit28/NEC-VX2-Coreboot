# Build guide

## Host dependencies

On Debian or Ubuntu, install the Coreboot build dependencies, including build-essential, git, make, gcc, g++, gnat, bison, flex, libncurses-dev, zlib1g-dev, libssl-dev, libelf-dev, libgmp-dev, libmpc-dev, libmpfr-dev, uuid-dev, pkg-config, Python 3, NASM, ACPICA tools and ImageMagick.

The normal build needs a working network connection to fetch the official Coreboot submodules, pinned EDK2 and edk2-platforms sources, and iPXE, unless those exact revisions are already available.

## Upstream source and commits

Clone official Coreboot and check out the exact upstream base:

    git clone https://review.coreboot.org/coreboot.git coreboot-vx2
    cd coreboot-vx2
    git checkout --detach 54d8aa82a1963837c9c46e033f2995633604e428
    git submodule update --init --recursive

Apply the three ordered patches as commits so the version reflects actual history and each Change-Id is preserved:

    git am /path/to/package/patches/0001-device-cardbus-Program-bridge-window-limit-registers.patch
    git am /path/to/package/patches/0002-mb-nec-Add-support-for-VersaPro-VX-2.patch
    git am /path/to/package/patches/0003-soc-intel-common-Expose-IGD-option-ROM-through-ACPI-.patch

The complete current series is listed in ../reference/gerrit-commit-list.txt. The current official coreboot submodule gitlinks are in ../reference/coreboot-submodule-gitlinks.txt. EDK2 is pinned to 57642656c3ddc5d55aeb2e8c3fb86c81276da4a7; edk2-platforms to 4db2845d14425599238be86b8a73d288f7c0b4a6; iPXE to 7c39c04a537ce29dccc6f2bae9749d1d371429c1. Do not silently substitute newer revisions.

## Firmware inputs

Follow [BLOB-EXTRACTION.md](BLOB-EXTRACTION.md). Before building, create and verify a full 16 MiB original SPI flash dump from your own target NEC VX-2 mainboard. Extract its Flash Descriptor, Intel ME, GbE and NEC VBT from that dump; do not use board-specific blobs from another unit. Use the original NEC Legacy VBIOS from the same dump, or optionally the newer T480 Build 1063. FSP/microcode come from the pinned submodules. Keep your original dump for recovery. The reference checksum list is ../reference/firmware-input-sha256.txt; machine-specific inputs may legitimately differ from the developer's reference. Proprietary firmware files are deliberately not included in the package. This candidate was built with the same target NEC Descriptor/HAP, ME, GbE, FSP, NEC VBT and T480 Legacy VBIOS bytes as the verified BASIS ROM. No testboard-specific descriptor, ME or GbE input was used.

## Configuration

The full effective configuration is configs/NEC-VX2-26.09.config; configs/defconfig is the minimal Kconfig input. The full config sanitizes local path values. Select the matching Legacy VBIOS path and PCI ID as described below, and keep the generated UEFIPAYLOAD at build/nec-vx2-26.09-928/UEFIPAYLOAD.fd. The configured splash is Documentation/coreboot_logo.bmp; CONFIG_EDK2_CBFS_ASSETS remains unset.

### Legacy VBIOS selection

When using the original NEC VBIOS, set both configuration parameters together:

```ini
CONFIG_VGA_BIOS_ID="8086,5917"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,5917.rom"
```

When using the optional T480 VBIOS, retain the published reference configuration:

```ini
CONFIG_VGA_BIOS_ID="8086,0406"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,0406.rom"
```

Check the effective `.config` after `olddefconfig`, including when starting from the minimal defconfig. The actual NEC GPU PCI ID remains `8086:5917` in either case. The published 26.09-928 reference ROM used the T480 variant; changing to the NEC variant changes the binary and requires validation of the resulting build.

## Fresh build

Use a new output directory. The version is derived from the commit history, not typed into Kconfig:

    COREBOOT=/path/to/coreboot-vx2
    OBJ="$COREBOOT/build/nec-vx2-26.09-928"
    mkdir -p "$OBJ"
    cp /path/to/package/configs/defconfig "$OBJ/.config"
    make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig
    KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
    make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" KERNELVERSION="$KERNELVERSION" -j"$(nproc)"

The derived result after applying the three commits is 26.09-928. The normal Coreboot build creates a fresh EDK2 UEFIPAYLOAD.fd in the output directory. Verify that the final coreboot.rom is exactly 16 MiB and compare it with the documented BASIS before any controlled hardware test.

## Rebuilding after a logo change without the old dependency patch

The upstream EDK2 Makefile does not list the BMP as an incremental dependency. After changing the logo, clean the generated EDK2 output and use a new Coreboot output directory so no old UEFIPAYLOAD is reused:

    make -C "$COREBOOT/payloads/external/edk2" clean
    OBJ="$COREBOOT/build/nec-vx2-logo-rebuild"
    mkdir -p "$OBJ"
    cp /path/to/package/configs/defconfig "$OBJ/.config"
    make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig
    KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
    make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" KERNELVERSION="$KERNELVERSION" -j"$(nproc)"

The fresh EDK2 build reconverts Documentation/coreboot_logo.bmp and builds it into LogoDxe. Confirm the converted BMP, LogoDxe, firmware volume and final CBFS payload after rebuilding. The removed historical patch 0006 was only an incremental dependency rule; it is unnecessary for this clean full build.

This package contains source and checksums, not a ready-to-flash ROM. The exact 26.09-928 ROM identified by `reference/ROM-SHA256.txt` was successfully flashed and hardware-tested by the port developer on 2026-11-30. A newly built ROM must still be validated against that reference before flashing.
