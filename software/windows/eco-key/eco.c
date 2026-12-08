// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <powrprof.h>
#include <objbase.h>
#include <stdlib.h>
#include "key.h"
#include "energy.h"
#include "schemes.h"
#include "modes.h"
#include <shellapi.h>
#include "../gui/app.h"
#include "../gui/policy.h"

const WCHAR app_class[]=L"ExPLIT.VX2.EcoKey", app_mutex[]=L"Local\\ExPLIT.VX2.EcoKey", run_name[]=L"ExPLIT VX2 ECO";
#define balanced selected[0]
#define saver selected[1]
static HANDLE internal;
static int held;
static BOOL enabled=TRUE,cli_switch;
static unsigned count;
static BOOL matches(HANDLE device)
{
    WCHAR name[1024] = {0};
    UINT n = sizeof name / sizeof name[0];
    if (!device || GetRawInputDeviceInfoW(device, RIDI_DEVICENAME, name, &n) == (UINT)-1)
        return FALSE;
    name[1023] = 0;
    return vx2_keyboard(name);
}

static void show_keyboards(void)
{
    count=0;
    UINT devices = 0;
    if (GetRawInputDeviceList(NULL, &devices, sizeof(RAWINPUTDEVICELIST)) == (UINT)-1) {
        fprintf(stderr, "Cannot enumerate keyboard devices (Windows error %lu).\n", GetLastError());
        return;
    }
    if (!devices) { if (diagnostic) wprintf(L"Matching NCT0011 Raw Input keyboards: 0\n"); return; }
    RAWINPUTDEVICELIST *list = calloc(devices, sizeof *list);
    if (!list) { fputs("Insufficient memory to list keyboards.\n", stderr); return; }
    UINT got = GetRawInputDeviceList(list, &devices, sizeof *list);
    if (got != (UINT)-1) {
        unsigned found = 0;
        for (UINT i = 0; i < got; i++)
            if (list[i].dwType == RIM_TYPEKEYBOARD && matches(list[i].hDevice)) found++;
        count=found;
        if (diagnostic) wprintf(L"Matching NCT0011 Raw Input keyboards: %u\n",found);
        if (!found && diagnostic) wprintf(L"No matching keyboard path; the ECO button cannot switch power plans.\n");
    } else fprintf(stderr, "Cannot read keyboard list (Windows error %lu).\n", GetLastError());
    free(list);
}


static BOOL native;
static struct cycle sequence;
static int effective=-1,energy_level=-1;
static BOOL WINAPI console_stop(DWORD event)
{
    return (event==CTRL_C_EVENT || event==CTRL_BREAK_EVENT) && PostMessageW(window,WM_COMMAND,CMD_EXIT,0);
}
static DWORD notify_error=ERROR_NOT_READY;
static BOOL trace,waiting;
static HPOWERNOTIFY subscription;
static const WCHAR *flag_name(int flag){return flag==1?L"On":flag==0?L"Off":L"Unknown";}
static const WCHAR *level_name(int level){return level==2?L"High savings":level==1?L"Standard":level==0?L"Off":L"Not reported";}
int model_backend(void){return native?1:verified?2:3;}
void model_energy_change(const POWERBROADCAST_SETTING *s)
{
    if (s && IsEqualGUID(&s->PowerSetting,&vx_energy_status) && s->DataLength==sizeof(DWORD)) {
        DWORD value;memcpy(&value,s->Data,sizeof value);energy_level=value<=2?(int)value:-1;
    }
}
static const WCHAR *label(enum plan p);
static void trace_state(const WCHAR *point)
{
    SYSTEMTIME t;GetSystemTime(&t);ModeState s;read_modes(&s);
    wprintf(L"%04u-%02u-%02uT%02u:%02u:%02u.%03uZ %ls: configured AC=%ls (rc %lu), DC=%ls (rc %lu); effective=%ls; Energy Saver notification=%ls\n",
      t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds,point,label(s.configured[0]),s.error[0],
      label(s.configured[1]),s.error[1],effective_name(effective),level_name(energy_level));energy_diag();fflush(stdout);
}
void model_energy_tick(void)
{
    energy_maintain();
    if (waiting) {
        DWORD e;int flag=energy_flag(&e);DWORD error=energy_problem();
        if (flag==1 || error || e || !energy_pending()) {
            waiting=FALSE;
            if (trace) trace_state(L"ECO - deferred status");
            if (flag==1) notice(L"Windows now reports Energy Saver on.",FALSE);
            else if (error) notice(L"Windows did not confirm Energy Saver. Check the status and threshold recovery information.",TRUE);
        }
    }
}

