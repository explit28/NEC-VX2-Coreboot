/* SPDX-License-Identifier: GPL-2.0-only */
/* NEC battery methods, following the OEM ECOR mailbox protocol. */
Device (BAT0)
{
	Name (_HID, EisaId ("PNP0C0A"))
	Name (_UID, 0)

	Name (BIFP, Package (0x0D)
	{
		0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1,
		0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1, 1,
		"", "", "", ""
	})
	Name (BSTP, Package (0x04)
	{
		0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
	})
	Name (SERN, Buffer (0x06) {0x20, 0x20, 0x20, 0x20, 0x20, 0})
	Name (BTYP, Buffer (0x05) {0, 0, 0, 0, 0})

	OperationRegion (BREG, SystemMemory, 0xFE800100, 0x0100)
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0x38),
		BSTA, 7,
		BPRS, 1,
		Offset (0x7A),
		BIUC, 8,
		BIDB, 8,
		Offset (0x81),
		HIID, 8
	}
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0xA0),
		SBRC, 16,
		SBFC, 16,
		SBAE, 16,
		SBRS, 16,
		SBAC, 16,
		SBVO, 16,
		SBAF, 16,
		SBBS, 16
	}
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0xA0),
		SBBM, 16,
		SBMD, 16,
		SBCC, 16
	}
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0xA0),
		SBDC, 16,
		SBDV, 16,
		SBOM, 16,
		SBSI, 16,
		SBDT, 16,
		SBSN, 16
	}
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0xA0),
		SBCH, 32
	}
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0xA0),
		SBMN, 128
	}
	Field (BREG, ByteAcc, NoLock, Preserve)
	{
		Offset (0xA0),
		SBDN, 128
	}

	Method (_STA, 0, NotSerialized)
	{
		If (BPRS)
		{
			Return (0x1F)
		}

		Return (0x0F)
	}

	/* OEM BIUL handshake. BIDB is written only after the OEM timeout. */
	Method (BIUL, 1, Serialized)
	{
		Local0 = 0x0A
		While (Local0)
		{
			If (Arg0 == BIUC)
			{
				Return (One)
			}

			Local0--
			If (Local0 == 0)
			{
				BIDB = Arg0
			}
			Sleep (0x14)
		}

		If (Arg0 == BIUC)
		{
			Return (One)
		}

		Return (Zero)
	}

	Mutex (BATM, 0)
	Method (_BIF, 0, Serialized)
	{
		/* Do not wait indefinitely for another battery mailbox caller. */
		Local1 = Package (0x0D)
		{
			0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1,
			0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1, 1,
			"", "", "", ""
		}
		If (Acquire (BATM, 0x03E8))
		{
			Return (Local1)
		}

		Local0 = BIFR ()
		Release (BATM)
		Return (Local0)
	}

	Method (BIFR, 0, NotSerialized)
	{
		/* Start each response with ACPI's unknown-value encoding. */
		BIFP [0] = 0xFFFFFFFF
		BIFP [1] = 0xFFFFFFFF
		BIFP [2] = 0xFFFFFFFF
		BIFP [3] = 1
		BIFP [4] = 0xFFFFFFFF
		BIFP [5] = 0xFFFFFFFF
		BIFP [6] = 0xFFFFFFFF
		BIFP [7] = 1
		BIFP [8] = 1
		BIFP [9] = ""
		BIFP [10] = ""
		BIFP [11] = ""
		BIFP [12] = ""

		If (!BPRS)
		{
			Return (BIFP)
		}

		/* Bound the OEM busy-state wait to 250 ms. */
		Local6 = 0x0A
		While ((BSTA & 0x07) == 0x07)
		{
			If (Local6 == 0)
			{
				Return (BIFP)
			}
			Local6--
			Sleep (0x19)
		}

		/* Select OEM mailbox data with the documented HIID/BIUC/BIDB flow. */
		HIID = 1
		Sleep (0x14)
		If (!BIUL (HIID))
		{
			Return (BIFP)
		}
		Local7 = SBBM
		Local7 >>= 0x0F
		BIFP [0] = (Local7 ^ 1)

		HIID = 0
		Sleep (0x14)
		If (!BIUL (HIID))
		{
			BIFP [0] = 0xFFFFFFFF
			Return (BIFP)
		}
		Local1 = SBFC
		If ((Local1 == 0xFFFF) || (Local1 == 0))
		{
			Local1 = 0xFFFFFFFF
		}
		ElseIf (Local7)
		{
			Local1 *= 0x0A
		}
		BIFP [2] = Local1

		HIID = 2
		Sleep (0x14)
		If (!BIUL (HIID))
		{
			BIFP [1] = 0xFFFFFFFF
			Return (BIFP)
		}
		Local0 = SBDC
		If ((Local0 == 0xFFFF) || (Local0 == 0))
		{
			Local0 = 0xFFFFFFFF
		}
		ElseIf (Local7)
		{
			Local0 *= 0x0A
		}
		BIFP [1] = Local0
		Local4 = SBDV
		If ((Local4 == 0) || (Local4 == 0xFFFF))
		{
			Local4 = 0xFFFFFFFF
		}
		BIFP [4] = Local4
		If ((Local1 != 0xFFFFFFFF) && (Local1 != 0))
		{
			Divide (Local1, 0x14, Local2, BIFP [5])
		}
		If (Local7)
		{
			BIFP [6] = 0xC8
		}
		ElseIf (Local4 != 0xFFFFFFFF)
		{
			Divide (0x00030D40, Local4, Local2, BIFP [6])
		}

		HIID = 6
		Sleep (0x14)
		If (!BIUL (HIID))
		{
			Return (BIFP)
		}
		BIFP [9] = SBDN

		HIID = 4
		Sleep (0x14)
		If (!BIUL (HIID))
		{
			Return (BIFP)
		}
		BTYP = SBCH
		BIFP [11] = BTYP

		HIID = 5
		Sleep (0x14)
		If (!BIUL (HIID))
		{
			Return (BIFP)
		}
		BIFP [12] = SBMN

		/* OEM SBSN is a five-digit decimal serial field. */
		SERN = Buffer (0x06) {0x20, 0x20, 0x20, 0x20, 0x20, 0}
		Local0 = SBSN
		Local2 = 4
		While (Local0)
		{
			Divide (Local0, 0x0A, Local1, Local0)
			SERN [Local2] = (Local1 + 0x30)
			Local2--
		}
		BIFP [10] = SERN

		Return (BIFP)
	}

	Method (_BST, 0, Serialized)
	{
		/* An unavailable mailbox must not expose a previous cached sample. */
		BSTP [0] = 0
		BSTP [1] = 0xFFFFFFFF
		BSTP [2] = 0xFFFFFFFF
		BSTP [3] = 0xFFFFFFFF
		If (Acquire (BATM, 0x03E8))
		{
			Return (BSTP)
		}

		Local0 = BSTR ()
		Release (BATM)
		Return (Local0)
	}

	Method (BSTR, 0, NotSerialized)
	{
		BSTP [0] = 0
		BSTP [1] = 0xFFFFFFFF
		BSTP [2] = 0xFFFFFFFF
		BSTP [3] = 0xFFFFFFFF
		If (!BPRS)
		{
			Return (BSTP)
		}

		Sleep (0x32)
		HIID = 0
		Sleep (0x32)
		If (HIID != 0)
		{
			Return (BSTP)
		}
		If (!BIUL (HIID))
		{
			Return (BSTP)
		}

		Local0 = 0
		If (BSTA & 0x20)
		{
			Local0 = 0x02
		}
		ElseIf (BSTA & 0x40)
		{
			Local0 = 0x01
		}
		If ((BSTA & 0x07) == 0)
		{
			Local0 |= 0x04
		}

		If ((BSTA & 0x07) == 0x07)
		{
			BSTP [0] = 0x04
			BSTP [1] = 0xFFFFFFFF
			BSTP [2] = 0xFFFFFFFF
			BSTP [3] = 0xFFFFFFFF
			Return (BSTP)
		}

		BSTP [0] = Local0
		Local4 = SBVO
		If ((Local4 == 0) || (Local4 == 0xFFFF))
		{
			Local4 = 0xFFFFFFFF
		}
		BSTP [3] = Local4
		If (DerefOf (BIFP [0]) == 0xFFFFFFFF)
		{
			Return (BSTP)
		}

		Local2 = (DerefOf (BIFP [0]) ^ 1)
		Local3 = Local2
		Local1 = SBAC
		If (Local1 == 0xFFFF)
		{
			Local1 = 0xFFFFFFFF
		}
		ElseIf (Local1 >= 0x8000)
		{
			If (Local0 & 0x01)
			{
				Local1 = (0x00010000 - Local1)
			}
			Else
			{
				Local1 = 0
			}
		}
		ElseIf (!(Local0 & 0x02))
		{
			Local1 = 0
		}
		If ((Local2) && (Local4 != 0xFFFFFFFF) &&
		    (Local1 != 0xFFFFFFFF))
		{
			Local1 = ((Local1 * Local4) / 0x03E8)
		}
		ElseIf (Local2)
		{
			Local1 = 0xFFFFFFFF
		}
		BSTP [1] = Local1

		Local2 = SBRC
		If (Local2 == 0xFFFF)
		{
			Local2 = 0xFFFFFFFF
		}
		ElseIf (Local3)
		{
			Local2 *= 0x0A
		}
		BSTP [2] = Local2
		Return (BSTP)
	}
}
