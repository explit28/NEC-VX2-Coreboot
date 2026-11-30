# Problems and solutions

Historical bring-up problems and their resolutions, restored from the [original development table](https://github.com/explit28/NEC-VX2-Coreboot/blob/31215e6668f20976f60a26c9421431d1f3354091/README.md#development-problems-and-resolutions) and updated for the owner-tested stable reference `26.09-913` (2026-11-30). Earlier experiments are not recommended as the final configuration.

| Problem | Change or finding | Result |
|---|---|---|
| Internal panel stayed black with early libgfxinit | eDP AUX and external DDC probes failed to read EDID. OEM GOP and matching VBT through EDK2 provided the initial working display. Native libgfxinit was later restored and adopted in the stable build. | **Resolved** on 26.09-913. |
| Legacy Intel VGA ROM ran but produced no visible image | VBE modes `0x118` and `0x11b` lit the backlight without visible output. OEM GOP initially provided working display. The stable build uses native libgfxinit and does not execute the legacy VBIOS. | Legacy execution path failed; **working alternative adopted**. |
| USB boot was unreliable during bring-up | Tested again after adding the board's USB port configuration and PCIe bring-up changes. | **USB live boot confirmed**. USB devices worked on all five ports. |
| Internal NVMe disappeared with trimmed Intel ME | Restored the full original ME. Tested first with HAP clear, then with HAP set and build-time ME cleaning disabled. | **NVMe boot confirmed with full ME and HAP set**. The earlier reboot loop has no confirmed root cause. |
| UEFI Secure Boot support needed a variable store | Enabled SMMSTORE and MrChromebox EDK II Secure Boot support. | **Enforcement confirmed** by Ubuntu booting from NVMe through shim with kernel lockdown active. |
| Internal WLAN reported a hardware RF-kill block | The OEM GPD9 pad setting alone left the block in place. The fix opens the LPC MMIO window and sets the OEM EC `DCWL` bit during ACPI initialization. | **Internal WLAN confirmed working** with the retrofitted AX200. |
| CardBus prefetchable window allocation failed | The same Linux warning occurs with the original NEC BIOS. | Data-transfer tests passed with the tested cards. |
| Windows reported Code 31 (`STATUS_DEVICE_DATA_ERROR`) for the CardBus bridge | Matched the OEM root-port function and CardBus window order, then tested the OEM-derived register writes in the UEFI Shell. A partial sequence removed the `1217:8150` companion function from Windows while Code 31 persisted. The complete sequence for `1217:8134` was then added late in coreboot ramstage. The stable source additionally uses generic CardBus base/limit window programming (patch 0002). | **Resolved**. FireWire and USB 2.0 CardBus cards and a 16-bit PCMCIA card reader passed data-transfer tests under Linux and Windows. |
| Windows could not use the internal SD reader during bring-up | Initially moved the secondary bus from `07` to `08` as a workaround. Replaced this with dynamic PCI bus allocation in the stable source (patch 0003). | **Resolved**; SD data transfer confirmed. |
| HDMI detected the monitor but produced no image | Linux read EDID under coreboot; the test board also failed to show HDMI output with the original NEC BIOS. The daughterboard connection was suspected but not proven faulty. | **Resolved** according to the owner's stable-build functional confirmation; exact cause not established. |
| Windows listed an Intel multimedia controller (`8086:1919`) without a driver | Installed a matching Intel Imaging Signal Processor 2500 driver; owner confirmed recognition. The board retains `imgu off`; no additional PCI hiding workaround is used. | **Missing-driver issue resolved**; the reason for continued enumeration and imaging functionality are not established separately. |
| TPM 2.0 devices were absent in Linux | Added the coreboot LPC TPM driver node. | **Linux detection restored** via `tpm_tis`. |
| COM1 missing or unusable under Windows | Added ACPI PNP0501 device `UARA`, UID `0x0A`, I/O `0x3F8`–`0x3FF`, IRQ 4 (patch 0004). | **Resolved**; Windows operation confirmed and Linux enumeration recorded. |

## Windows Intel UHD 620 — Code 43 (resolved)

Both Intel Windows drivers worked with the original NEC BIOS. Earlier coreboot builds produced Code 43 with Intel 31.0.101.2140; the older NEC 2019 driver could cause `VIDEO_TDR_FAILURE`. Linux graphics and firmware display output could work even while Windows acceleration failed.

Earlier experiments included OEM GOP/VBT, FSP-GOP, IGD subsystem-ID correction (verified `0x60CF17AA`), ACPI `_DSM`/SWSCI and OpRegion changes, DVMT changes, embedding the original legacy VBIOS without executing it, and HAP/ME comparisons. None established a single fix for Code 43. Native libgfxinit also initially caused i915 display timeouts on the complete notebook.

**Working stable configuration:** native libgfxinit, original NEC notebook VBT, common 64 MiB DVMT default, ThinkPad T480 legacy VBIOS build 1063 embedded but not executed, generic Intel IGD ACPI `_ROM` generation (patch 0005), and standard MrChromebox EDK2 without proprietary Intel GOP or NEC panel/diagnostic DXEs. `CONFIG_EDK2_CUSTOM_BUILD_PARAMS` is empty.

**Result:** the owner confirms Windows Intel UHD 620 Code 43 is gone on the final 26.09-913 firmware. No single change has been isolated as the proven root cause or sole fix; runtime use of `_ROM` by Windows has not been independently established. Earlier diagnostic history remains in the [archived Windows graphics notes](https://github.com/explit28/NEC-VX2-Coreboot/blob/d5160e6fbecb2887e31692eb0bd30e780d847548/docs/windows-graphics.md).

## Coreboot logo did not appear in the EDK2 boot screen

The embedded BMP was not included as an EDK2 payload prerequisite when `EDK2_CBFS_ASSETS` was disabled. If an older `UEFIPAYLOAD.fd` already existed, changing `CONFIG_EDK2_BOOTSPLASH_FILE` could leave the payload stale. Patch 0006 makes the configured logo file a prerequisite of the EDK2 payload target. The final reference build log records `BOOTSPLASH_IMAGE=TRUE`; the actual EDK2 module list includes `LogoDxe` and `BootSplashConfigDxe`.

**Result:** the owner confirms the coreboot logo and ESC boot menu work on the stable reference.
