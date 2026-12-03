# Firmware input extraction and checksums

This source package contains no full ROM or proprietary firmware binaries. 

**Mandatory: Before flashing coreboot, create and verify a complete 16 MiB SPI flash dump of the original NEC firmware from your own target VX-2 mainboard. The Intel Flash Descriptor, Intel ME region, GbE region and original NEC VBT must be extracted from this dump. Never substitute these board-specific blobs with files or a full ROM dump from another notebook or testboard. Keep the original dump as your recovery backup.**

Use the original NEC VX-2 Legacy VBIOS extracted from your own full SPI dump as the standard input. A slightly newer Lenovo ThinkPad T480 Legacy VBIOS (Build 1063) is an optional alternative, not a requirement. Intel FSP and microcode are obtained through the pinned coreboot submodules.

Keep your original dump read-only and extract into a separate directory. Verify the dump size and consistency with repeated reads before extraction. Preserve the target board's flash layout and board-specific data. The checksums in `../reference/firmware-input-sha256.txt` identify the tested reference build inputs; board-specific blobs from your own VX-2 may legitimately differ. Do not copy reference blobs from another machine merely to match these hashes. Any intentional descriptor/HAP change must be understood and validated separately before building.

| Input | Required source / extraction | Required coreboot path |
| --- | --- | --- |
| `descriptor_hap.bin` | Extract the flash descriptor from your own target VX-2 full SPI dump with `ifdtool -x`; preserve your own board-specific descriptor data and verify the intended HAP state. | `3rdparty/blobs/mainboard/nec/vx-2/descriptor_hap.bin` |
| `me.bin` | Extract the Intel ME region from the same full SPI dump of your own VX-2 with `ifdtool -x`. | `3rdparty/blobs/mainboard/nec/vx-2/me.bin` |
| `gbe.bin` | Extract the GbE region from the same full SPI dump of your own VX-2 with `ifdtool -x`. | `3rdparty/blobs/mainboard/nec/vx-2/gbe.bin` |
| `IntelGopVbt.bin` | From your own VX-2 original firmware dump, extract the raw NEC VBT section with GUID `878AC2CC-5343-46F2-B563-51F89DAF56BA` using UEFIExtract. | `3rdparty/blobs/mainboard/nec/vx-2/IntelGopVbt.bin` |
| `pci8086,5917.rom` | Extract the original 64 KiB NEC Legacy VBIOS Build 1051 from your own VX-2 full dump (standard). | `3rdparty/blobs/mainboard/nec/vx-2/pci8086,5917.rom` |
| `pci8086,0406.rom` | Optional newer T480 Legacy VBIOS Build 1063, instead of the NEC VBIOS. | `3rdparty/blobs/mainboard/nec/vx-2/pci8086,0406.rom` |
| Kaby Lake FSP | Use the coreboot FSP submodule revision listed in `../reference/coreboot-submodule-gitlinks.txt`. | `3rdparty/fsp/KabylakeFspBinPkg/Fsp.fd` |
| Intel microcode | Use the pinned coreboot microcode submodule. The combined microcode blob hash is listed in the reference checksum file. | Paths listed in `../reference/firmware-input-sha256.txt` |


## Legacy VBIOS options

Both options use native libgfxinit for display initialization. The embedded Legacy VBIOS is not executed during boot. The actual NEC UHD 620 device remains `8086:5917`. Earlier NEC VBIOS configurations used CBFS mapping `8086:5917`; the later T480 reference configuration uses `8086:0406`. The original NEC Legacy VBIOS is Build 1051 with internal PCI ID `8086:5917`; the optional T480 Legacy VBIOS is Build 1063 with internal PCI ID `8086:0406`. The configured CBFS mapping is distinct from the internal PCI ID. The original NEC VBIOS also works; the exact published 26.09-953 reference ROM used the optional newer T480 variant.

| Legacy VBIOS | Version | Internal PCI ID | CBFS mapping | SHA-256 |
| --- | --- | --- | --- | --- |
| NEC VersaPro VX-2 (standard) | Build 1051 | `8086:5917` | `8086:5917` | `35a56f16410dc7ac41c987c49eeb55627b9f16efa312c6100ac81c035e773445` |
| Lenovo ThinkPad T480 (optional) | Build 1063 | `8086:0406` | `8086:0406` | `ce080d5e13b21e3bae3d5371fd059270e29649efad3d41dce040b53681410fea` |

The original NEC Build 1051 reference file is 65,536 bytes (64 KiB). Extract the raw Legacy VGA option ROM, verify its PCI data structure and calculate its SHA-256 checksum. Use the filename and CBFS mapping appropriate to the selected variant.

When using the original NEC VBIOS, set both configuration parameters together:

```ini
CONFIG_VGA_BIOS_ID="8086,5917"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,5917.rom"
```

When using the optional T480 VBIOS, retain the published reference configuration:

```ini
CONFIG_VGA_BIOS_ID="8086,0406"
CONFIG_VGA_BIOS_FILE="3rdparty/blobs/mainboard/nec/vx-2/pci8086,0406.rom"
```

Check the effective `.config` after `olddefconfig`, including when starting from the minimal defconfig. The actual NEC GPU PCI ID remains `8086:5917` in either case. The tested 26.09-953 reference ROM used the T480 variant; changing to the NEC variant changes the binary and requires validation of the resulting build. The previous stable 26.09-928 image remains the recovery and comparison baseline.

## Flash region extraction

Example extraction from your own verified 16 MiB original VX-2 SPI dump:

```sh
mkdir extracted
cd extracted
ifdtool -x /path/to/your-own-vx2-full-dump.rom
```

`ifdtool` output names vary by version. Confirm region boundaries and record SHA-256 checksums of your extracted files. Compare them with the reference list for diagnostic purposes, not as a requirement for machine-specific data to be identical. If the flash layout or HAP state differs from the intended build configuration, investigate before proceeding. Never change a blob simply to force a checksum match.

The separate testboard files `descriptor_testmb_hap.bin`, `gbe_testmb.bin` and `me_testmb.bin` are not included or used in the stable reference build. Do not mix them with product notebook inputs. Do not put a source SPI image, extracted blob, OEM key, UUID, or device-specific identity value in a public update package.
