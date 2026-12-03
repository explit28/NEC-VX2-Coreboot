# ROM comparison

Tested reference: coreboot 26.09-928 (SHA-256 listed in [ROM-SHA256.txt](ROM-SHA256.txt)). The comparison was performed before hardware testing.
BASIS: protected 26.09-913 reference ROM.

## Firmware regions

The two images are both exactly 16,777,216 bytes. FMAP tables are byte-identical (SHA-256 d79a429d18586555e6bdd0707ec343ac1c2b6ac15be43371dcec5b138eece478). Region offsets and lengths are unchanged.

SI_DESC, SI_GBE, SI_ME, RW_MRC_CACHE and SMMSTORE are IDENTICAL by extracted-region SHA-256. Therefore the Flash Descriptor, GbE, ME/HAP state, MRC cache and variable-store region are unchanged. Their hashes are listed in the table below.

| Region | BASIS SHA-256 | Candidate SHA-256 | Result |
|---|---|---|---|
| SI_DESC | 8369dbab432fd94db5d974297102cef0dcba991767d215cc088fea0278ca3d2a | 8369dbab432fd94db5d974297102cef0dcba991767d215cc088fea0278ca3d2a | IDENTICAL |
| SI_GBE | a0f7ea3a037c697e515e5ca826f05dddf9caf696f1c279be80d52f94cd110dda | a0f7ea3a037c697e515e5ca826f05dddf9caf696f1c279be80d52f94cd110dda | IDENTICAL |
| SI_ME | fff6c1eb6dfa9fae6977c5805a3e3a7ad1bb04eb8e73ad54bbe6b460c74c21ab | fff6c1eb6dfa9fae6977c5805a3e3a7ad1bb04eb8e73ad54bbe6b460c74c21ab | IDENTICAL |
| RW_MRC_CACHE | 71189f7fb6aed638640078fba3a35fda6c39c8962e74dcc75935aac948da9063 | 71189f7fb6aed638640078fba3a35fda6c39c8962e74dcc75935aac948da9063 | IDENTICAL |
| SMMSTORE | 043e238a765f7cfbc62596a50e53c8ffb6b188a99357b0ebede251725d67589f | 043e238a765f7cfbc62596a50e53c8ffb6b188a99357b0ebede251725d67589f | IDENTICAL |

FMAP region layout, the embedded descriptor/ME/GbE, and the 16 MiB map are unchanged. No testboard-specific flash regions were used.

## CBFS and ACPI

The complete extracted CBFS inventory is in [CBFS-COMPARISON.txt](CBFS-COMPARISON.txt). Eight named entries are IDENTICAL, including CPU microcode, Intel FIT, DSDT, FSP-M, FSP-S, VBT and T480 legacy VBIOS. The VBT and VBIOS extracted content hashes match the BASIS inputs. Eight entries differ: bootblock, build_info, config, fallback/payload, postcar, ramstage, romstage and revision. The first and stage/payload changes are EXPECTED UPSTREAM CHANGE / EXPECTED PATCH CLEANUP; build_info, revision and path-only config differences are EXPECTED BUILD METADATA CHANGE. No CBFS file was unexpectedly added or removed.

The DSDT is byte-identical to the BASIS DSDT (SHA-256 83e8f82978a705c58bdc66ed8024797d811fe411b9deaf78affb51668332879a). The source keeps the reference IGD _DSM and the COM1 PNP0501 resources. Generic IGD _ROM remains implemented in the final Intel commit.

## Configuration and FSP

All 752 effective Kconfig symbols were compared. 750 values are unchanged. The only two differences are CONFIG_PAYLOAD_FILE and CONFIG_VGA_BIOS_FILE paths: the candidate points to its fresh UEFIPAYLOAD.fd and repository-relative T480 ROM. The embedded T480 VBIOS bytes themselves are IDENTICAL. Native libgfxinit, original NEC VBT, disabled legacy VBIOS execution, iPXE, logo, ESC boot manager, Shell, Secure Boot support, SMMSTORE and TPM configuration remain effective.

No mainboard DVMT override is present. The common Skylake FSP parameter code selects the 64 MiB default; no new FSP-M/FSP-S binary is introduced. FSP-M and FSP-S extracted CBFS entries are byte-identical to BASIS. Runtime FSP-UPD values still require hardware/log validation.

## EDK2

See [EDK2-COMPARISON.txt](EDK2-COMPARISON.txt) and [edk2-module-list.txt](edk2-module-list.txt). The fresh 10 MiB payload has the same 100 module Name/INF pairs as the saved BASIS module inventory. 90 FFS module GUIDs were found in both actual payload volumes; six build-report records have no corresponding FFS file in either volume. No candidate-only or reference-only FFS module GUID was found.

The generated EDK2 LogoDxe FFS is present at the same offset in both payloads. Its .text, .rsrc and .reloc sections match; .rsrc hash is 79f01eb2e16a841b4ba87d4a361f95f4f45940aa8d747d7b1df42e08058edccf. The .data section differs in build metadata. The fresh candidate fallback/payload contains the entire candidate UEFIPAYLOAD.fd byte-for-byte at offset 8192. Logo source, conversion and embedding evidence is in the EDK2 report.

Shell, UefiPxeBcDxe/iPXE, BootManagerMenuApp and SecureBootConfigDxe remain present in the fresh build. ESC handling is configured with PcdBootManagerEscape=1. These were static checks performed before flashing; the subsequent runtime test is recorded in the release notes.

## Remaining static limits

Dynamic ACPI tables, real PCI bus/resource allocation, display output, Windows driver behavior, and runtime suspend/resume cannot be proven from ROM bytes alone. The HDMI no-image result is a known pre-existing issue and is not counted as a candidate regression.

Static assessment before flashing: no unexpected difference was found in the critical firmware regions or static configuration. Subsequent release status: the exact 26.09-928 ROM was flashed and passed hardware testing on 2026-11-30. The image is the stable project reference; HDMI remains a known open issue.
