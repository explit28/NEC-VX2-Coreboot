# Problems and solutions

## Coreboot logo did not appear in the EDK2 boot screen

The embedded BMP was not included as an EDK2 payload prerequisite when `EDK2_CBFS_ASSETS` was disabled. If an older `UEFIPAYLOAD.fd` already existed, changing `CONFIG_EDK2_BOOTSPLASH_FILE` could leave the payload stale. Patch 0006 makes the configured logo file a prerequisite of the EDK2 payload target. The final reference build log records `BOOTSPLASH_IMAGE=TRUE`; the actual EDK2 module list includes `LogoDxe` and `BootSplashConfigDxe`.

## Windows Intel graphics Code 43

The owner reports that Code 43 is resolved on the final tested 26.09-913 build. The release records the complete working configuration and source inputs; it does not attribute the result to one change as the proven sole cause.

## EDK2 modules in the stable profile

The published EDK2 module list is the inventory from the tested payload. It includes `LogoDxe` and `BootSplashConfigDxe`; it contains no NEC panel DXE, NEC diagnostic DXE, or proprietary Intel GOP. The stable configuration leaves `CONFIG_EDK2_CUSTOM_BUILD_PARAMS` empty.

## ACPI option-ROM runtime behavior

The generic Intel IGD `_ROM` generation is included in the source and the stable build. The package's static build evidence does not confirm that the method was present in live ACPI tables or consumed by Windows on the notebook.
