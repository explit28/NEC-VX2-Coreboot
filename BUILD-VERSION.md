# Stable release version derivation

The tested stable image is coreboot `26.09-953`, derived from release tag `26.09` at upstream base `a53565387f6354252a7fa3d52e7e9ae3a1d1fb3c` plus four local commits. Its SHA-256 is `0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9`.

The public Gerrit series integrates the webcam port entry into the existing mainboard commit and contains three commits. On the same upstream base, its distance from tag `26.09` is 952, so a future build from this consolidated series will derive `26.09-952`. This is a history-count change only. It does not rename or modify the already tested `26.09-953` ROM.

Derive the version from Git history after applying the patches; do not hardcode the count:

```sh
KERNELVERSION="$(git describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
```

For the clean three-patch series, the resulting value is `26.09-952`. The exact tested `26.09-953` image was hardware-tested on 2026-12-03. The previous stable `26.09-928` ROM remains the recovery and comparison baseline.
