# Tested 981 versus consolidated 965 validation

The prior validation compared both 16 MiB images. The descriptor, GbE, ME, FMAP, MRC cache and SMMSTORE matched. The 17,490 different bytes were confined to COREBOOT; linked stage differences traced to version/time fields and consequent compression and metadata changes. DSDT, EDK2 payload, FSP-M/S, microcode, FIT, VBT and the active ramstage HDA command stream matched. The complete effective configuration matched. Only the original 981 binary was physically tested in this comparison. [Image identities](../BUILD-VERSION.md).