static const WCHAR *label(enum plan p)
{
    return p==SAVER?L"Best Power Efficiency":p==BALANCED?L"Balanced":
           p==PERFORMANCE?L"Best Performance":p==OTHER?L"Other plan":L"Unavailable";
}
static enum plan active_plan(const GUID *id)
{
    for (int i=0;i<3;i++) if (IsEqualGUID(&selected[i],id)) return (enum plan)(BALANCED+i);
    if (IsEqualGUID(id,&GUID_TYPICAL_POWER_SAVINGS)) return BALANCED;
    if (IsEqualGUID(id,&GUID_MAX_POWER_SAVINGS)) return SAVER;
    if (IsEqualGUID(id,&GUID_MIN_POWER_SAVINGS)) return PERFORMANCE;
    return OTHER;
}
static BOOL base_guid(GUID *id)
{
    GUID *g=NULL;
    DWORD e=PowerGetActiveScheme(NULL,&g);
    if (!e && g) {*id=*g;LocalFree(g);return TRUE;}
    return FALSE;
}
static BOOL balanced_base(const GUID *id)
{
    if (IsEqualGUID(id,&GUID_TYPICAL_POWER_SAVINGS)) return TRUE;
    if (IsEqualGUID(id,&GUID_MAX_POWER_SAVINGS) || IsEqualGUID(id,&GUID_MIN_POWER_SAVINGS)) return FALSE;
    DWORD ac,dc;
    return !PowerReadACValueIndex(NULL,id,&NO_SUBGROUP_GUID,&GUID_POWERSCHEME_PERSONALITY,&ac) &&
           !PowerReadDCValueIndex(NULL,id,&NO_SUBGROUP_GUID,&GUID_POWERSCHEME_PERSONALITY,&dc) &&
           ac==2 && dc==2;
}
static BOOL all_plans(void)
{
    return verified && scheme_exists(&selected[0]) && scheme_exists(&selected[1]) && scheme_exists(&selected[2]);
}
static DWORD initialize(void)
{
    native=mode_api();
    if (native) {
        ModeState st; GUID base;read_modes(&st);
        /* On a non-Balanced base some builds reject even the getter. Only
         * change the base on a user action, never when polling Settings. */
        BOOL unsupported=st.source<0?(mode_unsupported(st.error[0]) && mode_unsupported(st.error[1])):
                                         mode_unsupported(st.error[st.source]);
        if (base_guid(&base) && !IsEqualGUID(&base,&GUID_TYPICAL_POWER_SAVINGS)) return 0;
        if (!unsupported) return on_source(&st)!=UNKNOWN?0:
            st.source>=0 && st.error[st.source]?st.error[st.source]:ERROR_INVALID_STATE;
        native=FALSE;
    }
    return prepare_schemes();
}
static enum plan actual(const ModeState *s)
{
    GUID base;
    if (native && on_source(s)!=UNKNOWN) return on_source(s);
    if (!base_guid(&base)) return UNKNOWN;
    if (native && (s->source<0 || s->error[s->source]==ERROR_ACCESS_DENIED)) return UNKNOWN;
    if (native && IsEqualGUID(&base,&GUID_TYPICAL_POWER_SAVINGS)) return UNKNOWN;
    return active_plan(&base);
}
static void select_plan(enum plan target)
{
    DWORD err=0;GUID old;
    waiting=FALSE;
    if (target!=SAVER && (err=energy_release())!=0) {
        WCHAR msg[140];swprintf(msg,140,L"Could not restore the automatic Energy Saver threshold (error %lu).",err);
        notice(msg,TRUE);return;
    }
    if (native) {
        BOOL moved=FALSE;
        if (!base_guid(&old)) err=ERROR_INVALID_STATE;
        else if (!balanced_base(&old)) {
            err=activate_checked(&GUID_TYPICAL_POWER_SAVINGS);moved=!err;
        }
        if (!err) {
            err=write_modes(target);
            if (mode_unsupported(err) && !moved && !IsEqualGUID(&old,&GUID_TYPICAL_POWER_SAVINGS)) {
                err=activate_checked(&GUID_TYPICAL_POWER_SAVINGS);moved=!err;
                if (!err) err=write_modes(target);
            }
            GUID check;
            if (!err && (!base_guid(&check) || !IsEqualGUID(&check,moved?&GUID_TYPICAL_POWER_SAVINGS:&old))) err=ERROR_INVALID_STATE;
        }
        if (err && moved) {
            GUID now;
            if (!base_guid(&now) || (IsEqualGUID(&now,&GUID_TYPICAL_POWER_SAVINGS) && activate_checked(&old)))
                err=ERROR_PARTIAL_COPY;
        }
        if (mode_unsupported(err) || err==ERROR_FILE_NOT_FOUND) {native=FALSE;err=prepare_schemes();}
    }
    if (!native && !err) {
        if (!all_plans()) err=ERROR_NOT_READY;
        else err=activate_checked(&selected[target-BALANCED]);
    }
    DWORD flag_error=0,request_error=0;
    if (target==SAVER) request_error=energy_request();
    int flag=energy_flag(&flag_error);
    waiting=target==SAVER && !request_error && flag==0;
    if (!err && (flag!=(target==SAVER) || request_error)) {
        WCHAR msg[250];
        swprintf(msg,250,L"Mode preference: %ls. Actual Energy Saver: %ls. %ls (request %lu, status %lu).",
             label(target),flag_name(flag),target==SAVER && !request_error?L"Waiting for Windows; check Quick Settings":
             target==SAVER?L"Use Quick Settings if Windows permits":L"Windows retains control; check Quick Settings",request_error,flag_error);
        notice(msg,request_error!=0 || target!=SAVER);
    } else if (err) {
        WCHAR msg[200];swprintf(msg,200,L"Windows did not confirm the requested power mode (error %lu). Energy Saver: %ls; request error %lu.",err,flag_name(flag),request_error);
        notice(msg,TRUE);
    } else {
        sequence.seen=1;sequence.initial_balanced=0;
        WCHAR msg[128];swprintf(msg,128,L"%ls: %ls; Energy Saver %ls",native?L"Configured Windows power mode":L"Active fallback plan",label(target),flag_name(flag));
        notice(msg,FALSE);
    }
    refresh();
}
static void press(void)
{
    if (diagnostic) wprintf(L"NCT0011: ECO press (E0 17).\n");
    if (!enabled || (diagnostic && !cli_switch)) return;
    ModeState s;read_modes(&s);
    DWORD e;enum plan p=energy_flag(&e)==1?SAVER:actual(&s);observe_plan(&sequence,p);
    enum plan target=p==UNKNOWN && !e?SAVER:next_plan(p,1,sequence.initial_balanced);
    if (target==UNKNOWN) {notice(native?L"Cannot read the current Windows power mode.":scheme_status,TRUE);return;}
    if (trace) trace_state(L"ECO make - before");
    select_plan(target);
    if (trace) trace_state(L"ECO make - immediate readback");
}

