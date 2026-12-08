# Firmware identities

| Image | Source revision | SHA-256 (16,777,216-byte ROM) |
|---|---|---|
| **26.09-974 LATEST STABLE**, tested MAIN, 2026-12-08 | `a960ffbdf0260cf1d26f1c7da6acc3d3d71a2b13` | `0838994a3f5b660f588b425a09c7ec319b6e427d9513e984d7a8c1773fb500da` |
| Previous 26.09-969 STABLE, recovery MAIN | `e3fc940abf9fe2b4dc28708c89db452b31c411e7` | `f725e4c0351891fdce8ca5db28e218d7eda3e392c4fffe24da6e790b691e97dc` |
| Diagnostic 26.09-969, never promoted | `1a1e0f077193f14cda5598ecaafe02edde84e390` | `130571b2e9fd9957097c5ee1269178e86b48da09c6f2749ddba988fb5473cd0b` |
| Previous 26.09-981 STABLE, tested on Linux and Windows, 2026-12-07 | `00c0cc49450b73a7b84331b5b9c4b986c2a835c4` | `225eec6c3b0660497bca29704f11266d91da4a6485920bb91280578a42b2cff0` |
| 26.09-965 UPSTREAM-VALIDATION, not physically tested | `05842c54b9dba0e1e6f4918af4aa17ea0f6e6c6c` | `6248f10442a85a2750fa80ee87141b9f0ff3f0a3e5f64bad35ccddd96eb63fbd` |
| Historical 26.09-965 STABLE, tested 2026-12-05 | `ed85abd97050108ede9b3e6b0050c23ba6d10eec` | `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6` |

The 974 integration build uses official base `8c6f33f0419bf166bd49888d1fe9bcd12c63d0cb` and three local commits; its displayed version is 26.09-974. The promoted ROM is byte-identical to the tested candidate. Linux CardBus acceptance requires the documented kernel parameters. The separate Gerrit series uses the older review base and must not be confused with the exact integration commit.

The 969 tested source has three local commits on official coreboot `14b161360b208d1613e84e3db65352eca3ad9882`: tag 26.09 + 966 upstream commits + 3 = **26.09-969**. The former 981 used a longer development stack on the same base. The rejected diagnostic branch has the same count but different source and ROM bytes. The individual MAIN digests above distinguish the releases. See the [build guide](Documentation/BUILD.md), [981 recovery record](reference/previous-26.09-981/ARCHIVE.md) and [965 history](reference/previous-26.09-965/ARCHIVE.md).
