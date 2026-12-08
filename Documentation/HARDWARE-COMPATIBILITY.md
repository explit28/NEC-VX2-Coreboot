# Hardware compatibility

Current stable firmware: coreboot `26.09-974` · System: NEC VersaPro VX-2 / Compal LA-C423P · Hardware validation date: 2026-12-08.

✅ Working (hardware-tested) · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

The 974 CardBus tests supplement the previous hardware record; other rows retain their historical test scope. The 969 validation established that previously supported hardware continued to work. “969 Linux and Windows” carries forward the dual-OS test results from 981. Other rows retain their original OS scope; a firmware event is distinct from application support. On historical 965 only internal speakers were confirmed among the analog audio functions.

## Linux and Windows hardware test matrix

| Hardware / function | Linux | Windows | Notes |
|---|:---:|:---:|---|
| Operating system boot | ✅ | ✅ | Linux and Windows 11; earlier stable validation |
| Intel UHD Graphics 620 (`8086:5917`) | ✅ | ✅ | Windows/Linux acceleration; no Code 43 on 26.09-965 without Legacy VBIOS |
| Internal eDP display | ✅ | ✅ | Native libgfxinit; earlier stable validation |
| External VGA | ✅ | ✅ | Earlier stable validation |
| External HDMI video | ❓ | ❓ | 981 Linux: external display not detected. Earlier tests: EDID read, no visible picture. Cause unknown. |
| USB 2.0 | ✅ | ✅ | Existing external ports; earlier stable validation |
| USB 3.0 (SuperSpeed) | ✅ | ✅ | Earlier stable validation |
| Integrated USB webcam (`04f2:b5ab`) | ✅ | ✅ | Optional ThinkPad L570 Chicony webcam retrofit; USB2 HS07 |
| NVMe SSD | ✅ | ✅ | M.2 2280 drive-bay adapter `AM1SS000100`; earlier stable validation |
| SATA SSD/HDD | ✅ | ✅ | Internal drive bay; earlier stable validation |
| M.2 SATA SSD | ✅ | ✅ | Previously tested Kingston drive |
| SATA DVD-R/RW drive | ✅ | ✅ | Built-in optical drive; earlier stable validation |
| SD/MMC card reader (`1217:8621`) | ✅ | ✅ | Dynamic PCI bus allocation; earlier stable validation |
| 32-bit CardBus (`1217:8134`) | ⚠️ | ✅ | 974: all tested cards work with `pci=realloc=on intel_iommu=off`; USB 2.0 DMA issue without workaround |
| 16-bit PCMCIA | ⚠️ | ✅ | 974: recognition restored with `pci=realloc=on` |
| COM1 / DB9 serial port | ✅ | ✅ | ACPI PNP0501, I/O `0x3f8`, IRQ 4; earlier stable validation |
| Internal WLAN | ✅ | ✅ | Retrofitted Intel AX200; earlier stable validation |
| WLAN after resume | ✅ | ✅ | Earlier stable validation |
| Bluetooth | ✅ | ✅ | Earlier stable validation |
| Internal speaker playback | ✅ | ✅ | 969 Linux and Windows |
| Speakers selected with jack empty | ✅ | ✅ | 969 Linux and Windows |
| Headphone playback | ✅ | ✅ | 969 Linux and Windows |
| Headphone insertion detection | ✅ | ✅ | 969 Linux and Windows |
| Headphone removal detection | ✅ | ✅ | 969 Linux and Windows |
| Automatic speaker/headphone switching | ✅ | ✅ | 969 Linux and Windows |
| Internal microphone capture | ✅ | ✅ | 969 Linux and Windows |
| Volume control | ✅ | ✅ | 969 Linux and Windows |
| Mute | ✅ | ✅ | 969 Linux and Windows |
| Audio after suspend/resume | ✅ | ✅ | 969 Linux and Windows |
| HDMI audio | ✅ | ✅ | 969 Linux and Windows |
| External microphone | ✅ | ✅ | 969 Linux and Windows |
| RJ45 Ethernet | ✅ | ✅ | 969 Linux and Windows |
| Internal keyboard / touchpad | ✅ | ✅ | 969 Linux and Windows |
| Suspend / resume | ✅ | ✅ | 969 Linux and Windows |
| Shutdown | ✅ | ✅ | 969 Linux and Windows |
| Battery reporting | ✅ | ✅ | 969 Linux and Windows |
| Battery charge level | ✅ | ✅ | 969 Linux and Windows |
| Charging/discharging status | ✅ | ✅ | 969 Linux and Windows |
| AC adapter insertion | ✅ | ✅ | 969 Linux and Windows |
| AC adapter removal | ✅ | ✅ | 969 Linux and Windows |
| Charging LED while powered on | ✅ | ✅ | 969 Linux and Windows |
| Charging LED while powered off | ✅ | ✅ | 969 Linux and Windows |
| Physical ECO button / keyboard event | ✅ | — | Owner confirmed extended PS/2 scan E0 17; Linux atkbd reports translated scan 0x97. No separate Windows raw-event trace claimed. |
| OEM keyboard identification | ✅ | ✅ | Firmware exposes ACPI NCT0011 with generic keyboard compatibility; this is a device identifier, not a plan change. |
| ECO power-profile binding | Supported | ⚠️ | Linux can map the event to an input key and select an OS profile. The original Windows 10 ECO Mode Setting Tool does not work on tested Windows 11. |
| NEC battery diagnostic application | — | ⚠️ | Does not work under Windows 11. Standard ACPI battery reporting and charging remain functional. |
| Battery operation | ✅ | ✅ | Earlier stable validation |
| Battery charging | ✅ | ✅ | Earlier stable validation |
| TPM 2.0 | ✅ | — | Linux detection via `tpm_tis`; Windows-specific result not recorded |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | — | ✅ | Separate PCI device; Windows recognition only, not the USB webcam |
| UEFI Secure Boot | ✅ | ✅ | Earlier stable validation |

