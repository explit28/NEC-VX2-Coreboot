# NEC VersaPro VX-2 — Stable Release 26.09

Reference firmware version: `26.09-913`  
Coreboot source commit: `d409088c277026aa0adf4d11538f4a95e11d746d`  
Tested ROM SHA-256: see `../reference/ROM-SHA256.txt` (ROM not included).

- Owner reports the Coreboot logo appears in the EDK2 boot screen and the ESC boot menu works.
- Owner reports Windows Intel UHD 620 Code 43 is resolved on the final tested firmware. No single change is claimed as the sole cause.
- Stable configuration uses libgfxinit, the NEC notebook VBT, the common 64 MiB DVMT setting, T480 Legacy VBIOS Build 1063 as a non-executed option ROM, and iPXE.
- `CONFIG_EDK2_CUSTOM_BUILD_PARAMS` is empty. NEC panel/diagnostic DXEs and proprietary Intel GOP are not selected.
- The complete EDK2 module list and CBFS inventory are included as reference text.
- The listed VX-2 hardware and functional tests were confirmed by the owner on 2026-11-30, except HDMI video output, which remains under investigation.

The package contains no complete ROM or proprietary firmware input binaries. Review `HARDWARE-COMPATIBILITY.md` for the scope of confirmed hardware results and scope limitations.

Patch series maintenance (2026-11-30): patch 0001 omits the experimental DVMT override; patch 0005 now contains only the generic IGD ACPI `_ROM` integration. The locally validated source tree `1ffcdf6987c77aa560d82709696b34584cf39190` matches the stable reference including its local source edits. No new firmware was built or flashed; the reference ROM and configurations are unchanged.
