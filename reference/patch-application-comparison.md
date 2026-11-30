# Patch application and stable-source comparison

## Patch application

All six patches passed `git apply --check` and were applied in order in a separate temporary Coreboot source clone checked out at public upstream base `096fd34d9ca95a267802c25ce697498d41243378`. No Coreboot or firmware build was run for this verification.

Patch series:

1. `0001-nec-versapro-vx2-port.patch` — NEC VX-2 / LA-C423P port and board documentation.
2. `0002-generic-cardbus-window-programming.patch` — generic CardBus windows.
3. `0003-dynamic-sd-reader-bus-assignment.patch` — dynamic SD-reader PCI bus assignment.
4. `0004-com1-acpi.patch` — COM1 ACPI device.
5. `0005-intel-igd-acpi-rom-and-dvmt-default.patch` — generic Intel IGD ACPI `_ROM` and removal of the NEC 128 MiB DVMT override.
6. `0006-edk2-bootsplash-rebuild-dependency.patch` — make the configured BMP a prerequisite of `$(obj)/UEFIPAYLOAD.fd` when the splash is embedded in EDK2.

## Result compared with the stable reference

The applied tree was compared to the copied stable source at `d409088c277026aa0adf4d11538f4a95e11d746d`, including its three tracked local changes. The resulting Coreboot tree object was `2c118e22143a0171181e1872e797d68217031bdc`. It exactly matched a separately assembled expected tree based on the stable source commit, the three saved local code edits, and the two documented public-documentation cleanups. All 24,475 tracked non-submodule source paths were present; the compared tree objects matched. Generated `include/` outputs were excluded.

The three stable local source changes are reproduced byte-for-byte by patches 0005 and 0006:

- `src/mainboard/nec/versapro_vx2/memory_init_params.c` removes the 128 MiB override; the common Kaby Lake DVMT default is 64 MiB.
- `src/soc/intel/common/block/graphics/graphics.c` calls the generic `pci_rom_ssdt()` helper.
- `payloads/external/Makefile.mk` adds the embedded Coreboot BMP to the EDK2 payload prerequisites.

Two public-facing source documentation differences are intentional:

- `src/mainboard/nec/versapro_vx2/Kconfig`: removed a stale comment describing the board initialization as experimental.
- `Documentation/mainboard/nec/versapro_vx2.md`: replaced the old experimental profile and conflicting test claims with the stable 26.09 release profile and current evidence boundaries.

No other tracked Coreboot source differences were found. The package's standalone `src/mainboard/nec/versapro_vx2/` copy matches the resulting stable board source; patch 0001 already adds that source, so it must not be overlaid again.

## Submodule checkouts

The reference build had 20 Coreboot submodule/gitlink paths. Their recorded recursive status and exact SHAs are in `submodules-status.txt`; the active blobs, FSP, microcode, libgfxinit and libhwbase checkouts are pinned again in `source-revisions.txt` and the build guide. Some reference worktrees were at commits newer/different than the superproject gitlinks, and a few optional submodules were uninitialized. These dependency checkout differences are documented rather than folded into the six source patches.
