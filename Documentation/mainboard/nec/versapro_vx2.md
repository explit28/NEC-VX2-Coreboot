# NEC VersaPro VX-2

The NEC VersaPro VX-2 uses the Compal LA-C423P mainboard, an Intel Core
i5-8250U processor, Intel UHD Graphics 620 (`8086:5917`), two DDR4 SO-DIMM
slots and a 16 MiB Winbond W25Q128BV SPI flash.

## Tested stable firmware

The current stable project firmware is coreboot 26.09-953. The exact 16 MiB
image has SHA-256
`0cf9e6da07c6f94e66e4087b18c56ff891d0451986c13a3d4489003c39e187f9` and passed
physical webcam testing on 2026-12-03 under Linux and Windows. The previous
stable 26.09-928 image, SHA-256
`6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729`, remains the
recovery and comparison baseline.

The webcam test confirmed USB detection and camera operation. The other
hardware results below were established on earlier stable firmware, including
26.09-928; they were not all repeated as part of the 26.09-953 webcam test.
HDMI remains unresolved: Linux and Windows read the monitor EDID, but neither
displays an image.

## Graphics configuration

The tested configuration uses native libgfxinit and the original NEC notebook
VBT. It keeps the common Skylake/Kaby Lake 64 MiB DVMT default; the board has
no DVMT override. A legacy VBIOS is embedded as a CBFS option ROM for operating
system access through Intel IGD ACPI `_ROM`. coreboot does not execute the
legacy VBIOS. The Intel IGD ACPI callback exposes the option ROM through
`_ROM`.

The tested EDK2 payload uses the standard MrChromebox configuration. It does
not use the proprietary Intel GOP or custom NEC panel or diagnostic DXEs. The
custom EDK2 build parameters are empty.

These Kconfig values are from the tested 26.09-953 configuration:

```text
CONFIG_MAINBOARD_HAS_LIBGFXINIT=y
CONFIG_MAINBOARD_USE_LIBGFXINIT=y
CONFIG_NO_EARLY_GFX_INIT=y
CONFIG_INTEL_GMA_ADD_VBT=y
CONFIG_INTEL_GMA_VBT_FILE="3rdparty/blobs/mainboard/nec/vx-2/IntelGopVbt.bin"
CONFIG_INTEL_GMA_ACPI=y
CONFIG_ON_DEVICE_ROM_LOAD=y
CONFIG_VGA_BIOS=y
# CONFIG_VGA_ROM_RUN is not set
CONFIG_VGA_BIOS_ID="8086,0406"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,0406.rom"
CONFIG_PAYLOAD_EDK2=y
CONFIG_EDK2_UEFIPAYLOAD=y
CONFIG_EDK2_REPO_MRCHROMEBOX=y
CONFIG_EDK2_TAG_OR_REV="57642656c3ddc5d55aeb2e8c3fb86c81276da4a7"
CONFIG_EDK2_CUSTOM_BUILD_PARAMS=""
```

The tested image uses the optional ThinkPad T480 Legacy VBIOS Build 1063. Its
primary PCI ID is `8086:0406`; the matching CBFS entry is `pci8086,0406.rom`.
The physical GPU remains `8086:5917`. The original NEC VBIOS is Build 1051 for
that GPU and can be selected with the matching ID and CBFS filename instead.
Both are legacy option ROMs and must remain unexecuted with
`CONFIG_VGA_ROM_RUN` unset. The VBIOS files are not distributed with coreboot.

## Board support

The port configures the board GPIO, embedded controller, memory and device
routing. The O2Micro CardBus controller is configured by the mainboard code;
CardBus window allocation and programming use the generic coreboot PCI bridge
code. The SD reader uses normal dynamic PCI bus assignment. ACPI describes
COM1 as a PNP0501 serial device with I/O range `0x3f8` and IRQ 4.

The webcam retrofit is optional. It replaces the original microphone PCB above
the internal display with a Lenovo ThinkPad L570 webcam assembly from Chicony
Electronics Co., Ltd. The replacement keeps the two-microphone arrangement and
adds an integrated USB camera. It is not standard equipment on every VX-2.

The camera enumerates as **Integrated Camera**, USB VID:PID `04f2:b5ab`. Windows
reports hardware ID `USB\VID_04F2&PID_B5AB&MI_00`. The OEM ACPI camera object
`WCAM` is under xHCI port `HS07`; the tested coreboot configuration enables
USB2 entry `[6]` with `USB2_PORT_MID(OC_SKIP)`. That is the only USB port-map
change for webcam support. The camera was detected and its video operation
confirmed under both Linux and Windows on 2026-12-03. No camera-specific
coreboot driver or proprietary firmware was needed for this tested setup.

This USB webcam is separate from the Intel Imaging Signal Processor 2500
(`8086:1919`). The ISP is not the camera device and is not enabled by the
webcam port setting.

## Earlier hardware support and open items

Earlier firmware tests covered Linux and Windows boot, internal eDP, external
VGA, graphics acceleration, NVMe, SATA and M.2 SATA, the optical drive, other
USB 2.0 and SuperSpeed ports, the SD reader, 32-bit CardBus, 16-bit PCMCIA,
COM1, WLAN and resume, Bluetooth, Ethernet, audio, suspend/resume, TPM 2.0,
Secure Boot, battery operation and charging. Firmware tests also covered the
EDK2 setup, boot menu, UEFI Shell, boot logo, USB boot and iPXE. These results
are the previously established compatibility scope; they are not represented
as new regression tests of 26.09-953.

HDMI remains unresolved: the operating systems read the monitor EDID, but no
image is displayed. A possible contact issue on the separate HDMI daughterboard
has not been confirmed. Back up and verify the original 16 MiB flash image
before any controlled flash operation. Board-specific descriptor, ME and GbE
inputs are not included with coreboot.
