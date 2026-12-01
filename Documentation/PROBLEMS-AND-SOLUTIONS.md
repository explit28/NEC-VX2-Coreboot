# Problems and solutions

Bring-up problems, solutions and hardware test results for Coreboot 26.09-928 (2026-11-30).

| Problem | Change or finding | Result |
|---|---|---|
| Internal panel stayed black with early libgfxinit | eDP AUX and external DDC probes failed to read EDID. OEM GOP and matching VBT through EDK2 provided the initial working display. Native libgfxinit was later restored and adopted in the stable build. | **Resolved** on 26.09-913; retained in 26.09-928. |
| Legacy Intel VGA ROM ran but produced no visible image | VBE modes `0x118` and `0x11b` lit the backlight without visible output. OEM GOP initially provided working display. The stable build uses native libgfxinit and does not execute the legacy VBIOS. | Legacy execution path failed; **working alternative adopted**. |
| USB boot was unreliable during bring-up | Tested again after adding the board's USB port configuration and PCIe bring-up changes. | **USB live boot confirmed**. USB devices worked on all five ports. |
| Internal NVMe disappeared with trimmed Intel ME | Restored the full original ME. Tested first with HAP clear, then with HAP set and build-time ME cleaning disabled. | **NVMe boot confirmed with full ME and HAP set**. The earlier reboot loop has no confirmed root cause. |
| UEFI Secure Boot support needed a variable store | Enabled SMMSTORE and MrChromebox EDK II Secure Boot support. | **Enforcement confirmed** by Ubuntu booting from NVMe through shim with kernel lockdown active. |
| Internal WLAN reported a hardware RF-kill block | The OEM GPD9 pad setting alone left the block in place. The fix opens the LPC MMIO window and sets the OEM EC `DCWL` bit during ACPI initialization. | **Internal WLAN confirmed working** with the retrofitted AX200. |
| CardBus prefetchable window allocation failed | The same Linux warning occurs with the original NEC BIOS. | Data-transfer tests passed with the tested cards. |
| Windows reported Code 31 (`STATUS_DEVICE_DATA_ERROR`) for the CardBus bridge | Matched the OEM root-port function and CardBus window order, then tested the OEM-derived register writes in the UEFI Shell. A partial sequence removed the `1217:8150` companion function from Windows while Code 31 persisted. The complete sequence for `1217:8134` was then added late in coreboot ramstage. Generic CardBus base/limit programming is implemented in [patch 0001](../patches/0001-device-cardbus-Program-bridge-window-limit-registers.patch). | **Resolved**. FireWire and USB 2.0 CardBus cards and a 16-bit PCMCIA card reader passed data-transfer tests under Linux and Windows. |
| Windows could not use the internal SD reader during bring-up | Initially moved the secondary bus from `07` to `08` as a workaround. Removed the fixed-bus workaround and returned to dynamic PCI bus allocation. | **Resolved**; SD data transfer confirmed. |
| HDMI detects the monitor but produces no image | EDID is read under both Linux and Windows, but neither displays an image. HDMI is on a separate daughterboard; a poor connector contact is suspected, but not proven. Earlier testing with the original NEC BIOS on the test board also produced no HDMI image. | ❓ **Further testing required.** Inspect the daughterboard connection and retest with the same monitor and cable. |
| Windows listed an Intel multimedia controller (`8086:1919`) without a driver | Installed a matching Intel Imaging Signal Processor 2500 driver; Windows recognized the device. The board retains `imgu off`; no additional PCI hiding workaround is used. | **Missing-driver issue resolved**; the reason for continued enumeration and imaging functionality are not established separately. |
| TPM 2.0 devices were absent in Linux | Added the coreboot LPC TPM driver node. | **Linux detection restored** via `tpm_tis`. |
| COM1 missing or unusable under Windows | Added ACPI PNP0501 device UARA, UID 0x0A, I/O 0x3F8–0x3FF, IRQ 4. COM1 support is included in [patch 0002](../patches/0002-mb-nec-Add-support-for-VersaPro-VX-2.patch). | **Resolved**; Windows operation confirmed and Linux enumeration recorded. |

