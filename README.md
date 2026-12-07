# NEC VersaPro VX-2 — Coreboot & Software

Open-source firmware, hardware documentation and English-language operating-system utilities by ExPLIT.

**Coreboot 26.09-969 STABLE** · Linux and Windows hardware tested · [Windows utilities 0.1.1 preview available](#windows-11-software)

<p align="center">
  <img src="docs/images/NEC_VersaPro_VX-2_Coreboot.jpg" width="48%" alt="NEC VersaPro VX-2 coreboot startup">
  <img src="docs/images/NEC_VersaPro_VX-2_Coreboot_Bootmanager.jpg" width="48%" alt="NEC VersaPro VX-2 EDK2 Boot Manager">
</p>

*Original project photographs — coreboot startup and EDK2 Boot Manager.*

[Stable firmware](#stable-firmware) · [Model variants](#model-variants) · [Windows software](#windows-11-software) · [Hardware compatibility](Documentation/HARDWARE-COMPATIBILITY.md) · [Build guide](Documentation/BUILD.md)

## Stable firmware

ExPLIT’s coreboot port for the NEC VersaPro VX-2 / Compal LA-C423P was hardware-tested under Linux and Windows on **2026-12-07**. Intel UHD 620 graphics use native libgfxinit and the NEC VBT, without a Legacy VBIOS or proprietary GOP.

The NEC Realtek ALC293 initialization restores headphone detection, automatic speaker/headphone switching and internal microphone capture. EC and ACPI support provide battery and AC adapter reporting, charging LED operation and suspend/resume. The optional HS07 webcam retrofit, CardBus and 16-bit PCMCIA remain supported.

**HDMI audio works under Linux and Windows; HDMI video remains unresolved.** The latest Linux test did not detect the external display. Earlier tests read its EDID but produced no picture. See the [hardware matrix](Documentation/HARDWARE-COMPATIBILITY.md) for the full test record. The external microphone works on both systems. The physical ECO button produces extended keyboard scan `E0 17`. The firmware restores NEC keyboard ID `NCT0011`; [Linux can bind the key to a power profile](Documentation/ECO.md). The original Windows 10 ECO Mode Setting Tool and NEC battery diagnostics do not work under Windows 11.

The [CardBus](https://review.coreboot.org/c/coreboot/+/97774/5) and [mainboard](https://review.coreboot.org/c/coreboot/+/97759/9) changes are under review. **26.09-969 is LATEST STABLE**, replacing 26.09-981. The version number is lower because the same upstream history now carries three consolidated local commits. The [release identities](BUILD-VERSION.md) distinguish the tested ROM from the earlier diagnostic build with the same version.

- [Release notes](Documentation/RELEASE-NOTES.md) and [bring-up history](Documentation/PROBLEMS-AND-SOLUTIONS.md)
- [Build guide](Documentation/BUILD.md), [969 configuration](configs/NEC-VX2-26.09-969.config) and [local OEM inputs](Documentation/BLOB-EXTRACTION.md)
- [Source comparison and package exclusions](reference/source-series-validation.md) and [stable ROM checksum](reference/ROM-SHA256.txt)
- [Project photographs and boot screenshots](docs/images/)

Firmware images are not distributed. The public patches require two local source inputs before building.

## Model variants

The NEC VersaPro VX-2 series includes compact keyboards without a numeric keypad and full-size keyboards with a numeric keypad. The compact-keyboard project device has been hardware-tested with coreboot. Compatibility with other variants has not been established. Reference photographs of other configurations do not imply firmware compatibility.

| Compact keyboard — without numeric keypad | Full-size keyboard — with numeric keypad |
| :---: | :---: |
| <img src="docs/images/VersaPro_VX-2_Short_KB.png" width="420" alt="NEC VersaPro VX-2 compact Japanese keyboard without numeric keypad"> | <img src="docs/images/VersaPro_VX-2_Long_KB.png" width="420" alt="NEC VersaPro VX-2 full-size Japanese keyboard with numeric keypad"> |
| Reference photograph of the tested keyboard variant | Reference photograph; coreboot compatibility not yet verified |

*Both keyboard photographs are illustrative reference images supplied for this project.*

## Windows 11 software

English-language portable x64 command-line utilities, version 0.1.1, are available as a public pre-release. Reproducible builds and automated tests passed; physical Windows 11 hardware acceptance remains pending.

**[Download ExPLIT VX-2 Windows x64 v0.1.1 (ZIP)](https://github.com/explit28/NEC-VX2-Coreboot/releases/download/windows-v0.1.1/ExPLIT-VX2-Windows-x64-0.1.1.zip)** — 1,362,254 bytes

[Release notes and downloads](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.1.1)

SHA-256: `0fdd0e4ca3c09d037e939456711c63c86ebd3d3491b5c58144f5009d92650e50`

The ZIP includes both utilities, source code, installation and removal instructions, and hardware acceptance procedures. Start ECO testing with `vx2-eco.exe --observe` before enabling power-plan switching.

| Utility | Purpose | Status |
| --- | --- | --- |
| NEC VX-2 ECO Key | Observe the ECO key event and optionally switch power plans | Hardware test pending |
| NEC VX-2 Battery Diagnostics | Read-only battery reporting via standard Windows interfaces | Hardware test pending |

Neither utility requires a proprietary NEC driver or background service. Neither currently includes a GUI or tray icon.

[Official NEC Windows 10 driver catalogue (Japanese)](https://search.smartupdate.jp/download/pc/module/sabun/win1064_versa_2018.htm) · [GitHub Releases](https://github.com/explit28/NEC-VX2-Coreboot/releases)

## Linux integration

See the [ECO integration guide](Documentation/ECO.md) for input mapping and power-profile switching.

## Hardware gallery

<img src="docs/images/vx2-nvme-installed.jpg" width="65%" alt="NVMe SSD installed in the project NEC VersaPro VX-2">

*Original project photograph — NVMe installation.*

[All project photographs](docs/images/)
