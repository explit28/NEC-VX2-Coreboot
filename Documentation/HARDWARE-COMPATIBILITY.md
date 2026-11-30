# Hardware compatibility

**Tested firmware:** coreboot `26.09-913` · **Tested system:** NEC VersaPro VX-2 / Compal LA-C423P · **Confirmation:** 2026-11-30.

✅ Working (owner-confirmed) · ❓ Further testing required · ⚠️ Limitation · — Not separately confirmed / not applicable.

The owner confirmed the previously listed VX-2 hardware and functional tests on the stable build, except HDMI video output, which requires further investigation. For hardware previously reported without an OS-specific split, the two checkmarks reflect that broad confirmation rather than separately archived Linux and Windows test logs. TPM and imaging-driver results retain their narrower documented scope.

## Linux and Windows hardware test matrix

| Hardware / function | Linux | Windows | Notes |
|---|:---:|:---:|---|
| Operating system boot | ✅ | ✅ | Linux and Windows 11 |
| Intel UHD Graphics 620 (`8086:5917`) | ✅ | ✅ | Hardware acceleration; Windows Code 43 resolved |
| Internal eDP display | ✅ | ✅ | Native libgfxinit |
| External VGA | ✅ | ✅ | Video output |
| External HDMI | ❓ | ❓ | EDID is read under Linux and Windows, but no image is displayed. Further testing required. HDMI is on a separate daughterboard; a poor connector contact is suspected. |
| USB 2.0 | ✅ | ✅ | All five physical ports |
| USB SuperSpeed | ✅ | ✅ | SuperSpeed operation |
| NVMe SSD | ✅ | ✅ | M.2 2280 drive-bay adapter `AM1SS000100` |
| SATA SSD/HDD | ✅ | ✅ | Internal drive bay |
| mSATA | ✅ | ✅ | Previously tested Kingston drive |
| SATA optical drive | ✅ | ✅ | Built-in CD/DVD drive |
| SD/MMC card reader (`1217:8621`) | ✅ | ✅ | Dynamic PCI bus allocation; data transfer |
| 32-bit CardBus (`1217:8134`) | ✅ | ✅ | FireWire and USB 2.0 cards; data transfer |
| 16-bit PCMCIA | ✅ | ✅ | Card reader; data transfer |
| COM1 / DB9 serial port | ✅ | ✅ | ACPI PNP0501, I/O 0x3F8, IRQ 4 |
| Internal WLAN | ✅ | ✅ | Retrofitted Intel AX200 |
| WLAN after resume | ✅ | ✅ | Intel AX200 |
| Bluetooth | ✅ | ✅ | Functional support |
| Audio | ✅ | ✅ | Playback |
| RJ45 Ethernet | ✅ | ✅ | Wired network |
| Internal keyboard / touchpad | ✅ | ✅ | Internal input |
| Suspend / resume | ✅ | ✅ | Functional support |
| Battery operation | ✅ | ✅ | Battery power |
| Battery charging | ✅ | ✅ | Charging |
| TPM 2.0 | ✅ | — | Linux detection via `tpm_tis`; Windows-specific result not separately recorded |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | — | ✅ | Windows driver installation and recognition only; imaging functionality not established |
| UEFI Secure Boot | ✅ | ✅ | OS boot with Secure Boot enabled |

## Firmware and pre-boot tests

| Firmware function | Status | Notes |
|---|:---:|---|
| coreboot boot / EDK2 payload | ✅ | Stable reference |
| coreboot splash logo | ✅ | EDK2 boot screen |
| ESC boot menu | ✅ | EDK2 |
| UEFI Shell | ✅ | Firmware environment |
| Graphical firmware setup | ✅ | EDK2 |
| USB live boot | ✅ | Previously tested Ubuntu Live |
| Pre-boot USB keyboard | ✅ | Firmware input |
| Secure Boot setting persistence | ✅ | SMMSTORE |
| iPXE network boot | ✅ | Owner-confirmed |
| CardBus 64 MiB prefetchable window | ⚠️ | Historical Linux allocation warning also seen with OEM BIOS; tested cards work |

## Test scope

Other NEC models, board revisions, panel SKUs, memory options and untested WLAN cards are not covered. TPM measured boot and individual TPM command tests are not separately documented. Individual port speeds, device models and OS-specific logs are not included for every test. Earlier results and failed approaches are preserved in the [historical test matrix](https://github.com/explit28/NEC-VX2-Coreboot/blob/31215e6668f20976f60a26c9421431d1f3354091/docs/test-matrix.md) and [Problems and solutions](PROBLEMS-AND-SOLUTIONS.md).
