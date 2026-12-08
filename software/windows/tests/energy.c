// SPDX-License-Identifier: GPL-2.0-only
/* Real transaction logic, isolated scheme/status/preferences providers. */
#include <windows.h>
#include <powrprof.h>
#include <objbase.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
static SYSTEM_POWER_STATUS os_status;
static GUID active={1,0,0,{0}},original={1,0,0,{0}};
static DWORD threshold=20,writes,applies,fail_write;static ULONGLONG clock_ms;
static BYTE record[20];static BOOL saved;
static DWORD getrecord(void *data,DWORD *n){
 if(!saved)return ERROR_FILE_NOT_FOUND;
 assert(*n==sizeof record);memcpy(data,record,*n);return 0;
}
static DWORD putrecord(const void *data,DWORD n){assert(n==sizeof record);memcpy(record,data,n);saved=TRUE;return 0;}
static DWORD getplan(GUID **g){*g=LocalAlloc(LPTR,sizeof active);**g=active;return 0;}
static DWORD writeval(const GUID *id,DWORD v){assert(IsEqualGUID(id,&original));if(fail_write)return fail_write;threshold=v;writes++;return 0;}
static DWORD apply(const GUID *id){assert(IsEqualGUID(id,&active));applies++;return 0;}
#define GetSystemPowerStatus(p) (*(p)=os_status,TRUE)
#define GetTickCount64() clock_ms
#define PowerGetActiveScheme(key,id) getplan(id)
#define PowerSetActiveScheme(key,id) apply(id)
#define PowerReadDCValueIndex(key,id,grp,setting,v) ((void)(id),*(v)=threshold,0)
#define PowerWriteDCValueIndex(key,id,grp,setting,v) writeval(id,v)
#define RegGetValueW(k,p,e,t,a,v,n) ((void)(p),(void)(e),getrecord(v,n))
#define RegSetKeyValueW(k,p,e,t,v,n) putrecord(v,n)
static DWORD drop(void){saved=FALSE;return 0;}
#define RegDeleteKeyValueW(k,p,e) drop()
#define PowerSettingAccessCheck(k,g) 0UL
#include "../eco-key/energy.c"
int main(void)
{
 os_status.BatteryLifePercent=56;
 assert(!energy_request() && saved && threshold==100 && writes==1);
 energy_maintain();assert(saved && writes==1);
 clock_ms=5100;energy_maintain();assert(!saved && threshold==20 && energy_problem()==ERROR_TIMEOUT);
 assert(!energy_request());os_status.SystemStatusFlag=1;energy_maintain();clock_ms+=10000;energy_maintain();
 assert(saved && threshold==100);
 os_status.SystemStatusFlag=0;energy_maintain();assert(!saved && threshold==20);
 os_status.ACLineStatus=1;assert(energy_request()==ERROR_NOT_SUPPORTED && !saved);
 os_status.ACLineStatus=0;assert(!energy_request());os_status.ACLineStatus=1;energy_maintain();assert(!saved && threshold==20);
 os_status.ACLineStatus=0;assert(!energy_request());threshold=37;energy_maintain();assert(threshold==37 && !saved);
 assert(!energy_request());active.Data1=9;DWORD prior=applies;energy_maintain();assert(applies==prior && threshold==37 && !saved);
 active=original;assert(!energy_request());owned=FALSE;assert(!energy_release() && threshold==37 && !saved);
 assert(!energy_request());fail_write=ERROR_ACCESS_DENIED;assert(energy_release()==ERROR_ACCESS_DENIED && saved && threshold==100);
 fail_write=0;assert(!energy_release() && !saved && threshold==37);
 fail_write=ERROR_ACCESS_DENIED;assert(energy_request()==ERROR_ACCESS_DENIED && !saved && threshold==37);
 os_status.SystemStatusFlag=1;prior=writes;assert(!energy_request() && writes==prior && !saved);
 os_status.SystemStatusFlag=0;os_status.BatteryFlag=BATTERY_FLAG_CRITICAL;assert(energy_request()==ERROR_NOT_SUPPORTED);
 puts("PASS: pending is not On; timeout, manual off, AC, external threshold/plan change, interrupted recovery, policy denial, critical battery and pre-existing saver");
 return 0;
}
