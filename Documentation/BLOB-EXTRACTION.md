# Firmware input extraction and checksums

This source package contains no full ROM or proprietary firmware binaries. Obtain only files you are authorized to use. Keep source images read-only and extract into a disposable directory. The candidate must use the validated product-target inputs and match `../reference/firmware-input-sha256.txt`; do not change flash regions or HAP state during the build.

| Input | Authorized source / extraction | Required Coreboot path |
| --- | --- | --- |
| `descriptor_hap.bin` | Extract the flash descriptor from the authorized VX-2 SPI image with `ifdtool -x`; use only the descriptor matching the reviewed SHA-256 and HAP state. | `3rdparty/blobs/mainboard/nec/vx-2/descriptor_hap.bin` |
| `me.bin` | Extract the Intel ME region from the same authorized VX-2 SPI image with `ifdtool -x`. | `3rdparty/blobs/mainboard/nec/vx-2/me.bin` |
| `gbe.bin` | Extract the GbE region from the same authorized VX-2 SPI image with `ifdtool -x`. | `3rdparty/blobs/mainboard/nec/vx-2/gbe.bin` |
| `IntelGopVbt.bin` | Extract the raw NEC VBT section with GUID `878AC2CC-5343-46F2-B563-51F89DAF56BA` using UEFIExtract. | `3rdparty/blobs/mainboard/nec/vx-2/IntelGopVbt.bin` |
| `T480-LegacyVideoRom.rom` | Extract the 64 KiB Legacy VBIOS Build 1063 from an authorized Lenovo T480 firmware package. | `3rdparty/blobs/mainboard/nec/vx-2/T480-LegacyVideoRom.rom` |
| Kaby Lake FSP | Use the Coreboot FSP submodule revision listed in `../reference/submodule-revisions.txt`. | `3rdparty/fsp/KabylakeFspBinPkg/Fsp.fd` |
| Intel microcode | Use the pinned Coreboot microcode submodule. Candidate microcode content hashes and the combined CBFS blob hash are recorded in the local build report. | Paths listed in `../reference/firmware-input-sha256.txt` |

Example extraction from an authorized SPI image:

```sh
mkdir extracted
cd extracted
ifdtool -x /path/to/authorized-vx2-spi-image.rom
```

`ifdtool` output names vary by version. Confirm region boundaries and verify every extracted file against the checksum list. If the descriptor's checksum or HAP state differs, stop and resolve the source; do not alter it to make the build proceed.

The separate testboard files `descriptor_testmb_hap.bin`, `gbe_testmb.bin` and `me_testmb.bin` are not included or used for this candidate. Do not mix them with product notebook inputs. Do not put a source SPI image, extracted blob, OEM key, UUID, or device-specific identity value in a public update package.
