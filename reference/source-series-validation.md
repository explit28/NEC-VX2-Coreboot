# Tested source and public package

## 974 stable and Gerrit review series

The 974 integration revision `a960ffbdf0260cf1d26f1c7da6acc3d3d71a2b13` on `8c6f33f0419bf166bd49888d1fe9bcd12c63d0cb` contains the corrected CardBus implementation, NEC board and ECO keyboard ID. The signed review chain was uploaded on 2026-12-08: [Allocator #97996](https://review.coreboot.org/c/coreboot/+/97996) → [CardBus #97774](https://review.coreboot.org/c/coreboot/+/97774) → [NEC mainboard #97759](https://review.coreboot.org/c/coreboot/+/97759). Review commit prefixes: `d97f95cc956d`, `fcc1d7cd7b54`, `46cc6af25a9f`. The exported unsigned series applied to the integration base reproduced the complete tested Git tree; adding sign-offs preserved all tree IDs and Change-Ids. The review base is `aeaf118229d6906c208412150b240ab6e8576a1f`, not the tested integration base. Local register simulation, 18 memrange cases, lint, documentation and checkpatch style passed; physical Linux acceptance is conditional. The 974 ROM and exact transport package are not distributed here.

## Archived 969 transport package

The three original local commits on official main `14b161360b208d1613e84e3db65352eca3ad9882` are the consolidated CardBus change (ff627e8eba3d), NEC mainboard (229c188f9c9c) and OEM keyboard ID restoration (e3fc940abf9f). The complete tested tree is cc64512cf892f4f3b404445ca9a4bc3dbb9f3f78. Compared to the complete 981 source tree, only board Kconfig and board documentation differ. All audio, EC, battery, GPIO and platform code is retained.

Public patches intentionally omit the VBT, ordered HDA source and historical board documentation. The two board source mirrors omit the same private inputs. The [build guide](../Documentation/BUILD.md) restores the private inputs and historical source documents and checks the tree, parent and original commit ID at every step. Commit metadata is preserved verbatim. Current hardware results are in the [matrix](../Documentation/HARDWARE-COMPATIBILITY.md), not in the pre-test source snapshot.

Original build records: full compilation succeeded; independent iASL: 0 errors, 0 warnings, 25 remarks. Stable lint, extended lint and Sphinx passed. Raw per-patch checkpatch reported a missing sign-off for an empty nominal author on all three commits. Git metadata independently verifies the matching author, committer and sign-off. Promotion copied the tested binary without rebuilding it.
