# Stable project release 26.09-928 — 2026-11-30

This source package rebases the NEC VersaPro VX-2 port onto official Coreboot main 54d8aa82a1963837c9c46e033f2995633604e428. It retains three logical commits: generic CardBus window programming, the NEC board port with COM1 ACPI, and generic Intel IGD ACPI _ROM.

The release retains the effective 26.09-913 configuration and the SHA-verified target firmware inputs. It removes the historical forced SD bus number, 128 MiB DVMT override and EDK2 bootsplash dependency patch. COM1 is folded into the board commit. The generic IGD _ROM change remains independent.

The local fresh build produced a 16 MiB ROM with SHA-256 6897d3218f95047f9542c4f6308642f8bbc91c4b61729c952fe33ae75df38729. Critical flash regions, FMAP, DSDT, FSP-M/S, microcode, VBT and T480 Legacy VBIOS matched the protected BASIS image. The port developer subsequently flashed this exact ROM and confirmed successful hardware testing on 2026-11-30. The release is stable for the tested VX-2 system; HDMI video output remains a known open issue.

Historical 26.09-913 Linux/Windows results, the Windows UHD 620 Code 43 troubleshooting history, screenshots and HDMI status remain preserved. Hardware validation was performed by ExPLIT, the Coreboot port developer; individual new-build test logs are not included in this repository. The separate Roda RK9 build was not completed due to unavailable isolated x86_32 toolchain and matching iASL. The new common Intel FSP framebuffer HOB guard was identified as a potential runtime change during static review; no regression was reported in the tested VX-2. No single change is claimed as the proven sole cause of the earlier Windows graphics issue.

This release publishes the exact three validated source patches and configurations without changing their bytes. The in-tree mainboard documentation in the original commit predates the new hardware test. The three commits were submitted for independent Gerrit review on 2026-11-30; this is not an official merged Coreboot release.
