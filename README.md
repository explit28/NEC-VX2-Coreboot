# NEC VersaPro VX-2 — coreboot 26.09-969 stable

ExPLIT’s coreboot port for the NEC VersaPro VX-2 / Compal LA-C423P was hardware-tested under Linux and Windows on **2026-12-07**. Intel UHD 620 graphics use native libgfxinit and the NEC VBT, without a Legacy VBIOS or proprietary GOP.

The NEC Realtek ALC293 initialization restores headphone detection, automatic speaker/headphone switching and internal microphone capture. EC and ACPI support provide battery and AC adapter reporting, charging LED operation and suspend/resume. The optional HS07 webcam retrofit, CardBus and 16-bit PCMCIA remain supported.

**HDMI audio works under Linux and Windows; HDMI video remains unresolved.** The latest Linux test did not detect the external display. Earlier tests read its EDID but produced no picture. See the [hardware matrix](Documentation/HARDWARE-COMPATIBILITY.md) for the full test record. The external microphone works on both systems. The physical ECO button produces extended keyboard scan `E0 17`. The firmware restores NEC keyboard ID `NCT0011`; [Linux can bind the key to a power profile](Documentation/ECO.md). The original Windows 10 ECO Mode Setting Tool and NEC battery diagnostics do not work under Windows 11.

The [CardBus](https://review.coreboot.org/c/coreboot/+/97774/5) and [mainboard](https://review.coreboot.org/c/coreboot/+/97759/9) changes are under review. **26.09-969 is LATEST STABLE**, replacing 26.09-981. The version number is lower because the same upstream history now carries three consolidated local commits. The [release identities](BUILD-VERSION.md) distinguish the tested ROM from the earlier diagnostic build with the same version.

- [Release notes](Documentation/RELEASE-NOTES.md) and [bring-up history](Documentation/PROBLEMS-AND-SOLUTIONS.md)
- [Build guide](Documentation/BUILD.md), [969 configuration](configs/NEC-VX2-26.09-969.config) and [local OEM inputs](Documentation/BLOB-EXTRACTION.md)
- [Source comparison and package exclusions](reference/source-series-validation.md) and [stable ROM checksum](reference/ROM-SHA256.txt)
- [Project photographs and boot screenshots](docs/images/)

Firmware images are not distributed. The public patches require two local source inputs before building.
