# Effective configuration comparison

The complete effective Kconfig for stable 26.09-953 and promoted 26.09-965 was compared. Seven values differ, all from requested VBT relocation and Legacy VBIOS removal.

| Symbol | 26.09-953 | 26.09-965 | Reason |
|---|---|---|---|
| `CONFIG_INTEL_GMA_HAVE_VBT` | absent | `y` | Board selects its mainboard VBT. |
| `CONFIG_INTEL_GMA_VBT_FILE` | blob tree VBT path | `src/mainboard/nec/versapro_vx2/vbt.bin` | Relocated, byte-identical NEC VBT. |
| `CONFIG_VGA_BIOS` | `y` | `n` | Legacy VBIOS removed. |
| `CONFIG_VGA_BIOS_DGPU` | `n` | absent | Hidden when `CONFIG_VGA_BIOS=n`. |
| `CONFIG_VGA_BIOS_FILE` | T480 Legacy VBIOS path | absent | No VBIOS file configured. |
| `CONFIG_VGA_BIOS_SECOND` | `n` | absent | Hidden when `CONFIG_VGA_BIOS=n`. |
| `CONFIG_VGA_ROM_RUN_DEFAULT` | `y` | absent | Hidden when `CONFIG_VGA_BIOS=n`. |

All other effective Kconfig values match, including 16 MiB ROM / 8 MiB BIOS layout, common 64 MiB DVMT, native libgfxinit, EDK2 revision and payload settings, boot logo, ESC Boot Manager, LVGL, Shell, iPXE, Secure Boot, SMMSTORE, TPM 2.0, ME/HAP, GPIO, PCI resource allocation, USB2/USB3, storage and webcam entry `[6]` at HS07 using `USB2_PORT_MID(OC_SKIP)`.

The full current configuration uses repository-relative paths; machine-specific paths from the clean test build are preserved in the local archive. The minimal defconfig does not set a VBIOS ID or file path. The effective Kconfig may display the SoC's hidden default `CONFIG_VGA_BIOS_ID="8086,0406"`; with `CONFIG_VGA_BIOS=n` it does not select, map or spoof a GPU. The actual GPU remains `8086:5917`.
