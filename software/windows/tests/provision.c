// SPDX-License-Identifier: GPL-2.0-only
/* Exercise the production transaction with an in-memory provider. Never call
 * native power-changing functions, touch real preferences or display UAC. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <powrprof.h>
#include <objbase.h>
#include <shellapi.h>
#include <stdio.h>
#include <assert.h>
static GUID ids[12],current,saved[3],custom={0xdeadbeef,0,0,{0}};
static DWORD ac[12],dc[12],pers[12],denied,fail_set;
static int num,copies,modern,asks;
static int indexof(const GUID *g){for(int i=0;i<num;i++) if(IsEqualGUID(g,&ids[i]))return i;return -1;}
static void add(const GUID *g,DWORD personality){ids[num]=*g;pers[num]=personality;ac[num]=dc[num]=50;num++;}
static DWORD en(DWORD i,BYTE *g){if(i>=(DWORD)num)return ERROR_NO_MORE_ITEMS;memcpy(g,&ids[i],16);return 0;}
static DWORD val(const GUID *g,const GUID *sub,DWORD *v,BOOL on_ac){
 int i=indexof(g);if(i<0)return ERROR_NOT_FOUND;
 *v=IsEqualGUID(sub,&NO_SUBGROUP_GUID)?pers[i]:(on_ac?ac[i]:dc[i]);return 0;}
static DWORD duplicate(const GUID *s,GUID **d){
 if(denied)return denied;
 if(indexof(*d)>=0)return ERROR_ALREADY_EXISTS;
 add(*d,IsEqualGUID(s,&GUID_MAX_POWER_SAVINGS)?0:IsEqualGUID(s,&GUID_MIN_POWER_SAVINGS)?1:2);copies++;return 0;}
static DWORD getactive(GUID **g){*g=LocalAlloc(LPTR,16);**g=current;return 0;}
static DWORD setactive(const GUID *g){if(indexof(g)<0 || (fail_set && indexof(g)>=0 && pers[indexof(g)]==0))return ERROR_NOT_SUPPORTED;current=*g;return 0;}
static DWORD getreg(const WCHAR *n,void *v){if(!wcscmp(n,L"Handling"))return ERROR_NOT_FOUND;memcpy(v,&saved[!wcscmp(n,L"PerformanceGuid")?2:!wcscmp(n,L"SaverGuid")],16);return 0;}
static DWORD setreg(const WCHAR *n,const void *v){if(!wcscmp(n,L"Handling"))return 0;memcpy(&saved[!wcscmp(n,L"PerformanceGuid")?2:!wcscmp(n,L"SaverGuid")],v,16);return 0;}
#define PowerEnumerate(k,s,p,a,i,g,n) en(i,g)
#define PowerReadACValueIndex(k,g,s,p,v) val(g,s,v,TRUE)
#define PowerReadDCValueIndex(k,g,s,p,v) val(g,s,v,FALSE)
#define PowerWriteACValueIndex(k,g,s,p,v) (ac[indexof(g)]=(v),0)
#define PowerWriteDCValueIndex(k,g,s,p,v) (dc[indexof(g)]=(v),0)
#define PowerWriteFriendlyName(k,g,s,p,v,n) ((void)(v),0)
#define PowerRestoreIndividualDefaultPowerScheme(g) (add(g,IsEqualGUID(g,&GUID_MAX_POWER_SAVINGS)?0:IsEqualGUID(g,&GUID_MIN_POWER_SAVINGS)?1:2),0)
#define PowerDeleteScheme(k,g) ((void)(g))
#define PowerGetActiveScheme(k,g) getactive(g)
#define PowerSetActiveScheme(k,g) setactive(g)
#define PowerDuplicateScheme(k,s,d) duplicate(s,d)
#define RegGetValueW(k,s,n,t,a,v,l) ((void)(l),getreg(n,v))
#define RegSetKeyValueW(k,s,n,t,v,l) ((void)(l),setreg(n,v))
#define ShellExecuteExW(se) ((void)(se),asks++,SetLastError(ERROR_CANCELLED),FALSE)
#define GetPwrCapabilities(c) (((BYTE*)(c))[20]=modern,TRUE)
#include "../eco-key/schemes.c"
#include "../gui/policy.h"
static void reset(int mask){
 num=copies=asks=modern=denied=fail_set=0;memset(saved,0,sizeof saved);current=custom;add(&custom,9);
 if(mask&1)add(standard[0],2);
 if(mask&2)add(standard[1],0);
 if(mask&4)add(standard[2],1);
}
int main(void){
 for(int mask=0;mask<=7;mask++){
  reset(mask);assert(!prepare_schemes() && verified);
  assert(IsEqualGUID(&current,&custom) && copies==3-!!(mask&1)-!!(mask&2)-!!(mask&4));
  assert(IsEqualGUID(&saved[0],&selected[0]) && IsEqualGUID(&saved[1],&selected[1]));
  int n=num;assert(!prepare_schemes() && num==n);
  assert(!activate_checked(&selected[1]) && IsEqualGUID(&current,&saved[1]));
  assert(next_plan(SAVER,verified,1)==BALANCED);assert(!activate_checked(&selected[0]));
 }
 puts("PASS: eight scheme-presence combinations, assigned IDs, activation, restoration, idempotence");
 reset(5);GUID local={123,456,0,{0}};add(&local,0);assert(!prepare_schemes() && !copies && IsEqualGUID(&selected[1],&local));
 num--;assert(!prepare_schemes() && copies==1 && !IsEqualGUID(&selected[1],&local));
 puts("PASS: compatible custom scheme, no friendly-name dependency, external removal repaired");
 reset(5);denied=ERROR_ACCESS_DENIED;assert(prepare_schemes()==ERROR_CANCELLED && !verified && asks==1);
 reset(5);denied=ERROR_FILE_NOT_FOUND;assert(!prepare_schemes() && IsEqualGUID(&selected[1],standard[1]));
 reset(5);denied=ERROR_NOT_SUPPORTED;assert(prepare_schemes() && !verified && IsEqualGUID(&current,&custom));
 reset(7);fail_set=1;assert(prepare_schemes() && !verified && IsEqualGUID(&current,&custom));
 reset(7);modern=fail_set=1;assert(!prepare_schemes() && verified && IsEqualGUID(&selected[1],&efficient));
 assert(efficiency_settings(&efficient) && IsEqualGUID(&current,&custom));
 assert(!prepare_schemes() && copies==1);
 puts("PASS: denied/cancelled, failed provisioning, rejected activation, Modern Standby alternative, no duplicates");
 return 0;
}
