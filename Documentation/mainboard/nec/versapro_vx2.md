# NEC VersaPro VX-2

26.09-974 STABLE retains the 132-command NEC ALC293 initialization, both microphones, automatic jack switching, HDMI audio and the tested EC, battery and AC adapter paths under Linux and Windows. HDMI video remains unresolved.

The physical ECO button emits E0 17. The debounced GPP_D7 / GPE 0x27 handler and EC request are unchanged from 981; the internal keyboard now advertises NEC's NCT0011 hardware ID. Linux can bind the scan to an OS profile action. The Windows 10 NEC ECO and battery diagnostic applications do not work on Windows 11. See the [compatibility matrix](../../HARDWARE-COMPATIBILITY.md).

CardBus and PCMCIA work in Windows. Linux acceptance requires `pci=realloc=on intel_iommu=off` for all tested cards; disabling IOMMU reduces DMA protection. See the [diagnostic record](../../PROBLEMS-AND-SOLUTIONS.md#cardbus-linux-diagnostics).
