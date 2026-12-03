# Build guide

## Host dependencies

On Debian or Ubuntu, install the coreboot build dependencies, including build-essential, git, make, gcc, g++, gnat, bison, flex, libncurses-dev, zlib1g-dev, libssl-dev, libelf-dev, libgmp-dev, libmpc-dev, libmpfr-dev, uuid-dev, pkg-config, Python 3, NASM, ACPICA tools and ImageMagick.

A network connection is required to fetch the official coreboot submodules, pinned EDK2 and edk2-platforms sources, and iPXE unless those exact revisions are already available.

## Upstream source and patches

Clone official coreboot and check out the upstream base used for the tested 26.09-953 source:

```sh
git clone https://review.coreboot.org/coreboot.git coreboot-vx2
cd coreboot-vx2
git checkout --detach a53565387f6354252a7fa3d52e7e9ae3a1d1fb3c
git submodule update --init --recursive
```

Apply the three ordered patches as commits so the existing Change-IDs are preserved:

```sh
git am /path/to/package/patches/0001-device-cardbus-Program-bridge-window-limit-registers.patch
git am /path/to/package/patches/0002-mb-nec-Add-support-for-VersaPro-VX-2.patch
git am /path/to/package/patches/0003-soc-intel-common-Expose-IGD-option-ROM-through-ACPI-.patch
```

The current official coreboot `main` was checked on 2026-12-03 and points to this same base. The tested ROM was built from four local commits; the public series combines the webcam change into the mainboard patch. Therefore the future three-patch build derives version `26.09-952`, while the unmodified tested ROM remains `26.09-953`. See [BUILD-VERSION.md](../BUILD-VERSION.md) and [the source history report](../reference/upstream-and-history.txt).

coreboot submodule gitlinks are recorded in `../reference/coreboot-submodule-gitlinks.txt`. External payload revisions remain EDK2 `57642656c3ddc5d55aeb2e8c3fb86c81276da4a7`, edk2-platforms `4db2845d14425599238be86b8a73d288f7c0b4a6`, and iPXE `7c39c04a537ce29dccc6f2bae9749d1d371429c1`.

## Firmware inputs

Follow [BLOB-EXTRACTION.md](BLOB-EXTRACTION.md). Before building for a notebook, create and verify a full 16 MiB SPI dump from that same target VX-2. Extract its Flash Descriptor, Intel ME, GbE region and NEC VBT. Do not use board-specific blobs from another machine. Use the original NEC Legacy VBIOS or the optional T480 Build 1063. FSP and microcode come from the pinned submodules. Keep the original dump for recovery. Reference input checksums are in `../reference/firmware-input-sha256.txt`; target-specific values may differ. Proprietary firmware files are not included.

## Configuration

Use the complete effective 26.09-953 configuration in [NEC-VX2-26.09.config](../configs/NEC-VX2-26.09.config) or the [minimal defconfig](../configs/defconfig). The six absolute paths from the local test environment have been replaced with package-relative blob locations and a local payload output path. Kconfig values and feature settings are otherwise unchanged. The config selects the T480 Legacy VBIOS mapping `8086:0406`, keeps the original NEC VBT, and leaves legacy VBIOS execution disabled.

For the original NEC VBIOS, set both values together:

```ini
CONFIG_VGA_BIOS_ID="8086,5917"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,5917.rom"
```

For the optional T480 VBIOS used in the tested image:

```ini
CONFIG_VGA_BIOS_ID="8086,0406"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,0406.rom"
```

The physical GPU remains `8086:5917` in either configuration. Check the effective `.config` after `olddefconfig`.

## Fresh build

Use a new output directory. Derive the firmware version from Git history; do not type in a commit count:

```sh
COREBOOT=/path/to/coreboot-vx2
OBJ="$COREBOOT/build/nec-vx2-26.09-952"
mkdir -p "$OBJ"
cp /path/to/package/configs/defconfig "$OBJ/.config"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig
KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" KERNELVERSION="$KERNELVERSION" -j"$(nproc)"
```

The three-patch source series on the specified base derives `26.09-952`. The tested `26.09-953` ROM remains the primary stable binary. A rebuilt image with a different checksum is a separate build and must not be described as the exact tested ROM. Check that any resulting ROM is 16 MiB, compare its flash regions and CBFS with the stable reference, and test the hardware before treating it as stable.

This package contains source and checksums, not a ready-to-flash ROM. The stable ROM checksum is in [ROM-SHA256.txt](../reference/ROM-SHA256.txt). Webcam operation was confirmed under Linux and Windows on 26.09-953; other compatibility results refer to earlier stable firmware unless stated otherwise.

## Rebuilding after a logo change

The upstream EDK2 Makefile does not list the BMP as an incremental dependency. After changing the logo, clean the generated EDK2 output and use a new coreboot output directory so no old `UEFIPAYLOAD.fd` is reused:

```sh
make -C "$COREBOOT/payloads/external/edk2" clean
OBJ="$COREBOOT/build/nec-vx2-logo-rebuild"
mkdir -p "$OBJ"
cp /path/to/package/configs/defconfig "$OBJ/.config"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig
KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" KERNELVERSION="$KERNELVERSION" -j"$(nproc)"
```

The fresh EDK2 build reconverts `Documentation/coreboot_logo.bmp` and builds it into LogoDxe. Confirm the converted BMP, LogoDxe, firmware volume and final CBFS payload after rebuilding.
