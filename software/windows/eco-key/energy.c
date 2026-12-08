// SPDX-License-Identifier: GPL-2.0-only
#include <windows.h>
#include <powrprof.h>
#include <objbase.h>
#include <stdio.h>
#include "energy.h"

const GUID vx_energy_status={0x550e8400,0xe29b,0x41d4,{0xa7,0x16,0x44,0x66,0x55,0x44,0,0}};
const GUID vx_energy_group={0xde830923,0xa562,0x41af,{0xa0,0x86,0xe3,0xa2,0xc6,0xba,0xd2,0xda}};
const GUID vx_energy_threshold={0xe69653ca,0xcf7f,0x4f05,{0xaa,0x73,0xcb,0x83,0x3f,0xa9,0x0a,0xd4}};
static const WCHAR prefs[]=L"Software\\ExPLIT\\VX2\\Eco",entry[]=L"EnergyThresholdRecovery1";
struct recovery {GUID scheme;DWORD original;};
static BOOL owned;
static DWORD problem;
static ULONGLONG deadline;
DWORD energy_problem(void){return problem;}
BOOL energy_pending(void){return owned && deadline!=0;}

int energy_flag(DWORD *error)
{
    SYSTEM_POWER_STATUS ps;
    if (!GetSystemPowerStatus(&ps)) {*error=GetLastError();return -1;}
    if (ps.SystemStatusFlag>1) {*error=ERROR_INVALID_DATA;return -1;}
    *error=0;return ps.SystemStatusFlag;
}
static DWORD current(GUID *id)
{
    GUID *g=NULL;DWORD e=PowerGetActiveScheme(NULL,&g);
    if (!e && !g) e=ERROR_INVALID_DATA;
    if (!e) *id=*g;
    LocalFree(g);return e;
}
static DWORD read_threshold(const GUID *id,DWORD *value)
{
    return PowerReadDCValueIndex(NULL,id,&vx_energy_group,&vx_energy_threshold,value);
}
static DWORD apply_if_current(const GUID *id,BOOL require_active)
{
    GUID active;DWORD e=current(&active);
    if (!e && IsEqualGUID(id,&active)) e=PowerSetActiveScheme(NULL,id);
    else if (!e && require_active) e=ERROR_INVALID_STATE;
    return e;
}
DWORD energy_release(void)
{
    struct recovery r;DWORD n=sizeof r,value;
    DWORD e=RegGetValueW(HKEY_CURRENT_USER,prefs,entry,RRF_RT_REG_BINARY,NULL,&r,&n);
    owned=FALSE;deadline=0;
    if (e==ERROR_FILE_NOT_FOUND || e==ERROR_PATH_NOT_FOUND) return problem=0;
    if (e || n!=sizeof r || r.original>=100) return problem=e?e:ERROR_INVALID_DATA;
    e=read_threshold(&r.scheme,&value);
    if (e==ERROR_FILE_NOT_FOUND) return problem=RegDeleteKeyValueW(HKEY_CURRENT_USER,prefs,entry);
    if (!e && value==100) {
        e=PowerSettingAccessCheck(ACCESS_DC_POWER_SETTING_INDEX,&vx_energy_threshold);if(e) return problem=e;
        e=PowerWriteDCValueIndex(NULL,&r.scheme,&vx_energy_group,&vx_energy_threshold,r.original);
        if (!e) e=read_threshold(&r.scheme,&value);
        if (!e && value!=r.original) e=ERROR_INVALID_STATE;
    }
    /* If the user changed the value, keep it. Never reactivate an old plan. */
    if (!e && value==r.original) e=apply_if_current(&r.scheme,FALSE);
    if (!e) e=RegDeleteKeyValueW(HKEY_CURRENT_USER,prefs,entry);
    return problem=e;
}
DWORD energy_request(void)
{
    SYSTEM_POWER_STATUS ps;struct recovery r;
    if (!GetSystemPowerStatus(&ps)) return GetLastError();
    if (ps.SystemStatusFlag==1) return 0;
    if (ps.SystemStatusFlag!=0 || ps.ACLineStatus!=0 || ps.BatteryLifePercent>100 ||
        ps.BatteryFlag==255 || (ps.BatteryFlag&(BATTERY_FLAG_CRITICAL|BATTERY_FLAG_NO_BATTERY)))
        return ERROR_NOT_SUPPORTED;
    /* No threshold rewrite for an already active or unconfirmed request. */
    if (owned) return ERROR_IO_PENDING;
    DWORD e=energy_release();if(e) return e;
    e=current(&r.scheme);if (!e) e=read_threshold(&r.scheme,&r.original);
    if (!e) e=PowerSettingAccessCheck(ACCESS_DC_POWER_SETTING_INDEX,&vx_energy_threshold);
    if (e || r.original>=100) return e?e:ERROR_NOT_SUPPORTED;
    e=RegSetKeyValueW(HKEY_CURRENT_USER,prefs,entry,REG_BINARY,&r,sizeof r);
    if (e) return e;
    GUID now;DWORD check;
    e=current(&now);
    if (!e && !IsEqualGUID(&now,&r.scheme)) e=ERROR_INVALID_STATE;
    if (!e) e=read_threshold(&r.scheme,&check);
    if (!e && check!=r.original) e=ERROR_INVALID_STATE;
    if (e) {RegDeleteKeyValueW(HKEY_CURRENT_USER,prefs,entry);return e;}
    e=PowerWriteDCValueIndex(NULL,&r.scheme,&vx_energy_group,&vx_energy_threshold,100);
    if (e) {RegDeleteKeyValueW(HKEY_CURRENT_USER,prefs,entry);return e;}
    e=read_threshold(&r.scheme,&check);
    if (!e && check!=100) e=ERROR_INVALID_STATE;
    if (!e) e=apply_if_current(&r.scheme,TRUE);
    if (e) {DWORD cleanup=energy_release();return cleanup?cleanup:e;}
    owned=TRUE;deadline=GetTickCount64()+5000;return 0;
}
void energy_maintain(void)
{
    if (!owned) return;
    SYSTEM_POWER_STATUS ps;
    struct recovery r;DWORD n=sizeof r,v;GUID active;
    BOOL active_record=!RegGetValueW(HKEY_CURRENT_USER,prefs,entry,RRF_RT_REG_BINARY,NULL,&r,&n)
        && n==sizeof r && !current(&active) && IsEqualGUID(&active,&r.scheme)
        && !read_threshold(&active,&v) && v==100;
    if (active_record && GetSystemPowerStatus(&ps) && ps.ACLineStatus==0) {
        if (ps.SystemStatusFlag==1) {deadline=0;return;}
        if (ps.SystemStatusFlag==0 && GetTickCount64()<deadline) return;
    }
    BOOL timeout=deadline && GetTickCount64()>=deadline;
    DWORD e=energy_release();
    if (!e && timeout) problem=ERROR_TIMEOUT;
}
void energy_diag(void)
{
    SYSTEM_POWER_STATUS ps;BOOL ok=GetSystemPowerStatus(&ps);
    DWORD e=ok?0:GetLastError();
    wprintf(L"GetSystemPowerStatus: %lu; source: %ls; Energy Saver flag: ",e,
        !ok?L"Unknown":ps.ACLineStatus==1?L"AC":ps.ACLineStatus==0?L"DC":L"Unknown");
    if (ok) wprintf(L"%u (%ls)\n",ps.SystemStatusFlag,ps.SystemStatusFlag==0?L"Off":ps.SystemStatusFlag==1?L"On":L"Unknown");
    else wprintf(L"Unknown\n");
    GUID id;e=current(&id);WCHAR name[40]=L"Unavailable";
    if (!e) StringFromGUID2(&id,name,40);
    wprintf(L"PowerGetActiveScheme: %lu; scheme: %ls\n",e,name);
    if (!e) for(int i=0;i<2;i++){
        DWORD v=0;DWORD rc=i?read_threshold(&id,&v):PowerReadACValueIndex(NULL,&id,&vx_energy_group,&vx_energy_threshold,&v);
        wprintf(L"%ls ESBATTTHRESHOLD read: %lu",i?L"DC":L"AC",rc);
        if (!rc && v<=100) wprintf(L"; %lu%%",v);
        wprintf(L"\n");
    }
}
