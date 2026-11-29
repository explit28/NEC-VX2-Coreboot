# Windows graphics and `8086:1919`

## Native libgfxinit update (2026-11-29)

The full notebook build 26.09-913 uses native libgfxinit instead of Intel OEM GOP, common 64 MiB DVMT, original NEC VBT, and T480 legacy VBIOS build 1063 (not executed, mapped CBFS ID 8086:0406). The generic IGD ACPI _ROM generator call is included. The owner reports working display outputs but Windows Intel UHD 620 still reports Code 43. Native initialization is preferred for subsequent tests. The combined test does not establish which individual changes affected the runtime state; neither actual _ROM exposure nor Windows consumption is verified. Next capture should verify the generated AML and compare the OEM and native coreboot handoff states. See [build provenance](build-provenance.md).

## Earlier OEM-GOP findings

Windows boots on the NEC VersaPro VX-2, but the Intel UHD 620 (`8086:5917`) driver reports Code 43. The owner reports that both available Intel Windows drivers work under the original NEC BIOS; an older driver can cause `VIDEO_TDR_FAILURE` under Coreboot. Linux graphics acceleration works with the tested OEM-GOP configuration. The same Code 43 remained with the OEM GOP, matching OEM VBT and GOP, and with the legacy VGA option ROM embedded but not executed. The hypothesis that stale or mismatched GOP/VBT binaries explain the issue was not supported by the byte comparison and should not be repeated as an established cause.

The earlier OEM-GOP reference uses Coreboot/FSP System Agent initialization and Coreboot's generic IGD OpRegion/ACPI path, then runs the Intel OEM GOP through EDK2. The OEM BIOS has additional System Agent PEI/DXE initialization and OEM ACPI graphics methods, including `SANV`/`IGDM`, a larger OpRegion declaration and an IGD `_DSM`. These are implementation differences, not proof that missing OEM AML or a particular FSP setting causes Code 43. The effective graphics state at Windows driver start (PCI configuration, OpRegion contents, GGC/DVMT/GGTT reservations, DMAR/VT-d, and the memory map after GOP) has not been captured as a matched OEM/Coreboot pair.

## OEM binary comparison and legacy VBIOS test

The reported extraction used only `VX-2_121_C1KS88C0043_ME_11_8_97_4339.bin` as the OEM source. GOP (69,568 bytes), VBT (4,608 bytes), and legacy VBIOS (65,536 bytes) matched the active local blobs byte-for-byte. The GOP extracted from the tested EDK2 payload also matched. The 4,449-byte alternative VBT copy matches the first 4,449 bytes of the 4,608-byte image; the difference is trailing data. No numerical GOP version string was established.

The legacy VBIOS has a valid checksum and primary PCIR ID `8086:0406`; the final detailed inspection found no separate device-ID list. Coreboot maps the actual IGD ID `8086:5917` to `8086:0406`. The test embeds the unmodified ROM as `pci8086,5917.rom` in CBFS, with `CONFIG_VGA_BIOS=y`, `CONFIG_NO_GFX_INIT=y` and `CONFIG_VGA_ROM_RUN` disabled. Its reported SHA-256 is `35a56f16410dc7ac41c987c49eeb55627b9f16efa312c6100ac81c035e773445`. The owner reports unchanged Code 43 after testing. Presence in CBFS does not prove OS access through the PCI ROM BAR, shadow memory, UEFI protocols or ACPI. Those runtime paths remain to be verified.

## Related Coreboot ThinkPad code

The local upstream source contains the Kaby Lake `sklkbl_thinkpad` path used by T480, T480s, T580 and X280 variants. Its shared SoC code enables the internal graphics FSP path and defaults to 64 MiB stolen memory; the currently published NEC board hook selects 128 MiB (`IGD_SM_128MB`), not 32 MiB. Earlier OEM analysis indicated a 32 MiB policy; the two values must not be conflated. The effective runtime reservation still needs a matched readback. The boards use separate VBT/GPIO data. The X280 is the closest IGD-only source reference; T480/T480s/T580 have optional discrete-GPU paths. This is a source/configuration comparison only: no reliable public evidence of Windows Intel graphics acceleration on those Coreboot builds was found in the available project records, so their existence is not cited as proof of Windows support.

## Next useful comparison

A targeted read-only capture should compare the original NEC BIOS and Coreboot at the point after GOP and before Windows starts:

1. IGD PCI `00:02.0`: subsystem ID, Command, BAR0/BAR2, ASLS and SWSCI, plus the ASLS OpRegion header/mailboxes.
2. Host/IGD GGC, BDSM, BGSM, TOLUD and GT stolen-memory readback; EFI memory map and the full exposed DMAR table/RMRR/DRHD scopes.
3. Actual FSP-M/FSP-S graphics UPD values and PCI/graphics state after GOP, including display power, AUX, DDI and CDCLK only where comparable OEM values can be captured.
4. DSDT/SSDT inventory and methods that the Windows driver can reach.

Existing analysis shows the OEM and Coreboot memory maps can be internally consistent, but the required same-boot Windows handoff captures are incomplete. A display working in GOP or Linux does not by itself establish a Windows-compatible runtime handoff. Avoid combining OpRegion, DVMT, VBT, GOP and ACPI changes in one test.

## Intel multimedia / Imaging Signal Processor `8086:1919`

The device remains visible under Windows even though the board devicetree includes `device ref imgu off`. In this Coreboot revision, Skylake `chip.c` maps the `imgu` devicetree enable state into FSP-S `SaImguEnable` using `is_devfn_enabled(SA_DEVFN_IMGU)`. The intended disable path is therefore already present at source level. Because the device still enumerated in the owner's test, do not add another board-specific PCI hide/remove workaround without checking the resolved devicetree, effective FSP-S UPD, and post-FSP PCI configuration on that exact build. The reason the FSP-requested disable did not produce the observed OS result remains open.

A Microsoft Update Catalog package for **Intel Imaging Signal Processor 2500**, version `30.18305.6.5127`, has an INF match for `PCI\VEN_8086&DEV_1919`. The owner subsequently confirmed successful driver installation and recognition as Intel Imaging Signal Processor 2500 on the VX-2. The exact installed driver version was not separately read back; the version above identifies the previously recommended package. Imaging functionality and the reason the device remains enumerated have not been verified. No additional firmware patch is required merely to resolve the missing-driver issue. [Search the Microsoft Update Catalog](https://www.catalog.update.microsoft.com/Search.aspx?q=PCI%5CVEN_8086%26DEV_1919). Do not describe it as a confirmed NEC/OEM driver or as fixing Code 43.

## Evidence and references

- [Microsoft: Device Manager Code 43](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/cm-prob-failed-post-start)
- [Intel Skylake IGD OpRegion specification](https://cdrdv2-public.intel.com/728117/skl_opregion_rev0p5.pdf)
- [Linux i915 documentation](https://www.kernel.org/doc/html/v6.15/gpu/i915.html)

Earlier IGD NVS, ACPI `_DSM`, SWSCI and EDK2 experiments remain in the local development backup and public archive history; they are not part of the current clean Coreboot source snapshot. Windows Intel UHD 620 Code 43 remains unresolved. The missing-driver issue for `8086:1919` is resolved according to the owner; OEM-equivalent device hiding and imaging functionality remain unverified.
