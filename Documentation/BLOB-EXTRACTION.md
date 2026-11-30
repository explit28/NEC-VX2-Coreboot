# Firmware input extraction and checksums

The public source package contains no full ROM or proprietary firmware binaries. Obtain and use the inputs below only from authorized sources, and respect the source license and redistribution terms. Use a disposable extraction directory and keep the original firmware image read-only.

| Input | Authorized source / extraction | Required Coreboot path |
| --- | --- | --- |
| `descriptor_hap.bin` | Extract the flash descriptor from the VX-2 SPI image with `ifdtool -x`; set the HAP bit with `ifdtool -M 1 -O descriptor_hap.bin descriptor.bin`. | `3rdparty/blobs/mainboard/nec/vx-2/descriptor_hap.bin` |
| `me.bin` | Extract the Intel ME region from the same authorized SPI image with `ifdtool -x`. | `3rdparty/blobs/mainboard/nec/vx-2/me.bin` |
| `gbe.bin` | Extract the GbE region from the same authorized SPI image with `ifdtool -x`. | `3rdparty/blobs/mainboard/nec/vx-2/gbe.bin` |
| `IntelGopVbt.bin` | Extract the raw NEC VBT section with GUID `878AC2CC-5343-46F2-B563-51F89DAF56BA` using UEFIExtract. | `3rdparty/blobs/mainboard/nec/vx-2/IntelGopVbt.bin` |
| `LegacyVideoRom.rom` | Extract the 64 KiB Legacy VBIOS Build 1063 from the authorized Lenovo T480 firmware package. | `3rdparty/blobs/mainboard/nec/vx-2/LegacyVideoRom.rom` |
| Kaby Lake FSP | Use the Coreboot FSP submodule at the commit in `../reference/source-revisions.txt`. | `3rdparty/fsp/KabylakeFspBinPkg/Fsp.fd` |
| Intel microcode | Use the Coreboot microcode submodule at the pinned commit; the final build uses signatures `06-4e-03`, `06-8e-09` and `06-8e-0a`. | Paths listed in `../reference/blob-sha256.txt` |

Example descriptor/region extraction:

```sh
mkdir extracted
cd extracted
ifdtool -x /path/to/authorized-vx2-spi-image.rom
```

`ifdtool` filenames vary by version. Check region boundaries and verify all extracted files against `../reference/blob-sha256.txt`. Do not put a source SPI image, extracted blob, OEM key, UUID, or device-specific identity value in a public update package.
