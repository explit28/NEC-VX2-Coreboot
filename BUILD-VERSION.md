# Firmware identities

| Image | Source revision | SHA-256 (16,777,216-byte ROM) |
|---|---|---|
| 26.09-981 STABLE, tested on Linux and Windows, 2026-12-07 | `00c0cc49450b73a7b84331b5b9c4b986c2a835c4` | `225eec6c3b0660497bca29704f11266d91da4a6485920bb91280578a42b2cff0` |
| 26.09-965 UPSTREAM-VALIDATION, not physically tested | `05842c54b9dba0e1e6f4918af4aa17ea0f6e6c6c` | `6248f10442a85a2750fa80ee87141b9f0ff3f0a3e5f64bad35ccddd96eb63fbd` |
| Historical 26.09-965 STABLE, tested 2026-12-05 | `ed85abd97050108ede9b3e6b0050c23ba6d10eec` | `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6` |

Consolidating the development history into two review commits on the existing review base reduces the distance from the release tag. Signed Gerrit PS9 is `c597c1a48b0cb261372264a240211819675d6d31`; it has the **same Git tree** as the validation build. The hardware-tested binary remains the original 981. See the [source comparison](reference/source-series-validation.md) and [historical records](reference/previous-26.09-965/).

The [build guide](Documentation/BUILD.md) derives the release and count from clean Git history and passes them as KERNELVERSION; the Git revision is recorded separately.
