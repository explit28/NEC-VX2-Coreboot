/* SPDX-License-Identifier: GPL-2.0-only */
/* Minimal OS notifications for OEM EC query codes with known semantics. */
Method (_Q22, 0, NotSerialized)
{
	If (\_SB.PCI0.LPCB.EC.BAT0.BPRS)
	{
		Notify (\_SB.PCI0.LPCB.EC.BAT0, 0x80)
	}
}

Method (_Q24, 0, NotSerialized)
{
	Notify (\_SB.PCI0.LPCB.EC.BAT0, 0x80)
}

Method (_Q4A, 0, NotSerialized)
{
	Notify (\_SB.PCI0.LPCB.EC.BAT0, 0x81)
}

Method (_Q4B, 0, NotSerialized)
{
	Notify (\_SB.PCI0.LPCB.EC.BAT0, 0x80)
}

/* OEM Q26/Q27 are the adapter-state events; omit unrelated policy calls. */
Method (_Q26, 0, NotSerialized)
{
	Sleep (0x01F4)
	Notify (\_SB.PCI0.LPCB.EC.AC, 0x80)
}

Method (_Q27, 0, NotSerialized)
{
	Sleep (0x01F4)
	Notify (\_SB.PCI0.LPCB.EC.AC, 0x80)
}
