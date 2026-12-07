// SPDX-License-Identifier: GPL-2.0-only
#include <assert.h>
#include <string.h>
#include "../battery-diagnostics/report.h"
#include "../eco-key/key.h"
static void check_report(struct battery_sample s, const char *expected)
{
    char actual[1024] = {0};
    FILE *f = tmpfile();
    assert(f);
    print_sample(f, &s);
    rewind(f);
    size_t n = fread(actual, 1, sizeof actual, f);
    assert(n < sizeof actual && !ferror(f) && strcmp(actual, expected) == 0);
    fclose(f);
}

int main(void)
{
    double w;
    assert(!wear_percent(0,45000,&w) && !wear_percent(50000,UINT32_MAX,&w));
    assert(wear_percent(50000,45000,&w) && w == 10);
    assert(wear_percent(50000,51000,&w) && w == 0);
    assert(vx2_keyboard(L"\\\\?\\acpi#NCT0011#4&example#{GUID}"));
    assert(!vx2_keyboard(L"\\\\?\\HID#NCT0011#external") && !vx2_keyboard(L""));
    assert(!vx2_keyboard(L"\\\\?\\ACPI#NCT00110#not-this-keyboard"));
    int down = 0;
    assert(!eco_press(0x17,0,&down) && !eco_press(0x17,4,&down) && !eco_press(0x5e,2,&down));
    assert(eco_press(0x17,2,&down) && !eco_press(0x17,2,&down));
    assert(!eco_press(0x17,3,&down) && eco_press(0x17,2,&down));
    check_report((struct battery_sample){.design=UINT32_MAX, .cycles=UINT32_MAX,
                 .temperature_read=1, .decikelvin=UINT32_MAX},
                 "  Live battery status unavailable.\n");
    check_report((struct battery_sample){.relative=1, .live=1, .charging=1,
                 .online=1, .millivolts=UINT32_MAX},
                 "  Remaining: 0 relative units\n  External power: online\n  State: charging\n");
    check_report((struct battery_sample){.design=50000, .full=45000, .cycles=35,
                 .live=1, .discharging=1, .remaining=12000, .millivolts=11100,
                 .temperature_read=1, .decikelvin=2982},
                 "  Design capacity: 50000 mWh\n  Full charge capacity: 45000 mWh\n"
                 "  Estimated capacity loss vs design: 10.0%\n  Reported cycle count: 35\n"
                 "  Remaining: 12000 mWh\n  External power: offline\n  State: discharging\n"
                 "  Voltage: 11.100 V\n  Battery temperature: 25.1 C\n");
    return 0;
}
