/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * NEC VersaPro VX-2 / LA-C423P
 * Mainboard ACPI tables.
 * Minimal EC is included automatically by Skylake lpc.asl.
 * Battery and ECO methods are board-specific; fan controls and hotkeys are
 * not ported.
 */

#include <acpi/acpi.h>

DefinitionBlock(
	"dsdt.aml",
	"DSDT",
	ACPI_DSDT_REV_2,
	OEM_ID,
	ACPI_TABLE_CREATOR,
	COREBOOT_OEM_REVISION
)
{
	#include <acpi/dsdt_top.asl>
	#include <soc/intel/common/block/acpi/acpi/platform.asl>
	#include <soc/intel/common/block/acpi/acpi/globalnvs.asl>
	#include <cpu/intel/common/acpi/cpu.asl>

	Device (\_SB.PCI0)
	{
		#include <soc/intel/skylake/acpi/systemagent.asl>
		#include <soc/intel/skylake/acpi/pch.asl>
		#include <drivers/intel/gma/acpi/default_brightness_levels.asl>
	}

	Scope (\_SB.PCI0.GFX0)
	{
		/* NEC IGD power and mode notifications from the tested BIOS. */
		Method (_DSM, 4, Serialized)
		{
			If (Arg0 == ToUUID ("3e5b41c6-eb1d-4260-9d15-c71fbadae414") &&
			    Arg1 == One)
			{
				If (Arg2 == Zero)
				{
					Return (Buffer (One) { 0x7D })
				}

				If ((Arg2 >= 0x02) && (Arg2 <= 0x06))
				{
					Return (One)
				}
			}

			Return (Buffer (One) { Zero })
		}
	}

	Scope (\_SB.PCI0.LPCB.EC)
	{
		#include "acpi/ac_adapter.asl"
		#include "acpi/battery.asl"
		#include "acpi/power_events.asl"
	}

	Scope (\_GPE)
	{
		#include "acpi/eco_button.asl"
	}

	#include <southbridge/intel/common/acpi/sleepstates.asl>
}
