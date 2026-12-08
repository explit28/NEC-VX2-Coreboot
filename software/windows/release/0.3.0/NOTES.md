# Windows Power Manager & Battery Gauge 0.3.0

Choose **View → Taskbar**, **System tray** or **Taskbar and system tray**. For a wide percentage gauge or power-mode label, turn on **Extended gauge beside taskbar**. Click the independent gauge to open details. The native button uses Explorer's supported overlay/progress interfaces; the wide widget does not embed in Explorer.

- **NEC VX-2 Battery Gauge** shows a proportional five-color charge gauge, AC and charge status, pack properties, health and available electrical measurements. Battery charging/discharge power and derived current require valid absolute measurements. It is read-only.
- **NEC VX-2 Power Manager** keeps the hardware-tested NCT0011 / E0 17 input and three-mode Windows backend. Its indicator follows the observed selection. See interval CPU utilization and a Windows-reported processor frequency in details. No verified fan RPM, CPU temperature or adapter wattage is available from this platform interface.
- **Install:** run the combined x64 Setup for either or both applications, or unpack the portable ZIP. Setup retains the existing per-user installation, component choices, sign-in settings and power configuration, and restarts installed clients that were running. No PowerShell scripts, drivers or firmware update required.

Unsigned pre-release. The owner confirmed 0.2.2 on the physical Windows 11 VX-2. The 0.3.0 acceptance procedure includes real Explorer, taskbar auto-hide, multiple monitors, suspend/resume and comparison with actual battery and power readings; hardware acceptance is pending.
