# Stable release version derivation

Version format: RELEASE-COMMITDISTANCE.

Official release tag: 26.09 (8b0e34f90e08547cf19e550a43ed72f69c39d6ed).
Current official main: 54d8aa82a1963837c9c46e033f2995633604e428, distance 925 from the release.
The final three commits produce distance 928 and version 26.09-928.

Recalculate only after applying the commits:

    KERNELVERSION="$(git describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')"

The ROM contains COREBOOT_VERSION 26.09-928 and source commit c97f6753acf0. The 26.09-928 ROM was successfully flashed and hardware-tested by the port developer on 2026-11-30. The previous 26.09-913 image remains the protected recovery and comparison reference.
