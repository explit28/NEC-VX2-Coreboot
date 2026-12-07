# Firmware inputs and local extraction

Do not publish full firmware ROMs, SPI dumps, proprietary VBIOS files or board-specific input blobs. For a local build, use a verified full SPI backup from the same NEC VX-2. Keep a read-only recovery copy. Do not use another notebook's descriptor, ME, GbE or VBT.

| Input | Local source | Coreboot placement |
| --- | --- | --- |
| Flash Descriptor with HAP state | Extract from the target's own 16 MiB SPI dump using `ifdtool -x` | `3rdparty/blobs/mainboard/nec/vx-2/descriptor_hap.bin` |
| Intel ME | Extract the ME region from the same dump using `ifdtool -x` | `3rdparty/blobs/mainboard/nec/vx-2/me.bin` |
| GbE | Extract the GbE region from the same dump using `ifdtool -x` | `3rdparty/blobs/mainboard/nec/vx-2/gbe.bin` |
| NEC VBT | Extract the raw section from your own original VX-2 firmware using UEFIExtract; see below | `src/mainboard/nec/versapro_vx2/vbt.bin` |
| FSP and microcode | Use the pinned coreboot submodules | Coreboot submodule paths |
| EDK2, edk2-platforms and iPXE | Use the revisions recorded in the current configuration and reference files | External payload paths |

## NEC VBT local extraction and rights

The source patch selects the VBT from the mainboard directory. The binary is intentionally not included in this repository: no NEC redistribution grant has been established. The firmware build requires the original VBT, but local extraction and possession do not grant permission to redistribute it. Coreboot's `3rdparty/blobs/README.md` requires a distribution license that allows unlimited redistribution. `Documentation/index.md` describes project-distributed blobs as redistributable, and `Documentation/getting_started/site-local.md` directs non-redistributable files to local site-local storage. Comparable mainboards use board-specific VBT files or Kconfig paths, but those conventions do not establish rights for this NEC binary. Its license and distribution grant remain unknown; keep it local until rights are documented.

Extract it only for local use from your own original VX-2 firmware image:

1. Run UEFIExtract on your own verified VX-2 firmware image or firmware volume.
2. Locate the VBT file/section with GUID `878AC2CC-5343-46F2-B563-51F89DAF56BA` and extract its raw VBT section, not an enclosing FFS/FV container.
3. Copy the extracted bytes to `src/mainboard/nec/versapro_vx2/vbt.bin` in the coreboot source tree.
4. Verify the file is 4,608 bytes and SHA-256 `407ceb6c1a3eafafc9aa441207bc23d69728465ebc046997d300b7052da2ad33`.
5. Keep the extracted binary local. Do not upload it to GitHub, Gerrit or another public source tree without documented redistribution rights.

The expected checksum identifies the tested NEC VBT. It does not establish its license or authorize distribution. Confirm rights before submitting the binary upstream; until then, the NEC board patch is not ready for Gerrit submission.

## Descriptor regions

For local region extraction, use `ifdtool` on the target's own backup and heed the region names printed by that version:

```sh
mkdir extracted
cd extracted
ifdtool -x /path/to/your-own-vx2-spi-backup.rom
sha256sum flashregion_*
```

Reference checksums are diagnostic. Do not change machine-specific data just to match them. The current graphics configuration disables `CONFIG_VGA_BIOS`; no Legacy VBIOS extraction or GOP driver is needed.
