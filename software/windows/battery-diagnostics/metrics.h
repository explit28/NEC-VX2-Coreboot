// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_METRICS_H
#define VX2_METRICS_H
#include <stdint.h>
/* Windows reports capacity in mWh unless BATTERY_CAPACITY_RELATIVE is set.
 * Do not manufacture a wear percentage when either capacity is unknown. */
static inline int wear_percent(uint32_t design, uint32_t full, double *value)
{
    if (!design || !full || design == UINT32_MAX || full == UINT32_MAX)
        return 0;
    /* A full rating above design is possible; it indicates no estimated loss. */
    *value = full >= design ? 0.0 : 100.0 * (design - full) / design;
    return 1;
}
#endif
