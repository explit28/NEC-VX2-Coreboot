# Build on Linux

Use x86-64 MinGW-w64 GCC, windres and binutils; wixl and msitools (0.103); Python 3 with olefile; Bash and coreutils. Only Windows system DLLs are needed on the target. Run from software/windows or the unpacked source directory:

```sh
out="$PWD/out"
scripts/build.sh "$out"
scripts/build-setup.sh "$out"
python3 scripts/package.py "$out"
(cd "$out" && sha256sum -c SHA256SUMS.txt)
```

WINCC and WINDRES can select prefixed tools. The checked-in original multi-size ICO assets are used directly. Regenerating them is optional: run `python3 resources/icons/generate.py` with Pillow. A fixed compiler, libraries and packagers are needed for identical bytes. The build disables PE timestamps, normalizes unsigned MSI package metadata and uses fixed ZIP metadata. Windows Installer ProductCode is version-specific; never publish different final bits as a replacement for an accepted release of the same version.

## Tests

```sh
cc -std=c11 -Wall -Wextra -Werror tests/logic.c -o "$out/logic" && "$out/logic"
cc -std=c11 -Wall -Wextra -Werror tests/policy.c -o "$out/policy" && "$out/policy"
scripts/build-tests.sh "$out"
```

On a **disposable Windows 11 user profile**, put the two test executables beside the two apps and Setup. Run `windows-smoke.exe --disposable-session` in an interactive Explorer session, then `installer-smoke.exe --disposable-session`. The first dispatches tray activation, close, startup, duplicate launch, synthetic resume and TaskbarCreated messages, and exits both apps. The second drives the real installer dialog for battery only, ECO only and both, with/without startup; verifies MSI state, files and shortcuts; then uses Windows Installer uninstall and checks an unrelated file survives. These are test programs, not dependencies; they refuse to run without the explicit disposable-session switch. The tests do not synthesize a real ECO key, perform a real suspend, change power schemes, or restart Explorer. See [physical acceptance](ACCEPTANCE.md) for those checks.
