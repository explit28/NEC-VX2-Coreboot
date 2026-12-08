# NEC VX-2 Windows Tools 0.3.0

**Windows 11 x64 pre-release.** The owner confirmed 0.2.2 on the physical VX-2. Version 0.3.0 retains its battery interface, keyboard filter and per-user installer, and adds a taskbar battery gauge and power mode indicator. Hardware acceptance of this version is pending. Developed by ExPLIT; independent of NEC.

## Install or run portable

* **Installer:** run ExPLIT-VX2-Windows-x64-0.3.0-Setup.exe. Select Battery Gauge, Power Manager, or both. Start at sign-in is off unless selected. The x64 graphical setup embeds a standard x64 Windows Installer package. It installs for the current user under Local AppData > ExPLIT > VX-2 Windows Tools, with Start Menu shortcuts. No PowerShell, service or third-party runtime is required. Setup upgrades the installed version in place and reopens previously running apps. Exit any separate portable listener first.
* **Portable:** extract the entire 0.3.0 ZIP to a folder you own. Double-click vx2-battery.exe or vx2-eco.exe. No console opens. They show their window initially; choose your presentation from View.
* **Signing:** installer and apps are unsigned. Compare SHA-256 with the separate delivery manifest. Honor your normal Windows and organization software policies. No change to Defender, SmartScreen, Secure Boot, execution policy or driver-signature settings is needed.
* **Removal:** choose Exit in each app. Use Settings > Apps > Installed apps > ExPLIT NEC VX-2 Windows Tools > Uninstall. MSI removes the selected files and project shortcuts, not arbitrary files in the install directory. Rerun Setup to change components. For portable use, turn off Start with Windows before moving/removing the folder. A portable copy and an installed copy should not both be set to start at sign-in. The installer does not remove the separate 0.1.1 package; fallback provisioning briefly tests activation and restores the original plan.

## Use

Left-click an icon to open the window. Right-click for actions, About, startup or Exit. Choose **View → Taskbar**, **System tray**, or **Taskbar and system tray** (default). Close minimizes to the taskbar when enabled. Select **Extended gauge beside taskbar** for a wider horizontal indicator; move the details window to choose its monitor. A second launch opens the existing instance. The windows use DPI-aware native controls, system high-contrast colors and light/dark content and title bar where Windows supports them. Windows controls/menus and notifications follow OS settings.

**Battery Gauge.** The battery icon shows approximate charge with an AC or discharge mark where known. Hover for percentage and live status. The window provides per-pack readings and a charge bar; if multiple system batteries are present the tray represents the first readable pack, not their sum. The app refreshes on Windows power notifications, resume, a ten-second timer, and manual Refresh. Capacity health is full charge divided by design capacity; wear is derived capacity loss, not a manufacturer health diagnosis. Relative units are not mWh. No charge percentages are inferred without live remaining capacity and usable full capacity. Runtime appears only for a discharging pack with a positive, non-unknown class-driver time estimate. Pack temperature, voltage and cycles are shown only if reported. The horizontal gauge shows percentage and state over proportional fill (red below 10%, orange below 30%, yellow below 50%, light green below 75%, then green). Identity, directional watts and derived current appear only when supported. See [telemetry limits](TELEMETRY.md) and [taskbar design](TASKBAR.md). No writes, calibration or charge-limit controls.

**Power Manager.** Starting in Balanced, press the physical ECO button four times: **Best Power Efficiency → Balanced → Best Performance → Best Power Efficiency**. A held button counts once. After startup the cycle follows the current OS selection, including changes made in Settings. In the window or tray menu choose any of the three modes directly. The tray menu marks the configured selection for the current power source.

Use **Application > Open Power & battery settings** to compare the app with Windows. The window shows AC and DC preferences separately, the current source, effective mode (when reported), and the backend. ECO normally sets both preferences. Energy Saver and other Windows overrides can change effective behavior without changing the configured preference. On older or restricted systems the app identifies its traditional power scheme fallback. See [integration and upgrade details](PROVISIONING.md).

## Diagnostics

Run from a terminal. For ECO diagnostics, first Exit the tray listener. No arguments now open the GUI; --tray starts minimized or hidden according to presentation. --report replaces the old no-argument console snapshot. The 0.1.1 arbitrary plan-pair behavior has deliberately been retired.

```powershell
.\vx2-battery.exe --report | Out-Host
.\vx2-eco.exe --observe | Out-Host
.\vx2-eco.exe --switch | Out-Host
.\vx2-eco.exe --version | Out-Host
```

Ctrl+C stops an interactive diagnostic listener. GUI-subsystem executables may return control immediately in some shells; a pipeline waits and captures output. Use --help for all switches.

See [physical acceptance](ACCEPTANCE.md), [build and test instructions](BUILD.md), [compatibility matrix](compatibility/MATRIX.md), and [English localization guide](localization/README.md). The code and acknowledgments are under licenses/. No proprietary NEC software is included.
