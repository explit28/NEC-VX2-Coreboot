#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
# Run from a coreboot clone containing the pinned base and Gerrit PS9.
# Reconstruct existing commit objects; never create or sign new commits.
set -euo pipefail
package=$(cd "$(dirname "$0")/.." && pwd)
: "${VBT:?set VBT to the absolute path of the locally extracted VBT}"
base=14b161360b208d1613e84e3db65352eca3ad9882
review=c597c1a48b0cb261372264a240211819675d6d31
board=src/mainboard/nec/versapro_vx2
doc=Documentation/mainboard/nec/versapro_vx2.md
commits=(ff627e8eba3d86e6f79c6d3e4653cd3acf2b041d 229c188f9c9c75894ef9d7d9e576f12a098d0c63 e3fc940abf9fe2b4dc28708c89db452b31c411e7)
tmp=$(mktemp -d)
trap 'rm -r -- "$tmp"' EXIT
export GIT_INDEX_FILE="$tmp/index"
git read-tree "$base"
git show "$review:$board/hda_verb.c" > "$tmp/hda_verb.c"
printf '%s  %s\n' 407ceb6c1a3eafafc9aa441207bc23d69728465ebc046997d300b7052da2ad33 "$VBT" f03f7acdaaa847a0a61d6e1b55e2abe33f7213e012bf78a3e7be9342509105da "$tmp/hda_verb.c" | sha256sum -c -
put() { git update-index --add --cacheinfo "100644,$(git hash-object -w -- "$2"),$1"; }
patches=("$package"/patches/*.patch)
test "${#patches[@]}" = 3
parent=$base
for i in 0 1 2; do
    id=${commits[i]}
    meta="$package/reference/source-metadata/$id.commit"
    git apply --cached "${patches[i]}"
    if (( i == 1 )); then
        put "$board/data.vbt" "$VBT"
        put "$board/hda_verb.c" "$tmp/hda_verb.c"
        git show "$review:$doc" > "$tmp/board.md"
        put "$doc" "$tmp/board.md"
    elif (( i == 2 )); then
        put "$doc" "$package/reference/source-metadata/tested-board-document.txt"
    fi
    test "$(git write-tree)" = "$(sed -n '1s/^tree //p' "$meta")"
    test "$parent" = "$(sed -n '2s/^parent //p' "$meta")"
    test "$id" = "$(git hash-object -t commit -w -- "$meta")"
    echo "Verified $id"
    parent=$id
done
