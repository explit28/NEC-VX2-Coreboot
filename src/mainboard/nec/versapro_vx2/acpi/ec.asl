/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * NEC stock ECDT (TP-N28): EC at \_SB.PCI0.LPCB.EC,
 * command/status port 0x66, data port 0x62, GPE 0x50.
 * EC fields, battery, thermal and vendor SMI methods are not yet ported.
 * Included automatically by src/soc/intel/skylake/acpi/lpc.asl.
 */
Device (EC)
{
	Name (_HID, EisaId ("PNP0C09"))
	Name (_UID, 0)
	Name (_GPE, 0x50)
	/* DCWL is bit 5 at 0xFE80013A in the OEM EC memory-mapped region. */
	OperationRegion (WLER, SystemMemory, 0xFE80013A, 1)
	Field (WLER, ByteAcc, NoLock, Preserve)
	{
		WLRG, 8
	}

	/* OEM ECO button action: EC shared-memory byte at offset 0xBBE. */
	OperationRegion (ECMB, SystemMemory, 0xFE800000, 0x1000)
	Field (ECMB, AnyAcc, Lock, Preserve)
	{
		/* OEM OS and EC-ready flags at FE8008A3. */
		Offset (0x8A3),
		OSTY, 4,
		, 2,
		ECRD, 1,
		, 1,
		Offset (0xBBE),
		ECOB, 8
	}

	/* OEM EC mode values: XP=0, Vista=1, Linux=2, Win7=3, Win8=4,
	 * Win8.1=5, Win10 and later Windows=6. */
	Method (OSTP, 0, NotSerialized)
	{
		Local0 = One
		If (_OSI ("Windows 2001"))
		{
			Local0 = Zero
		}
		If (_OSI ("Windows 2001 SP1"))
		{
			Local0 = Zero
		}
		If (_OSI ("Windows 2001 SP2"))
		{
			Local0 = Zero
		}
		If (_OSI ("Windows 2006"))
		{
			Local0 = One
		}
		If (_OSI ("Linux"))
		{
			Local0 = 2
		}
		If (_OSI ("Windows 2009"))
		{
			Local0 = 3
		}
		If (_OSI ("Windows 2012"))
		{
			Local0 = 4
		}
		If (_OSI ("Windows 2013"))
		{
			Local0 = 5
		}
		If (_OSI ("Windows 2015"))
		{
			Local0 = 6
		}
		OSTY = Local0
	}

	/* The NEC EC AML sets ECRD when its memory interface is available. */
	Method (_REG, 2, NotSerialized)
	{
		If (Arg0 == 0)		/* SystemMemory */
		{
			If (Arg1)
			{
				OSTP ()
			}
			ECRD = Arg1
		}
	}

	Method (_INI, 0, Serialized)
	{
		Local0 = WLRG
		If (Local0 != 0xFF)
		{
			WLRG = Local0 | 0x20
		}
	}
	Name (_CRS, ResourceTemplate ()
	{
		IO (Decode16, 0x62, 0x62, 0x01, 0x01)
		IO (Decode16, 0x66, 0x66, 0x01, 0x01)
	})
}
