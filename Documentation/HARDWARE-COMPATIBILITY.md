# Hardware compatibility

The owner confirmed all listed VX-2 hardware and functional tests on stable firmware `26.09-913` on 2026-11-30. Detailed independent logs are not included. Other board revisions and models remain outside the validated scope.

| Platform or feature | Status | Evidence / limits |
| --- | --- | --- |
| NEC VersaPro VX-2, Compal LA-C423P | Stable reference tested | Owner reports successful use of the final flashed reference on the VX-2 / Compal LA-C423P with Intel Core i5-8250U and UHD Graphics 620. Other board revisions are not covered. |
| Coreboot boot logo in EDK2 | Confirmed on stable reference | Owner reports the Coreboot BMP appeared in the EDK2 boot screen. |
| EDK2 ESC boot menu | Confirmed on stable reference | Owner reports the ESC boot menu works. |
| Windows Intel UHD 620 Code 43 | Resolved on stable reference | Owner reports Code 43 disappeared on the final tested build. No single change is claimed as the proven sole cause. |
| Internal eDP display | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| External VGA | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| HDMI | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Linux graphics acceleration | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Windows boot | Confirmed by owner on stable reference | Windows Intel graphics Code 43 no longer appears. |
| Linux boot | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| NVMe and SATA | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| USB 2.0 and USB SuperSpeed | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Firmware keyboard input | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Ethernet, audio and Bluetooth | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Internal WLAN with retrofitted Intel AX200 | Confirmed on stable reference | Tested with retrofitted AX200; other WLAN cards are not covered. |
| Suspend/resume | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Secure Boot setting persistence | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| TPM 2.0 detection under Linux | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| Battery operation and charging | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| SD card data transfer | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| 32-bit CardBus and 16-bit PCMCIA data transfer | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| COM1 OS enumeration and serial I/O | Confirmed on stable reference | Owner-confirmed functional test; individual test logs not included. |
| iPXE network boot | Confirmed on stable reference | Owner-confirmed live network boot. |
| Other NEC VersaPro models, panel SKUs, memory options or board revisions | Not tested | This port targets the VX-2 / LA-C423P only. |
