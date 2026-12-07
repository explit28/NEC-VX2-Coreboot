# Effective firmware configuration

The archived 981 full configuration SHA-256 is `08d71de6ba552c0dac963dd1e596de8f97fb48ddc0a6dbd5bdac3e759fa0ca71`. The versioned public copy and the unversioned alias are identical. Exactly four string values were relocated: IFD_BIN_PATH, ME_BIN_PATH and GBE_BIN_PATH point into the documented per-board blob directory; PAYLOAD_FILE points to build/vx2/UEFIPAYLOAD.fd. No other lines changed. The minimal defconfig expands to the same full config for that object directory.

The tested descriptor/HAP, ME, GbE, FMAP, CBFS, native libgfxinit, default 64 MiB DVMT and NEC VBT are retained. No Legacy VBIOS or proprietary GOP is selected. The NEC board selects active HDA and includes the EC, AC and battery implementation. MrChromebox EDK2 revision 57642656c3ddc5d55aeb2e8c3fb86c81276da4a7, edk2-platforms revision 4db2845d14425599238be86b8a73d288f7c0b4a6, logo, ESC Boot Manager, LVGL, UEFI Shell, iPXE, Secure Boot, SMMSTORE and TPM 2.0 are unchanged.

Raw tested UEFIPAYLOAD.fd SHA-256: 191a9132bc71292e0c7076fe4e15571ac11109cfb62946d1211da366d1b8314a. Extracted CBFS fallback/payload SHA-256: 60679ac55cfabd7e37e97871d0d0f40c1a474dabdea8d972ab19c5d6bd1aee30 (CBFS payload format).
