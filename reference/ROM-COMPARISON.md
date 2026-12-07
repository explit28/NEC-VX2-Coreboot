# Tested 969 versus previous 981 STABLE

Both MAIN ROMs are 16,777,216 bytes; 17,498 changed bytes are confined to COREBOOT. Descriptor/HAP, GbE, ME, FMAP, MRC cache, SMMSTORE, CBFS member list, EDK2 payload, FSP-M/S, FIT, microcode, NEC VBT and all 132 active OEM HDA commands match. Linked stage differences are build/version metadata. In the DSDT only the keyboard hardware ID and resulting checksum change; keyboard resources, compatible ID, GPE routing and EC/battery handling are unchanged. There are no diagnostic counters. See [release identities](../BUILD-VERSION.md).
