// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_POLICY_H
#define VX2_POLICY_H
#include <stdint.h>
enum plan { UNKNOWN, BALANCED, SAVER, PERFORMANCE, OTHER };
/* The first observed Balanced gets a one-shot exception. An external
 * change, a manual choice or a confirmed step consumes the exception. */
struct cycle { int seen, initial_balanced; };
static inline void observe_plan(struct cycle *c, enum plan p)
{
    if (p==UNKNOWN) return;
    if (!c->seen) { c->seen=1; c->initial_balanced=p==BALANCED; }
    else if (p!=BALANCED) c->initial_balanced=0;
}
static inline enum plan next_plan(enum plan p,int ready,int initial_balanced)
{
    if (!ready || p==UNKNOWN) return UNKNOWN;
    if (p==BALANCED && !initial_balanced) return PERFORMANCE;
    return p==SAVER?BALANCED:SAVER;
}
static inline int plan_icon(enum plan p)
{
    return p==BALANCED?101:p==SAVER?100:p==PERFORMANCE?103:102;
}
static inline int charge_percent(int live, uint32_t remaining, uint32_t full)
{
    if (!live || !full || full == UINT32_MAX || remaining == UINT32_MAX) return -1;
    uint64_t p = ((uint64_t)remaining * 100 + full / 2) / full;
    return p > 100 ? 100 : (int)p;
}
#endif
