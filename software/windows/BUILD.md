# Build on Linux

Use x86-64 MinGW-w64 GCC, windres and binutils; wixl and msitools (0.103); Python 3 with olefile; Bash and coreutils. Only Windows system DLLs are needed on the target. Run from software/windows or the unpacked source directory:

```sh
out="$PWD/out"
scripts/build.sh "$out"
scripts/build-setup.sh "$out"
python3 scripts/package.py "$out"
(cd "$out" && sha256sum -c SHA256SUMS.txt)
```

WINCC and WINDRES can select prefixed tools. The checked-in original multi-size ICO assets are used directly. Regenerating them is optional: run `python3 resources/icons/generate.py` with Pillow. A fixed compiler, libraries and packagers are needed for identical bytes. The build disables PE timestamps, normalizes unsigned MSI package metadata and uses fixed ZIP metadata. Windows Installer ProductCode remains stable across this minor upgrade; never publish different final bits as a replacement for an accepted release of the same version.

## Tests

```sh
cc -std=c11 -Wall -Wextra -Werror tests/logic.c -o "$out/logic" && "$out/logic"
cc -std=c11 -Wall -Wextra -Werror tests/policy.c -o "$out/policy" && "$out/policy"
scripts/build-tests.sh "$out"
```

On a **disposable Windows 11 user profile**, put the test executables beside the two apps and Setup. Run `windows-smoke.exe --disposable-session` in an interactive Explorer session, then `installer-smoke.exe --disposable-session`. The first dispatches tray activation, close, startup, duplicate launch, synthetic resume and TaskbarCreated messages, and exits both apps. The second drives the real installer dialog for battery only, ECO only and both, with/without startup; verifies MSI state, files and shortcuts; then uses Windows Installer uninstall and checks an unrelated file survives. These are test programs, not dependencies; they refuse to run without the explicit disposable-session switch. ECO startup can now provision and briefly activate real plans. Use only a disposable system for GUI/installer tests. Run eco-cycle.exe for simulated end-to-end ECO dispatch, modes.exe for native AC/DC provider fixtures and provision.exe for simulated power-provider failures. To exercise upgrades, place the published 0.3.0 Setup beside 0.3.1 and run installer-smoke.exe --disposable-session --upgrade. The tests do not synthesize a physical ECO key, perform a real suspend, or restart Explorer. See [physical acceptance](ACCEPTANCE.md) for those checks.

For the destructive rollback test, build a **test-only** setup beside the release files with `scripts/build-rollback-fixture.sh "$out/installer/vx2.msi" "$out"`. In a separate empty disposable profile run `installer-smoke.exe --disposable-session --rollback`. It installs the original 0.3.0, drives a copy of Setup whose MSI deliberately aborts after InstallExecute, and verifies that a previous-version app can run from the rolled-back installation or the recovery folder. Never publish the injected fixture.

Run gauge.exe for simulated battery states, GDI fill/colors and work-area placement on 96/192 DPI. The fixture draws to a bitmap and does not validate native Explorer layout.

For 0.3.1, run energy.exe and eco-cycle.exe to test threshold rollback and actual-status versus configured-mode handling against isolated providers. Run vx2-eco.exe --diagnose without closing the normal GUI to capture its active backend. Follow ENERGY-SAVER.md for the Windows 11 comparison.