void model_input(UINT msg,WPARAM wp,LPARAM lp)
{
    if (msg == WM_INPUT) {
        RAWINPUT input;
        UINT size = sizeof input;
        UINT got = GetRawInputData((HRAWINPUT)lp, RID_INPUT, &input, &size, sizeof(RAWINPUTHEADER));
        if (got != (UINT)-1 && got >= offsetof(RAWINPUT, data) + sizeof(RAWKEYBOARD)
            && input.header.dwType == RIM_TYPEKEYBOARD && input.data.keyboard.MakeCode == 0x17
            && (input.data.keyboard.Flags & RI_KEY_E0) && matches(input.header.hDevice)) {
            if (internal != input.header.hDevice) { internal = input.header.hDevice; held = 0; }
            if (diagnostic && !cli_switch && held && (input.data.keyboard.Flags & 7) == (RI_KEY_E0 | RI_KEY_BREAK))
                wprintf(L"NCT0011: ECO release.\n");
            if (eco_press(input.data.keyboard.MakeCode, input.data.keyboard.Flags, &held)) press();
        }
    } else if (msg == WM_INPUT_DEVICE_CHANGE && wp == GIDC_REMOVAL && (HANDLE)lp == internal) {
        internal = NULL;
        held = 0;
    }
    if (msg==WM_INPUT_DEVICE_CHANGE) show_keyboards();
}
void model_resume(void) { internal=NULL; held=0; show_keyboards(); }
BOOL model_start(HWND hwnd)
{
    RAWINPUTDEVICE device={1,6,RIDEV_INPUTSINK|RIDEV_DEVNOTIFY,hwnd};
    if (!RegisterRawInputDevices(&device,1,sizeof device)) return FALSE;
    enabled=handling_setting(FALSE,1);
    if (!diagnostic || cli_switch) {
        energy_release(); /* recover an interrupted threshold request before selecting a backend */
        initialize();
        subscription=RegisterPowerSettingNotification(hwnd,&vx_energy_status,DEVICE_NOTIFY_WINDOW_HANDLE);
        notify_error=subscription?0:GetLastError();
        if (cli_switch) {SetTimer(hwnd,1,1000,NULL);SetConsoleCtrlHandler(console_stop,TRUE);}
        ModeState s;read_modes(&s);observe_plan(&sequence,actual(&s));
        watch_effective(hwnd);
    }
    show_keyboards();
    if (diagnostic) wprintf(L"%ls. Ctrl+C to stop.\n",cli_switch?((native || verified)?L"Three-mode switching enabled":scheme_status):L"Observe only");
    return TRUE;
}
void model_command(int cmd)
{
    if (cmd==CMD_BALANCED) select_plan(BALANCED);
    if (cmd==CMD_SAVER) select_plan(SAVER);
    if (cmd==CMD_PERFORMANCE) select_plan(PERFORMANCE);
    if (cmd==CMD_SETTINGS && (INT_PTR)ShellExecuteW(window,L"open",L"ms-settings:powersleep",NULL,NULL,SW_SHOWNORMAL)<=32)
        notice(L"Windows could not open Power & battery settings.",TRUE);
    if (cmd==CMD_REPAIR) {initialize();watch_effective(window);}
    if (cmd==CMD_HANDLING) {
        if (!handling_setting(TRUE,!enabled)) enabled=!enabled;
        else notice(L"Could not save the ECO handling preference.",TRUE);
    }
}
static ULONGLONG ticks(FILETIME f)
{
    return ((ULONGLONG)f.dwHighDateTime<<32)|f.dwLowDateTime;
}
static void cpu_report(View *v)
{
    static ULONGLONG last, total, idle;
    static WCHAR sample[192];
    ULONGLONG now=GetTickCount64();
    if (!last || now-last>=1900) {
        FILETIME i,k,u;
        wcscpy(sample,L"CPU utilization: Not available");
        if (GetSystemTimes(&i,&k,&u)) {
            ULONGLONG t=ticks(k)+ticks(u),id=ticks(i);
            if (total && t>total && id>=idle && id-idle<=t-total)
                swprintf(sample,ARRAYSIZE(sample),L"CPU utilization (interval): %.1f%%",100.0*(1.0-(double)(id-idle)/(t-total)));
            total=t; idle=id;
        }
        SYSTEM_INFO si;GetSystemInfo(&si);
        /* PROCESSOR_POWER_INFORMATION ABI (older MinGW user headers omit it). */
        struct {ULONG Number,MaxMhz,CurrentMhz,MhzLimit,MaxIdleState,CurrentIdleState;} *a=calloc(si.dwNumberOfProcessors,sizeof *a);
        if (a && !CallNtPowerInformation(ProcessorInformation,NULL,0,a,si.dwNumberOfProcessors*sizeof *a)
            && a[0].CurrentMhz)
            append(sample,ARRAYSIZE(sample),L"\r\nProcessor %lu reported frequency: %lu MHz",a[0].Number,a[0].CurrentMhz);
        else append(sample,ARRAYSIZE(sample),L"\r\nProcessor frequency: Not available");
        free(a);last=now;
    }
    append(v->details,ARRAYSIZE(v->details),L"\r\n\r\n%ls\r\nFan speed: Not available\r\nCPU temperature: Not available",sample);
}
void model_update(View *v)
{
    ModeState s;read_modes(&s);
    enum plan p=actual(&s);DWORD observed_err;observe_plan(&sequence,energy_flag(&observed_err)==1?SAVER:p);
    GUID base;WCHAR id[40]=L"Unavailable";
    BOOL known=base_guid(&base);
    if (known) StringFromGUID2(&base,id,40);
    const BOOL compatible_base=known && balanced_base(&base);
    v->switching=native?p!=UNKNOWN:all_plans();v->handling=enabled;
    if (!native && verified && !v->switching) {
        verified=FALSE;PostMessageW(window,WM_COMMAND,CMD_REPAIR,0);
    }
    DWORD status_error;int flag=energy_flag(&status_error);
    enum plan configured=native?on_source(&s):p;
    enum plan displayed=flag==1?SAVER:flag<0?UNKNOWN:configured==SAVER?OTHER:configured;
    const WCHAR *caption=flag==1?L"ECO - Energy Saver on":flag<0?L"Energy Saver unknown":
                         configured==SAVER?L"Efficiency - Saver off":label(displayed);
    lstrcpynW(v->indicator,displayed==SAVER?L"ECO":displayed==BALANCED?L"Balanced":
              displayed==PERFORMANCE?L"Performance":caption,ARRAYSIZE(v->indicator));
    v->mode=displayed;v->icon=plan_icon(displayed);
    lstrcpynW(v->heading,caption,ARRAYSIZE(v->heading));
    append(v->tip,ARRAYSIZE(v->tip),L"%ls: %ls; Energy Saver %ls",native?L"Configured mode":L"Fallback plan",label(configured),flag_name(flag));
    append(v->details,ARRAYSIZE(v->details),
        L"%ls\r\nPower source: %ls\r\nConfigured AC: %ls   |   DC: %ls\r\nEffective mode: %ls\r\n"
        L"ECO button: %ls   |   Matching keyboards: %u\r\nBase scheme: %ls\r\n\r\n%ls",
        native?L"Windows Power Mode APIs":L"Traditional schemes: Settings synchronization unavailable",
        s.source==0?L"AC adapter":s.source==1?L"Battery":L"Unknown",label(s.configured[0]),label(s.configured[1]),
        effective_name(effective),enabled?L"Enabled":L"Disabled",count,id,
        !native?scheme_status:!compatible_base?L"A mode selection will request the Balanced base plan. Existing plan settings are preserved.":
        L"Windows may temporarily override the configured mode.");
    if (!native) for (int i=0;i<3;i++) {
        WCHAR guid[40];StringFromGUID2(&selected[i],guid,40);
        const WCHAR *names[]={L"Balanced",L"Power Saver",L"High Performance"};
        append(v->details,ARRAYSIZE(v->details),L"\r\n%ls: %ls  %ls",names[i],
               scheme_exists(&selected[i])?L"Available":L"Missing",guid);
    }
    if (native && (s.error[0] || s.error[1]))
        append(v->details,ARRAYSIZE(v->details),L"\r\nConfigured-mode query: AC error %lu; DC error %lu (0 = success).",s.error[0],s.error[1]);
    append(v->details,ARRAYSIZE(v->details),L"\r\nActual Energy Saver: %ls (status %lu); notification: %ls (registration %lu)",
           flag_name(flag),status_error,level_name(energy_level),notify_error);
    if (waiting) append(v->details,ARRAYSIZE(v->details),L"\r\nWaiting for Windows to confirm Energy Saver.");
    if (energy_problem()) append(v->details,ARRAYSIZE(v->details),L"\r\nEnergy Saver policy/recovery error %lu; check Quick Settings.",energy_problem());
    cpu_report(v);
}
int model_cli(int argc,WCHAR **argv)
{
    wprintf(L"%ls\n",WIDEN(VX2_BANNER));
    if (argc==2 && !wcscmp(argv[1],L"--diagnose")) {
        HRESULT init=CoInitialize(NULL);BOOL api=mode_api();ModeState s;read_modes(&s);
        HWND gui=FindWindowW(app_class,NULL);DWORD_PTR backend=0;
        if (gui) SendMessageTimeoutW(gui,WM_APP+4,0,0,SMTO_ABORTIFHUNG,400,&backend);
        wprintf(L"Running listener backend: %ls; configured-mode exports: %ls\n",
                backend==1?L"Native Power Modes":backend==2?L"Traditional schemes":backend==3?L"Not ready":L"No response / no listener",
                api?L"Available":L"Unavailable");
        energy_diag();
        wprintf(L"Configured AC: %ls (rc %lu); DC: %ls (rc %lu)\n",label(s.configured[0]),s.error[0],label(s.configured[1]),s.error[1]);
        int m=-1;HRESULT hr=effective_snapshot(&m);
        wprintf(L"Effective mode: %ls (HRESULT 0x%08lx)\n",effective_name(m),(unsigned long)hr);
        if(gui && SendMessageTimeoutW(gui,WM_APP+5,0,0,SMTO_ABORTIFHUNG,400,&backend))
            wprintf(L"Energy Saver notification: %ls\n",level_name((int)backend-1));
        wprintf(L"Status: GetSystemPowerStatus + GUID_ENERGY_SAVER_STATUS notifications; no documented Quick Settings setter.\n");
        View tmp={0};cpu_report(&tmp);wprintf(L"%ls\n",tmp.details);if (SUCCEEDED(init)){diag_wmi();CoUninitialize();}
        return 0;
    }
    if (argc==3 && !wcscmp(argv[1],L"--switch") && !wcscmp(argv[2],L"--log")) {cli_switch=trace=TRUE;return -1;}
    if (argc==2 && !wcscmp(argv[1],L"--provision")) { CoInitialize(NULL);DWORD err=initialize();CoUninitialize();if (native && err) fwprintf(stderr,L"Windows could not read the configured power mode (error %lu).\n",err);
        else wprintf(L"%ls\n",native?L"Native Windows Power Mode backend selected.":scheme_status);
        return err?1:0; }
    if (argc==2 && !wcscmp(argv[1],L"--observe")) return -1;
    if ((argc==2 || argc==4) && !wcscmp(argv[1],L"--switch")) {
        /* Accept the fixed 0.2.1 argument pair as an alias, never as overlay IDs. */
        if (argc==4 && (_wcsicmp(argv[2],L"a1841308-3541-4fab-bc81-f71556f20b4a") ||
                        _wcsicmp(argv[3],L"381b4222-f694-41f0-9685-ff5bb260df2e"))) {
            fwprintf(stderr,L"Use --switch for the three-mode cycle. Custom pairs are not supported.\n");return 2;
        }
        cli_switch=TRUE; return -1;
    }
    if (argc==2 && !wcscmp(argv[1],L"--version")) return 0;
    wprintf(L"Usage: vx2-eco.exe [--tray | --diagnose | --observe | --switch [--log] | --provision | --help | --version]\n");
    return argc==2 && !wcscmp(argv[1],L"--help")?0:2;
}

void model_effective(int mode) { effective=mode;refresh(); }
int model_energy_level(void){return energy_level+1;}
void model_stop(void) {
    if (!diagnostic || cli_switch) energy_release();
    if (cli_switch) SetConsoleCtrlHandler(console_stop,FALSE);
    if (subscription) UnregisterPowerSettingNotification(subscription);
    stop_effective();
}
