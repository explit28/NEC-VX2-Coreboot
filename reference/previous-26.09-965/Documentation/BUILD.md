# Build guide

## Host tools

Install coreboot's documented build requirements, including a C/C++ toolchain, GNAT, make, Git, bison, flex, ncurses, OpenSSL, libelf, GMP/MPFR/MPC, UUID, pkg-config, Python 3, NASM, ACPICA tools and ImageMagick. Network access is needed to fetch pinned submodules, EDK2, edk2-platforms and iPXE unless the revisions are already available.

## Source and patches

Use official coreboot main `aeaf118229d6906c208412150b240ab6e8576a1f`. Apply only the two open changes, in order; #97821 is already merged in this base.

```sh
git clone https://review.coreboot.org/coreboot.git coreboot-vx2
cd coreboot-vx2
git checkout --detach aeaf118229d6906c208412150b240ab6e8576a1f
git submodule update --init --recursive
git am /path/to/package/patches/0001-device-cardbus-Program-bridge-window-limit-registers.patch
git am /path/to/package/patches/0002-mb-nec-Add-support-for-VersaPro-VX-2.patch
```

Before building, follow [BLOB-EXTRACTION.md](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/BLOB-EXTRACTION.md) to supply the board-specific Flash Descriptor, Intel ME, GbE and locally extracted NEC VBT. The VBT must be placed at `src/mainboard/nec/versapro_vx2/vbt.bin`; it is not included because redistribution rights are unconfirmed. The build does not use or require either Legacy VBIOS. Do not add a proprietary GOP.

## Configuration and clean build

Use [the full effective 26.09-965 configuration](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/configs/NEC-VX2-26.09-965.config) or [minimal defconfig](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/configs/defconfig). These keep native libgfxinit and the original NEC VBT and disable `CONFIG_VGA_BIOS`. Local path values in the full config are repository-relative. The physical GPU is `8086:5917`.

```sh
COREBOOT=/path/to/coreboot-vx2
OBJ="$COREBOOT/build/nec-vx2-26.09-965"
mkdir -p "$OBJ"
cp /path/to/package/configs/defconfig "$OBJ/.config"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig
KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" KERNELVERSION="$KERNELVERSION" -j"$(nproc)"
```

The two-commit series on the specified base derives `26.09-965`. Do not hardcode the count or include a Git hash or dirty suffix in the firmware version. Verify effective configuration, 16 MiB size, FMAP and IFD regions, VBT checksum, CBFS contents, and absence of Legacy VBIOS entries before testing. The 26.09-965 project release was physically tested on 2026-12-05; a locally rebuilt image with a different checksum is a separate firmware image.

The archive retains the stable ROM checksum but this repository does not distribute ROMs or original SPI dumps. See [release notes](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/RELEASE-NOTES.md), [ROM comparison](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/reference/ROM-COMPARISON.md) and [hardware compatibility](https://github.com/explit28/NEC-VX2-Coreboot/blob/47157b19c3b8d4e3352d1fd6986ca88e9682f5f6/Documentation/HARDWARE-COMPATIBILITY.md).

## Rebuilding after a logo change

After changing `Documentation/coreboot_logo.bmp`, clean the generated EDK2 output and use a new coreboot output directory so an old `UEFIPAYLOAD.fd` is not reused:

```sh
make -C "$COREBOOT/payloads/external/edk2" clean
OBJ="$COREBOOT/build/nec-vx2-logo-rebuild"
mkdir -p "$OBJ"
cp /path/to/package/configs/defconfig "$OBJ/.config"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig
KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
make -C "$COREBOOT" obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" KERNELVERSION="$KERNELVERSION" -j"$(nproc)"
```
