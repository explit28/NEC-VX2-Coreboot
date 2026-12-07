# Hardware compatibility

Current stable firmware: coreboot `26.09-981` · System: NEC VersaPro VX-2 / Compal LA-C423P · Hardware validation date: 2026-12-07.

✅ Working (hardware-tested) · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

The owner confirmed the functions marked “981 Linux and Windows” on both systems. Other notes retain their original test scope. On historical 965 only internal speakers were confirmed among the analog audio functions.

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
| 32-bit CardBus (`1217:8134`) | ✅ | ✅ | FireWire and USB 2.0 cards; earlier stable validation |
| 16-bit PCMCIA | ✅ | ✅ | Card reader; earlier stable validation |
| COM1 / DB9 serial port | ✅ | ✅ | ACPI PNP0501, I/O `0x3f8`, IRQ 4; earlier stable validation |
| Internal WLAN | ✅ | ✅ | Retrofitted Intel AX200; earlier stable validation |
| WLAN after resume | ✅ | ✅ | Earlier stable validation |
| Bluetooth | ✅ | ✅ | Earlier stable validation |
| Internal speaker playback | ✅ | ✅ | 981 Linux and Windows |
| Speakers selected with jack empty | ✅ | ✅ | 981 Linux and Windows |
| Headphone playback | ✅ | ✅ | 981 Linux and Windows |
| Headphone insertion detection | ✅ | ✅ | 981 Linux and Windows |
| Headphone removal detection | ✅ | ✅ | 981 Linux and Windows |
| Automatic speaker/headphone switching | ✅ | ✅ | 981 Linux and Windows |
| Internal microphone capture | ✅ | ✅ | 981 Linux and Windows |
| Volume control | ✅ | ✅ | 981 Linux and Windows |
| Mute | ✅ | ✅ | 981 Linux and Windows |
| Audio after suspend/resume | ✅ | ✅ | 981 Linux and Windows |
| HDMI audio | ✅ | ✅ | 981 Linux and Windows |
| External microphone | ✅ | ✅ | 981 Linux and Windows |
| RJ45 Ethernet | ✅ | ✅ | 981 Linux and Windows |
| Internal keyboard / touchpad | ✅ | ✅ | 981 Linux and Windows |
| Suspend / resume | ✅ | ✅ | 981 Linux and Windows |
| Shutdown | ✅ | ✅ | 981 Linux and Windows |
| Battery reporting | ✅ | ✅ | 981 Linux and Windows |
| Battery charge level | ✅ | ✅ | 981 Linux and Windows |
| Charging/discharging status | ✅ | ✅ | 981 Linux and Windows |
| AC adapter insertion | ✅ | ✅ | 981 Linux and Windows |
| AC adapter removal | ✅ | ✅ | 981 Linux and Windows |
| Charging LED while powered on | ✅ | ✅ | 981 Linux and Windows |
| Charging LED while powered off | ✅ | ✅ | 981 Linux and Windows |
| ECO button | ❓ | ❓ | Functionality under investigation |
| Battery operation | ✅ | ✅ | Earlier stable validation |
| Battery charging | ✅ | ✅ | Earlier stable validation |
| TPM 2.0 | ✅ | — | Linux detection via `tpm_tis`; Windows-specific result not recorded |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | — | ✅ | Separate PCI device; Windows recognition only, not the USB webcam |
| UEFI Secure Boot | ✅ | ✅ | Earlier stable validation |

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
| CardBus 64 MiB prefetchable window | ⚠️ | Historical Linux allocation warning also occurs with OEM BIOS; tested cards work |

## Stable release

See [firmware identities](../BUILD-VERSION.md) for the tested 981 checksum and historical rollback references. No ROM is distributed here.
