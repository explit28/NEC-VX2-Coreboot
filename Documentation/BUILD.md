# Build guide

## Assemble the previous tested 26.09-969 source

The 969 recovery ROM is a particular hardware-tested binary. The public package contains source, not that ROM. Start with a full coreboot clone with release tags; use your own board's private firmware inputs. The local extraction steps and HDA source checksum are in [BLOB-EXTRACTION.md](BLOB-EXTRACTION.md).

Set PACKAGE to the absolute path of this publication checkout, and VBT to the absolute path of the raw VBT extracted locally. Run in Bash:

```bash
set -eu
: "${PACKAGE:?set publication checkout}" "${VBT:?set path to extracted NEC VBT}"
export VBT
git clone https://review.coreboot.org/coreboot.git coreboot-vx2
cd coreboot-vx2
git fetch --no-tags origin refs/changes/59/97759/9
test "$(git rev-parse FETCH_HEAD)" = c597c1a48b0cb261372264a240211819675d6d31
"$PACKAGE/tools/assemble-source.sh"
git checkout --detach e3fc940abf9fe2b4dc28708c89db452b31c411e7
git submodule update --init --recursive
```

The [assembly script](../tools/assemble-source.sh) applies the three transport patches to an isolated Git index. It supplies the local VBT, the pinned PS9 HDA source for private use, and the exact historical board documents, then verifies every tree, parent and commit against the tested history. This also preserves the original Git dates and automatic version count. The [current hardware matrix](HARDWARE-COMPATIBILITY.md) supersedes the pre-test status in the original commit.

## Configuring a local build

Use the standard coreboot build dependencies, cross toolchain and iASL. Install the documented private descriptor/HAP, ME, and GbE inputs. Use the pinned MrChromebox EDK2 and matching payload inputs; see the [input digests](../reference/firmware-input-sha256.txt) and [configuration comparison](../reference/configuration-comparison.md). Keep privately supplied files untracked and locally excluded, including within submodules.

```bash
set -eu
obj=build/vx2
mkdir -p "$obj"
cp "$PACKAGE/configs/NEC-VX2-26.09-969.config" "$obj/.config"
test -z "$(git status --porcelain)"
desc=$(git describe --match '[0-9][0-9].[0-9][0-9]' --long --abbrev=12 --dirty)
[[ $desc =~ ^([0-9]{2}\.[0-9]{2}-[0-9]+)-g[0-9a-f]+$ ]]
version=${BASH_REMATCH[1]}
args=(obj="$obj" DOTCONFIG="$PWD/$obj/.config" KCONFIG_CONFIG="$PWD/$obj/.config" KERNELVERSION="$version")
make "${args[@]}" olddefconfig
cmp "$PACKAGE/configs/NEC-VX2-26.09-969.config" "$obj/.config"
make "${args[@]}" -j"$(nproc)"
```

Check the generated version header, CBFS revision/build_info, SMBIOS version, layout, firmware inputs and payload before using a local build. A locally built ROM with machine-specific inputs is not necessarily byte-identical to the archived stable image.


## 26.09-974 source availability

The current stable ROM was built from `a960ffbdf0260cf1d26f1c7da6acc3d3d71a2b13` on `8c6f33f0419bf166bd49888d1fe9bcd12c63d0cb`. Its effective configuration is unchanged from 969. The bundled patches, metadata and assembly script above remain pinned to 969; they do not reconstruct 974. The updated review series is [Allocator #97996](https://review.coreboot.org/c/coreboot/+/97996) → [CardBus #97774](https://review.coreboot.org/c/coreboot/+/97774) → [NEC mainboard #97759](https://review.coreboot.org/c/coreboot/+/97759). Its review base differs from the integration build base; do not identify a build of the review series as the exact archived 974 ROM. The 974 transport patches and exact commit metadata are not yet packaged here.

## Preserving UEFI settings during updates

The actual 969, 970 and 974 MAIN images have identical IFD/FMAP layout. SMMSTORE occupies `0x810000–0x88ffff` (512 KiB: 192 KiB variables, 64 KiB FTW working, 256 KiB FTW spare). COREBOOT occupies `0x891000–0xffffff`. All release differences are inside COREBOOT. Full-ROM or BIOS-region writes overwrite the erased release variable store and lose saved boot entries/settings.

For these compatible images, selective COREBOOT flashing is the preferred update method, after checking the actual installed and target FMAP/IFD, chip voltage, erase geometry and variable-store compatibility. COREBOOT starts on a 4 KiB boundary, not a 64 KiB boundary. Take two independent complete backups, preserve all bytes outside COREBOOT and verify the full chip and SMMSTORE afterwards. The underlying external flashrom command is:

```sh
# WRITES FLASH. Only after the checks above and a verified personalized image.
flashrom -p ch341a_spi -c "$CHIP" --fmap -i COREBOOT -w personalized.rom
```

File-backed simulation preserved BootOrder, both FTW regions and all bytes outside COREBOOT; physical qualification and internal flashing are not established. Never assume future layouts match. The local update script is not included in this repository.
