# Problems and solutions

This file preserves the bring-up history and test scope. The current stable firmware is coreboot 26.09-974; physical validation on 2026-12-05 confirmed Windows and Linux graphics operation without a Legacy VBIOS. The historical cause of Windows Code 43 has not been isolated.

| Problem | Change or finding | Result |
|---|---|---|
| Internal panel stayed black with early libgfxinit | eDP AUX and external DDC probes did not read EDID. Native libgfxinit was later restored with the NEC VBT. | Internal graphics works with native libgfxinit on 26.09-965. |
| Legacy Intel VGA ROM ran but produced no visible image | VBE modes `0x118` and `0x11b` lit the backlight without visible output. | Legacy VBIOS is removed; native libgfxinit is used. |
| USB boot was unreliable during bring-up | Updated board USB port configuration and PCIe initialization. | USB live boot remains functional. |
| Internal NVMe disappeared with trimmed Intel ME | Restored the full original ME; compared HAP settings and ME cleaning behavior. | NVMe boot remains functional with the tested full ME/HAP configuration. The earlier reboot loop has no isolated cause. |
| UEFI Secure Boot needed a variable store | Enabled SMMSTORE and MrChromebox EDK2 Secure Boot support. | Secure Boot configuration remains functional. |
| Internal WLAN reported a hardware RF-kill block | The OEM GPD9 pad setting alone did not clear the block; board EC initialization sets the OEM `DCWL` bit. | Internal WLAN and RF-kill behavior remain functional. |
| CardBus memory window allocation failed | Linux requests two 64 MiB windows; firmware initially reserves 32/33 MiB parent windows. | `pci=realloc=on` restores 16-bit recognition; see diagnostics below. |
| Windows reported Code 31 for the CardBus bridge | Matched the OEM root-port function and register order; added generic bridge window allocation and limits. | Windows transfers work; Linux limitations are documented below. |
| Windows could not use the internal SD reader | Removed the fixed secondary-bus workaround and returned to dynamic PCI bus allocation. | SD/MMC transfer remains functional. |
| Earlier HDMI tests detected the monitor but produces no image | EDID is read under Linux and Windows; no image is displayed. The separate daughterboard contact theory is unconfirmed. | Unresolved. |
| Windows listed Intel multimedia controller `8086:1919` without a driver | Installed a matching Intel Imaging Signal Processor 2500 driver. | Windows device recognition works; imaging functionality and continued PCI enumeration are not established. This is separate from the USB webcam. |
| TPM 2.0 was absent in Linux | Added the coreboot LPC TPM driver node. | Linux detection via `tpm_tis` remains functional. |
| COM1 missing or unusable under Windows | Added ACPI PNP0501 device UARA, UID `0x0A`, I/O `0x3F8–0x3FF`, IRQ 4. | COM1 remains functional. |

## Historical Windows Intel UHD 620 Code 43 investigation

Earlier coreboot builds produced Windows Code 43 with Intel driver 31.0.101.2140; an older NEC 2019 driver could produce `VIDEO_TDR_FAILURE`. Linux graphics and firmware display output could work while Windows acceleration failed.

The investigation tested OEM GOP/VBT, FSP-GOP, IGD subsystem-ID correction, ACPI `_DSM`/SWSCI and OpRegion changes, DVMT changes, the original NEC Legacy VBIOS, the ThinkPad T480 Build 1063 Legacy VBIOS without executing it, and HAP/ME configurations. Earlier native libgfxinit builds also produced i915 display timeouts. Those experiments did not isolate one root cause for Code 43. The available history does not establish that Windows invoked ACPI `_ROM` at runtime.

The 2026-12-05 hardware test confirms Windows UHD 620 acceleration without Code 43 and without an embedded Legacy VBIOS. This demonstrates that an embedded Legacy VBIOS is unnecessary for the tested configuration; it does not identify the historical Code 43 cause. The merged generic Intel ACPI `_ROM` support remains in coreboot `main`; with no ROM available, generic probing emits a missing-ROM warning and omits the `_ROM` method.

## Webcam retrofit

