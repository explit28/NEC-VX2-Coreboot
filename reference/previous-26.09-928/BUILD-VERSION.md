# Dynamic coreboot version

For a release build, derive `KERNELVERSION` from the local coreboot Git history rather than hard-coding a version or hash. Apply the patch series, make a local commit for the patchset, then run:

```sh
KERNELVERSION="$(git describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"
```

Pass that value to the regular coreboot `make` command as `KERNELVERSION="$KERNELVERSION"`. The tested reference firmware reported `26.09-913`; a new public checkout can have a different dynamically derived commit distance after the patchset is committed.
