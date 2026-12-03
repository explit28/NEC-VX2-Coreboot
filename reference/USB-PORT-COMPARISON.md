# USB port map: stable 26.09-928 vs tested 26.09-953

The tested webcam firmware changes one USB2 FSP array entry in `src/mainboard/nec/versapro_vx2/devicetree.cb`. It enables the optional internal camera at OEM ACPI `HS07/WCAM` as `[6] = USB2_PORT_MID(OC_SKIP)`. This is the exact setting in the hardware-tested ROM source.

| USB2 entry | 26.09-928 | 26.09-953 | Overcurrent / role |
|---:|---|---|---|
| 0 | External rear | Unchanged | OC0 |
| 1 | External right upper | Unchanged | OC0 |
| 2 | External right middle | Unchanged | OC1 |
| 3 | External right lower | Unchanged | OC1 |
| 4 | External left | Unchanged | OC2 |
| 5 | Disabled | Disabled | No mapping |
| 6 | Disabled | `USB2_PORT_MID(OC_SKIP)` | Optional internal webcam at HS07/WCAM |
| 7 | Internal AX200 Bluetooth | Unchanged | OC_SKIP |
| 8 | Disabled | Disabled | No mapping |
| 9 | Disabled | Disabled | No mapping |

USB3 entries 0–4 and their OC0/OC1/OC2 assignments are unchanged. No unused port was enabled beyond the single evidence-based USB2 entry `[6]`. No GPIO, EC, generic Intel USB, or camera-specific driver change was required for the tested assembly.

The test retrofit replaces the original microphone PCB above the display with a Lenovo ThinkPad L570 Chicony assembly. Linux and Windows both detected the camera and successfully captured video on 2026-12-03. The Intel Imaging Signal Processor `8086:1919` is a separate PCI device.
