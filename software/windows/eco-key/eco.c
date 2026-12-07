// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <powrprof.h>
#include <objbase.h>
#include <stdlib.h>
#include "key.h"
#include "schemes.h"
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


static enum plan active(GUID *out)
{
    GUID *id=NULL;
    if (PowerGetActiveScheme(NULL,&id)!=ERROR_SUCCESS || !id) return UNKNOWN;
    *out=*id; LocalFree(id);
    return IsEqualGUID(out,&balanced)?BALANCED:IsEqualGUID(out,&saver)?SAVER:OTHER;
}

static void select_plan(enum plan target)
{
    if (!verified || !scheme_exists(&balanced)||!scheme_exists(&saver)) { notice(scheme_status,TRUE); return; }
    DWORD err=activate_checked(target==SAVER?&saver:&balanced);
    GUID id;
    if (err) {
        verified=FALSE; wcscpy(scheme_status,L"Activation failed. Choose Repair power schemes to retry.");
        WCHAR text[128]; swprintf(text,128,L"Windows refused the power plan change (error %lu).",err);
        notice(text,TRUE);
    } else if (active(&id)!=target) notice(L"The requested plan could not be confirmed active.",TRUE);
    else notice(target==SAVER?L"Power Saver is active.":L"Balanced is active.",FALSE);
    refresh();
}

static void press(void)
{
    if (diagnostic) wprintf(L"NCT0011: ECO press (E0 17).\n");
    if (!enabled || (diagnostic && !cli_switch)) return;
    GUID id;
    enum plan current=active(&id);
    enum plan target=next_plan(current,verified && scheme_exists(&balanced)&&scheme_exists(&saver),enabled);
    if (target==UNKNOWN) { notice(current==UNKNOWN?L"Windows could not read the active power plan.":scheme_status,TRUE); return; }
    select_plan(target);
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
    if (!diagnostic || cli_switch) prepare_schemes();
    show_keyboards();
    if (diagnostic) wprintf(L"%ls. Ctrl+C to stop.\n",cli_switch?(verified?L"Balanced / Power Saver switching enabled":scheme_status):L"Observe only");
    return TRUE;
}
void model_command(int cmd)
{
    if (cmd==CMD_BALANCED) select_plan(BALANCED);
    if (cmd==CMD_SAVER) select_plan(SAVER);
    if (cmd==CMD_REPAIR) prepare_schemes();
    if (cmd==CMD_HANDLING) {
        if (!handling_setting(TRUE,!enabled)) enabled=!enabled;
        else notice(L"Could not save the ECO handling preference.",TRUE);
    }
}
void model_update(View *v)
{
    GUID id;
    enum plan p=active(&id);
    WCHAR name[128]=L"Unavailable", guid[40]=L"";
    if (p!=UNKNOWN) {
        StringFromGUID2(&id,guid,ARRAYSIZE(guid));
        DWORD bytes=sizeof name;
        if (p==BALANCED) wcscpy(name,L"Balanced");
        else if (p==SAVER) wcscpy(name,L"Power Saver");
        else if (PowerReadFriendlyName(NULL,&id,NULL,NULL,(BYTE*)name,&bytes)!=ERROR_SUCCESS)
            wcscpy(name,L"Other power plan");
    }
    WCHAR bid[40],sid[40];StringFromGUID2(&balanced,bid,40);StringFromGUID2(&saver,sid,40);
    BOOL b=scheme_exists(&balanced),s=scheme_exists(&saver);
    if (verified && (!b || !s)) { verified=FALSE; wcscpy(scheme_status,L"A selected scheme disappeared. Checking again.");
        PostMessageW(window,WM_COMMAND,CMD_REPAIR,0); }
    v->switching=verified&&b&&s; v->handling=enabled;
    v->icon=plan_icon(p);
    lstrcpynW(v->heading,name,ARRAYSIZE(v->heading));
    wcscpy(v->tip,L"Active power plan: "); append(v->tip,ARRAYSIZE(v->tip),L"%.100ls",name);
    append(v->details,ARRAYSIZE(v->details),
        L"ACTIVE WINDOWS PLAN\r\n%ls\r\n\r\nECO button: %ls\r\nMatching internal keyboards: %u\r\n"
        L"Balanced: %ls  %ls\r\nPower Saver: %ls  %ls\r\n\r\n%ls",
        guid,enabled?(v->switching?L"Enabled":L"Waiting for both plans"):L"Disabled",count,
        b?L"Available":L"Missing",bid,s?L"Available":L"Missing",sid,
        scheme_status);
}
int model_cli(int argc,WCHAR **argv)
{
    wprintf(L"%ls\n",WIDEN(VX2_BANNER));
    if (argc==2 && !wcscmp(argv[1],L"--provision")) { CoInitialize(NULL);DWORD err=prepare_schemes();CoUninitialize();wprintf(L"%ls\n",scheme_status);return err?1:0; }
    if (argc==2 && !wcscmp(argv[1],L"--observe")) return -1;
    if ((argc==2 || argc==4) && !wcscmp(argv[1],L"--switch")) {
        if (argc==4 && (_wcsicmp(argv[2],L"a1841308-3541-4fab-bc81-f71556f20b4a") ||
            _wcsicmp(argv[3],L"381b4222-f694-41f0-9685-ff5bb260df2e"))) {
            fwprintf(stderr,L"Only Power Saver and Balanced are supported. Use --switch without arguments.\n"); return 2;
        }

        cli_switch=TRUE; return -1;
    }
    if (argc==2 && !wcscmp(argv[1],L"--version")) return 0;
    wprintf(L"Usage: vx2-eco.exe [--tray | --observe | --switch | --provision | --help | --version]\n");
    return argc==2 && !wcscmp(argv[1],L"--help")?0:2;
}
