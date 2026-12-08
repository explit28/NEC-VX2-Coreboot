// SPDX-License-Identifier: GPL-2.0-only
#include "modes.h"
#include <string.h>

static const GUID mode_ids[]={
    {0}, /* Balanced: GUID_POWER_MODE_NONE, not the Balanced scheme */
    {0x961cc777,0x2547,0x4f9d,{0x81,0x74,0x7d,0x86,0x18,0x1b,0x8a,0x7a}},
    {0xded574b5,0x45a0,0x4f42,{0x87,0x37,0x46,0x34,0x5c,0x09,0xc2,0x38}}
};
typedef DWORD (WINAPI *GetMode)(GUID *);
typedef DWORD (WINAPI *SetMode)(const GUID *);
typedef void (WINAPI *Callback)(int,void *);
typedef HRESULT (WINAPI *Subscribe)(ULONG,Callback,void *,void **);
typedef HRESULT (WINAPI *Unsubscribe)(void *);
static GetMode get[2];
static SetMode set[2];
static Subscribe subscribe;
static Unsubscribe unsubscribe;
static void *registration;

BOOL mode_api(void)
{
    HMODULE dll=GetModuleHandleW(L"powrprof.dll"); /* linked system dependency */
    if (dll) {
#define BIND(slot,name) do { FARPROC f=GetProcAddress(dll,name); memcpy(&(slot),&f,sizeof f); } while (0)
        BIND(get[0],"PowerGetUserConfiguredACPowerMode");
        BIND(get[1],"PowerGetUserConfiguredDCPowerMode");
        BIND(set[0],"PowerSetUserConfiguredACPowerMode");
        BIND(set[1],"PowerSetUserConfiguredDCPowerMode");
        BIND(subscribe,"PowerRegisterForEffectivePowerModeNotifications");
        BIND(unsubscribe,"PowerUnregisterFromEffectivePowerModeNotifications");
#undef BIND
    }
    return get[0] && get[1] && set[0] && set[1];
}
BOOL mode_unsupported(DWORD e)
{
    return e==ERROR_NOT_SUPPORTED || e==ERROR_CALL_NOT_IMPLEMENTED || e==ERROR_PROC_NOT_FOUND;
}
void read_modes(ModeState *s)
{
    SYSTEM_POWER_STATUS ps;
    s->source=GetSystemPowerStatus(&ps) && ps.ACLineStatus<=1 ? !ps.ACLineStatus : -1;
    for (int i=0;i<2;i++) {
        GUID id;
        s->configured[i]=UNKNOWN;
        s->error[i]=get[i]?get[i](&id):ERROR_PROC_NOT_FOUND;
        if (s->error[i]) continue;
        for (int j=0;j<3;j++) if (IsEqualGUID(&mode_ids[j],&id)) s->configured[i]=(enum plan)(BALANCED+j);
        if (s->configured[i]==UNKNOWN) s->error[i]=ERROR_INVALID_DATA;
    }
}
enum plan on_source(const ModeState *s)
{
    return s->source>=0?s->configured[s->source]:
        s->configured[0]==s->configured[1]?s->configured[0]:UNKNOWN;
}
DWORD write_modes(enum plan target)
{
    if (target<BALANCED || target>PERFORMANCE) return ERROR_INVALID_PARAMETER;
    ModeState old,after;
    read_modes(&old);
    BOOL changed[2]={FALSE,FALSE},unsupported[2]={FALSE,FALSE};
    DWORD e=0;
    for (int i=0;i<2;i++) {
        if (mode_unsupported(old.error[i]) && old.source==1-i) continue;
        if (old.error[i]) {e=old.error[i];break;}
        if (old.configured[i]==target) continue;
        e=set[i](&mode_ids[target-BALANCED]);
        if (mode_unsupported(e) && old.source==1-i) {unsupported[i]=TRUE;e=0;continue;}
        if (e) break;
        changed[i]=TRUE;
    }
    read_modes(&after);
    for (int i=0;!e && i<2;i++) {
        if ((unsupported[i] || mode_unsupported(old.error[i])) && after.source==1-i) continue;
        if (after.configured[i]!=target) e=after.error[i]?after.error[i]:ERROR_INVALID_STATE;
    }
    if (e) {
        /* Only undo our own write if the value still equals our request. */
        for (int i=0;i<2;i++) if (changed[i] && after.configured[i]==target) {
            DWORD undo=set[i](&mode_ids[old.configured[i]-BALANCED]);
            if (undo) e=ERROR_PARTIAL_COPY;
        }
        read_modes(&after);
        for (int i=0;i<2;i++) if (changed[i] && after.configured[i]!=old.configured[i]) e=ERROR_PARTIAL_COPY;
    }
    return e;
}
static void WINAPI effective_event(int value,void *context)
{
    PostMessageW((HWND)context,WM_APP+3,(WPARAM)value,0);
}
void watch_effective(HWND hwnd)
{
    if (!registration && subscribe && unsubscribe &&
        FAILED(subscribe(2,effective_event,hwnd,&registration)))
        subscribe(1,effective_event,hwnd,&registration);
}
void stop_effective(void)
{
    if (registration) unsubscribe(registration);
    registration=NULL;
}
const WCHAR *effective_name(int value)
{
    static const WCHAR *const names[]={L"Battery/Energy Saver (high savings)",L"Better Battery / standard savings",
        L"Balanced",L"High Performance",L"Maximum Performance",L"Game Mode",L"Mixed Reality"};
    return value>=0 && (unsigned)value<ARRAYSIZE(names)?names[value]:L"Unavailable";
}

/* --diagnose only: obtain the initial effective-mode callback without a GUI.
 * Static storage stays valid even if a provider fails unregistration. */
static volatile LONG snapshot_value=-1;
static void WINAPI snapshot_event(int mode,void *unused)
{
    (void)unused;InterlockedExchange(&snapshot_value,mode);
}
HRESULT effective_snapshot(int *mode)
{
    *mode=-1;
    if (!subscribe || !unsubscribe) return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    void *cookie=NULL;InterlockedExchange(&snapshot_value,-1);
    HRESULT hr=subscribe(2,snapshot_event,NULL,&cookie);
    if (FAILED(hr)) hr=subscribe(1,snapshot_event,NULL,&cookie);
    if (FAILED(hr)) return hr;
    for (int i=0;i<20 && (*mode=InterlockedCompareExchange(&snapshot_value,-1,-1))<0;i++) Sleep(25);
    hr=unsubscribe(cookie);
    return FAILED(hr)?hr:*mode<0?HRESULT_FROM_WIN32(ERROR_TIMEOUT):S_OK;
}
