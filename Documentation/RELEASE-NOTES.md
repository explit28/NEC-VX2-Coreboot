# Release notes

## 26.09-974 LATEST STABLE — 2026-12-08

The exact tested MAIN ROM was promoted without rebuilding. CardBus review corrections program all four Type 2 windows with decode disabled, close absent or invalid windows, and use the existing STORED contract instead of temporary FIXED flags. A separate allocator correction prevents repeated relocation of a child resource; window sizing is unchanged.

Windows CardBus and PCMCIA work. Linux recognizes 16-bit cards with `pci=realloc=on`; all tested cards including USB 2.0 mouse and flash drive work with `pci=realloc=on intel_iommu=off`. This is a temporary workaround with reduced DMA protection, not unconditional compatibility. HDMI video remains unresolved.

Source: `a960ffbdf0260cf1d26f1c7da6acc3d3d71a2b13`. Official integration base: `8c6f33f0419bf166bd49888d1fe9bcd12c63d0cb`. Size: 16,777,216 bytes. SHA-256: `0838994a3f5b660f588b425a09c7ec319b6e427d9513e984d7a8c1773fb500da`. The 969 recovery archive was checksum-verified.

Gerrit upload succeeded on 2026-12-08: [Allocator #97996](https://review.coreboot.org/c/coreboot/+/97996) → [CardBus #97774](https://review.coreboot.org/c/coreboot/+/97774) → [NEC mainboard #97759](https://review.coreboot.org/c/coreboot/+/97759). The earlier approvals were reset on upload. Local register tests, 18 memrange cases, stable/extended lint, documentation and checkpatch style checks passed. The review series reproduces the tested tree when applied to the integration base. See [Linux diagnostics](PROBLEMS-AND-SOLUTIONS.md#cardbus-linux-diagnostics) and [source validation](../reference/source-series-validation.md).

## Previous 26.09-969 STABLE — 2026-12-07

ExPLIT promoted the exact functional MAIN ROM after physical testing. Previously supported Linux and Windows hardware remains functional, including the full OEM audio sequence, battery and adapter reporting, charging light, and suspend/resume. The keyboard exposes NEC’s NCT0011 hardware ID and the physical ECO button generates E0 17. Linux can bind that event to operating-system power profiles. The original NEC ECO Mode Setting Tool and battery diagnostic utility do not work on Windows 11. HDMI audio works; HDMI video remains unresolved.

Source: `e3fc940abf9fe2b4dc28708c89db452b31c411e7`. Official base: `14b161360b208d1613e84e3db65352eca3ad9882`. Size: 16,777,216 bytes. SHA-256: `f725e4c0351891fdce8ca5db28e218d7eda3e392c4fffe24da6e790b691e97dc`. The consolidated commit history accounts for the lower version. No ROM was rebuilt for promotion. The former 981 remains a recovery release.

## Previous 26.09-981 STABLE — 2026-12-07

The owner hardware-tested the complete firmware under Linux and Windows. NEC’s full ALC293 initialization enables headphone playback, jack detection, automatic output switching and internal microphone capture. ACPI battery reporting, AC adapter detection, EC initialization, charging LED operation and power management were validated. Both systems passed the external microphone, volume, mute, audio after resume, RJ45 Ethernet, internal keyboard and touchpad, suspend/resume, shutdown and HDMI audio tests. At the time of the 981 test, ECO button functionality was under investigation; HDMI video remains unresolved.

The displayed version is derived from the release tag and Git distance without a hash suffix. The existing board review was updated to [patch set 9](https://review.coreboot.org/c/coreboot/+/97759/9); the four latest review requests were addressed (HDA table, VBT provenance, Kconfig ordering and standard VBT path).

Size: 16,777,216 bytes. SHA-256: `225eec6c3b0660497bca29704f11266d91da4a6485920bb91280578a42b2cff0`. Tested source: `00c0cc49450b73a7b84331b5b9c4b986c2a835c4`.

## Historical stable release 26.09-965 — 2026-12-05

coreboot 26.09-965 was the stable project release for the NEC VersaPro VX-2 / Compal LA-C423P. The 16 MiB VBIOS-free ROM has SHA-256 `53b275501b4185e4fc7545d15c055af6fc94017785a95c1a7c4d6301f28861b6` and passed physical hardware testing under Windows and Linux on 2026-12-05. Windows Intel UHD 620 acceleration works without Code 43; Linux graphics works. Previously supported hardware remains functional.

The embedded Legacy VBIOS is removed. The firmware uses native libgfxinit and the original NEC VBT. It retains the common 64 MiB DVMT default, existing MrChromebox EDK2 revision, coreboot logo, ESC Boot Manager, LVGL renderer, UEFI Shell, iPXE, Secure Boot, SMMSTORE, TPM 2.0, Intel ME/HAP and flash configuration. The physical GPU remains `8086:5917`. HDMI output remains unresolved; no successful HDMI video output was reported.

The optional ThinkPad L570 Chicony webcam retrofit remains supported: `04f2:b5ab`, HS07, USB2 entry `[6]`, `USB2_PORT_MID(OC_SKIP)`. The detailed compatibility matrix is in [HARDWARE-COMPATIBILITY.md](HARDWARE-COMPATIBILITY.md).

Previous stable 26.09-953 and 26.09-928 images remain preserved locally for recovery. This GitHub repository contains no ROM, SPI dump, Legacy VBIOS or NEC VBT binary. VBT rights remain unconfirmed; build users must perform the documented local extraction and placement procedure.
