// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <powrprof.h>
#include <objbase.h>
#include <shellapi.h>
#include <stdio.h>
#include <stddef.h>
#include "schemes.h"

static const GUID *const standard[]={&GUID_TYPICAL_POWER_SAVINGS,&GUID_MAX_POWER_SAVINGS,&GUID_MIN_POWER_SAVINGS};
/* Fixed destinations prevent duplicates if creation succeeds but Setup is interrupted. */
static const GUID clone[]={
    {0x007bbb4a,0x0d2e,0x4133,{0xad,0x1d,0x4f,0xd3,0xef,0x66,0x80,0x9c}},
    {0x5364171d,0x29fc,0x4bf9,{0xbb,0x0c,0x7a,0xb0,0x82,0xd9,0x08,0x91}},
    {0xb1f09322,0x6326,0x47e5,{0xb1,0x46,0xa4,0xe9,0x31,0x9c,0xf4,0x54}}
};
/* Microsoft PERFEPP: 0 = performance, 100 = maximum energy efficiency. */
static const GUID epp={0x36687f9e,0xe3a5,0x4dbf,{0xb1,0xdc,0x15,0xeb,0x38,0x1c,0x68,0x63}};
static const GUID efficient={0x197d8df5,0xc7a8,0x438b,{0xa6,0x83,0xfc,0xf3,0xbc,0x5b,0xac,0x32}};
static BOOL efficiency_settings(const GUID *id)
{
    DWORD ac,dc;
    return !PowerReadACValueIndex(NULL,id,&GUID_PROCESSOR_SETTINGS_SUBGROUP,&epp,&ac) &&
           !PowerReadDCValueIndex(NULL,id,&GUID_PROCESSOR_SETTINGS_SUBGROUP,&epp,&dc) && ac==100 && dc==100;
}
static const WCHAR key[]=L"Software\\ExPLIT\\VX2\\Eco";
static const WCHAR *const assignment[]={L"BalancedGuid",L"SaverGuid",L"PerformanceGuid"};
GUID selected[3];
BOOL verified;
WCHAR scheme_status[320];
DWORD handling_setting(BOOL write,DWORD value)
{
    DWORD n=sizeof value;
    if (write) return RegSetKeyValueW(HKEY_CURRENT_USER,key,L"Handling",REG_DWORD,&value,n);
    return RegGetValueW(HKEY_CURRENT_USER,key,L"Handling",RRF_RT_REG_DWORD,NULL,&value,&n)==0?!!value:1;
}
static DWORD item(DWORD i,GUID *id)
{
    DWORD n=sizeof *id;
    DWORD e=PowerEnumerate(NULL,NULL,NULL,ACCESS_SCHEME,i,(BYTE *)id,&n);
    return !e && n!=sizeof *id?ERROR_INVALID_DATA:e;
}
BOOL scheme_exists(const GUID *id)
{
    GUID g;
    for (DWORD i=0;!item(i,&g);i++) if (IsEqualGUID(&g,id)) return TRUE;
    return FALSE;
}
/* Windows' Personality setting: 0 = Power saver, 1 = High performance, 2 = Balanced. */
static BOOL compatible(const GUID *id,int role)
{
    DWORD ac,dc,expected=role==2?1:role==1?0:2;
    if (IsEqualGUID(id,&efficient)) return role==1 && efficiency_settings(id);
    for (int i=0;i<3;i++) if (IsEqualGUID(id,standard[i])) return role==i;
    return IsEqualGUID(id,standard[role]) ||
        (!PowerReadACValueIndex(NULL,id,&NO_SUBGROUP_GUID,&GUID_POWERSCHEME_PERSONALITY,&ac) &&
         !PowerReadDCValueIndex(NULL,id,&NO_SUBGROUP_GUID,&GUID_POWERSCHEME_PERSONALITY,&dc) &&
         ac==expected && dc==expected);
}
DWORD activate_checked(const GUID *id)
{
    DWORD e=PowerSetActiveScheme(NULL,id);
    if (!e) {
        GUID *actual=NULL;
        e=PowerGetActiveScheme(NULL,&actual);
        if (!e && (!actual || !IsEqualGUID(actual,id))) e=ERROR_INVALID_STATE;
        LocalFree(actual);
    }
    return e;
}
static DWORD elevated_copy(const GUID *source,const GUID *target)
{
    WCHAR sys[MAX_PATH],exe[MAX_PATH],src[39],dst[39],args[128];
    UINT n=GetSystemDirectoryW(sys,MAX_PATH);
    if (!n || n>=MAX_PATH || swprintf(exe,MAX_PATH,L"%ls\\powercfg.exe",sys)<0) return ERROR_BAD_PATHNAME;
    StringFromGUID2(source,src,39); StringFromGUID2(target,dst,39);
    src[37]=dst[37]=0;
    swprintf(args,128,L"/duplicatescheme %ls %ls",src+1,dst+1);
    SHELLEXECUTEINFOW se={.cbSize=sizeof se,.fMask=SEE_MASK_NOCLOSEPROCESS,.lpVerb=L"runas",
        .lpFile=exe,.lpParameters=args,.nShow=SW_HIDE};
    if (!ShellExecuteExW(&se)) return GetLastError();
    DWORD code=ERROR_GEN_FAILURE;
    WaitForSingleObject(se.hProcess,INFINITE);
    GetExitCodeProcess(se.hProcess,&code); CloseHandle(se.hProcess); return code;
}
static DWORD resolve(int role)
{
    GUID saved={0},g,candidate={0};
    BOOL found=FALSE,has_saved=FALSE;
    DWORD n=sizeof saved,e;
    selected[role]=*standard[role];
    has_saved=RegGetValueW(HKEY_CURRENT_USER,key,assignment[role],RRF_RT_REG_BINARY,NULL,&saved,&n)==0 &&
              n==sizeof saved;
    /* Prefer the user's validated assignment, then canonical ID, then a compatible personality. */
    if (has_saved && scheme_exists(&saved) && compatible(&saved,role)) {selected[role]=saved; return 0;}
    for (DWORD i=0;!(e=item(i,&g));i++) {
        if (IsEqualGUID(&g,standard[role])) return 0;
        if (!found && compatible(&g,role)) {candidate=g;found=TRUE;}
    }
    if (e!=ERROR_NO_MORE_ITEMS) return e;
    if (found) {selected[role]=candidate;return 0;}
    GUID dest=clone[role],*out=&dest;
    e=PowerDuplicateScheme(NULL,standard[role],&out);
    if (e==ERROR_FILE_NOT_FOUND || e==ERROR_PATH_NOT_FOUND || e==ERROR_NOT_FOUND) {
        /* Some systems cannot duplicate an absent template. Ask Windows to
         * restore only that individual built-in GUID after a fresh, complete
         * absence check. Never reset a scheme already present or all schemes. */
        DWORD scan;
        for (DWORD i=0;!(scan=item(i,&g));i++)
            if (IsEqualGUID(&g,standard[role])) return 0;
        if (scan!=ERROR_NO_MORE_ITEMS) return scan;
        DWORD restored=PowerRestoreIndividualDefaultPowerScheme(standard[role]);
        if (!restored && scheme_exists(standard[role])) return 0;
        if (restored) e=restored;
    }
    if (e==ERROR_ACCESS_DENIED || e==ERROR_PRIVILEGE_NOT_HELD) e=elevated_copy(standard[role],&dest);
    if (!e || e==ERROR_ALREADY_EXISTS) {
        if (!out || !scheme_exists(out) || !compatible(out,role)) e=ERROR_INVALID_DATA;
        else {selected[role]=*out;e=0;}
    }
    if (out!=&dest) LocalFree(out);
    return e;
}
static BOOL modern_standby(void)
{
    SYSTEM_POWER_CAPABILITIES caps={0};
    /* Windows SDK AoAc is byte 20, immediately before DiskSpinDown.
     * MinGW-w64 11 names the same ABI field spare2[2]. */
    _Static_assert(offsetof(SYSTEM_POWER_CAPABILITIES,DiskSpinDown)==21,"power capability ABI");
    return GetPwrCapabilities(&caps) && ((const BYTE *)&caps)[20];
}
/* Configure only a copy we just created. Never rewrite an existing plan. */
static DWORD derive_saver(void)
{
    if (scheme_exists(&efficient)) {
        if (!efficiency_settings(&efficient)) return ERROR_INVALID_DATA;
        selected[1]=efficient;return 0;
    }
    GUID dest=efficient,*out=&dest;
    DWORD e=PowerDuplicateScheme(NULL,&selected[0],&out);
    if (e==ERROR_ACCESS_DENIED || e==ERROR_PRIVILEGE_NOT_HELD) e=elevated_copy(&selected[0],&dest);
    if (e) return e;
    if (!out || !IsEqualGUID(out,&efficient) || !scheme_exists(out)) {
        if (out!=&dest) LocalFree(out);
        return ERROR_INVALID_DATA;
    }
    if (out!=&dest) LocalFree(out);
    const WCHAR label[]=L"ExPLIT Power Saver (Balanced-derived)";
    e=PowerWriteACValueIndex(NULL,&efficient,&GUID_PROCESSOR_SETTINGS_SUBGROUP,&epp,100);
    if (!e) e=PowerWriteDCValueIndex(NULL,&efficient,&GUID_PROCESSOR_SETTINGS_SUBGROUP,&epp,100);
    if (!e && !efficiency_settings(&efficient)) e=ERROR_INVALID_DATA;
    if (!e) e=PowerWriteFriendlyName(NULL,&efficient,NULL,NULL,(UCHAR *)label,sizeof label);
    if (!e) selected[1]=efficient;
    return e;
}
DWORD prepare_schemes(void)
{
    verified=FALSE;
    HANDLE lock=CreateMutexW(NULL,FALSE,L"Local\\ExPLIT.VX2.PowerProvision");
    if (!lock) return GetLastError();
    DWORD wait=WaitForSingleObject(lock,30000),e=0;
    if (wait!=WAIT_OBJECT_0 && wait!=WAIT_ABANDONED) {
        wcscpy(scheme_status,L"Another power scheme check is in progress. Choose Reinitialize power integration to retry.");
        CloseHandle(lock);return ERROR_BUSY;
    }
    GUID *original=NULL;
    selected[0]=*standard[0];selected[1]=*standard[1];selected[2]=*standard[2];
    e=PowerGetActiveScheme(NULL,&original);
    if (!e && !original) e=ERROR_INVALID_DATA;
    BOOL standby=modern_standby();
    if (!e) e=resolve(0);
    if (!e) {
        e=resolve(1);
        if (e==ERROR_NOT_FOUND || e==ERROR_FILE_NOT_FOUND || e==ERROR_NOT_SUPPORTED ||
            (standby && e!=0 && e!=ERROR_CANCELLED && e!=ERROR_ACCESS_DENIED)) e=derive_saver();
    }
    if (!e) e=resolve(2);
    if (!e && IsEqualGUID(&selected[0],&selected[1])) e=ERROR_INVALID_DATA;
    DWORD restore=0;
    if (!e) {
        e=activate_checked(&selected[0]);
        if (!e) {
            e=activate_checked(&selected[1]);
            if (e && standby && e!=ERROR_ACCESS_DENIED && !IsEqualGUID(&selected[1],&efficient)) {
                e=derive_saver();
                if (!e) e=activate_checked(&selected[1]);
            }
        }
        if (!e) e=activate_checked(&selected[2]);
        restore=activate_checked(original);
        if (restore) e=restore;
    }
    for (int r=0;!e && r<3;r++)
        e=RegSetKeyValueW(HKEY_CURRENT_USER,key,assignment[r],REG_BINARY,&selected[r],sizeof(GUID));
    LocalFree(original);
    if (restore) swprintf(scheme_status,320,L"Windows could not restore the original active plan (error %lu). Check Windows Power Options.",restore);
    else if (e) {
        swprintf(scheme_status,320,L"%lsWindows could not provision or activate all three schemes (error %lu). Switching is disabled. Check device or organization policy, then choose Reinitialize power integration.",
                 standby?L"Modern Standby is enabled; Windows may permit only Balanced. ":L"",e);
    } else if (IsEqualGUID(&selected[1],&efficient)) wcscpy(scheme_status,L"Power Saver uses a Balanced-derived scheme with maximum processor efficiency preference. All three activations verified.");
    else wcscpy(scheme_status,L"All three schemes passed activation and readback. The original active plan was restored.");
    verified=!e;
    ReleaseMutex(lock);CloseHandle(lock);return e;
}
