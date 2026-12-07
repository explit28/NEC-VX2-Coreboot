// SPDX-License-Identifier: GPL-2.0-only
#include <windows.h>
#include <assert.h>
#include <stdio.h>
static int source=0;
static BOOL power_status(SYSTEM_POWER_STATUS *s){s->ACLineStatus=source<0?255:!source;return TRUE;}
#define GetSystemPowerStatus power_status
#include "../eco-key/modes.c"
static GUID states[2];
static DWORD dc_error;
static BOOL ignore;
static DWORD WINAPI ac_read(GUID *id){*id=states[0];return 0;}
static DWORD WINAPI dc_read(GUID *id){*id=states[1];return 0;}
static DWORD WINAPI ac_write(const GUID *id){states[0]=*id;return 0;}
static DWORD WINAPI dc_write(const GUID *id){if(!dc_error && !ignore)states[1]=*id;return dc_error;}
int main(void){
    ModeState s;read_modes(&s);assert(mode_unsupported(s.error[0]));
    get[0]=ac_read;get[1]=dc_read;set[0]=ac_write;set[1]=dc_write;
    assert(!write_modes(SAVER));read_modes(&s);
    assert(s.configured[0]==SAVER && s.configured[1]==SAVER);
    states[1]=mode_ids[2]; /* Settings changed DC while on AC */
    read_modes(&s);assert(on_source(&s)==SAVER);
    source=1;read_modes(&s);assert(on_source(&s)==PERFORMANCE);
    source=-1;read_modes(&s);assert(on_source(&s)==UNKNOWN);
    source=0;dc_error=ERROR_ACCESS_DENIED;
    assert(write_modes(BALANCED)==ERROR_ACCESS_DENIED);
    assert(IsEqualGUID(&states[0],&mode_ids[1]) && IsEqualGUID(&states[1],&mode_ids[2]));
    dc_error=0;ignore=TRUE;assert(write_modes(BALANCED)==ERROR_INVALID_STATE);
    dc_error=ERROR_NOT_SUPPORTED;assert(!write_modes(BALANCED));
    read_modes(&s);assert(s.configured[0]==BALANCED && s.configured[1]==PERFORMANCE);
    assert(!wcscmp(effective_name(0),L"Battery/Energy Saver (high savings)"));
    assert(on_source(&s)==BALANCED); /* effective saver did not replace user preference */
    puts("PASS: configured AC/DC, external change, source changes, readback mismatch, partial rollback, unsupported DC, separate effective override");
    return 0;
}
