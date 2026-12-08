# Windows Power Manager & Battery Gauge 0.3.1

The ECO leaf now requires Windows to report actual Energy Saver On. Best Power Efficiency and the Power Saver plan alone never qualify. Power Manager keeps the approved GUI and three-stage ECO key interface, monitors actual saver changes, and offers read-only `--diagnose` and optional `--switch --log` snapshots.

On battery the ECO request tries a documented temporary automatic activation threshold, checks the real state, and restores the previous policy after a failed request or when leaving ECO. This is experimental, not a public API for the manual Quick Settings toggle. On AC or if Windows keeps an automatic/policy saver enabled, use Quick Settings where permitted. No brightness or CPU frequency controls are written.

Use the per-user x64 Setup to upgrade 0.3.0 in place or extract the portable ZIP. Battery Gauge remains read-only. The binaries are unsigned. Physical Windows 11 acceptance, including manual-versus-key dimming and workload comparison, is pending. See [the comparison procedure](https://github.com/explit28/NEC-VX2-Coreboot/blob/windows-v0.3.1/software/windows/ENERGY-SAVER.md).
