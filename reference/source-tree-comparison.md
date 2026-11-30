# Source tree comparison

Base is official Coreboot main 54d8aa82a1963837c9c46e033f2995633604e428. The local final series has three commits and 24 unique changed paths across all commits.

1. Generic CardBus commit: src/device/cardbus_device.c, src/include/device/cardbus.h, src/include/device/pci_def.h, and the Roda RK9 caller.
2. NEC board commit: new src/mainboard/nec/versapro_vx2 support plus the mainboard index and board documentation.
3. Generic Intel IGD commit: adds pci_rom_ssdt() to the common Intel graphics ACPI callback.

No src/device/pci_device.c fixed SD bus workaround, 128 MiB DVMT override, proprietary GOP, EDK2 Makefile dependency patch, or experimental panel/diagnostic DXE is in the source series. The complete patch files are in ../patches. Full source diff is available in the local review artifact, not included in the public package.
