**Windows 11 x64 preview. Firmware 26.09-969 remains STABLE.**

ECO Key now automatically finds, provisions and activation-tests Balanced and Power Saver when installed or launched, without manual commands. It restores the original plan after testing, honors localized and assigned GUIDs, and offers **Repair power schemes**. A Balanced-derived processor-efficiency plan is tried where supported. If Windows policy or hardware rejects a switch, ECO reports failure. Battery Information remains read-only.

Run the graphical Setup over 0.2.0. Setup retains per-user installation, selected components and startup choices; it gracefully closes and reopens the installed tray apps. Battery-only installations do not provision schemes. Portable users can exit both apps and extract the ZIP over the previous folder.

The installer and executables are unsigned. Simulations and Wine tests do not establish physical Windows 11 compatibility. Native hardware acceptance is pending. See [validation](https://github.com/explit28/NEC-VX2-Coreboot/blob/windows-v0.2.1/software/windows/VALIDATION.md), [provisioning and upgrade details](https://github.com/explit28/NEC-VX2-Coreboot/blob/windows-v0.2.1/software/windows/PROVISIONING.md), and the [acceptance procedure](https://github.com/explit28/NEC-VX2-Coreboot/blob/windows-v0.2.1/software/windows/ACCEPTANCE.md).
