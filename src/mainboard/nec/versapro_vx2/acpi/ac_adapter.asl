/* SPDX-License-Identifier: GPL-2.0-only */
/* AC adapter status from the NEC EC shared-memory interface. */
Device (AC)
{
	Name (_HID, "ACPI0003")
	Name (_UID, 0)

	Method (_STA, 0, NotSerialized)
	{
		Return (0x0F)
	}

	/* OEM ECMM: FE800000 + 0x8A2, ADPT is bit 7 (FE8008A3[7]). */
	OperationRegion (ACMM, SystemMemory, 0xFE8008A3, One)
	Field (ACMM, ByteAcc, NoLock, Preserve)
	{
		, 7,
		ADPT, 1
	}

	Method (_PSR, 0, NotSerialized)
	{
		Return (ADPT)
	}
}
