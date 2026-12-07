# NEC VX-2 Windows Tools 0.2.2

**Windows 11 x64 pre-release.** The owner confirmed 0.2.1 on the physical VX-2. Version 0.2.2 retains its battery interface, keyboard filter and per-user installer, and adds native Windows Power Mode support. Hardware acceptance of this version is pending. Developed by ExPLIT; independent of NEC.

## Install or run portable

* **Installer:** run ExPLIT-VX2-Windows-x64-0.2.2-Setup.exe. Select Battery Information, ECO Key, or both. Start at sign-in is off unless selected. The x64 graphical setup embeds a standard x64 Windows Installer package. It installs for the current user under Local AppData > ExPLIT > VX-2 Windows Tools, with Start Menu shortcuts. No PowerShell, service or third-party runtime is required. Setup upgrades the installed version in place and reopens previously running apps. Exit any separate portable listener first.
* **Portable:** extract the entire 0.2.2 ZIP to a folder you own. Double-click vx2-battery.exe or vx2-eco.exe. No console opens. They show their window initially; use the notification area (including its overflow) afterward.
* **Signing:** installer and apps are unsigned. Compare SHA-256 with the separate delivery manifest. Honor your normal Windows and organization software policies. No change to Defender, SmartScreen, Secure Boot, execution policy or driver-signature settings is needed.
* **Removal:** choose Exit in each app. Use Settings > Apps > Installed apps > ExPLIT NEC VX-2 Windows Tools > Uninstall. MSI removes the selected files and project shortcuts, not arbitrary files in the install directory. Rerun Setup to change components. For portable use, turn off Start with Windows before moving/removing the folder. A portable copy and an installed copy should not both be set to start at sign-in. The installer does not remove the separate 0.1.1 package; fallback provisioning briefly tests activation and restores the original plan.

## Use

Left-click an icon to open the window. Right-click for actions, About, startup or Exit. Closing or minimizing the window normally leaves the app in the tray. A second launch opens the existing instance. The windows use DPI-aware native controls, system high-contrast colors and light/dark content and title bar where Windows supports them. Windows controls/menus and notifications follow OS settings.

**Battery Information.** The battery icon shows approximate charge with an AC or discharge mark where known. Hover for percentage and live status. The window provides per-pack readings and a charge bar; if multiple system batteries are present the tray represents the first readable pack, not their sum. The app refreshes on Windows power notifications, resume, a ten-second timer, and manual Refresh. Capacity health is full charge divided by design capacity; wear is derived capacity loss, not a manufacturer health diagnosis. Relative units are not mWh. No charge percentages are inferred without live remaining capacity and usable full capacity. Runtime appears only for a discharging pack with a positive, non-unknown class-driver time estimate. Pack temperature, voltage and cycles are shown only if reported. No writes, calibration or charge-limit controls.

**ECO Key.** Starting in Balanced, press the physical ECO button four times: **Best Power Efficiency → Balanced → Best Performance → Best Power Efficiency**. A held button counts once. After startup the cycle follows the current OS selection, including changes made in Settings. In the window or tray menu choose any of the three modes directly. The tray menu marks the configured selection for the current power source.

Use **Application > Open Power & battery settings** to compare the app with Windows. The window shows AC and DC preferences separately, the current source, effective mode (when reported), and the backend. ECO normally sets both preferences. Energy Saver and other Windows overrides can change effective behavior without changing the configured preference. On older or restricted systems the app identifies its traditional power scheme fallback. See [integration and upgrade details](PROVISIONING.md).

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
