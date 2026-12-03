# Hardware compatibility

**Current stable firmware:** coreboot `26.09-953` · **System:** NEC VersaPro VX-2 / Compal LA-C423P · **Webcam test date:** 2026-12-03.

✅ Working (hardware-tested) · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

The exact 26.09-953 image passed physical webcam enumeration and video-operation tests under Linux and Windows. The remaining matrix rows describe hardware support established on earlier stable firmware, including 26.09-928; those functions were not all retested on 26.09-953. HDMI video output remains unresolved.

## Linux and Windows hardware test matrix

| Hardware / function | Linux | Windows | Notes |
|---|:---:|:---:|---|
| Operating system boot | ✅ | ✅ | Linux and Windows 11; earlier stable validation |
| Intel UHD Graphics 620 (`8086:5917`) | ✅ | ✅ | Hardware acceleration; Windows Code 43 resolved on earlier stable firmware |
| Internal eDP display | ✅ | ✅ | Native libgfxinit; earlier stable validation |
| External VGA | ✅ | ✅ | Earlier stable validation |
| External HDMI | ❓ | ❓ | EDID is read, but no image is displayed; unresolved |
| USB 2.0 | ✅ | ✅ | Existing external ports; earlier stable validation |
| USB SuperSpeed | ✅ | ✅ | Earlier stable validation |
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
| Audio | ✅ | ✅ | Playback; earlier stable validation |
| RJ45 Ethernet | ✅ | ✅ | Earlier stable validation |
| Internal keyboard / touchpad | ✅ | ✅ | Earlier stable validation |
| Suspend / resume | ✅ | ✅ | Earlier stable validation |
| Battery operation | ✅ | ✅ | Earlier stable validation |
| Battery charging | ✅ | ✅ | Earlier stable validation |
| TPM 2.0 | ✅ | — | Linux detection via `tpm_tis`; Windows-specific result not recorded |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | — | ✅ | Separate PCI device; Windows recognition only, not the USB webcam |
| UEFI Secure Boot | ✅ | ✅ | Earlier stable validation |

## Optional webcam retrofit

The webcam is an optional Lenovo ThinkPad L570 assembly from Chicony Electronics Co., Ltd. It replaces the original microphone PCB above the internal display, retains the same two-microphone arrangement, and adds an integrated USB camera. It is not standard equipment on every NEC VersaPro VX-2.

The camera enumerates as **Integrated Camera**, USB ID `04f2:b5ab`. Windows hardware ID: `USB\VID_04F2&PID_B5AB&MI_00`. The OEM ACPI object `WCAM` is under xHCI port `HS07`; the stable configuration enables USB2 entry `[6]` with `USB2_PORT_MID(OC_SKIP)`. No other USB2 or USB3 port was changed for webcam support. Physical camera operation was confirmed under both Linux and Windows on 2026-12-03. The tested setup requires no camera-specific coreboot driver or proprietary firmware.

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

The tested stable project ROM is coreboot `26.09-953`, 16 MiB, SHA-256 `0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9`. The previous stable `26.09-928` ROM remains the recovery and comparison baseline; its SHA-256 is `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`. The full ROMs are not distributed in this repository.
