# External firmware and payload inputs

This repository does not distribute proprietary firmware, a complete ROM, or an EDK2 payload binary.

For the NEC VersaPro VX-2 reference configuration, use a lawful local dump of the target notebook and provide these complete-notebook inputs under `3rdparty/blobs/mainboard/nec/vx-2/`:

- `descriptor_hap.bin` — target SPI descriptor with the tested HAP setting.
- `me.bin` — complete original ME region; do not use a cleaned or reduced image.
- `gbe.bin` — target GbE region.
- `IntelGopDriver.efi` — original Intel OEM GOP.
- `IntelGopVbt.bin` — matching OEM VBT.
- `pci8086,5917.rom` — matching legacy VGA option ROM. The tested configuration embeds it but does not execute it.

## Verified reference inputs

The reported binary comparison used only `VX-2_121_C1KS88C0043_ME_11_8_97_4339.bin`. Its ME region was identified as version `11.8.97.4739`, despite the filename. The original descriptor, GbE, full ME, GOP, VBT and legacy VBIOS matched the local reference inputs; the selected HAP descriptor differs intentionally at offset `0x102`. The tested EDK2 payload contains an identical OEM GOP. No replacement of these inputs was indicated by the comparison. These are reported local verification results; the proprietary binaries are not available here for independent reproduction.

## Build dependencies

The build also requires the Kabylake FSP package expected by Coreboot's configuration and an EDK2 payload based on MrChromebox revision `44b9aa144a5ff5ceb843245388fb00c87a06895f` with edk2-platforms revision `4db2845d14425599238be86b8a73d288f7c0b4a6`. The tested build enabled the NEC VX-2 panel DXE and diagnostic options in that pinned EDK2 source. These binaries and source dependencies are not vendored here.

Do not use firmware blobs from the test motherboard, a different NEC model, or another system. Never publish OEM dumps, Intel ME/GbE/descriptor images, GOP/VBT/VGA ROM binaries, the EDK2 payload binary, or a complete ROM in this repository.
