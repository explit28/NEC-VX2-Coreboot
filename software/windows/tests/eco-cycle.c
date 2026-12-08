// SPDX-License-Identifier: GPL-2.0-only
/* Drive real ECO dispatch and view updates using an isolated OS model. */
#include <windows.h>
#include <powrprof.h>
#include <assert.h>
#include <stdarg.h>
#include "../eco-key/modes.h"
static GUID base;
static DWORD fake_base(GUID **g){*g=LocalAlloc(LPTR,sizeof base);**g=base;return 0;}
#define PowerGetActiveScheme(k,g) fake_base(g)
#include "../eco-key/eco.c"
HWND window;
BOOL diagnostic,verified;
GUID selected[3];
WCHAR scheme_status[320];
static ModeState os;
static int exports=1,notifications,requests,prepared,changes,errors;
static DWORD refusal;
static int saved_flag,permit=1,forced;
const GUID vx_energy_status={0};
int energy_flag(DWORD *e){*e=0;return saved_flag;}
DWORD energy_release(void){if(!forced)saved_flag=0;return 0;}
DWORD energy_request(void){if(!permit)return ERROR_NOT_SUPPORTED;saved_flag=1;return 0;}
void energy_maintain(void){}
DWORD energy_problem(void){return 0;}
BOOL energy_pending(void){return FALSE;}
void energy_diag(void){}
void diag_wmi(void){}
HRESULT effective_snapshot(int *v){*v=-1;return E_NOTIMPL;}
BOOL mode_api(void){return exports;}
void read_modes(ModeState *s){*s=os;}
enum plan on_source(const ModeState *s){return s->configured[s->source];}
BOOL mode_unsupported(DWORD e){return e==ERROR_NOT_SUPPORTED;}
DWORD write_modes(enum plan p){requests++;if(!refusal)os.configured[0]=os.configured[1]=p;return refusal;}
DWORD prepare_schemes(void){prepared++;verified=TRUE;return 0;}
BOOL scheme_exists(const GUID *id){(void)id;return TRUE;}
DWORD activate_checked(const GUID *id){changes++;base=*id;return 0;}
DWORD handling_setting(BOOL write,DWORD v){(void)write;return v;}
void watch_effective(HWND hwnd){(void)hwnd;}
void stop_effective(void){}
const WCHAR *effective_name(int x){return x==0?L"System override":L"Unknown";}
void append(WCHAR *b,size_t n,const WCHAR *fmt,...){size_t l=wcslen(b);va_list a;va_start(a,fmt);vswprintf(b+l,n-l,fmt,a);va_end(a);}
void refresh(void){}
void notice(const WCHAR *s,BOOL err){(void)s;if(err)errors++;else notifications++;}
static View view(void){View v={0};model_update(&v);return v;}
static void key(void){
 for(int i=0;i<4;i++) if(eco_press(0x17,2,&held)) press();
 assert(!eco_press(0x17,3,&held));
}
int main(void){
 base=GUID_TYPICAL_POWER_SAVINGS;selected[0]=base;selected[1]=GUID_MAX_POWER_SAVINGS;selected[2]=GUID_MIN_POWER_SAVINGS;
 os.configured[0]=os.configured[1]=BALANCED;assert(!initialize());view();
 const enum plan expected[]={SAVER,BALANCED,PERFORMANCE,SAVER};
 for(unsigned i=0;i<ARRAYSIZE(expected);i++){
  key();View v=view();assert(v.mode==(int)expected[i] && v.icon==plan_icon(expected[i]));
  assert(requests==(int)i+1 && notifications==requests);
 }
 saved_flag=0;os.configured[0]=BALANCED;view();key();assert(view().mode==PERFORMANCE);
 saved_flag=1;os.configured[1]=SAVER;os.source=1;model_effective(0);View v=view();
 assert(v.mode==SAVER && wcsstr(v.details,L"System override") && notifications==5);
 model_command(CMD_BALANCED);assert(view().mode==BALANCED && os.configured[0]==BALANCED);
 base=GUID_MAX_POWER_SAVINGS;refusal=ERROR_ACCESS_DENIED;key();
 assert(IsEqualGUID(&base,&GUID_MAX_POWER_SAVINGS) && errors==1 && !prepared);
 refusal=0;saved_flag=0;key();assert(IsEqualGUID(&base,&GUID_TYPICAL_POWER_SAVINGS));
 exports=0;assert(!initialize() && prepared==1);base=selected[1];key();assert(view().mode==BALANCED);
 key();assert(view().mode==PERFORMANCE);key();assert(view().mode==SAVER);
 saved_flag=0;permit=0;model_command(CMD_SAVER);v=view();
 assert(v.mode!=SAVER && wcsstr(v.heading,L"Saver off"));
 saved_flag=1;assert(view().mode==SAVER);forced=1;int successes=notifications;model_command(CMD_BALANCED);assert(notifications==successes && view().mode==SAVER);saved_flag=-1;assert(view().mode==UNKNOWN);
 puts("PASS: configured efficiency alone never reports ECO; external On and unknown state override the profile");
 puts("PASS: startup and repeated physical-event sequence; one step per make/repeats/break; external source/mode and effective override; manual selection; migration rollback; three fallback steps");
 return 0;
}
