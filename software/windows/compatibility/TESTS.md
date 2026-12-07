# Historical test records — Windows x64 tools 0.1.0 and 0.1.1

The owner subsequently confirmed 0.1.1 on the physical Windows 11 notebook. The observations below record earlier test sessions. For the new GUI candidate see [current test results](../VALIDATION.md).

**Release status: candidate for physical testing.** Both EXEs were cross-built on Linux. Neither has been tested in a Windows 11 session or on a physical VX-2 by this development run. The owner's original-tool failures and the previously validated firmware features are separate evidence.

| Layer | Result |
|---|---|
| Exact model and catalog | OEM PC-VKT16XZG2; live NEC January 2018 Type VX / eighth-generation column matched all 20 URLs and published byte lengths. Each endpoint served ZIP data (HTTP 200 on a successful request; transient denials or interrupted transfers also occurred). Complete local copies passed length, SHA-256 reference comparison and ZIP member CRC checks. No HTTP error page was accepted as a package. |
| Static evidence | Review of package metadata, model lists, vendor instructions, MSI properties, resources and existing ECO trace. The [assessment](ANALYSIS.md) distinguishes necessary dependencies from unproven failure causes. Windows catalog trust/HVCI load outcomes were not observed. |
| Native simulated inputs | GCC C11 fixture test passed: exact NCT0011 path filtering, E0 vs E1, ordinary key rejection, held/released ECO repeat suppression; wear with unknown, zero and above-design capacities. Report-output fixtures passed for failed status query and unknown values, empty relative pack on AC, and discharging absolute-capacity pack with reported voltage, cycles and temperature. These are synthetic readings. |
| Build | MinGW-w64 x86-64 GCC POSIX (Ubuntu package 13.2.0-6ubuntu1+26.1), warnings treated as errors. Two builds in different directories produced identical PE32+ x64 console binaries with zero PE timestamps. Battery imports KERNEL32, msvcrt and SETUPAPI; ECO additionally uses USER32, ole32 and POWRPROF, without SETUPAPI. |
| PowerShell | Both scripts parsed in PowerShell 7 on Linux. Archive verifier accepted the original keyboard ZIP, rejected an unknown filename and rejected a same-length altered copy. PnP, event-log and power-plan collection require Windows; they were not simulated. |
| Execution boundary | A Wine startup attempt stopped at wineserver creation (read-only runtime directory) before application execution. No Wine result is counted as a Windows or device test. |
| Release assembly | Two deterministic ZIP builds compared byte-for-byte. The allowlist includes only the two project EXEs, corresponding source, scripts, tests, original documentation, factual metadata and license notices. Verify the separate release SHA256SUMS.txt before use. |

Run the portable fixtures from software/windows with a native C compiler: `cc -std=c11 -Wall -Wextra -Werror tests/logic.c -o /tmp/vx2-logic && /tmp/vx2-logic`. The NEC page and the linked license inspected here had SHA-256 `65aaded944bbd7170b0491aca12fbfd3ae067d2357462c5e1ef3d558ea0f3853` and `65f88a5d965c0a48993206acf90399f33948d4e5307dac29d734e8db45c2eb75`, respectively. See the [build commands](../README.md) and [catalog verification](../drivers/README.md).

## Windows 11 acceptance record to complete on PC-VKT16XZG2

Record the OS build, firmware version (26.09-969 STABLE), test date, EXE digests and active keyboard/power drivers. Use a standard user session. Do not install NEC software to run these tests.

| Check | Evidence to record | Failure / stop condition |
|---|---|---|
| Battery on AC and battery power | Run the reader, record exit code and available fields; compare state and capacity with Windows Settings and a fresh battery report. Repeat after sleep/resume. | Zero or missing data presented as a measurement, implausible units, or changed charge settings. Do not attempt calibration or change charge limits. |
| Missing fields | If the pack does not report temperature or cycles, confirm the fields are absent. If a pack is absent, expect a clear diagnostic; do not remove an internal battery for this test. | Inferred sensor values or a fabricated manufacturer health rating. |
| ECO input only | Record matching keyboard count, then press, hold, release and press again. Check an ordinary key and an external keyboard. Confirm active scheme unchanged. Repeat after resume. | Zero matches, lost releases, repeated presses while held or events from an unrelated device: do not enable switching. |
| Optional Windows scheme action | Only after observation succeeds and two distinct plans already exist, record the active GUID, follow the [switch test](../eco-key/README.md), and check the GUID after each action. Close listener and restore original scheme. | Only one plan, policy denies change, target GUID not confirmed, or another tool handles the event. Observation is still usable if input passes. |
| Historical OEM failures | For an already observed failure, correlate its timestamp/stage with existing MSI, SideBySide, PnP/service and Code Integrity evidence; distinguish stock NEC firmware from coreboot. | Without a failing trace the first error remains unidentified. Do not install an original package on Windows 11 to reproduce it under the catalog license. |

Physical acceptance requires the observations above; a clean install, a running process or a cross-compiled EXE alone is insufficient.

## 0.1.1 delivery candidate

The 0.1.0 release artifacts were retained. The 0.1.1 command-line apps have English PE version resources (company, filename, product and version verified), asInvoker manifests and no installer dependency. Linux-hosted PowerShell tests covered per-user file installation/removal using a disposable profile, refusal to overwrite an existing installation, rejection of a corrupt executable, and preservation of an unrelated report on removal. English catalog lookup returned 20 entries, resolved ACPI NCT0011, and rejected an unknown ID. The Intel English-setup helper verified the original 298,678,264-byte ZIP, located the US-English MUI and previewed the language argument; no OEM code ran. Repeated Windows cross-builds and the portable C fixtures were checked locally. None of these tests observed a Windows desktop, a physical button, live battery values, or an actual plan change. Follow [the physical procedure](../ACCEPTANCE.md) before scheduling tray development or publication.
