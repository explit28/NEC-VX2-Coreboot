**Windows software 0.2.0 PREVIEW** for the NEC VersaPro VX-2. Firmware 26.09-969 remains LATEST STABLE. No firmware update is required.

### NEC VX-2 Battery Information

The native Windows window and dynamic tray icon show battery percentage, charging/discharging state and AC adapter status. Battery-class readings include design, full-charge and remaining capacity; estimated capacity health and wear; and cycle count, voltage and temperature when reported. Runtime is shown only when the discharging battery provides a usable estimate. Readings refresh automatically and are strictly read-only. Startup with Windows is optional.

### NEC VX-2 ECO Key

The native Windows application listens to the internal NCT0011 keyboard for the extended E0 17 scan from the physical ECO button. Press/release tracking suppresses duplicates and key repeats. When both standard schemes exist, a press from Power Saver selects Balanced; a press from Balanced or another readable plan selects Power Saver. The tray icon follows the actual active Windows plan, including changes made elsewhere. Startup with Windows is optional.

### Install or run portable

Use **ExPLIT-VX2-Windows-x64-0.2.0-Setup.exe** for a graphical per-user installation; select Battery Information, ECO Key, or both. Remove through Windows Settings > Apps after exiting the applications. Alternatively, extract **ExPLIT-VX2-Windows-x64-0.2.0.zip** and run the EXEs directly. Individual EXEs and **SHA256SUMS.txt** are also supplied. Normal installation requires neither PowerShell scripts nor proprietary NEC drivers. The installer and executables are unsigned.

### Validation

The owner confirmed version 0.1.1 on the physical NEC VersaPro VX-2 under Windows 11. For 0.2.0 the reproducible builds and automated tests passed. GUI smoke tests, battery-only, ECO-only and combined installation tests, and uninstall tests passed **under Wine**, including preservation of an unrelated user file. **Physical Windows 11 acceptance of 0.2.0 remains pending.** No simulated screenshots are presented as Windows screenshots.

[Source, installation and removal instructions](https://github.com/explit28/NEC-VX2-Coreboot/tree/windows-v0.2.0/software/windows) · [Hardware acceptance procedure](https://github.com/explit28/NEC-VX2-Coreboot/blob/windows-v0.2.0/software/windows/ACCEPTANCE.md) · [Previous hardware-tested 0.1.1 CLI release](https://github.com/explit28/NEC-VX2-Coreboot/releases/tag/windows-v0.1.1)
