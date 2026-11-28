# Hardware test status

The owner reports testing the 16 MiB NEC VersaPro VX-2 reference ROM and the later serial/VBIOS ROM on hardware. The latest tested ROM SHA-256 is recorded in [build provenance](build-provenance.md). The reports confirm the functions below without supplying per-port logs, detailed measurements, card models or register readbacks. Status is reported at the level of evidence available.

| Area | Reported status | Notes |
|---|---|---|
| Boot and preboot graphics | Tested | Intel OEM GOP/VBT through EDK2. EDK2 LVGL menu and UEFI Shell are included. VGA output was previously confirmed. |
| Linux | Tested previously | Linux boot and Intel graphics acceleration were reported working with the OEM GOP configuration. No benchmark or final-run log was supplied. |
| Windows | Boots; graphics issue remains | Intel UHD 620 reports Code 43. Do not infer working Windows graphics acceleration from preboot GOP output. |
| COM1 serial | Tested | Linux detects COM1; the owner confirms it now works under Windows with the PNP0501 ACPI description (`UARA`, UID `0x0A`, I/O `0x3F8`–`0x3FF`, IRQ 4). The fix is local and not yet submitted to Gerrit. No baud-rate or loopback-test details were supplied. |
| CardBus / PCMCIA | Tested | O2 Micro `1217:8134`; generic programming of two memory and two I/O base/limit windows; 32-bit CardBus and 16-bit PCMCIA support reported working. Exact readbacks and card models are unavailable. |
| SD reader | Tested | O2 Micro `1217:8621`; dynamic PCI bus assignment. The final observed bus number and physical root-port function were not supplied. |
| Intel Imaging Signal Processor 2500 (`8086:1919`) | Windows driver installation successful | The owner confirms that the driver works and Windows identifies the device by name. It remains enumerated; imaging functionality has not been independently tested. The original Gerrit `imgu off` declaration is retained; no experimental disable change is included. |
| USB, SATA, NVMe, LAN/WLAN, audio, TPM 2.0, keyboard/touchpad, battery, suspend/resume | Previously supported; included in the owner's reported test scope | No component-by-component final-run measurements were supplied. Earlier WLAN tests used a retrofitted Intel AX200. |
| HDMI | Unresolved | Earlier reports recorded no image under coreboot and the original NEC BIOS; the connector is on a daughterboard. No further result was supplied. |
| Roda RK9 | Not tested separately | The generic CardBus commit also changes the TI PCI7xx1 driver. No separate RK9 build or hardware test is claimed. |

The tested configuration keeps the generic Coreboot IGD/OpRegion path and uses the OEM GOP in EDK2. The legacy VGA option ROM is present in CBFS but is not executed; adding it did not resolve Code 43. The generic CardBus fix retains Memory Window 0 as prefetchable, writes each assigned limit before its base, and closes unassigned windows. Functional support was reported; a final configuration-space dump was not supplied.
