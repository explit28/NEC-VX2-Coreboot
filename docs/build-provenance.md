# Reference build provenance

This records the owner's tested ROMs and the sanitized configuration published in this repository. Neither ROM binary nor any proprietary firmware input is distributed here.

## Preferred native graphics notebook ROM (26.09-913)

- Test date: 2026-11-29; full notebook, not TestMB.
- SHA-256: `3b9f73822554fb55254bf2e3bc2c42bb1149b611479d646d1113e586cdb3469f`; size 16,777,216 bytes.
- Reported source: `nec-vx2-igd-development`, HEAD `d409088c277026aa0adf4d11538f4a95e11d746d` plus local changes.
- Native libgfxinit, generic EDK2 framebuffer graphics, original NEC notebook VBT, common 64 MiB DVMT default (runtime readback not supplied).
- Official T480 legacy VBIOS build 1063, CBFS name `pci8086,0406.rom`, execution disabled. Generic IGD ACPI _ROM generator call added; runtime AML and Windows access remain unverified.
- Build report confirms byte-identical notebook IFD/HAP, full ME and GbE compared with 26.09-911, and COM1 present in DSDT.
- Owner reports successful hardware operation including display outputs; Windows graphics Code 43 persists. No individual final-run measurements supplied.
- Exact config, source patch, build log and ROM remain local under NEC-VX2-Testbuild/. The public configuration and source overlay still reproduce the earlier reference below, not this build. No binary or proprietary blobs published.

## Earlier tested serial/VBIOS ROM

- Filename: `NEC-VX2-GOP-VBIOS-Serial-IMGU-Fix-26.09-911.rom` (local artifact only).
- Size: 16,777,216 bytes (16 MiB).
- SHA-256: `39f5ef0cd5a8460053701e218d49fe2d657a28b8c3f5d4b299e4dd22132290a6`.
- Displayed Coreboot version: `26.09-911`.
- Base and upstream source: Coreboot `096fd34d9ca95a267802c25ce697498d41243378`, CardBus change #97774 patchset 3 `132efe17ebf3984e278c5a129ff62fbb51f197fd`, NEC change #97759 patchset 4 `0cd05ad6a9dcab0cddd6cb0a080c738b207e3cdc`.
- COM1 source change: local commit `a15c7323e22cbf4f2b1341b88e738cbbf7d64e13`, Change-Id `I90b5e67a91ff277b52c475d0cb556c3a7423d367`; this patch is not in Gerrit. The tested build log identifies the `0cd05ad6…` source revision with a dirty tree containing the COM1 ASL change and a devicetree comment-only IMGU edit. The published snapshot includes the COM1 source change and retains the original Gerrit IMGU source; it does not claim a byte-identical whole-tree match to the dirty build tree.
- Configuration: `config/tested-upstream.config` is copied from the saved configuration for this ROM. Only the machine serial-number setting was removed and the local EDK2 payload path normalized. All other saved settings were retained.
- Graphics path: the NEC FSP-M hook selects 128 MiB DVMT preallocation. The build uses the original Intel OEM GOP and VBT with EDK2 LVGL; `NO_GFX_INIT=y`, FSP GOP and libgfxinit disabled. The original VGA ROM for `8086:5917` is embedded in CBFS but `VGA_ROM_RUN` is disabled. The ROM was not executed and its inclusion did not fix Windows Code 43.
- SPI layout: IFD `0x000000–0x000fff`, GbE `0x001000–0x002fff`, ME `0x003000–0x7fffff`, BIOS `0x800000–0xffffff`.
- Inputs reported byte-identical to the matching OEM dump: GOP, VBT, legacy VGA ROM, descriptor/ME/GbE regions as applicable. Intel ME version: `11.8.97.4739` (the OEM reference filename ends in `4339`, but the reported parsed version is `4739`). The GOP in EDK2 was reported byte-identical to the OEM GOP.
- FSP: Kaby Lake FSP `3.7.6.0`. EDK2: MrChromebox revision `44b9aa144a5ff5ceb843245388fb00c87a06895f`, edk2-platforms revision `4db2845d14425599238be86b8a73d288f7c0b4a6`.

The COM1 change was confirmed working under Windows by the owner. The Intel UHD 620 still reports Code 43. The owner subsequently confirmed successful Windows driver installation for `8086:1919`, now identified as Intel Imaging Signal Processor 2500. This is a Windows-side result, not a firmware change; no IMGU disable or imaging-function validation is claimed. Hardware coverage is summarized in the [test matrix](hardware-test-matrix.md).

## Earlier upstream-review reference ROM

The earlier tested 16 MiB ROM had SHA-256 `5e66645f771b2eea21c8275990fc2287b6fc46f9ecb83a0a45d9564a5e0aed13` and used the Gerrit source without the later COM1 change or embedded legacy VGA option ROM. It also used the OEM GOP/VBT and EDK2. Its test report covered the dynamically enumerated SD reader, CardBus/PCMCIA and the other hardware listed in the matrix.

## Reproducing the inputs

Provide these complete-notebook files locally under `3rdparty/blobs/mainboard/nec/vx-2/`:

- `descriptor_hap.bin`
- `me.bin` — complete original ME region; do not use a cleaned or reduced image.
- `gbe.bin`
- `IntelGopDriver.efi`
- `IntelGopVbt.bin`
- `pci8086,5917.rom` — embedded as a PCI option ROM; execution remains disabled in the tested config.

Use the matching Kabylake FSP package and EDK2 payload built from the pinned revisions above. The sanitized configuration names `payloads/UEFIPAYLOAD.fd`; provide that local build output there. Do not use test-motherboard blobs or firmware from another model. Keep a verified original image and recovery method. Verify the final image structure and checksum locally before any flash operation.

For the tested Coreboot version format, use the dynamic `KERNELVERSION` make parameter documented in the [build instructions](../README.md). Example from the tested revision: `26.09-911`, not `26.09-911-g0cd05ad6a9dc-dirty`. Record the full Git revision and dirty state separately. Do not hard-code the commit distance: adding the COM1 commit or reconstructing the source history may change it. The exact tested ROM checksum describes the original test artifact, not a promise that rebuilding the sanitized configuration yields the same binary.
