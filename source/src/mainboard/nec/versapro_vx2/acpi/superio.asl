/* SPDX-License-Identifier: GPL-2.0-only */

/* Generic PS/2 controller ACPI definition */
#include <drivers/pc80/pc/ps2_controller.asl>

/* COM1 is decoded by LPC and is exposed by the OEM as a 16550A port. */
Device (UARA)
{
	Name (_HID, EisaId ("PNP0501"))
	Name (_UID, 0x0A)
	Name (_DDN, "COM1")

	Method (_STA, 0, NotSerialized)
	{
		Return (0x0F)
	}

	Name (_CRS, ResourceTemplate ()
	{
		IO (Decode16, 0x03F8, 0x03F8, 0x01, 0x08)
		IRQNoFlags () { 4 }
	})
}
