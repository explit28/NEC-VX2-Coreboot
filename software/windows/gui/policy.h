// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_POLICY_H
#define VX2_POLICY_H
#include <stdint.h>
enum plan { UNKNOWN, BALANCED, SAVER, OTHER };
static inline enum plan next_plan(enum plan actual, int both, int enabled)
{
    if (!both || !enabled || actual == UNKNOWN) return UNKNOWN;
    return actual == SAVER ? BALANCED : SAVER;
}
/* Icon IDs must reflect the last OS readback, including third-party plans. */
static inline int plan_icon(enum plan actual)
{
    return actual==BALANCED?101:actual==SAVER?100:102;
}
static inline int charge_percent(int live, uint32_t remaining, uint32_t full)
{
    if (!live || !full || full == UINT32_MAX || remaining == UINT32_MAX) return -1;
    uint64_t p = ((uint64_t)remaining * 100 + full / 2) / full;
    return p > 100 ? 100 : (int)p;
}
#endif
