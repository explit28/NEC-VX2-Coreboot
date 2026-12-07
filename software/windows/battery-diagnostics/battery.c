// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <setupapi.h>
#include <winioctl.h>
#include <initguid.h>
#include <batclass.h>
#include <stdio.h>
#include <stdlib.h>
#include "report.h"
#include <string.h>
#include "../gui/app.h"
#include "../gui/policy.h"

const WCHAR app_class[]=L"ExPLIT.VX2.Battery", app_mutex[]=L"Local\\ExPLIT.VX2.Battery", run_name[]=L"ExPLIT VX2 Battery";
static View *display;
static int packs;

static void show_pack(DWORD ordinal, const struct battery_sample *s, ULONG seconds)
{
    int pct=charge_percent(s->live,s->remaining,s->full);
    double wear;
    BOOL known_wear=wear_percent(s->design,s->full,&wear);
    const WCHAR *unit=s->relative?L"relative units":L"mWh";
    const WCHAR *state=!s->live?L"Status unavailable":s->charging?L"Charging":
        s->discharging?L"Discharging":L"Idle";
    WCHAR level[24]=L"Unknown level";
    if (pct>=0) swprintf(level,ARRAYSIZE(level),L"%d%%",pct);
    if (!display) {
        printf("System battery %lu\n",ordinal);
        print_sample(stdout,s);
        if (pct>=0) printf("  Current charge: %d%%\n",pct);
        if (known_wear) printf("  Full / design capacity: %.1f%%\n",100.0*s->full/s->design);
        if (seconds) printf("  Driver runtime estimate: %lu minutes\n",seconds/60);
        return;
    }
    if (!packs) {
        swprintf(display->heading,ARRAYSIZE(display->heading),L"%ls   %ls",level,state);
        swprintf(display->tip,ARRAYSIZE(display->tip),L"Battery %lu: %ls, %ls%ls",ordinal,level,state,
                 !s->live?L"":s->online?L", AC online":L", AC offline");
        display->percent=pct;
        int bucket=pct<0?0:(pct+24)/25;
        display->icon=pct<0?101:110+bucket+(s->discharging?10:s->online?5:0);
    }
#define LINE(...) append(display->details,ARRAYSIZE(display->details),__VA_ARGS__)
    LINE(L"Battery %lu  |  %ls  |  %ls\r\n",ordinal,level,state);
    if (s->live) LINE(L"AC adapter: %ls%ls\r\n",s->online?L"Online":L"Offline",s->critical?L"  |  Critical battery state":L"");
    if (s->design && s->design!=UINT32_MAX) LINE(L"Design capacity: %u %ls\r\n",s->design,unit);
    if (s->full && s->full!=UINT32_MAX) LINE(L"Full charge capacity: %u %ls\r\n",s->full,unit);
    if (s->live && s->remaining!=UINT32_MAX) LINE(L"Remaining capacity: %u %ls\r\n",s->remaining,unit);
    if (known_wear) LINE(L"Capacity health (full / design): %.1f%%\r\nEstimated wear: %.1f%%\r\n",100.0*s->full/s->design,wear);
    if (s->cycles && s->cycles!=UINT32_MAX) LINE(L"Cycle count: %u\r\n",s->cycles);
    if (s->live && s->millivolts && s->millivolts!=UINT32_MAX) LINE(L"Voltage: %.3f V\r\n",s->millivolts/1000.0);
    if (s->temperature_read && s->decikelvin && s->decikelvin!=UINT32_MAX) LINE(L"Battery temperature: %.1f C\r\n",s->decikelvin/10.0-273.15);
    if (seconds) LINE(L"Driver runtime estimate: %lu min\r\n",seconds/60);
    LINE(L"\r\n");
#undef LINE
    packs++;
}

static BOOL query(HANDLE h, DWORD code, void *in, DWORD in_size,
                  void *out, DWORD out_size)
{
    DWORD n = 0;
    return DeviceIoControl(h, code, in, in_size, out, out_size, &n, NULL)
        && n == out_size;
}

