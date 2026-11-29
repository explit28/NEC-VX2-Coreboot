# NEC VersaPro VX-2 coreboot development

This repository contains a source snapshot of the NEC VersaPro VX-2 port under review in coreboot Gerrit, the generic CardBus fix, a tested COM1 ACPI patch that is not yet in Gerrit, a sanitized reference configuration, and build notes. The Gerrit changes remain under review; the board is not yet part of a merged coreboot release.

## Preferred development build: libgfxinit (2026-11-29)

The owner reports successful operation of the full NEC notebook with the native libgfxinit build 26.09-913, including internal eDP and external VGA; Windows Intel UHD 620 still reports Code 43. This is now the preferred graphics initialization path for further development, not a claim that Windows acceleration works.

The build report records source branch `nec-vx2-igd-development`, HEAD `d409088c277026aa0adf4d11538f4a95e11d746d`, with additional local source changes; 16 MiB ROM, SHA-256 `3b9f73822554fb55254bf2e3bc2c42bb1149b611479d646d1113e586cdb3469f`. It uses libgfxinit, generic EDK2 framebuffer graphics, common 64 MiB DVMT default, original notebook VBT, and official ThinkPad T480 legacy VBIOS build 1063 stored as `pci8086,0406.rom` without execution. The actual IGD PCI ID remains `8086:5917`. A generic IGD ACPI `_ROM` generator call was added; its runtime presence and use by Windows have not yet been independently verified. The build report states that the notebook IFD with HAP, full ME and GbE match the previous notebook ROM and that COM1 remains in the DSDT.

The owner's broad functional report does not include individual test logs, runtime DVMT readback, or a new HDMI test. Code 43 persists despite the combined changes; no individual cause can be isolated from this test.

**Publication scope:** the existing source overlay, patches and sanitized configuration below still describe the earlier OEM-GOP 26.09-911 reference. The exact 26.09-913 source patch and configuration are local artifacts and are not yet included in this documentation update. No proprietary firmware or ROM binary is distributed. Gerrit changes remain unchanged.

## Hardware

The tested system is a NEC VersaPro VX-2 (Compal LA-C423P) with an Intel Core i5-8250U and UHD 620 (`8086:5917`), Nuvoton NPCE388N EC, 16 MiB SPI flash, O2 Micro CardBus/PCMCIA controller (`1217:8134`), and O2 Micro SD reader (`1217:8621`).

![NEC VersaPro VX-2 displaying the coreboot logo](docs/images/NEC_VersaPro_VX-2_Coreboot.jpg)

The owner reports successful operation of the OEM GOP with EDK2, Linux boot and graphics acceleration, a dynamically assigned SD-reader bus, 32-bit CardBus, 16-bit PCMCIA, and Windows COM1. Windows Intel UHD 620 Code 43 remains unresolved; device `8086:1919` is now recognized under Windows as Intel Imaging Signal Processor 2500 after successful driver installation reported by the owner. The tested ROM is not distributed here. See the [hardware test matrix](docs/hardware-test-matrix.md), [build provenance](docs/build-provenance.md), and [Windows graphics notes](docs/windows-graphics.md).

![NEC VersaPro VX-2 EDK2 boot manager](docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg)

### NVMe storage

NVMe boot was verified with an M.2 2280 PCIe SSD in a direct-plug adapter in the 2.5-inch drive bay. The tested caddy is marked `AM1SS000100`.

![Direct-plug NVMe caddy installed in the VX-2 drive bay](docs/images/vx2-nvme-installed.jpg)

## Current Gerrit source