**Linux CardBus test scope (kernel 7.0.0-44-generic):** USB mouse and USB flash drive on the NEC USB 2.0 CardBus adapter work with both parameters. `intel_iommu=off` reduces DMA protection; use only for temporary diagnosis with trusted hardware. See [diagnostics](PROBLEMS-AND-SOLUTIONS.md#cardbus-linux-diagnostics).

## Optional webcam retrofit

The webcam is an optional Lenovo ThinkPad L570 assembly from Chicony Electronics Co., Ltd. It replaces the original microphone PCB above the internal display, retains the same two-microphone arrangement, and adds an integrated USB camera. It is not standard equipment on every NEC VersaPro VX-2.

The camera enumerates as **Integrated Camera**, USB ID `04f2:b5ab`. Windows hardware ID: `USB\VID_04F2&PID_B5AB&MI_00`. The OEM ACPI object `WCAM` is under xHCI port `HS07`; the stable configuration enables USB2 entry `[6]` with `USB2_PORT_MID(OC_SKIP)`. No other USB2 or USB3 port was changed for webcam support. Physical validation on 2026-12-05 retained the tested webcam configuration under Windows and Linux. The tested setup requires no camera-specific coreboot driver or proprietary firmware.

The Intel Imaging Signal Processor 2500 (`8086:1919`) is a separate device. It is not the display-assembly USB webcam.

## Firmware and pre-boot tests

| Firmware function | Status | Notes |
|---|:---:|---|
| coreboot boot / EDK2 payload | ✅ | Earlier stable validation |
| coreboot splash logo | ✅ | EDK2 boot screen; earlier stable validation |
| ESC boot menu | ✅ | EDK2; earlier stable validation |
| UEFI Shell | ✅ | Earlier stable validation |
| Graphical firmware setup | ✅ | Earlier stable validation |
| USB live boot | ✅ | Previously tested Ubuntu Live |
| Pre-boot USB keyboard | ✅ | Earlier stable validation |
| Secure Boot setting persistence | ✅ | SMMSTORE; earlier stable validation |
| iPXE network boot | ✅ | Earlier stable validation |
| CardBus 64 MiB memory windows | ⚠️ | Linux requests two 64 MiB windows; `pci=realloc=on` restores allocation and 16-bit recognition |

## Stable release

See [firmware identities](../BUILD-VERSION.md) for the tested 974 checksum and historical rollback references. No ROM is distributed here.
