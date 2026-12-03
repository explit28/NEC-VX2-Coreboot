# Problems and solutions

Bring-up problems, fixes and hardware results for coreboot 26.09-953. The webcam is the new function tested on this release; prior results below retain their earlier test scope.

| Problem | Change or finding | Result |
|---|---|---|
| Internal panel stayed black with early libgfxinit | eDP AUX and external DDC probes failed to read EDID. OEM GOP and matching VBT through EDK2 provided the initial working display. Native libgfxinit was later restored and adopted in stable firmware. | **Resolved** on 26.09-913; retained on 26.09-928 and 26.09-953 configuration. |
| Legacy Intel VGA ROM ran but produced no visible image | VBE modes `0x118` and `0x11b` lit the backlight without visible output. The stable build uses native libgfxinit and does not execute the legacy VBIOS. | Legacy execution path failed; **working alternative adopted**. |
| USB boot was unreliable during bring-up | Retested after adding the board USB port configuration and PCIe initialization changes. | **USB live boot confirmed** on earlier stable firmware; USB devices worked on the five external ports. |
| Internal NVMe disappeared with trimmed Intel ME | Restored the full original ME. Tested first with HAP clear, then with HAP set and build-time ME cleaning disabled. | **NVMe boot confirmed with full ME and HAP set** on earlier stable firmware. The earlier reboot loop has no confirmed root cause. |
| UEFI Secure Boot support needed a variable store | Enabled SMMSTORE and MrChromebox EDK2 Secure Boot support. | Enforcement was confirmed on earlier stable firmware by Ubuntu booting from NVMe through shim with kernel lockdown active. |
| Internal WLAN reported a hardware RF-kill block | The OEM GPD9 pad setting alone left the block in place. The fix opens the LPC MMIO window and sets the OEM EC `DCWL` bit during ACPI initialization. | **Internal WLAN confirmed working** with the retrofitted AX200 on earlier stable firmware. |
| CardBus prefetchable window allocation failed | The same Linux warning occurs with the original NEC BIOS. | Tested cards passed data transfer on earlier stable firmware. |
| Windows reported Code 31 (`STATUS_DEVICE_DATA_ERROR`) for the CardBus bridge | Matched the OEM root-port function and CardBus window order, then tested OEM-derived register writes in UEFI Shell. The complete sequence for `1217:8134` was added late in coreboot ramstage. Generic CardBus base/limit programming is in [patch 0001](../patches/0001-device-cardbus-Program-bridge-window-limit-registers.patch). | **Resolved** on earlier stable firmware; FireWire and USB 2.0 CardBus cards and a 16-bit PCMCIA reader passed transfer tests. |
| Windows could not use the internal SD reader during bring-up | Removed the fixed secondary-bus workaround and returned to dynamic PCI bus allocation. | **Resolved** on earlier stable firmware; SD data transfer confirmed. |
| HDMI detects the monitor but produces no image | EDID is read under Linux and Windows, but neither displays an image. HDMI is on a separate daughterboard; a poor connector contact is suspected but unproven. | ❓ **Unresolved.** No image was present in earlier testing. |
| Windows listed an Intel multimedia controller (`8086:1919`) without a driver | Installed a matching Intel Imaging Signal Processor 2500 driver. | **Missing-driver issue resolved** for Windows recognition; imaging functionality and continued PCI enumeration are not established. This is separate from the USB webcam. |
| TPM 2.0 devices were absent in Linux | Added the coreboot LPC TPM driver node. | **Linux detection restored** via `tpm_tis` on earlier stable firmware. |
| COM1 missing or unusable under Windows | Added ACPI PNP0501 device UARA, UID 0x0A, I/O `0x3F8–0x3FF`, IRQ 4. COM1 support is included in [patch 0002](../patches/0002-mb-nec-Add-support-for-VersaPro-VX-2.patch). | **Resolved** on earlier stable firmware; Windows operation confirmed and Linux enumeration recorded. |

## Windows Intel UHD 620 — Code 43 (resolved)

Both Intel Windows drivers worked with the original NEC BIOS. Earlier coreboot builds produced Code 43 with Intel 31.0.101.2140; the older NEC 2019 driver could cause `VIDEO_TDR_FAILURE`. Linux graphics and firmware display output could work while Windows acceleration failed.

Earlier experiments included OEM GOP/VBT, FSP-GOP, IGD subsystem-ID correction (verified `0x60CF17AA`), ACPI `_DSM`/SWSCI and OpRegion changes, DVMT changes, embedding the original legacy VBIOS without executing it, and HAP/ME comparisons. None established one cause for Code 43. Native libgfxinit also initially caused i915 display timeouts on the complete notebook.

### Graphics changes in the stable configuration

- **ACPI option ROM exposure:** [Patch 0003](../patches/0003-soc-intel-common-Expose-IGD-option-ROM-through-ACPI-.patch) adds `pci_rom_ssdt(device)` to the common Intel graphics ACPI callback, exposing the embedded VBIOS through ACPI `_ROM` without executing it during firmware initialization.
- **Legacy VBIOS:** The tested stable image contains optional ThinkPad T480 Build 1063, with PCI ID and CBFS mapping `8086:0406` (`pci8086,0406.rom`). The physical GPU remains `8086:5917`. The original NEC VBIOS is also supported. See [VBIOS options](BLOB-EXTRACTION.md#legacy-vbios-options).
- **Graphics initialization and payload:** Native libgfxinit with the original NEC VBT, the common 64 MiB DVMT default, and standard MrChromebox EDK2 without proprietary GOP or NEC diagnostic DXEs. Legacy VBIOS execution remains disabled and `CONFIG_EDK2_CUSTOM_BUILD_PARAMS` is empty.

Earlier tests on 2026-11-29 still produced Code 43 with the T480 VBIOS and in native libgfxinit configurations. The working configuration combines these changes; replacing the VBIOS alone did not resolve the error. The available test sequence does not establish that Windows invoked `_ROM` at runtime.

**Result:** Windows UHD 620 Code 43 was resolved on earlier stable firmware and the working graphics configuration is retained in 26.09-953. The [current configuration](../configs/NEC-VX2-26.09.config) contains the settings.

## Integrated USB webcam not detected — resolved

The webcam was not enumerated with the previous stable 26.09-928 firmware. OEM ACPI places the `WCAM` camera object under xHCI `HS07`; USB2 configuration entry `[6]` was disabled in the previous NEC board configuration. Enabling only entry `[6]` with `USB2_PORT_MID(OC_SKIP)` enabled detection and operation on the tested 26.09-953 image.

The optional display-assembly retrofit is a Lenovo ThinkPad L570 Chicony Electronics PCB replacing the original microphone PCB above the display. It retains the two-microphone arrangement and adds the camera. Linux and Windows identify it as **Integrated Camera**, USB ID `04f2:b5ab`; Windows hardware ID is `USB\VID_04F2&PID_B5AB&MI_00`. Physical video operation was confirmed on 2026-12-03. No camera-specific coreboot driver or proprietary firmware is required for this tested setup. The single port change is integrated into the NEC mainboard patch; unused USB ports were not enabled.

The Intel Imaging Signal Processor 2500 (`8086:1919`) is a separate PCI device and is not this USB webcam.

## Stable release status

The exact 16 MiB coreboot 26.09-953 ROM, SHA-256 `0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9`, passed physical webcam tests under Linux and Windows on 2026-12-03. The previous stable 26.09-928 ROM, SHA-256 `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`, remains the recovery and comparison baseline. Other earlier hardware results are not represented as regression tests of 26.09-953. HDMI video output remains unresolved.
