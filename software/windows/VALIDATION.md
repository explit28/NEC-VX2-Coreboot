# 0.2.2 validation

**Hardware baseline:** the owner confirmed that 0.2.1 works on the physical NEC VersaPro VX-2 under Windows 11. Version 0.2.2 has not been accepted on that machine. No native Windows 11 desktop was available for this build.

| Test environment | Result and limits |
|---|---|
| Linux C fixtures | Checked NCT0011 path matching, E0 17 make, release and repeats, battery measurements, and the one-time Balanced startup exception versus the steady-state three-mode cycle. |
| Simulated OS providers (x64 test programs under Wine) | The real ECO dispatch, view and preference transaction were exercised with controlled OS responses. Four presses from Balanced selected efficiency, Balanced, performance and efficiency; repeats during a hold generated one request. Tests covered different AC/DC selections, an external change, an effective Energy Saver override while the configured selection stayed independent, explicit app choices, denied and unsupported writes, readback mismatch, rollback, and a missing native backend. Three icon IDs follow the three observed modes. |
| Simulated traditional schemes | Tested all eight present/missing combinations, assigned GUIDs, custom schemes, idempotence, activation verification and restoration, failed provisioning, and Modern Standby restrictions. These are not actual hardware power policy measurements. |
| Wine GUI | The apps launched, minimized/closed to tray, handled duplicate launch and sign-in preferences, and stayed responsive after synthetic resume and Explorer-restart messages. Wine cannot validate Explorer icon geometry, Windows 11 Settings, native overlay policy or a physical key press. |
| Wine installer | The original 0.2.1 Setup (SHA-256 6e1d171cc03764c3a510f20ac0c1bc28c350061e8a6b30e65dd4c5305b343bbd) was used for upgrades. The installer suite exercised clean installation, battery-only/ECO-only/both upgrades, running-client shutdown/restart, disabled handling and mixed startup choices, component changes, reinstall, downgrade refusal, unrelated files, uninstall and recovery after an injected failure. |
| Build verification | Unsigned native x64 GUI binaries. Compare the four artifacts and their checksum manifest with a separate build from the same committed source and toolchain. |

**Settings synchronization result:** preference reads, writes, error handling and external-change processing passed simulation. They do not prove that the Settings selector moves on a specific Windows build or that the documented exports are present there. Confirm both directions, AC/DC, effective overrides, real resume/Explorer restart and all four physical presses with the [hardware acceptance procedure](ACCEPTANCE.md) before promotion.
