// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_BATTERY_REPORT_H
#define VX2_BATTERY_REPORT_H

#include <inttypes.h>
#include <stdio.h>
#include "metrics.h"

/* Wire values come from the Windows battery class. A failed query must
 * remain distinguishable from a successful reading of zero remaining. */
struct battery_sample {
    uint32_t design, full, cycles, remaining, millivolts, decikelvin;
    int relative, live, online, charging, discharging, critical, temperature_read;
};

static inline void print_sample(FILE *out, const struct battery_sample *s)
{
    const char *unit = s->relative ? "relative units" : "mWh";
    double wear;
    if (s->design && s->design != UINT32_MAX)
        fprintf(out, "  Design capacity: %" PRIu32 " %s\n", s->design, unit);
    if (s->full && s->full != UINT32_MAX)
        fprintf(out, "  Full charge capacity: %" PRIu32 " %s\n", s->full, unit);
    if (wear_percent(s->design, s->full, &wear))
        fprintf(out, "  Estimated capacity loss vs design: %.1f%%\n", wear);
    if (s->cycles && s->cycles != UINT32_MAX)
        fprintf(out, "  Reported cycle count: %" PRIu32 "\n", s->cycles);
    if (s->live) {
        if (s->remaining != UINT32_MAX)
            fprintf(out, "  Remaining: %" PRIu32 " %s\n", s->remaining, unit);
        fprintf(out, "  External power: %s\n", s->online ? "online" : "offline");
        if (s->charging) fputs("  State: charging\n", out);
        if (s->discharging) fputs("  State: discharging\n", out);
        if (!s->charging && !s->discharging) fputs("  State: neither charging nor discharging\n", out);
        if (s->critical) fputs("  Battery reports critical state\n", out);
        if (s->millivolts && s->millivolts != UINT32_MAX)
            fprintf(out, "  Voltage: %.3f V\n", s->millivolts / 1000.0);
    } else {
        fputs("  Live battery status unavailable.\n", out);
    }
    if (s->temperature_read && s->decikelvin && s->decikelvin != UINT32_MAX)
        fprintf(out, "  Battery temperature: %.1f C\n", s->decikelvin / 10.0 - 273.15);
}
#endif
