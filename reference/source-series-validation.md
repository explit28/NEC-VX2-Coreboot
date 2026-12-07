# Tested source and public package

The three original local commits on official main `14b161360b208d1613e84e3db65352eca3ad9882` are the consolidated CardBus change (ff627e8eba3d), NEC mainboard (229c188f9c9c) and OEM keyboard ID restoration (e3fc940abf9f). The complete tested tree is cc64512cf892f4f3b404445ca9a4bc3dbb9f3f78. Compared to the complete 981 source tree, only board Kconfig and board documentation differ. All audio, EC, battery, GPIO and platform code is retained.

Public patches intentionally omit the VBT, ordered HDA source and historical board documentation. The two board source mirrors omit the same private inputs. The [build guide](../Documentation/BUILD.md) restores the private inputs and historical source documents and checks the tree, parent and original commit ID at every step. Commit metadata is preserved verbatim. Current hardware results are in the [matrix](../Documentation/HARDWARE-COMPATIBILITY.md), not in the pre-test source snapshot.

Original build records: full compilation succeeded; independent iASL: 0 errors, 0 warnings, 25 remarks. Stable lint, extended lint and Sphinx passed. Raw per-patch checkpatch reported a missing sign-off for an empty nominal author on all three commits. Git metadata independently verifies the matching author, committer and sign-off. Promotion copied the tested binary without rebuilding it.