The optional Lenovo ThinkPad L570 Chicony assembly replaces the original microphone PCB above the display, retains the two-microphone arrangement and adds the USB camera. The camera is `04f2:b5ab`; OEM ACPI places `WCAM` under xHCI port HS07. The coreboot port enables USB2 entry `[6]` with `USB2_PORT_MID(OC_SKIP)`. The camera and previously supported USB devices remain functional. The Intel Imaging Signal Processor `8086:1919` is separate from this camera.

The full hardware matrix and current test scope are in [HARDWARE-COMPATIBILITY.md](HARDWARE-COMPATIBILITY.md). HDMI video remains unresolved.

## Analog audio

Programming only the OEM pin defaults left headphones permanently reported as present: speakers were not selected with the jack empty, and headphones were silent. Bypassing coreboot HDA initialization restored speaker playback but left headphones and microphones unusable. Historical 965 confirmed only speaker playback.

NEC’s PeiBoardConfigInit contains two ALC293 tables with identical pin defaults and different coefficients. The MAIN configuration selects 132 commands. Coreboot preserves their order, including resets, Realtek coefficients, amplifier settings and power transitions. Tests on 981 under Linux and Windows confirmed jack insertion/removal, playback, automatic switching, internal and external microphones, volume, mute and audio after resume. No single command has been isolated as the cause.

## Battery, AC adapter and charging LED

Earlier releases lacked complete battery reporting. The ACPI AC and BAT0 devices read the OEM EC battery mailbox with bounded waits, deliver AC and battery notifications, and map the unknown-current sentinel correctly. Battery level, charging/discharging and adapter detection work on 981 under both Linux and Windows. The EC now receives the OEM OSTY/ECRD initialization with the established SCI/GPE routing. The charging LED works both powered on and powered off; the effect of an individual EC change has not been isolated.

## Remaining limitations

The latest Linux test did not detect the external HDMI display; earlier tests read EDID without a picture. HDMI audio works on both systems. The ECO button emits E0 17. The old generic keyboard ID did not match NEC’s keyboard INF; 969 restores NCT0011. Linux can bind this event to power profiles. The Windows 10 ECO utility and NEC battery diagnostics were tested on Windows 11 and do not work there; standard ACPI battery reporting is unaffected. See [ECO integration](ECO.md).


## CardBus Linux diagnostics

On 2026-12-08, 26.09-974 was tested with Ubuntu kernel 7.0.0-44-generic. The O2Micro bridge is PCI `1217:8134` rev 06, subsystem `17aa:60cd`, behind root port `00:1c.1` at `02:00.0`.

Without kernel parameters, the 16-bit socket detected 3.3 V cards but reported no CIS product information and exposed no PCMCIA devices. Linux failed to allocate both 64 MiB memory windows. The initial parent windows were 33 MiB non-prefetchable (`ccf00000–ceffffff`) and 32 MiB prefetchable (`caf00000–ccefffff`); yenta excluded both during memory probing.

With `pci=realloc=on`, the parent non-prefetchable window became `80000000–8bffffff` (192 MiB). The bridge BAR was assigned at `80000000`, and the two CardBus memory windows at `84000000–87ffffff` and `88000000–8bffffff` (64 MiB each). 16-bit recognition returned. The NEC USB 2.0 adapter enumerated two OHCI functions (1033:0035) and one EHCI function (1033:00e0), with valid BARs, IRQ 17 and root hubs. USB transfers still failed: DMAR logged requester `02:00.4`, reason 0x02 (context entry present bit clear), followed by repeated OHCI unrecoverable errors. The exact DMA alias mechanism remains unproven.

With `pci=realloc=on intel_iommu=off`, all tested cards worked, including a USB mouse and flash drive. The yenta `o2_speedup=off` test provided no improvement. The USB failure was also observed with 969, so it is not an established 974 regression. Disabling IOMMU reduces DMA protection; this is a temporary workaround, not a firmware fix. Future work: reserve suitable bridge resources, examine bus-number reservations and compare OEM DMAR/controller initialization and Linux DMA alias handling. No permanent VT-d disable is planned.
