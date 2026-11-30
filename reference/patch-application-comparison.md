# Patch application and stable-source comparison

## Patch application

All six patches passed git apply --check and were applied in order in a fresh isolated worktree at the pinned base commit 096fd34d9ca95a267802c25ce697498d41243378. No Coreboot or firmware build was run.

1. 0001-nec-versapro-vx2-port.patch — NEC VX-2 / LA-C423P port and board documentation. Its memory_init_params.c has no DVMT assignment; the board Kconfig and in-tree board documentation match the stable source.
2. 0002-generic-cardbus-window-programming.patch — generic CardBus window programming.
3. 0003-dynamic-sd-reader-bus-assignment.patch — dynamic SD-reader PCI bus assignment.
4. 0004-com1-acpi.patch — COM1 ACPI device.
5. 0005-intel-igd-acpi-rom.patch — only the pci_rom.h include directive and pci_rom_ssdt(device) in the shared Intel graphics SSDT generator.
6. 0006-edk2-bootsplash-rebuild-dependency.patch — make the configured BMP an EDK2 payload prerequisite when the splash is embedded in EDK2.

## Stable-source comparison

The applied patch series produces Git tree 1ffcdf6987c77aa560d82709696b34584cf39190. An alternate index assembled from stable Coreboot commit d409088c277026aa0adf4d11538f4a95e11d746d plus its three tracked local source edits produces the same tree hash. The stable commit's recorded tree is e9c7ecec5fcf7bd3578807f1fe669335736d36a4; the three edits are payloads/external/Makefile.mk, src/mainboard/nec/versapro_vx2/memory_init_params.c, and src/soc/intel/common/block/graphics/graphics.c.

A byte-and-mode comparison covered every changed regular file in both trees: all 29 regular paths match. Twenty submodule gitlink paths were excluded from filesystem byte comparison and remain recorded by the superproject; actual submodule checkout status is listed in submodules-status.txt. The generated, untracked include/ configuration outputs in the reference worktree were excluded. No tracked C, ASL, GPIO, devicetree, or Kconfig difference remains.

The corrected Patch 0001 places removal of the experimental IgdDvmt50PreAlloc = 0x04 assignment in the original board-port patch. It adds no explicit 64 MiB override and does not change common DVMT code. The shared Coreboot default remains get_uint_option("igd_dvmt_prealloc", IGD_SM_64MB). Patch 0005 contains no mainboard file changes and preserves the tested generic _ROM integration.

The full .config and minimal defconfig are unchanged: SHA-256 c3f4d82cfcbbb251517e67c77933a2ce560f2e45455064365eab433483e71900 and e7853dca18655620931a6f8ab63774e2b53471c5c2b24dad0508e91056c5d9b4. The reference ROM checksum remains 1d551f077da81b689457b4d51d76399f901572e9b097ec81c930b30775d1759c; no ROM was rebuilt or modified.

The standalone src/mainboard/nec/versapro_vx2/ snapshot matches the stable board source. Patch 0001 already adds this source, so do not overlay the snapshot after applying the series.

## Submodule checkouts

The reference build had 20 Coreboot submodule/gitlink paths. Their recorded recursive status and exact SHAs are in submodules-status.txt; active blobs, FSP, microcode, libgfxinit and libhwbase checkouts are also listed in source-revisions.txt and the build guide. Some reference worktrees were at commits different from the superproject gitlinks, and a few optional submodules were uninitialized. These dependency checkout differences are documented rather than folded into the six source patches.
