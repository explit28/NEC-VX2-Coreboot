# Build guide

## Host dependencies

On Debian or Ubuntu, install the host packages:

```sh
sudo apt install build-essential git make gcc g++ gnat bison flex \
  libncurses-dev zlib1g-dev libssl-dev libelf-dev libgmp-dev libmpc-dev \
  libmpfr-dev uuid-dev pkg-config python3 python3-dev python3-pyelftools \
  python-is-python3 nasm acpica-tools imagemagick
```

The `convert` executable is provided by ImageMagick. A working network connection is needed for Coreboot submodules and the pinned EDK2/edk2-platforms and iPXE sources unless those sources are already available locally.

The tested host used GNU Make 4.3, host GCC/G++ 13.3.0, Python 3.12.3, Git 2.43.0, pkg-config 1.8.1, NASM 3.02 and ACPICA iASL 20251212. The Coreboot x86_64-elf toolchain was v2026-07-28_508d4deedd with GCC 15.2.0 and GNU Binutils 2.46.1. ImageMagick was 6.9.12-98 Q16. See `../reference/toolchain-versions.txt` for the recorded versions.

## Get the pinned Coreboot source and apply the port

The patch series is based on public Coreboot upstream commit `096fd34d9ca95a267802c25ce697498d41243378` (the local checkout's `origin/main` at preparation time). The commit was independently retrieved through the public [GitHub mirror](https://github.com/coreboot/coreboot/commit/096fd34d9ca95a267802c25ce697498d41243378) on 2026-11-30. The preparation host's direct Git fetch was blocked by DNS/proxy resolution. Use the official remote below, or the public GitHub mirror if needed:

```sh
git clone https://review.coreboot.org/coreboot.git coreboot-vx2
cd coreboot-vx2
git checkout --detach 096fd34d9ca95a267802c25ce697498d41243378
git submodule update --init --recursive
```

From the Coreboot source root, apply all six patches in order:

```sh
(
  set -e
  for patch in /path/to/package/patches/000*.patch; do
    git apply --check "$patch"
    git apply "$patch"
  done
)
```

The first patch adds the NEC board source and historical in-tree board documentation. It uses the common DVMT default without a board-specific 128 MiB override. `0005-intel-igd-acpi-rom.patch` contains only the generic IGD ACPI `_ROM` integration. The embedded historical board documentation still describes the earlier OEM-GOP configuration and Code 43; follow this build guide and the current hardware compatibility matrix for the stable reference. The standalone `src/mainboard/nec/versapro_vx2/` copy in this package is for review; do not overlay it on top of the patch series.

The tested build used these exact Coreboot submodule checkouts:

```sh
git -C 3rdparty/blobs checkout c236894e3c1de8501f007a9bf61255684c89cd30
git -C 3rdparty/fsp checkout dbbe74b94666d495573c4057e10af5b6d2d21e44
git -C 3rdparty/intel-microcode checkout d71fe4e2f0f70a49ebbac7f2c7e915f181361974
git -C 3rdparty/libgfxinit checkout 7ac11bc0747628aec87d074643b54038aa08e1d4
git -C 3rdparty/libhwbase checkout 61f7287f18b249408a79bf9ab5e72568965cca2c
```

These hashes, EDK2 and edk2-platforms revisions, and iPXE revision are also in `../reference/source-revisions.txt`. The complete recursive submodule status is in `../reference/submodules-status.txt`; entries marked `-` were uninitialized and are not required by this build. After pinning the required submodules, record the reviewed patchset and submodule gitlinks in a local commit. Then derive `KERNELVERSION` as documented in `../BUILD-VERSION.md`.

## Firmware and payload inputs

Follow `BLOB-EXTRACTION.md` to obtain the authorized NEC descriptor/HAP, ME, GbE, NEC VBT, T480 Legacy VBIOS Build 1063, FSP and microcode inputs. Verify them against `../reference/blob-sha256.txt`. The package does not redistribute those binaries.

The full configuration pins EDK2 (`57642656c3ddc5d55aeb2e8c3fb86c81276da4a7`) and edk2-platforms (`4db2845d14425599238be86b8a73d288f7c0b4a6`) and uses the MrChromebox EDK2 repository. Coreboot's EDK2 make target checks out those revisions. Use iPXE revision `7c39c04a537ce29dccc6f2bae9749d1d371429c1` for the stable input set. `CONFIG_EDK2_BOOTSPLASH_FILE` is `Documentation/coreboot_logo.bmp`, included in the source tree and this package for reference.

## Configure and build

Use one new output path consistently for `obj`, `DOTCONFIG` and `KCONFIG_CONFIG`:

```sh
COREBOOT=/path/to/coreboot-vx2
PKG=/path/to/NEC-VX2-Coreboot
OBJ="$COREBOOT/build/nec-vx2-26.09"
mkdir -p "$OBJ"
cp "$PKG/configs/NEC-VX2-26.09.config" "$OBJ/.config"

make -C "$COREBOOT" \
  obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" olddefconfig

KERNELVERSION="$(git -C "$COREBOOT" describe --abbrev=12 --dirty --always | \
  sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
make -C "$COREBOOT" \
  obj="$OBJ" DOTCONFIG="$OBJ/.config" KCONFIG_CONFIG="$OBJ/.config" \
  KERNELVERSION="$KERNELVERSION" -j"$(nproc)"
```

The regular Coreboot target builds the EDK2 payload at `$(obj)/UEFIPAYLOAD.fd` and uses it as `CONFIG_PAYLOAD_FILE`. The stable configuration embeds `Documentation/coreboot_logo.bmp` in the EDK2 firmware volume (`EDK2_CBFS_ASSETS` is disabled). Patch 0006 makes that bitmap a prerequisite of `$(obj)/UEFIPAYLOAD.fd`, so a modified logo triggers an EDK2 payload rebuild. ImageMagick `convert` is included in the host dependency list for Coreboot asset conversion paths.

The stable profile has `CONFIG_EDK2_CUSTOM_BUILD_PARAMS=""`, uses libgfxinit and the standard 64 MiB DVMT value, embeds the NEC notebook VBT and the T480 Legacy VBIOS as a non-executed option ROM, and enables iPXE. It does not enable the NEC panel or diagnostic DXEs or a proprietary Intel GOP. The EDK2 module list and CBFS inventory from the tested reference are in `../reference/`.

The expected output is `$OBJ/coreboot.rom`. The tested reference ROM SHA-256 is in `../reference/ROM-SHA256.txt`; matching it requires the same source, build inputs and toolchain. This guide does not instruct flashing.
