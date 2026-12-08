# Effective firmware configuration

The 974 integration build used the exact same effective configuration as 969. The existing public configuration files remain unchanged.

The archived 969 full configuration SHA-256 is `d0b953cc89fce1e6ecfb6871a750a2cb1e2c9373daa890fe8211f1ba7a6c7b1b`. The versioned public copy and the unversioned alias are identical. Exactly four string values were relocated: IFD_BIN_PATH, ME_BIN_PATH and GBE_BIN_PATH point into the documented per-board blob directory; PAYLOAD_FILE points to build/vx2/UEFIPAYLOAD.fd. No other lines changed. The minimal defconfig expands to the same full config for that object directory.

Relative to 981, only CONFIG_PS2K_EISAID changes (PNP0303 to NCT0011). No symbols were added or removed.

The tested descriptor/HAP, ME, GbE, FMAP, CBFS, native libgfxinit, default 64 MiB DVMT and NEC VBT are retained. No Legacy VBIOS or proprietary GOP is selected. The NEC board selects active HDA and includes the EC, AC and battery implementation. MrChromebox EDK2 revision 57642656c3ddc5d55aeb2e8c3fb86c81276da4a7, edk2-platforms revision 4db2845d14425599238be86b8a73d288f7c0b4a6, logo, ESC Boot Manager, LVGL, UEFI Shell, iPXE, Secure Boot, SMMSTORE and TPM 2.0 are unchanged.

Raw tested UEFIPAYLOAD.fd SHA-256: 191a9132bc71292e0c7076fe4e15571ac11109cfb62946d1211da366d1b8314a. Stored CBFS fallback/payload SHA-256: a863cbb168fcaad26765085552eb20515518aae4e8bba2b1ed7601538d9eefb8 (2,264,604 bytes).
