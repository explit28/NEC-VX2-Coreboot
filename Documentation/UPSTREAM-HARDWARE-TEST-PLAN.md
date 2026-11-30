# NEC VersaPro VX-2 hardware regression test procedure

Target: NEC VersaPro VX-2 / Compal LA-C423P. This document preserves the original pre-flash procedure as a reusable regression-test template. The port developer successfully flashed and tested 26.09-928 on 2026-11-30; the known HDMI no-image issue remains open. The actual developer-confirmed release status is recorded in HARDWARE-COMPATIBILITY.md. Individual new-build test logs and exact sub-step results are not included here, so the template rows below remain blank rather than being presented as independently recorded tests. The known-good 26.09-913 image remains the comparison baseline.

Historical candidate identification (the image tested on 2026-11-30):

- ROM filename: `NEC-VX2-Coreboot-26.09-928-MINIMAL-TEST-UNTESTED.rom`
- Candidate ROM SHA-256: 6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729
- Board revision / serial / CPU / memory: record on test day
- Test date, tester, OS versions, device firmware versions: record on test day
- Backup ROM path and SHA-256: use the already verified 26.09-913 reference; do not overwrite it

For each row, record PASS, FAIL, WARNING or UNVERIFIED, the exact device and OS version, commands/screenshots/logs, and whether the same check passed on the reference ROM. “Pending” in this reusable template means no separate result has been entered in that row; it does not negate the developer-confirmed stable release status.

| Area | Test | Result template | Evidence / notes |
| --- | --- | --- | --- |
| Boot | Cold start, POST, repeated warm restart and power-off start | Pending | Capture serial log and boot completion |
| Boot logo | Confirm the Coreboot logo is visible in the EDK2 boot flow | Pending | Photograph or video; distinguish Coreboot and OS logos |
| Boot manager | Press ESC and verify the configured EDK2 boot manager opens and enumerates boot options | Pending | Capture menu and selected boot path |
| UEFI Shell | Start the UEFI Shell and run a basic filesystem/device enumeration | Pending | Capture shell output |
| Linux | Boot the tested Linux installation from NVMe and confirm normal operation | Pending | Record distro, kernel, boot log and device list |
| Windows | Boot the tested Windows installation and confirm normal operation | Pending | Record Windows build, Device Manager and event log |
| UHD 620 | In Windows, verify Intel UHD Graphics 620 is correctly enumerated with no Code 43 | Pending | Capture Device Manager details and driver version; no single patch is presumed to be the sole cause of the earlier fix |
| Linux graphics | Verify hardware acceleration and inspect `lspci`, kernel log and renderer information | Pending | Capture `lspci -nnk`, `dmesg` graphics messages and renderer output |
| Internal display | Verify eDP image, brightness controls, cold boot and resume | Pending | Record panel ID, brightness range, screenshots |
| VGA | Verify external VGA display and hot-plug behavior | Pending | Record monitor/adapter and resolution |
| HDMI | Recheck EDID and visible output | Pending | Earlier firmware read EDID but produced no image; a daughterboard contact issue is unconfirmed and is a pre-existing open point, not a candidate regression by itself |
| USB 2.0 | Test every USB 2.0 port with data and a known-good device | Pending | Record port, device, transfer result |
| USB SuperSpeed | Test every SuperSpeed port and confirm negotiated speed plus sustained data transfer | Pending | Record port/device/speed |
| NVMe | Cold boot, OS detection, read/write and restart | Pending | Record drive model and health/logs |
| SATA / mSATA | Detect and read/write on each available connector | Pending | Record drive model and port |
| Optical drive | Enumerate and read known media | Pending | Record drive/media |
| SD reader | Enumerate the reader dynamically, insert/remove cards and verify read/write | Pending | Record PCI BDF/bus topology before and after hot-plug, card and OS |
| CardBus | Test a known-good 32-bit CardBus card, enumeration, resources and data path | Pending | Record card model, OS, `lspci` and transfers |
| PCMCIA | Test a known-good 16-bit PCMCIA card and its data path | Pending | Record card model and OS |
| COM1 | Confirm OS enumeration and bidirectional serial I/O with a loopback or known-good peer | Pending | Record connector/pinout, baud rate and captured output |
| WLAN | Verify association and sustained network traffic | Pending | Record adapter, AP and throughput/logs |
| WLAN resume | Suspend, resume, and verify WLAN reconnects and passes traffic | Pending | Repeat at least three cycles and record results |
| Bluetooth | Pair and transfer data/audio with a known-good device | Pending | Record device and test |
| Ethernet | Verify link negotiation, DHCP/static connectivity and sustained traffic | Pending | Record link speed and logs |
| Audio | Verify playback, microphone input and jack detection where available | Pending | Record codec/device and test |
| Suspend / resume | Test suspend/resume, display, storage, network and input recovery | Pending | Repeat at least three cycles; capture kernel/Windows event logs |
| TPM 2.0 | Confirm TPM 2.0 enumeration and successful OS access | Pending | Record `tpm2_getcap` or Windows TPM status |
| Secure Boot | Verify firmware supports Secure Boot, setup/key enrollment and boot of a correctly signed OS; verify the setting persists | Pending | Record key state and OS Secure Boot status |
| Battery / charging | Verify battery reporting, AC detection, charging and discharge behavior | Pending | Record battery/charger IDs, charge current/status |
| iPXE | Start the included iPXE path and complete a controlled network boot | Pending | Record DHCP/TFTP/HTTP endpoint and boot result |

## Completion gate

All priority boot, display, storage, USB, SD, CardBus/PCMCIA, COM1, Windows graphics, Linux graphics, resume, TPM, Secure Boot, battery and iPXE checks must have a recorded result. A failure or unexplained candidate-only difference requires investigation and a new ROM comparison before calling the candidate stable. Hardware testing is a developer action; this plan does not perform or authorize flashing.
