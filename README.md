# NEC VersaPro VX-2 — Coreboot & Software

Open-source firmware, hardware documentation and English-language operating-system utilities by ExPLIT.

**Coreboot 26.09-974 STABLE** · Linux and Windows hardware tested · [Windows software: 0.3.1 PREVIEW](#windows-11-software)

<p align="center">
  <img src="docs/images/NEC_VersaPro_VX-2_Coreboot.jpg" width="48%" alt="NEC VersaPro VX-2 coreboot startup">
  <img src="docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg" width="48%" alt="NEC VersaPro VX-2 EDK2 Boot Manager">
</p>

*Original project photographs — coreboot startup and EDK2 Boot Manager.*

[Stable firmware](#stable-firmware) · [Model variants](#model-variants) · [Windows software](#windows-11-software) · [Hardware compatibility](Documentation/HARDWARE-COMPATIBILITY.md) · [Build guide](Documentation/BUILD.md)

## Stable firmware

ExPLIT’s coreboot port for the NEC VersaPro VX-2 / Compal LA-C423P was hardware-tested under Linux and Windows on **2026-12-08**. Intel UHD 620 graphics use native libgfxinit and the NEC VBT, without a Legacy VBIOS or proprietary GOP.

The NEC Realtek ALC293 initialization restores headphone detection, automatic speaker/headphone switching and internal microphone capture. EC and ACPI support provide battery and AC adapter reporting, charging LED operation and suspend/resume. The optional HS07 webcam retrofit remains supported. CardBus and 16-bit PCMCIA work under Windows; all tested cards, including a USB 2.0 adapter with mouse and flash drive, work under Linux with `pci=realloc=on intel_iommu=off`. The latter disables Intel DMA remapping and reduces DMA protection; it is a temporary workaround.

**HDMI audio works under Linux and Windows; HDMI video remains unresolved.** The latest Linux test did not detect the external display. Earlier tests read its EDID but produced no picture. See the [hardware matrix](Documentation/HARDWARE-COMPATIBILITY.md) for the full test record. The external microphone works on both systems. The physical ECO button produces extended keyboard scan `E0 17`. The firmware restores NEC keyboard ID `NCT0011`; [Linux can bind the key to a power profile](Documentation/ECO.md). The original Windows 10 ECO Mode Setting Tool and NEC battery diagnostics do not work under Windows 11.

The three dependent changes were uploaded to Gerrit on 2026-12-08: [Allocator #97996](https://review.coreboot.org/c/coreboot/+/97996) → [CardBus #97774](https://review.coreboot.org/c/coreboot/+/97774) → [NEC mainboard #97759](https://review.coreboot.org/c/coreboot/+/97759). **26.09-974 is LATEST STABLE**, replacing 26.09-969, which remains a recovery release. Review and CI approval are not yet established for the new revisions. See [release identities](BUILD-VERSION.md) and [CardBus Linux diagnostics](Documentation/PROBLEMS-AND-SOLUTIONS.md#cardbus-linux-diagnostics).

- [Release notes](Documentation/RELEASE-NOTES.md) and [bring-up history](Documentation/PROBLEMS-AND-SOLUTIONS.md)
- [Build guide and source availability](Documentation/BUILD.md), [unchanged 969 build configuration](configs/NEC-VX2-26.09-969.config) and [local OEM inputs](Documentation/BLOB-EXTRACTION.md)
- [Source comparison and package exclusions](reference/source-series-validation.md) and [stable ROM checksum](reference/ROM-SHA256.txt)
- [Project photographs and boot screenshots](docs/images/)

Firmware images are not distributed. The bundled reproducible source package remains the 969 snapshot; the updated 974 review series is linked above. The public patches require two local source inputs before building. For compatible updates, see [UEFI settings preservation](Documentation/BUILD.md#preserving-uefi-settings-during-updates).

## Model variants

The NEC VersaPro VX-2 series includes compact keyboards without a numeric keypad and full-size keyboards with a numeric keypad. The compact-keyboard project device has been hardware-tested with coreboot. Compatibility with other variants has not been established. Reference photographs of other configurations do not imply firmware compatibility.

| Compact keyboard — without numeric keypad | Full-size keyboard — with numeric keypad |
| :---: | :---: |
| <img src="docs/images/VersaPro_VX-2_Short_KB.png" width="420" alt="NEC VersaPro VX-2 compact Japanese keyboard without numeric keypad"> | <img src="docs/images/VersaPro_VX-2_Long_KB.png" width="420" alt="NEC VersaPro VX-2 full-size Japanese keyboard with numeric keypad"> |
| Reference photograph of the tested keyboard variant | Reference photograph; coreboot compatibility not yet verified |

*Both keyboard photographs are illustrative reference images supplied for this project.*

## Windows 11 software

**Windows software: 0.3.1 PREVIEW** · **Firmware: 26.09-974 STABLE**. These independent x64 taskbar and tray applications run on Windows 11 without proprietary NEC drivers or a firmware update.

**[Download the graphical x64 installer (recommended)](https://github.com/explit28/NEC-VX2-Coreboot/releases/download/windows-v0.3.1/ExPLIT-VX2-Windows-x64-0.3.1-Setup.exe)** — choose either application or both for the current user. Setup upgrades the installed copy in place, preserves component and sign-in choices, and reopens running apps. No PowerShell is required. For installation-free use, [download the portable x64 ZIP](https://github.com/explit28/NEC-VX2-Coreboot/releases/download/windows-v0.3.1/ExPLIT-VX2-Windows-x64-0.3.1.zip).

| Application | Individual download | Function |
| --- | --- | --- |
| NEC VX-2 Battery Gauge | [vx2-battery.exe](https://github.com/explit28/NEC-VX2-Coreboot/releases/download/windows-v0.3.1/vx2-battery.exe) | Horizontal charge gauge with percentage, pack health and available battery-side watts and current. Choose taskbar, tray, both, or add an independent gauge beside the taskbar. |
| NEC VX-2 Power Manager | [vx2-eco.exe](https://github.com/explit28/NEC-VX2-Coreboot/releases/download/windows-v0.3.1/vx2-eco.exe) | Distinguishes actual Energy Saver from the configured power mode. ECO tries a reversible DC battery threshold; AC manual activation uses Quick Settings. Includes read-only comparison diagnostics. |

[SHA-256 checksums](https://github.com/explit28/NEC-VX2-Coreboot/releases/download/windows-v0.3.1/SHA256SUMS.txt) · [Complete release notes](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.3.1) · [Source and usage](software/windows/README.md) · [Hardware acceptance procedure](software/windows/ACCEPTANCE.md)

The owner confirmed [0.3.0 and its GUI](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.3.0). **Physical Windows 11 Energy Saver equivalence for 0.3.1 is pending.** See the [manual versus ECO test](software/windows/ENERGY-SAVER.md). See the [test results and limits](software/windows/VALIDATION.md). The installer and executables are unsigned. The owner confirmed [0.2.2 on the physical VX-2 under Windows 11](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.2.2) and [0.2.1 on the physical VX-2 under Windows 11](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.2.1). The [previous graphical 0.2.0 release](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.2.0) and the [previous hardware-tested 0.1.1 command-line release](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.1.1) remain available for the VX-2.

[Official NEC Windows 10 driver catalogue (Japanese)](https://search.smartupdate.jp/download/pc/module/sabun/win1064_versa_2018.htm) · [GitHub Releases](https://github.com/explit28/NEC-VX2-Coreboot/releases)

## Linux integration

See the [ECO integration guide](Documentation/ECO.md) for input mapping and power-profile switching.

## Hardware gallery

<img src="docs/images/vx2-nvme-installed.jpg" width="65%" alt="NVMe SSD installed in the project NEC VersaPro VX-2">

*Original project photograph — NVMe installation.*

[All project photographs](docs/images/)
