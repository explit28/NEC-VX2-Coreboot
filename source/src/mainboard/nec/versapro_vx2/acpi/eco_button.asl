/* SPDX-License-Identifier: GPL-2.0-only */
/* NEC OEM ECO switch on active-low, edge-triggered GPP_D7 / GPE 0x27. */
Method (_L27, 0, Serialized)
{
	/* Match OEM's four-sample, 25 ms debounce and held-button condition. */
	Local0 = Zero
	Local1 = 4
	While ((Local1 != Zero) && (Local0 == Zero))
	{
		/* Native coreboot GRXS reads the same DW0 RX bit as OEM GGIV. */
		If (\_SB.PCI0.GRXS (79) != Zero)
		{
			Local0 = One
		}

		Sleep (0x19)
		Local1--
	}

	/* OEM's only ECO action is the 8-bit write to ECMB offset 0xBBE. */
	If (Local0 == Zero)
	{
		\_SB.PCI0.LPCB.EC.ECOB = 0xAA
	}
}
