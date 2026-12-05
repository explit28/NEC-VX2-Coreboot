# Effective configuration comparison

Effective symbol count: 752 in both files.
All effective Kconfig values match after sanitizing six machine-local input/output paths.
No Kconfig feature, USB, GPIO, EC, ACPI, payload or flash-layout setting changed.

Sanitized path values:
- `CONFIG_GBE_BIN_PATH` uses `3rdparty/blobs/mainboard/nec/vx-2/gbe.bin` in the public config.
- `CONFIG_IFD_BIN_PATH` uses `3rdparty/blobs/mainboard/nec/vx-2/descriptor_hap.bin` in the public config.
- `CONFIG_INTEL_GMA_VBT_FILE` uses `3rdparty/blobs/mainboard/nec/vx-2/IntelGopVbt.bin` in the public config.
- `CONFIG_ME_BIN_PATH` uses `3rdparty/blobs/mainboard/nec/vx-2/me.bin` in the public config.
- `CONFIG_PAYLOAD_FILE` uses `build/nec-vx2-26.09-952/UEFIPAYLOAD.fd` in the public config.
- `CONFIG_VGA_BIOS_FILE` uses `3rdparty/blobs/mainboard/nec/vx-2/pci8086,0406.rom` in the public config.

The public config preserves the complete effective configuration from the tested 26.09-953 build. Only machine-local absolute file paths were replaced with project-relative paths.
