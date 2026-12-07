# Building for the NEC VX-2

The 981 STABLE ROM is a specific, tested binary. These instructions assemble the **two-commit upstream tree**, whose version is 26.09-965. A local build is not the tested 981 binary. Use coreboot’s documented host dependencies, cross toolchain and iASL, a full clone with release tags, and pinned submodules. Use your own board’s firmware inputs.

## Assemble and verify the source

Set `PACKAGE` to the absolute path of this publication checkout and `VBT` to the raw VBT extracted from your own NEC firmware ([procedure](BLOB-EXTRACTION.md)). Run the following in Bash. The public patches contain neither the VBT nor the ordered audio table. Supply the latter from an authorized local copy of the pinned source. This example reads the exact C file from the public review for private assembly. Do not redistribute the omitted files.

```bash
set -eu
: "${PACKAGE:?set the publication checkout path}" "${VBT:?set the extracted VBT path}"
git clone https://review.coreboot.org/coreboot.git coreboot-vx2
cd coreboot-vx2
base=aeaf118229d6906c208412150b240ab6e8576a1f
ps9=c597c1a48b0cb261372264a240211819675d6d31
git checkout --detach "$base"
git fetch --no-tags origin refs/changes/59/97759/9
test "$(git rev-parse FETCH_HEAD)" = "$ps9"
for patch in "$PACKAGE"/patches/*.patch; do git apply --index "$patch"; done
# Restore the historical review document for exact tree verification.
git restore --source="$ps9" --staged --worktree -- Documentation/mainboard/nec/versapro_vx2.md
board=src/mainboard/nec/versapro_vx2
cp "$VBT" "$board/data.vbt"
git show "$ps9:$board/hda_verb.c" > "$board/hda_verb.c"
printf '%s  %s\n' '407ceb6c1a3eafafc9aa441207bc23d69728465ebc046997d300b7052da2ad33' "$board/data.vbt" | sha256sum -c -
printf '%s  %s\n' 'f03f7acdaaa847a0a61d6e1b55e2abe33f7213e012bf78a3e7be9342509105da' "$board/hda_verb.c" | sha256sum -c -
git add -f -- "$board/data.vbt" "$board/hda_verb.c"
test "$(git write-tree)" = "$(git rev-parse "$ps9^{tree}")"
git restore --source=HEAD --staged --worktree -- .
git checkout --detach "$ps9"
git submodule update --init --recursive
```

Use a **fresh clone** for these commands: the restore step discards only the staged assembly in that clone before selecting the identical signed source tree. The public patches alone cannot reproduce the complete board. The active HDA path is required.

## Configuration, inputs and version

Install your own descriptor with the tested HAP configuration, ME and GbE at the paths in [BLOB-EXTRACTION.md](BLOB-EXTRACTION.md). Keep private inputs untracked and locally excluded, including within submodules. Do not substitute another machine’s data. Use [the full effective configuration](../configs/NEC-VX2-26.09-981.config). The four path relocations and the payload checksum are in [the configuration record](../reference/configuration-comparison.md).

```bash
obj="$PWD/build/vx2"
mkdir -p "$obj"
cp "$PACKAGE/configs/NEC-VX2-26.09-981.config" "$obj/.config"
test -z "$(git status --porcelain)"
desc=$(git describe --match '[0-9][0-9].[0-9][0-9]' --long --abbrev=12 --dirty)
[[ $desc =~ ^([0-9]{2}\.[0-9]{2}-[0-9]+)-g[0-9a-f]+$ ]]
version=${BASH_REMATCH[1]}
args=(obj="$obj" DOTCONFIG="$obj/.config" KCONFIG_CONFIG="$obj/.config" KERNELVERSION="$version")
make "${args[@]}" olddefconfig
cmp "$PACKAGE/configs/NEC-VX2-26.09-981.config" "$obj/.config"
make "${args[@]}" -j"$(nproc)"
```

Use the pinned MrChromebox EDK2 settings and the existing coreboot logo. For comparison with the archived payload, check the SHA-256 of the generated or privately supplied UEFIPAYLOAD.fd. Confirm the 16 MiB size, ROM regions, CBFS revision and build_info, generated version header, SMBIOS version path and firmware inputs before hardware testing. Do not hardcode 981 into a consolidated build.
