# NEC VX-2 Windows Tools 0.2.0

**Hardware-test candidate for Windows 11 x64.** The owner confirmed both 0.1.1 console applications on the NEC VersaPro VX-2, coreboot 26.09-969 STABLE. This candidate uses the same battery-class queries and NCT0011 keyboard input in two native Win32 tray applications. The new UI, installer and two-plan policy still need acceptance on the notebook. Developed by ExPLIT; independent of NEC.

## Install or run portable

* **Installer:** run ExPLIT-VX2-Windows-x64-0.2.0-Setup.exe. Select Battery Information, ECO Key, or both. Start at sign-in is off unless selected. The x64 graphical setup embeds a standard x64 Windows Installer package. It installs for the current user under Local AppData > ExPLIT > VX-2 Windows Tools, with Start Menu shortcuts. No PowerShell, service or third-party runtime is required. Exit any older ECO listener first; the two versions must not handle the same key together.
* **Portable:** extract the entire 0.2.0 ZIP to a folder you own. Double-click vx2-battery.exe or vx2-eco.exe. No console opens. They show their window initially; use the notification area (including its overflow) afterward.
* **Signing:** installer and apps are unsigned. Compare SHA-256 with the separate delivery manifest. Honor your normal Windows and organization software policies. No change to Defender, SmartScreen, Secure Boot, execution policy or driver-signature settings is needed.
* **Removal:** choose Exit in each app. Use Settings > Apps > Installed apps > ExPLIT NEC VX-2 Windows Tools > Uninstall. MSI removes the selected files and project shortcuts, not arbitrary files in the install directory. To change components, uninstall then rerun Setup. For portable use, turn off Start with Windows before moving/removing the folder. A portable copy and an installed copy should not both be set to start at sign-in. The installer does not remove the separate 0.1.1 package or change the active power plan.

## Use

Left-click an icon to open the window. Right-click for actions, About, startup or Exit. Closing or minimizing the window normally leaves the app in the tray. A second launch opens the existing instance. The windows use DPI-aware native controls, system high-contrast colors and light/dark content and title bar where Windows supports them. Windows controls/menus and notifications follow OS settings.

**Battery Information.** The battery icon shows approximate charge with an AC or discharge mark where known. Hover for percentage and live status. The window provides per-pack readings and a charge bar; if multiple system batteries are present the tray represents the first readable pack, not their sum. The app refreshes on Windows power notifications, resume, a ten-second timer, and manual Refresh. Capacity health is full charge divided by design capacity; wear is derived capacity loss, not a manufacturer health diagnosis. Relative units are not mWh. No charge percentages are inferred without live remaining capacity and usable full capacity. Runtime appears only for a discharging pack with a positive, non-unknown class-driver time estimate. Pack temperature, voltage and cycles are shown only if reported. No writes, calibration or charge-limit controls.

**ECO Key.** The keyboard filter accepts only the internal ACPI NCT0011 device's extended E0 17 make/break. A hold counts once. The app reads the actual active GUID on each press. From Power Saver it selects Balanced; from any other readable plan it selects Power Saver. Both standard schemes must exist. Successful changes are read back before notification. External selections appear through power notifications or at the next poll; a third plan has a neutral icon. Handling can be disabled for this session without disabling manual selection. Windows may suppress notification banners.

| Standard scheme | Exact GUID |
|---|---|
| Balanced | 381b4222-f694-41f0-9685-ff5bb260df2e |
| Power Saver | a1841308-3541-4fab-bc81-f71556f20b4a |

**If Power Saver is missing:** run `powercfg /list`. Some Modern Standby devices or organization policies expose only Balanced. The apps never create, reset or delete plans. If your system and administrator allow it, export the **standard Power Saver** from a trusted compatible system that lists it, then explicitly import that file under the required, currently unused GUID. On the source: `powercfg /export "C:\Transfer\PowerSaver.pow" a1841308-3541-4fab-bc81-f71556f20b4a`. On the target: `powercfg /import "C:\Transfer\PowerSaver.pow" a1841308-3541-4fab-bc81-f71556f20b4a`. Use an existing transfer folder; import may require administrator privileges. Verify with `powercfg /list` and Refresh. If unavailable or denied, leave switching disabled. A different GUID with the same display name, or a Windows power-mode overlay, is not the required scheme.

## Diagnostics

Run from a terminal. For ECO diagnostics, first Exit the tray listener. No arguments now open the GUI; --tray starts hidden. --report replaces the old no-argument console snapshot. The 0.1.1 arbitrary plan-pair behavior has deliberately been retired.

```powershell
.\vx2-battery.exe --report | Out-Host
.\vx2-eco.exe --observe | Out-Host
.\vx2-eco.exe --switch | Out-Host
.\vx2-eco.exe --version | Out-Host
```

Ctrl+C stops an interactive diagnostic listener. GUI-subsystem executables may return control immediately in some shells; a pipeline waits and captures output. Use --help for all switches.

See [physical acceptance](ACCEPTANCE.md), [build and test instructions](BUILD.md), [compatibility matrix](compatibility/MATRIX.md), and [English localization guide](localization/README.md). The code and acknowledgments are under licenses/. No proprietary NEC software is included.
