// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_GAUGE_H
#define VX2_GAUGE_H
#include <stdint.h>
/* Packed RGB, independent of GDI byte order. */
static inline unsigned charge_rgb(int p)
{
    return p<0 || p>100 ? 0x808080 : p<10 ? 0xd83b36 : p<30 ? 0xed8c25 :
           p<50 ? 0xe1c72a : p<75 ? 0x90c940 : 0x309537;
}
static inline int usable_rate(int relative, int charging, int discharging, int32_t mw)
{
    return !relative && mw!=INT32_MIN && charging!=discharging &&
           ((charging && mw>0) || (discharging && mw<0));
}
#endif
