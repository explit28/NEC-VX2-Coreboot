# NEC VersaPro VX-2

The NEC VersaPro VX-2 uses the Compal LA-C423P mainboard, an Intel Core
i5-8250U processor, Intel UHD Graphics 620, and two DDR4 SO-DIMM slots.
The SPI flash is a 16 MiB Winbond W25Q128BV.

## Tested reference firmware

The current hardware-tested stable project image is coreboot 26.09-928,
SHA-256 `6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`.
The previous 26.09-913 image, SHA-256
`1d551f077da81b689457b4d51d76399f901572e9b097ec81c930b30775d1759c`, remains the protected recovery and comparison reference.
The image itself is not distributed here. Hardware testing confirmed that Linux and
Windows work with this image and that Windows Intel UHD 620 Code 43 is no
longer present. This image includes native libgfxinit, the NEC VBT, a
non-executed Legacy VBIOS (optional T480 Build 1063 in this reference image), EDK2, the coreboot logo,
and the ESC boot manager. The original NEC Legacy VBIOS is the standard input and also works according to the port developer; the newer T480 variant is optional.

The result is recorded for that exact image. It does not isolate the cause
of the earlier Windows graphics failure to a single source or configuration
change. The new upstream-based ROM was successfully flashed and hardware-tested
by the port developer on 2026-11-30. The original submitted-source patch and commit
message retain their historical pre-test wording; this public documentation
records the subsequent confirmation without changing the tested source tree.

Earlier development images with OEM GOP reported Windows Code 43 and, with
the NEC driver, `VIDEO_TDR_FAILURE`. These are historical results and do
not describe the tested stable images.

## Board support

The port preserves the tested board GPIO, EC, memory and device-tree setup.
The O2Micro CardBus controller setup is board-scoped. Shared CardBus window
allocation and programming is kept in the generic coreboot device code. The
SD reader remains on its OEM PCI path and uses normal dynamic PCI bus
assignment; no fixed bus number is required.

The board ACPI describes COM1 as a PNP0501 serial device with the OEM I/O
range and IRQ. Runtime enumeration and serial I/O should be checked again
on each newly built firmware image.

## Hardware history and open items

Earlier development tests reported Linux and Windows boot, eDP, external
VGA, Linux graphics acceleration, NVMe, SATA/mSATA, optical drive, USB 2.0,
USB SuperSpeed, SD data transfer, 32-bit CardBus, 16-bit PCMCIA, WLAN,
WLAN after resume, Bluetooth, Ethernet, audio, suspend/resume, TPM 2.0,
Secure Boot and battery charging. These results are historical and are not
all backed by individual archived logs for each ROM hash. The port developer has
confirmed the new firmware hardware tests; the public hardware matrix
records the scope of previously documented COM1, iPXE, and OS tests.

HDMI remains unresolved: the operating systems read the monitor EDID, but
no image is displayed. A possible contact issue on the separate HDMI
daughterboard has not been confirmed.

The 26.09-928 build is stable for the hardware-tested board; use the separate
Linux and Windows hardware test plan for subsequent builds. Back up and verify
the original 16 MiB flash image before any controlled flash test. Board
specific descriptor, ME and GbE inputs are not included with coreboot.
