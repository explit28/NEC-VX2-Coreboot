# Assemble the tested 26.09-969 source

The stable ROM is a particular hardware-tested binary. The public package contains source, not that ROM. Start with a full coreboot clone with release tags; use your own board's private firmware inputs. The local extraction steps and HDA source checksum are in [BLOB-EXTRACTION.md](BLOB-EXTRACTION.md).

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