static int inspect(HANDLE h, DWORD ordinal)
{
    ULONG timeout = 0, tag = 0;
    if (!query(h, IOCTL_BATTERY_QUERY_TAG, &timeout, sizeof timeout, &tag, sizeof tag) || !tag)
        return 0;
    BATTERY_QUERY_INFORMATION q = {0};
    BATTERY_INFORMATION info = {0};
    q.BatteryTag = tag;
    q.InformationLevel = BatteryInformation;
    if (!query(h, IOCTL_BATTERY_QUERY_INFORMATION, &q, sizeof q, &info, sizeof info)) {
        fprintf(stderr, "Battery %lu: static information unavailable.\n", ordinal);
        return 0;
    }
    if (!(info.Capabilities & BATTERY_SYSTEM_BATTERY))
        return 0;
    struct battery_sample s = {
        .design = info.DesignedCapacity, .full = info.FullChargedCapacity,
        .cycles = info.CycleCount, .relative = !!(info.Capabilities & BATTERY_CAPACITY_RELATIVE)
    };
    BATTERY_WAIT_STATUS w = {0};
    BATTERY_STATUS status = {0};
    w.BatteryTag = tag;
    s.live = query(h, IOCTL_BATTERY_QUERY_STATUS, &w, sizeof w, &status, sizeof status);
    if (s.live) {
        s.remaining = status.Capacity;
        s.millivolts = status.Voltage;
        s.online = !!(status.PowerState & BATTERY_POWER_ON_LINE);
        s.charging = !!(status.PowerState & BATTERY_CHARGING);
        s.discharging = !!(status.PowerState & BATTERY_DISCHARGING);
        s.critical = !!(status.PowerState & BATTERY_CRITICAL);
    }
    ULONG temperature = 0;
    q.InformationLevel = BatteryTemperature;
    s.temperature_read = query(h, IOCTL_BATTERY_QUERY_INFORMATION, &q, sizeof q,
                               &temperature, sizeof temperature);
    s.decikelvin = temperature;
    ULONG seconds=0;
    q.InformationLevel=BatteryEstimatedTime;
    if (!s.live || !s.discharging || s.charging || !query(h,IOCTL_BATTERY_QUERY_INFORMATION,
        &q,sizeof q,&seconds,sizeof seconds) || seconds==BATTERY_UNKNOWN_TIME) seconds=0;
    show_pack(ordinal,&s,seconds);
    return 1;
}

static int scan(void)
{
    HDEVINFO set = SetupDiGetClassDevsW(&GUID_DEVICE_BATTERY, NULL, NULL,
                                        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Cannot enumerate battery interfaces (Windows error %lu).\n", GetLastError());
        return 1;
    }
    int seen = 0, failed = 0;
    for (DWORD i = 0; ; i++) {
        SP_DEVICE_INTERFACE_DATA device = {0};
        device.cbSize = sizeof device;
        if (!SetupDiEnumDeviceInterfaces(set, NULL, &GUID_DEVICE_BATTERY, i, &device)) {
            if (GetLastError() != ERROR_NO_MORE_ITEMS) failed = 1;
            break;
        }
        DWORD size = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &device, NULL, 0, &size, NULL);
        if (size < sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) { failed = 1; continue; }
        PSP_DEVICE_INTERFACE_DETAIL_DATA_W path = calloc(1, size);
        if (!path) { failed = 1; break; }
        path->cbSize = sizeof *path;
        if (SetupDiGetDeviceInterfaceDetailW(set, &device, path, size, NULL, NULL)) {
            HANDLE h = CreateFileW(path->DevicePath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            if (h != INVALID_HANDLE_VALUE) {
                seen += inspect(h, i + 1);
                CloseHandle(h);
            } else {
                fprintf(stderr, "Battery interface %lu: cannot open for reading (error %lu).\n", i+1, GetLastError());
            }
        } else failed = 1;
        free(path);
    }
    SetupDiDestroyDeviceInfoList(set);
    if (!seen && !display) puts("No readable system battery. No measurements available.");
    if (failed) fputs("Battery interface enumeration incomplete.\n", stderr);
    return seen && !failed ? 0 : 1;
}

BOOL model_start(HWND hwnd) { (void)hwnd; return TRUE; }
void model_input(UINT m,WPARAM w,LPARAM l) { (void)m;(void)w;(void)l; }
void model_resume(void) {}
void model_command(int cmd) { (void)cmd; }
void model_update(View *v)
{
    v->icon=101;
    wcscpy(v->heading,L"Battery unavailable");
    wcscpy(v->tip,L"No readable system battery");
    display=v; packs=0;
    int rc=scan();
    display=NULL;
    if (!packs) wcscpy(v->details,L"No readable system battery. Check the Windows battery device and refresh.");
    else if (rc) append(v->details,ARRAYSIZE(v->details),L"Battery enumeration incomplete.");
}
int model_cli(int argc,WCHAR **argv)
{
    puts(VX2_BANNER);
    if (argc==2 && !wcscmp(argv[1],L"--report")) return scan();
    if (argc==2 && !wcscmp(argv[1],L"--version")) return 0;
    puts("Usage: vx2-battery.exe [--tray | --report | --help | --version]");
    return argc==2 && !wcscmp(argv[1],L"--help")?0:2;
}