## Windows Intel UHD 620 — Code 43 (resolved)

Both Intel Windows drivers worked with the original NEC BIOS. Earlier coreboot builds produced Code 43 with Intel 31.0.101.2140; the older NEC 2019 driver could cause `VIDEO_TDR_FAILURE`. Linux graphics and firmware display output could work even while Windows acceleration failed.

Earlier experiments included OEM GOP/VBT, FSP-GOP, IGD subsystem-ID correction (verified `0x60CF17AA`), ACPI `_DSM`/SWSCI and OpRegion changes, DVMT changes, embedding the original legacy VBIOS without executing it, and HAP/ME comparisons. None established a single fix for Code 43. Native libgfxinit also initially caused i915 display timeouts on the complete notebook.

### Graphics changes in the working configuration

- **ACPI option ROM exposure:** The Intel IGD SSDT callback previously replaced generic PCI ACPI handling without emitting its option-ROM method. [Patch 0003](../patches/0003-soc-intel-common-Expose-IGD-option-ROM-through-ACPI-.patch) adds `pci_rom_ssdt(device)` to `gma_generate_ssdt()` in `src/soc/intel/common/block/graphics/graphics.c`, exposing the embedded VBIOS through ACPI `_ROM` without executing it during firmware initialization.
- **Legacy VBIOS:** The stable reference build contains the newer ThinkPad T480 Build 1063 option ROM, using internal PCI ID and CBFS mapping `8086:0406` (`pci8086,0406.rom`) instead of the original NEC Build 1051 and mapping `8086:5917`. The physical GPU remains `8086:5917`. The original NEC VBIOS is also supported; the T480 variant is optional. See [VBIOS options](BLOB-EXTRACTION.md#legacy-vbios-options).
- **Graphics initialization and payload:** Native libgfxinit with the original NEC VBT, the common 64 MiB DVMT default, and standard MrChromebox EDK2 without proprietary GOP or NEC diagnostic DXEs. Legacy VBIOS execution remains disabled and `CONFIG_EDK2_CUSTOM_BUILD_PARAMS` is empty.

Earlier tests on 2026-11-29 still produced Code 43 with the T480 VBIOS and in native libgfxinit configurations. The working configuration combines the changes above; replacing the VBIOS alone did not resolve the error. The available test sequence does not isolate a single final change or establish that Windows invoked `_ROM` at runtime.

**Result:** Windows Intel UHD 620 Code 43 was resolved in 26.09-913 and the fix was retained in the hardware-tested 26.09-928 release. Earlier diagnostic history remains in the [archived Windows graphics notes](https://github.com/explit28/NEC-VX2-Coreboot/blob/d5160e6fbecb2887e31692eb0bd30e780d847548/docs/windows-graphics.md).

## Windows Intel Imaging Signal Processor 2500 — missing driver (resolved)

The Microsoft Update Catalog package for Intel Imaging Signal Processor 2500, version `30.18305.6.5127`, contains an INF match for `PCI\VEN_8086&DEV_1919`. Driver installation was successful and Windows recognized the device as Intel Imaging Signal Processor 2500 on the VX-2. The installed driver version was not read back; the version above identifies the recommended package.

[Search the Microsoft Update Catalog](https://www.catalog.update.microsoft.com/Search.aspx?q=PCI%5CVEN_8086%26DEV_1919).

The mainboard configuration retains `imgu off`. Imaging functionality and the reason for continued PCI enumeration remain unverified. No additional firmware patch is required to resolve the missing-driver issue. This driver is not established as an NEC OEM driver and is unrelated to the UHD 620 Code 43 fix.

## Stable release status

The upstream-based 26.09-928 ROM was flashed and successfully hardware-tested on 2026-11-30. Its SHA-256 is `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`. Previously documented HDMI video output remains unresolved; no new regression was identified. Static evidence and hardware test results do not independently isolate the cause of the earlier Code 43 issue.
