# 0.3.1 validation and acceptance limits

**Hardware baseline:** the owner confirmed 0.3.0 works on the VX-2, approved the graphical design, and reported that its ECO selection did not produce the same effects as Quick Settings. There is no native Windows 11 or physical VX-2 result for 0.3.1 here.

| Environment | Test and interpretation |
|---|---|
| Host C fixtures | NCT0011 / E0 17 make, break, repeat suppression, existing battery calculations, gauge boundaries and mode cycle. |
| Simulated Windows providers, x64 programs run under Wine | The production threshold transaction was exercised with separate actual status and policy values. Includes no immediate activation, timeout and restoration, actual On, manual Off, AC reconnection, externally edited threshold, changed base scheme, interrupted recovery, denied writes, critical battery and saver already On. Selecting an efficiency preference without an On reading must not draw the ECO leaf. Unknown status stays unknown. Mode fixtures retain native AC/DC preference, effective override and legacy scheme coverage. |
| GUI and diagnostics under Wine | GDI rendering and presentation smoke tests; synthetic shell and power messages. The read-only diagnostic reported an emulated Windows build, separate source/status, unsupported configured/effective mode APIs and missing panel brightness. First diagnostic run exposed an unimplemented Wine permission check: the diagnostic no longer invokes the write-access check. Real writes still check policy. Wine does not implement a Windows 11 Quick Settings test. |
| Installer under Wine | Graphical setup tests use the published 0.3.0 installer (SHA-256 8e1933cede7788949a633da1ae9436d444c4dcced7ce8740702f9a745bc7e754) and disposable profiles. They check battery-only, ECO-only and combined features, running clients, preserved startup/handling choices, reinstall, downgrade, uninstall and unrelated files. |
| Physical comparison A–D | **Not performed.** Quick Settings switch equivalence, actual dimming, CPU frequency under matched workload, battery discharge watts, latency, source transitions, suspend, and AC limitations require the owner's [comparison procedure](ENERGY-SAVER.md#side-by-side-capture). |

A changed profile, successful policy API call, simulated state transition or Wine CPU reading does not establish hardware acceptance. Capture the actual native On/Off state on the target machine before concluding the reported issue is fixed.