- Coreboot base: [`096fd34d9ca95a267802c25ce697498d41243378`](https://review.coreboot.org/plugins/gitiles/coreboot/+/096fd34d9ca95a267802c25ce697498d41243378/)
- [Generic CardBus window fix, change #97774, patchset 3](https://review.coreboot.org/c/coreboot/+/97774): `132efe17ebf3984e278c5a129ff62fbb51f197fd`
- [NEC VersaPro VX-2 port, change #97759, patchset 4](https://review.coreboot.org/c/coreboot/+/97759): `0cd05ad6a9dcab0cddd6cb0a080c738b207e3cdc` (depends on #97774)

The tracked coreboot source snapshot mirrors the two Gerrit commits except for the intentional COM1 edit in `src/mainboard/nec/versapro_vx2/acpi/superio.asl`. Patches `0001` and `0002` mirror the Gerrit commits exactly. Patch `0003-com1-acpi.patch` is a separate, locally prepared development change (`a15c7323e22cbf4f2b1341b88e738cbbf7d64e13`, Change-Id `I90b5e67a91ff277b52c475d0cb556c3a7423d367`). It adds a PNP0501 description for the LPC-decoded COM1 port and has been tested by the owner, but has not been uploaded to Gerrit. The tracked source includes this additional change in the existing `superio.asl` file. No experimental IMGU source change is included.

Apply the patches in order from inside a complete coreboot checkout at the listed base revision. Set `SNAPSHOT` to the absolute path of a separate checkout of this GitHub repository:

```sh
SNAPSHOT=/absolute/path/to/NEC-VX2-Coreboot
git am "$SNAPSHOT/patches/0001-cardbus.patch" \
       "$SNAPSHOT/patches/0002-nec-versapro-vx2.patch" \
       "$SNAPSHOT/patches/0003-com1-acpi.patch"
```

The first two patches reproduce the submitted Gerrit source; the third adds the locally tested serial-port fix. Applying mail patches can produce different commit hashes even when the resulting source trees match.

## Build outline

This is a patch and source snapshot, not a complete coreboot checkout or a ready-to-flash ROM.

1. Check out coreboot at the base revision above.
2. Apply the three patches in order.
3. Create an isolated output directory and import the reference configuration from the snapshot: `mkdir -p build && cp "$SNAPSHOT/config/tested-upstream.config" build/.config && make DOTCONFIG=build/.config obj=build olddefconfig`. This is the saved configuration for the earlier OEM-GOP reference ROM, with the system serial number removed and local build paths normalized.
4. Provide the matching Kabylake FSP, EDK2 sources/payload, and notebook firmware inputs listed in [OEM firmware requirements](docs/oem-firmware.md). The proprietary files and payload binary are not distributed here.
5. Keep a separate build directory and config path. The tested release display convention removes the Git hash and dirty suffix while retaining a dynamically derived commit distance:

```sh
make KERNELVERSION="$(git describe --abbrev=12 --dirty --always | sed -E 's/-g[0-9a-f]+(-dirty)?$//; s/-dirty$//')" DOTCONFIG=build/.config obj=build -j"$(nproc)"
```

The tested display was `26.09-911`; the required format is release tag plus dynamic commit distance (when nonzero), with no trailing Git hash or `-dirty`. Do not hard-code 911: a reconstructed checkout or additional commit can have a different distance. Use a checkout with the appropriate release tags and history. Record the complete source revision and working-tree state separately with `git rev-parse HEAD` and `git status --short`. See [build provenance](docs/build-provenance.md) before reproducing or flashing anything.

The reference configuration reserves 128 MiB of DVMT through the NEC FSP-M hook, enables the Intel OEM GOP/VBT, EDK2 LVGL and UEFI Shell, embeds the matching legacy VGA ROM in CBFS without running it, selects a 16 MiB ROM, and retains the target notebook's original flash layout. A successful build alone does not establish that an image is safe for a particular machine.

## Serial port and remaining Windows limitations

The local COM1 patch declares ACPI device `UARA` (`PNP0501`, UID `0x0A`) with I/O base `0x3F8`, length 8 and IRQ 4. Windows operation was confirmed by the owner. This is not yet a submitted Gerrit change.

Windows graphics Code 43 remains unresolved. Adding the original legacy VBIOS without executing it did not resolve the error. The Intel imaging controller `8086:1919` remains visible; the original `imgu off` declaration is retained, and no unverified disable workaround is included. The owner confirms that the matching Windows driver works and identifies the device as Intel Imaging Signal Processor 2500. See the [Windows graphics notes](docs/windows-graphics.md) for the driver candidate and remaining validation limits.

## Tested ROM provenance

The owner reports that the earlier tested serial/VBIOS ROM is 16,777,216 bytes and has SHA-256 `39f5ef0cd5a8460053701e218d49fe2d657a28b8c3f5d4b299e4dd22132290a6`. It is not published. The earlier fully tested upstream-review ROM has SHA-256 `5e66645f771b2eea21c8275990fc2287b6fc46f9ecb83a0a45d9564a5e0aed13`. The 26.09-911 ROM adds the COM1 ACPI change and embeds, but does not execute, the legacy VBIOS; Code 43 remained. Full provenance and the source-tree caveat are documented separately.

## Safety and project history

Keep a verified original firmware dump and a recovery plan before flashing. Use firmware only on the target NEC VersaPro VX-2, verify the descriptor/regions and checksum locally, and never treat the source snapshot or patch files as a flash image. No ROM or proprietary firmware is included.

The `archive-experimental-20261128` branch retains the earlier public development material. The local `nec-vx2-development-backup` remains the source of prior IGD, ACPI, DSM, SWSCI and EDK2 experiments. Experimental compatibility code is kept separate from the reduced Gerrit source snapshot.
