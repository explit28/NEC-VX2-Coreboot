// SPDX-License-Identifier: GPL-2.0-only
#include <assert.h>
#include "../gui/policy.h"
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
    return 0;
}
