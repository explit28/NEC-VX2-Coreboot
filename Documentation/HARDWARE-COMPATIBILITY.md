# Hardware compatibility

The statuses distinguish the owner-tested stable reference from results reported for earlier development firmware. Earlier results are useful compatibility evidence, but they do not establish that each function was retested on the exact 26.09-913 ROM whose SHA-256 is published here.

| Platform or feature | Status | Evidence / limits |
| --- | --- | --- |
| NEC VersaPro VX-2, Compal LA-C423P | Stable reference tested | Owner reports successful use of the final flashed reference on the VX-2 / Compal LA-C423P with Intel Core i5-8250U and UHD Graphics 620. Other board revisions are not covered. |
| Coreboot boot logo in EDK2 | Confirmed on stable reference | Owner reports the Coreboot BMP appeared in the EDK2 boot screen. |
| EDK2 ESC boot menu | Confirmed on stable reference | Owner reports the ESC boot menu works. |
| Windows Intel UHD 620 Code 43 | Resolved on stable reference | Owner reports Code 43 disappeared on the final tested build. No single change is claimed as the proven sole cause. |
| Internal eDP display | Earlier development test reported pass; stable-ROM-specific result not recorded | The precise image hash for that display test was not tied to the archived final ROM. |
| External VGA | Earlier development test reported pass; stable-ROM-specific result not recorded | Do not infer compatibility for every VGA adapter or display. |
| HDMI | Not confirmed on stable reference | No stable-reference HDMI result is recorded. |
| Linux graphics acceleration | Earlier development test reported working; not confirmed on the stable ROM | Do not infer the same result for every distribution/kernel. |
| Windows boot | Confirmed by owner on stable reference | Windows Intel graphics Code 43 no longer appears. |
| Linux boot | Reported on earlier development firmware; not reconfirmed on exact stable ROM | Stable-reference boot-menu use is confirmed separately above. |
| NVMe and SATA | Reported on earlier development firmware; not reconfirmed on exact stable ROM | Drive models and runtime results for the reference ROM are not recorded. |
| USB 2.0 and USB SuperSpeed | Reported on earlier development firmware; not reconfirmed on exact stable ROM | Port-by-port results for the stable ROM are unavailable. |
| Firmware keyboard input | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| Ethernet, audio and Bluetooth | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| Internal WLAN with retrofitted Intel AX200 | Reported on earlier development firmware, including resume; not reconfirmed on exact stable ROM | This does not establish compatibility with the original WLAN module or other cards. |
| Suspend/resume | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| Secure Boot setting persistence | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| TPM 2.0 detection under Linux | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| Battery operation and charging | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| SD card data transfer | Reported on earlier development firmware; not reconfirmed on exact stable ROM |  |
| 32-bit CardBus and 16-bit PCMCIA data transfer | Reported on earlier development firmware; not reconfirmed on exact stable ROM | Reported under Linux and Windows. |
| COM1 OS enumeration and serial I/O | Earlier Windows operation and Linux detection reported; not reconfirmed on exact stable ROM | The ACPI device is present in the stable source. Linux serial I/O and final-ROM runtime results are not separately confirmed. |
| iPXE network boot | Payload/module included; live network boot not confirmed | Presence in the EDK2 build is not a hardware test. |
| Other NEC VersaPro models, panel SKUs, memory options or board revisions | Not tested | This port targets the VX-2 / LA-C423P only. |
