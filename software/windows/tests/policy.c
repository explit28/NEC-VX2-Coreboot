// SPDX-License-Identifier: GPL-2.0-only
#include <assert.h>
#include "../gui/policy.h"
#include "../gui/gauge.h"
int main(void)
{
    assert(next_plan(BALANCED,1,1)==SAVER);
    assert(next_plan(SAVER,1,1)==BALANCED);
    assert(next_plan(OTHER,1,1)==SAVER);
    assert(next_plan(UNKNOWN,1,1)==UNKNOWN);
    assert(next_plan(BALANCED,0,1)==UNKNOWN);
    assert(next_plan(SAVER,0,0)==UNKNOWN);
    struct cycle c={0};enum plan p=BALANCED;
    const enum plan expected[]={SAVER,BALANCED,PERFORMANCE,SAVER,BALANCED,PERFORMANCE,SAVER};
    for (unsigned i=0;i<sizeof expected/sizeof expected[0];i++) {
        observe_plan(&c,p);p=next_plan(p,1,c.initial_balanced);assert(p==expected[i]);
    }
    observe_plan(&c,BALANCED);assert(next_plan(BALANCED,1,c.initial_balanced)==PERFORMANCE);
    assert(plan_icon(SAVER)!=plan_icon(PERFORMANCE) && plan_icon(PERFORMANCE)!=plan_icon(BALANCED));
    /* An external change to OTHER after selecting Saver must not return Balanced. */
    enum plan external=OTHER;
    assert(next_plan(external,1,1)==SAVER);
    assert(plan_icon(external)!=plan_icon(SAVER));
    assert(plan_icon(UNKNOWN)==plan_icon(OTHER));
    assert(plan_icon(BALANCED)!=plan_icon(SAVER));
    assert(charge_percent(0,0,200)==-1);
    assert(charge_percent(1,0,200)==0);
    assert(charge_percent(1,50,200)==25);
    assert(charge_percent(1,210,200)==100);
    assert(charge_percent(1,UINT32_MAX,20)==-1);
    assert(charge_percent(1,400,UINT32_MAX)==-1);
    assert(charge_percent(1,40,0)==-1);
    assert(charge_percent(1,3000000000u,4000000000u)==75);
    const int bounds[]={-1,0,9,10,29,30,49,50,74,75,100};
    const unsigned colors[]={0x808080,0xd83b36,0xd83b36,0xed8c25,0xed8c25,
        0xe1c72a,0xe1c72a,0x90c940,0x90c940,0x309537,0x309537};
    for(unsigned i=0;i<sizeof bounds/sizeof bounds[0];i++) assert(charge_rgb(bounds[i])==colors[i]);
    assert(usable_rate(0,1,0,10250) && usable_rate(0,0,1,-5000));
    assert(!usable_rate(1,1,0,50) && !usable_rate(0,1,0,-50) && !usable_rate(0,0,1,INT32_MIN));
    return 0;
}
