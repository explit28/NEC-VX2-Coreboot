# Windows Utilities 0.3.0 validation

**Physical baseline:** the project owner confirmed 0.2.2 on Windows 11 on the NEC VX-2. Version 0.3.0 is a hardware-test candidate. No native Windows 11 session or physical VX-2 was available for this build.

| Evidence | Result and limits |
|---|---|
| Linux C tests | Keyboard matching, make/release and repeat filtering; battery validity/units, all five color bands and exact boundaries; absolute rate validity; configured-state three-mode sequence. |
| Simulated battery and GDI (x64 under Wine) | Exercised live charging, discharging, AC removal, full and unavailable states. Read back actual drawn pixels for unknown, 0, 9, 10, 29, 30, 49, 50, 74, 75 and 100% at 96 and 192 DPI on light and dark surfaces. Negative-coordinate monitor and auto-hide inset geometry tested using fixtures. No battery hardware attached. |
| Power-provider fixtures (Wine) | Three mode/icon states, AC/DC and external changes, effective override, partial-write recovery, missing APIs, fallback provisioning and duplicate suppression. These tests do not simulate Explorer or press a physical key. |
| Wine GUI | Exercised taskbar-capable and tool-window styles, independent widget show/hide, tray interaction, startup shortcuts, duplicate launch, synthetic theme/display, resume and shell-restart messages, and explicit Exit. Wine lacks native Explorer icon geometry. A first concurrent test reached a five-second exit timeout; the repeat with a longer Wine-only wait reached both clean exits. |
| Wine installer | Used the original 0.2.2 Setup (SHA-256 c69d88a61f86ce93af535f98a2c7b8e675311045b4b28631e897cfafdb5ab635). Clean installations and in-place upgrades exercised Battery only, Power only and both, running-client shutdown/restart, preserved mixed startup and ECO handling, reinstall, component changes, downgrade refusal, unrelated files and uninstall. In the injected failure test Wine did not confirm MSI rollback; the preserved 0.2.2 recovery executable launched. |
| Actual hardware telemetry and shell | No measured fan RPM, adapter wattage, CPU package temperature, or wall power. An unavailable field is not a zero. Mixed-DPI monitors, real Explorer restart/auto-hide, high contrast, suspend, native Settings synchronization and battery readings still require the [acceptance procedure](ACCEPTANCE.md). |

The ZIP contains no screenshot purporting to be from Windows. Read [taskbar integration](TASKBAR.md) and [hardware evidence](TELEMETRY.md) for design limits. The applications and installer are unsigned.
