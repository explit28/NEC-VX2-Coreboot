# Source series validation

The latest prepared series contains only these two changes on official
coreboot `main` `aeaf118229d6906c208412150b240ab6e8576a1f`:

| Order | Gerrit change | Prepared source commit | Change-Id |
|---|---|---|---|
| 1 | #97774 — device/cardbus: Program bridge window limit registers | `66faa85e3f4ccea76549b8bd7fbcdc104af5d883` | `I9a9247b7294720b599f0af9e9f421c1186163093` |
| 2 | #97759 — mb/nec: Add support for VersaPro VX-2 | `7d443061849e6a864889346e20b4ea58556cdadd` | `Ic47966b6d08122709f3d73ad5c3634956e62dcc8` |

The exact tested ROM used the same base and #97774 commit, with #97759
`ed85abd97050108ede9b3e6b0050c23ba6d10eec`. The later #97759 commit changes
only upstream documentation and retains the same functional source and
configuration. It was not used to rebuild the ROM; its author must renew
personal DCO sign-off before Gerrit submission.

Gerrit #97821 is merged upstream as
`ebe7d19c7481e53b6b699dfcce72f19b436fdfbb` and is an ancestor of the stated
base. It is not a local patch. `git range-diff` confirms the local CardBus
commit is equivalent to current Gerrit #97774 patchset 4.

The two prepared patch files applied cleanly to the base on 2026-12-05.
`git describe --tags --long` on that clean result was
`26.09-965-g797195a054`; the firmware version generation removes the commit
hash and any dirty suffix, producing `26.09-965`. The promoted ROM itself
contains `COREBOOT_VERSION "26.09-965"`.

The public patch and source snapshot omit `vbt.bin` because redistribution
rights have not been established. Local build instructions explain how to
extract and place the VBT. This does not alter the tested ROM or its local
source provenance.
