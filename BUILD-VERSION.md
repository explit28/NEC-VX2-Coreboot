# Firmware version derivation

The current tested stable firmware is coreboot `26.09-965`, built from tag `26.09`, official main base `aeaf118229d6906c208412150b240ab6e8576a1f`, and two local commits. The tested ROM is 16 MiB with SHA-256 `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6`. The firmware version is derived from actual Git history and contains no commit hash or dirty suffix.

The exact tested ROM build provenance used #97774 `66faa85e3f4ccea76549b8bd7fbcdc104af5d883` and #97759 `ed85abd97050108ede9b3e6b0050c23ba6d10eec`. After testing, #97759 was amended for documentation accuracy; the prepared post-test commit is `7d443061849e6a864889346e20b4ea58556cdadd` and preserves the Change-Id. Compared with the tested source, the amendment changes only the upstream mainboard documentation. Functional source and configuration are unchanged; the ROM was not rebuilt. The author must renew personal DCO sign-off; the final signed hash is pending.

#97821 is merged upstream in the base. The current local series therefore has two commits and remains at commit distance 965 from tag `26.09`.
