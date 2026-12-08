// SPDX-License-Identifier: GPL-2.0-only
/* Run from the portable folder in a disposable Windows 11 user session. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

static void require(int ok,const char *check)
{
    if (!ok) { fprintf(stderr,"FAIL: %s (Windows error %lu)\n",check,GetLastError()); exit(1); }
    printf("PASS: %s\n",check);
}
static BOOL wine;
static void check_icon(const NOTIFYICONIDENTIFIER *id)
{
    RECT r;
    HRESULT hr=Shell_NotifyIconGetRect(id,&r);
    if (wine && FAILED(hr)) { puts("SKIP: Wine does not implement Explorer icon geometry."); return; }
    require(SUCCEEDED(hr),"Explorer can locate tray icon");
}
static HANDLE launch(const WCHAR *exe)
{
    WCHAR cmd[MAX_PATH+30]; swprintf(cmd,ARRAYSIZE(cmd),L"\"%ls\" --tray",exe);
    STARTUPINFOW si={.cb=sizeof si}; PROCESS_INFORMATION pi={0};
    require(CreateProcessW(exe,cmd,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi),"launch app");
    CloseHandle(pi.hThread); WaitForInputIdle(pi.hProcess,8000); return pi.hProcess;
}
static void exercise(const WCHAR *exe,const WCHAR *cls,const WCHAR *link)
{
    WCHAR *dir=NULL, path[MAX_PATH];
    require(SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Startup,0,NULL,&dir)),"locate Startup");
    require(swprintf(path,MAX_PATH,L"%ls\\%ls.lnk",dir,link)>0,"compose shortcut path"); CoTaskMemFree(dir);
    require(GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES && !FindWindowW(cls,NULL),"clean disposable session");
    HANDLE proc=launch(exe);
    HWND h=NULL;
    for (int i=0;!h && i<100;i++) { h=FindWindowW(cls,NULL); Sleep(50); }
    require(h!=NULL,"app window exists");
    NOTIFYICONIDENTIFIER id={.cbSize=sizeof id,.hWnd=h,.uID=1};
    SendMessageW(h,WM_COMMAND,114,0); /* Both: inspect taskbar window. */
    require((GetWindowLongPtrW(h,GWL_EXSTYLE)&WS_EX_APPWINDOW)!=0,"taskbar application window");
    SendMessageW(h,WM_COMMAND,115,0);
    HWND edge=FindWindowW(L"ExPLIT.EdgeGauge",NULL);
    require(edge && IsWindowVisible(edge),"independent extended gauge");
    SendMessageW(h,WM_THEMECHANGED,0,0);SendMessageW(h,WM_DISPLAYCHANGE,0,0);
    SendMessageW(h,WM_COMMAND,115,0);
    require(!IsWindowVisible(edge),"extended gauge disabled");
    SendMessageW(h,WM_COMMAND,113,0);
    require((GetWindowLongPtrW(h,GWL_EXSTYLE)&WS_EX_TOOLWINDOW)!=0,"system tray presentation");
    check_icon(&id); require(!IsWindowVisible(h),"hidden tray launch");
    SendMessageW(h,WM_APP+1,0,MAKELPARAM(NIN_SELECT,1));
    require(IsWindowVisible(h),"tray activation opens window");
    SendMessageW(h,WM_CLOSE,0,0);
    require(!IsWindowVisible(h),"close hides window");
    HANDLE second=launch(exe);
    require(WaitForSingleObject(second,5000)==WAIT_OBJECT_0,"second instance exits"); CloseHandle(second);
    /* The duplicate instance posts the reveal request; its process exit
     * does not guarantee the original UI thread has handled it yet. */
    for (int i=0;i<100 && !IsWindowVisible(h);i++) Sleep(50);
    require(IsWindowVisible(h),"second launch reveals first window");
    ShowWindow(h,SW_MINIMIZE);
    require(!IsWindowVisible(h),"minimize to tray");
    SendMessageW(h,WM_COMMAND,103,0);
    require(GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES,"enable startup shortcut");
    SendMessageW(h,WM_COMMAND,103,0);
    require(GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES,"disable startup shortcut");
    SendMessageW(h,WM_POWERBROADCAST,PBT_APMRESUMEAUTOMATIC,0);
    SendMessageW(h,RegisterWindowMessageW(L"TaskbarCreated"),0,0);
    check_icon(&id);
    SendMessageW(h,WM_APP+1,0,MAKELPARAM(NIN_SELECT,1));
    require(IsWindowVisible(h),"window responds after synthetic shell restart and resume");
    PostMessageW(h,WM_COMMAND,105,0);
    require(WaitForSingleObject(proc,wine?20000:5000)==WAIT_OBJECT_0,"explicit Exit stops app");
    CloseHandle(proc);
}
int wmain(int argc,WCHAR **argv)
{
    if (argc!=2 || wcscmp(argv[1],L"--disposable-session")) {
        puts("Run only in a disposable Windows user session, from the portable folder, with --disposable-session.");return 2;
    }
    wine=GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"wine_get_version")!=NULL;
    CoInitialize(NULL);
    exercise(L".\\vx2-battery.exe",L"ExPLIT.VX2.Battery",L"ExPLIT VX2 Battery");
    exercise(L".\\vx2-eco.exe",L"ExPLIT.VX2.EcoKey",L"ExPLIT VX2 ECO");
    CoUninitialize(); puts("PASS: both presentation clients exited"); return 0;
}
