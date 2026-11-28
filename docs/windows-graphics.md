# Windows graphics and `8086:1919`

## Confirmed status

Windows boots on the NEC VersaPro VX-2, but the Intel UHD 620 (`8086:5917`) driver reports Code 43. The owner reports that both available Intel Windows drivers work under the original NEC BIOS; an older driver can cause `VIDEO_TDR_FAILURE` under Coreboot. Linux graphics acceleration works with the tested OEM-GOP configuration. The same Code 43 remained with the OEM GOP, matching OEM VBT and GOP, and with the legacy VGA option ROM embedded but not executed. The hypothesis that stale or mismatched GOP/VBT binaries explain the issue was not supported by the byte comparison and should not be repeated as an established cause.

The current firmware uses Coreboot/FSP System Agent initialization and Coreboot's generic IGD OpRegion/ACPI path, then runs the Intel OEM GOP through EDK2. The OEM BIOS has additional System Agent PEI/DXE initialization and OEM ACPI graphics methods, including `SANV`/`IGDM`, a larger OpRegion declaration and an IGD `_DSM`. These are implementation differences, not proof that missing OEM AML or a particular FSP setting causes Code 43. The effective graphics state at Windows driver start (PCI configuration, OpRegion contents, GGC/DVMT/GGTT reservations, DMAR/VT-d, and the memory map after GOP) has not been captured as a matched OEM/Coreboot pair.

## Related Coreboot ThinkPad code

The local upstream source contains the Kaby Lake `sklkbl_thinkpad` path used by T480, T480s, T580 and X280 variants. Its shared SoC code enables the internal graphics FSP path and defaults to 64 MiB stolen memory; the NEC board hook selects 32 MiB to match the OEM policy. The boards use separate VBT/GPIO data. The X280 is the closest IGD-only source reference; T480/T480s/T580 have optional discrete-GPU paths. This is a source/configuration comparison only: no reliable public evidence of Windows Intel graphics acceleration on those Coreboot builds was found in the available project records, so their existence is not cited as proof of Windows support.

## Next useful comparison

A targeted read-only capture should compare the original NEC BIOS and Coreboot at the point after GOP and before Windows starts:

1. IGD PCI `00:02.0`: subsystem ID, Command, BAR0/BAR2, ASLS and SWSCI, plus the ASLS OpRegion header/mailboxes.
2. Host/IGD GGC, BDSM, BGSM, TOLUD and GT stolen-memory readback; EFI memory map and the full exposed DMAR table/RMRR/DRHD scopes.
3. Actual FSP-M/FSP-S graphics UPD values and PCI/graphics state after GOP, including display power, AUX, DDI and CDCLK only where comparable OEM values can be captured.
4. DSDT/SSDT inventory and methods that the Windows driver can reach.

Existing analysis shows the OEM and Coreboot memory maps can be internally consistent, but the required same-boot Windows handoff captures are incomplete. A display working in GOP or Linux does not by itself establish a Windows-compatible runtime handoff. Avoid combining OpRegion, DVMT, VBT, GOP and ACPI changes in one test.

## Intel multimedia / Imaging Signal Processor `8086:1919`

The device remains visible under Windows even though the board devicetree includes `device ref imgu off`. In this Coreboot revision, Skylake `chip.c` maps the `imgu` devicetree enable state into FSP-S `SaImguEnable` using `is_devfn_enabled(SA_DEVFN_IMGU)`. The intended disable path is therefore already present at source level. Because the device still enumerated in the owner's test, do not add another board-specific PCI hide/remove workaround without checking the resolved devicetree, effective FSP-S UPD, and post-FSP PCI configuration on that exact build. The reason the FSP-requested disable did not produce the observed OS result remains open.

A Microsoft Update Catalog package for **Intel Imaging Signal Processor 2500**, version `30.18305.6.5127`, has an INF match for `PCI\VEN_8086&DEV_1919`. This is a hardware-ID-compatible candidate, not a confirmed solution: it has not been installed or tested on the VX-2. [Search the Microsoft Update Catalog](https://www.catalog.update.microsoft.com/Search.aspx?q=PCI%5CVEN_8086%26DEV_1919). Do not describe it as a confirmed NEC/OEM driver or as fixing Code 43.

## Evidence and references

- [Microsoft: Device Manager Code 43](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/cm-prob-failed-post-start)
- [Intel Skylake IGD OpRegion specification](https://cdrdv2-public.intel.com/728117/skl_opregion_rev0p5.pdf)
- [Linux i915 documentation](https://www.kernel.org/doc/html/v6.15/gpu/i915.html)

Earlier IGD NVS, ACPI `_DSM`, SWSCI and EDK2 experiments remain in the local development backup and public archive history; they are not part of the current clean Coreboot source snapshot. Windows Intel UHD 620 Code 43 and the visible `8086:1919` device remain open issues.
