// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include "app.h"
#include <shobjidl.h>
#include "gauge.h"
#include "policy.h"
#include <shellapi.h>
#include <objbase.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <io.h>
#include <stdarg.h>
#include <string.h>

HWND window;
BOOL diagnostic;
static View view;
static HWND heading, body, gauge, action, secondary, third, glyph;
static HFONT normal, large;
static HBRUSH paper;
static COLORREF bg, fg;
static BOOL dark, added, version4;
static UINT taskbar;
static HPOWERNOTIFY subscriptions[3];
static NOTIFYICONDATAW tray;

void append(WCHAR *buf, size_t n, const WCHAR *fmt, ...)
{
    size_t used=wcslen(buf);
    if (used+1>=n) return;
    va_list ap; va_start(ap,fmt);
    _vsnwprintf(buf+used,n-used-1,fmt,ap); va_end(ap); buf[n-1]=0;
}

static void reveal(void)
{
    ShowWindow(window,SW_RESTORE);
    SetForegroundWindow(window);
}

static void menu(POINT);
#include "indicator.inc"

/* The artwork has five battery color bands; the full-size gauge retains exact fill. */
static void status_icon(void)
{
    tray.uFlags=NIF_ICON|NIF_TIP|NIF_MESSAGE|NIF_SHOWTIP;
    tray.hIcon=LoadImageW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(view.icon),
                          IMAGE_ICON,GetSystemMetricsForDpi(SM_CXSMICON,GetDpiForWindow(window)),
                          0,LR_SHARED|LR_DEFAULTSIZE);
    if (!(presentation&2)) { if (added) Shell_NotifyIconW(NIM_DELETE,&tray);added=FALSE;return; }
    lstrcpynW(tray.szTip,view.tip,ARRAYSIZE(tray.szTip));
    if (added && Shell_NotifyIconW(NIM_MODIFY,&tray)) return;
    added=Shell_NotifyIconW(NIM_ADD,&tray);
    if (!added) added=Shell_NotifyIconW(NIM_MODIFY,&tray);
    if (added) { tray.uVersion=NOTIFYICON_VERSION_4; version4=Shell_NotifyIconW(NIM_SETVERSION,&tray); }
}

void notice(const WCHAR *text, BOOL error)
{
    if (diagnostic) { fwprintf(error?stderr:stdout,L"%ls\n",text); return; }
    NOTIFYICONDATAW n=tray;
    n.uFlags=NIF_INFO; n.dwInfoFlags=error?NIIF_WARNING:NIIF_INFO;
    lstrcpynW(n.szInfoTitle,TITLE,ARRAYSIZE(n.szInfoTitle));
    lstrcpynW(n.szInfo,text,ARRAYSIZE(n.szInfo));
    if ((!added || !Shell_NotifyIconW(NIM_MODIFY,&n)) && error)
        MessageBoxW(window,text,TITLE,MB_OK|(error?MB_ICONWARNING:MB_ICONINFORMATION));
}

void refresh(void)
{
    if (diagnostic || !body) return;
    View next={.percent=-1,.icon=100};
    model_update(&next);
    if (wcscmp(next.heading,view.heading)) SetWindowTextW(heading,next.heading);
    if (wcscmp(next.details,view.details)) SetWindowTextW(body,next.details);
    view=next;
    if (gauge) InvalidateRect(gauge,NULL,FALSE);
    if (widget && extended) {align_widget();InvalidateRect(widget,NULL,FALSE);}
#ifdef VX2_ECO
    EnableWindow(action,TRUE);
    EnableWindow(secondary,view.switching);EnableWindow(third,view.switching);
#endif
    status_icon();apply_button();
    SendMessageW(glyph,STM_SETICON,(WPARAM)LoadImageW(GetModuleHandleW(NULL),
        MAKEINTRESOURCEW(view.icon),IMAGE_ICON,MulDiv(40,GetDpiForWindow(window),96),
        MulDiv(40,GetDpiForWindow(window),96),LR_SHARED),0);
}

static void dispatch(int id)
{
    switch(id) {
    case CMD_TASKBAR: case CMD_TRAY: case CMD_BOTH: case CMD_WIDGET: {
        BOOL w=id==CMD_WIDGET;
        DWORD choice=w?!extended:(DWORD)(id-CMD_TASKBAR+1);
        if (RegSetKeyValueW(HKEY_CURRENT_USER,prefs,w?L"ExtendedGauge":L"Presentation",REG_DWORD,&choice,sizeof choice)) {
            notice(L"Windows could not save the presentation preference.",TRUE);break;
        }
        if (w) extended=choice;else presentation=choice;
        apply_presentation();refresh();break;
    }
    case CMD_SHOW: reveal(); break;
    case CMD_REFRESH: refresh(); break;
    case CMD_STARTUP: toggle_startup(); break;
    case CMD_ABOUT:
        MessageBoxW(window,TITLE L"\nVersion " WIDEN(VX2_VERSION)
            L"\n\nDeveloped by ExPLIT\nNEC VersaPro VX-2 Coreboot & Software Project"
            L"\nhttps://github.com/explit28/NEC-VX2-Coreboot\n\nIndependent project; not affiliated with NEC.",
            L"About " TITLE,MB_OK|MB_ICONINFORMATION); break;
    case CMD_EXIT: DestroyWindow(window); break;
    default: model_command(id); refresh();
    }
}

static void presentation_menu(HMENU m)
{
    AppendMenuW(m,MF_STRING,CMD_TASKBAR,L"Taskbar");
    AppendMenuW(m,MF_STRING,CMD_TRAY,L"System tray");
    AppendMenuW(m,MF_STRING,CMD_BOTH,L"Taskbar and system tray");
    CheckMenuRadioItem(m,CMD_TASKBAR,CMD_BOTH,CMD_TASKBAR+presentation-1,MF_BYCOMMAND);
    AppendMenuW(m,MF_STRING|(extended?MF_CHECKED:0),CMD_WIDGET,L"Extended gauge beside taskbar");
}

static void menu(POINT pt)
{
    HMENU m=CreatePopupMenu();
    if (!m) return;
    refresh();
    AppendMenuW(m,MF_STRING,CMD_SHOW,L"Open window");
    AppendMenuW(m,MF_STRING,CMD_REFRESH,L"Refresh");
#ifdef VX2_ECO
    UINT flags=MF_STRING|(view.switching?0:MF_GRAYED);
    AppendMenuW(m,MF_STRING,CMD_SAVER,L"ECO / Energy Saver");
    AppendMenuW(m,flags,CMD_BALANCED,L"Balanced");
    AppendMenuW(m,flags,CMD_PERFORMANCE,L"Best Performance");
    if (view.mode>=BALANCED && view.mode<=PERFORMANCE)
        CheckMenuRadioItem(m,2,4,view.mode==SAVER?2:view.mode==BALANCED?3:4,MF_BYPOSITION);
    AppendMenuW(m,MF_STRING,CMD_SETTINGS,L"Open Power && battery settings");
    AppendMenuW(m,MF_STRING,CMD_REPAIR,L"Reinitialize power integration");
    AppendMenuW(m,MF_STRING|(view.handling?MF_CHECKED:0),CMD_HANDLING,L"Handle ECO button");
#endif
    AppendMenuW(m,MF_SEPARATOR,0,NULL);
    AppendMenuW(m,MF_STRING|(startup_owned()?MF_CHECKED:0),CMD_STARTUP,L"Start with Windows");
    presentation_menu(m);
    AppendMenuW(m,MF_STRING,CMD_ABOUT,L"About...");
    AppendMenuW(m,MF_STRING,CMD_EXIT,L"Exit");
    SetForegroundWindow(window);
    int cmd=TrackPopupMenu(m,TPM_RETURNCMD|TPM_RIGHTBUTTON,pt.x,pt.y,0,window,NULL);
    DestroyMenu(m); PostMessageW(window,WM_NULL,0,0);
    if (cmd) dispatch(cmd);
}

static void theme(void)
{
    DWORD light=1, bytes=sizeof light;
    HIGHCONTRASTW hc={.cbSize=sizeof hc};
    SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof hc,&hc,0);
    RegGetValueW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme",RRF_RT_REG_DWORD,NULL,&light,&bytes);
    dark=!light && !(hc.dwFlags&HCF_HIGHCONTRASTON);
    bg=dark?RGB(28,32,36):GetSysColor(COLOR_WINDOW);
    fg=dark?RGB(239,243,245):GetSysColor(COLOR_WINDOWTEXT);
    if (paper) DeleteObject(paper);
    paper=CreateSolidBrush(bg);
    DwmSetWindowAttribute(window,20,&dark,sizeof dark);
    RedrawWindow(window,NULL,NULL,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}

static void layout(BOOL fonts)
{
    UINT dpi=GetDpiForWindow(window);
#define PX(n) MulDiv((n),(int)dpi,96)
    if (fonts) {
        HFONT old=normal,oldbig=large;
        normal=CreateFontW(-PX(15),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
        large=CreateFontW(-PX(21),0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
        HWND controls[]={heading,body,action,secondary,third};
        for (size_t i=0;i<ARRAYSIZE(controls);i++) if (controls[i])
            SendMessageW(controls[i],WM_SETFONT,(WPARAM)(i?normal:large),TRUE);
        if (old) DeleteObject(old);
        if (oldbig) DeleteObject(oldbig);
    }
    RECT r; GetClientRect(window,&r);
    int w=r.right,h=r.bottom;
    MoveWindow(glyph,PX(16),PX(12),PX(42),PX(42),TRUE);
    MoveWindow(heading,PX(70),PX(16),w-PX(84),PX(34),TRUE);
    if (gauge) MoveWindow(gauge,PX(20),PX(66),w-PX(40),PX(32),TRUE);
    int y=gauge?PX(106):PX(66);
    MoveWindow(body,PX(20),y,w-PX(40),h-y-PX(62),TRUE);
    MoveWindow(action,PX(20),h-PX(46),PX(143),PX(32),TRUE);
    if (secondary) MoveWindow(secondary,PX(174),h-PX(46),PX(143),PX(32),TRUE);
    if (third) MoveWindow(third,PX(326),h-PX(46),PX(143),PX(32),TRUE);
#undef PX
}
static HWND control(const WCHAR *cl,const WCHAR *name,DWORD style,int id)
{
    return CreateWindowExW(0,cl,name,WS_CHILD|WS_VISIBLE|style,0,0,0,0,window,
                           (HMENU)(INT_PTR)id,GetModuleHandleW(NULL),NULL);
}

static LRESULT CALLBACK wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)
{
    if (taskbar && msg==taskbar && !diagnostic) { added=FALSE; refresh(); return 0; }
    if (button_created && msg==button_created) {button_ready=TRUE;apply_button();return 0;}
    switch(msg) {
    case WM_INITMENUPOPUP:
        if (GetMenuState((HMENU)wp,CMD_TASKBAR,MF_BYCOMMAND)!=(UINT)-1) {
            CheckMenuRadioItem((HMENU)wp,CMD_TASKBAR,CMD_BOTH,CMD_TASKBAR+presentation-1,MF_BYCOMMAND);
            CheckMenuItem((HMENU)wp,CMD_WIDGET,MF_BYCOMMAND|(extended?MF_CHECKED:MF_UNCHECKED));
        }
        break;
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *d=(DRAWITEMSTRUCT*)lp;
        if (gauge && d->hwndItem==gauge) {paint_indicator(d->hDC,d->rcItem,GetDpiForWindow(hwnd));return TRUE;}
        break;
    }
    case WM_MOVE: case WM_DISPLAYCHANGE: align_widget();break;
    case WM_APP+1: {
        UINT e=LOWORD(lp);
        if (e==NIN_SELECT || e==NIN_KEYSELECT || (!version4 && e==WM_LBUTTONUP)) reveal();
        if (e==WM_CONTEXTMENU || (!version4 && e==WM_RBUTTONUP)) {
            POINT p={(short)LOWORD(wp),(short)HIWORD(wp)};
            if (!version4 || (p.x==-1 && p.y==-1)) GetCursorPos(&p);
            menu(p);
        }
        return 0;
    }
    case WM_APP+2: if (!diagnostic) reveal(); return 0;
    case WM_CONTEXTMENU: if (!diagnostic) {POINT p; GetCursorPos(&p); menu(p);} return 0;
    case WM_COMMAND:
        if (diagnostic && LOWORD(wp)==CMD_EXIT) {DestroyWindow(hwnd);return 0;}
        if (!diagnostic && LOWORD(wp)>=CMD_SHOW && LOWORD(wp)<=CMD_WIDGET) dispatch(LOWORD(wp));
        return 0;
    case WM_INPUT: case WM_INPUT_DEVICE_CHANGE: model_input(msg,wp,lp); break;
    case WM_POWERBROADCAST:
#ifdef VX2_ECO
        if (wp==PBT_POWERSETTINGCHANGE) model_energy_change((const POWERBROADCAST_SETTING *)lp);
        model_energy_tick();
#endif
        if (wp==PBT_APMRESUMEAUTOMATIC || wp==PBT_APMRESUMESUSPEND) model_resume();
        refresh(); return TRUE;
    case WM_TIMER:
#ifdef VX2_ECO
        model_energy_tick();
#endif
        refresh(); return 0;
    case WM_SETTINGCHANGE: case WM_THEMECHANGED: if (body) {theme();refresh();} break;
    case WM_CTLCOLORSTATIC: case WM_CTLCOLOREDIT:
        if (paper) { SetBkColor((HDC)wp,bg); SetTextColor((HDC)wp,fg); return (LRESULT)paper; } break;
    case WM_ERASEBKGND:
        if (paper) { RECT r; GetClientRect(hwnd,&r); FillRect((HDC)wp,&r,paper); return 1; } break;
    case WM_DPICHANGED: {
        RECT *r=(RECT *)lp;
        SetWindowPos(hwnd,NULL,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER);
        if (body) { layout(TRUE); refresh(); } return 0;
    }
    case WM_SIZE:
        if (wp==SIZE_MINIMIZED && presentation==2 && added) ShowWindow(hwnd,SW_HIDE);
        else if (body) layout(FALSE);
        return 0;
    case WM_CLOSE:
        if (!diagnostic && (presentation&1)) ShowWindow(hwnd,SW_MINIMIZE);
        else if (!diagnostic && added) ShowWindow(hwnd,SW_HIDE);
        else DestroyWindow(hwnd);
        return 0;
#ifdef VX2_ECO
    case WM_APP+4: return model_backend();
    case WM_APP+5: return model_energy_level();
    case WM_APP+3: model_effective((int)wp);return 0;
#endif
    case WM_DESTROY:
#ifdef VX2_ECO
        model_stop();
#endif
        if (widget) DestroyWindow(widget);
        if (buttons) ITaskbarList3_Release(buttons);
        KillTimer(hwnd,1);
        if (added) Shell_NotifyIconW(NIM_DELETE,&tray);
        for (size_t i=0;i<ARRAYSIZE(subscriptions);i++)
            if (subscriptions[i]) UnregisterPowerSettingNotification(subscriptions[i]);
        PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

static void connect_console(void)
{
    AttachConsole(ATTACH_PARENT_PROCESS);
    if (_fileno(stdout)<0 || _get_osfhandle(_fileno(stdout))<0) freopen("CONOUT$","w",stdout);
    if (_fileno(stderr)<0 || _get_osfhandle(_fileno(stderr))<0) freopen("CONOUT$","w",stderr);
    setvbuf(stdout,NULL,_IONBF,0);
}

int WINAPI wWinMain(HINSTANCE instance,HINSTANCE prev,LPWSTR args,int show)
{
    (void)prev; (void)args; (void)show;
    int argc; WCHAR **argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    if (!argv) return 1;
    BOOL hidden=argc==2 && !wcscmp(argv[1],L"--tray");
    diagnostic=argc>1 && !hidden;
    if (diagnostic) {
        connect_console();
        int result=model_cli(argc,argv); if (result>=0) { LocalFree(argv); return result; }
    }
    LocalFree(argv);
    HANDLE mutex=CreateMutexW(NULL,FALSE,app_mutex);
    if (!mutex || GetLastError()==ERROR_ALREADY_EXISTS) {
        HWND old=FindWindowW(app_class,NULL);
        if (old && !diagnostic) PostMessageW(old,WM_APP+2,0,0);
        else if (diagnostic) fputs("Close the existing app using Exit before starting the listener.\n",stderr);
        else MessageBoxW(NULL,L"Another instance may already be running. Check the notification area.",TITLE,MB_OK);
        if (mutex) CloseHandle(mutex);
        return old && !diagnostic?0:1;
    }
    CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    INITCOMMONCONTROLSEX cc={sizeof cc,ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&cc);
    WNDCLASSW wc={.lpfnWndProc=wndproc,.hInstance=instance,.lpszClassName=app_class,
                  .hCursor=LoadCursor(NULL,IDC_ARROW),.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(100))};
    if (!RegisterClassW(&wc)) return 1;
    DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    UINT dpi=GetDpiForSystem();
    RECT bounds={0,0,MulDiv(480,dpi,96),MulDiv(400,dpi,96)};
    AdjustWindowRectExForDpi(&bounds,style,TRUE,0,dpi);
    HMENU bar=NULL;
    if (!diagnostic) {
        DWORD n=sizeof presentation;
        if (RegGetValueW(HKEY_CURRENT_USER,prefs,L"Presentation",RRF_RT_REG_DWORD,NULL,&presentation,&n)
            || presentation<1 || presentation>3) presentation=3;
        n=sizeof extended;RegGetValueW(HKEY_CURRENT_USER,prefs,L"ExtendedGauge",RRF_RT_REG_DWORD,NULL,&extended,&n);
        bar=CreateMenu();
        HMENU app=CreatePopupMenu();
        AppendMenuW(app,MF_STRING,CMD_REFRESH,L"&Refresh");
#ifdef VX2_ECO
        AppendMenuW(app,MF_STRING,CMD_SETTINGS,L"Open Power && battery settings");
        AppendMenuW(app,MF_STRING,CMD_REPAIR,L"Reinitialize power integration");
        AppendMenuW(app,MF_STRING,CMD_HANDLING,L"Toggle ECO button handling");
#endif
        AppendMenuW(app,MF_STRING,CMD_STARTUP,L"Toggle start with Windows");
        AppendMenuW(app,MF_STRING,CMD_ABOUT,L"&About...");
        AppendMenuW(app,MF_STRING,CMD_EXIT,L"E&xit");
        AppendMenuW(bar,MF_POPUP,(UINT_PTR)app,L"&Application");
        HMENU pm=CreatePopupMenu();presentation_menu(pm);AppendMenuW(bar,MF_POPUP,(UINT_PTR)pm,L"&View");
    }
    window=CreateWindowExW(0,app_class,TITLE,style,CW_USEDEFAULT,CW_USEDEFAULT,
        bounds.right-bounds.left,bounds.bottom-bounds.top,NULL,bar,instance,NULL);
    if (!window) return 1;
    tray.cbSize=sizeof tray; tray.hWnd=window; tray.uID=1; tray.uCallbackMessage=WM_APP+1;
    if (!model_start(window)) { notice(L"Windows could not initialize the device listener. Close this instance and inspect the input devices.",TRUE); return 1; }
    if (!diagnostic) {
        taskbar=RegisterWindowMessageW(L"TaskbarCreated");
        button_created=RegisterWindowMessageW(L"TaskbarButtonCreated");
        if (SUCCEEDED(CoCreateInstance(&CLSID_TaskbarList,NULL,CLSCTX_INPROC_SERVER,&IID_ITaskbarList3,(void**)&buttons))
            && FAILED(ITaskbarList3_HrInit(buttons))) {ITaskbarList3_Release(buttons);buttons=NULL;}
        WNDCLASSW widget_class={.lpfnWndProc=widget_proc,.hInstance=instance,.lpszClassName=L"ExPLIT.EdgeGauge",
                                .hCursor=LoadCursor(NULL,IDC_HAND)};
        if (RegisterClassW(&widget_class)) widget=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,
            widget_class.lpszClassName,TITLE,WS_POPUP,0,0,0,0,NULL,NULL,instance,NULL);
        glyph=control(L"STATIC",L"",SS_ICON|SS_CENTERIMAGE,0);
        heading=control(L"STATIC",L"",SS_CENTERIMAGE,0);
        body=control(L"EDIT",L"",ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL|WS_VSCROLL|WS_TABSTOP,0);
#ifdef VX2_ECO
        action=control(L"BUTTON",L"ECO / Energy Saver",WS_TABSTOP,CMD_SAVER);
        secondary=control(L"BUTTON",L"Balanced",WS_TABSTOP,CMD_BALANCED);
        third=control(L"BUTTON",L"Best Performance",WS_TABSTOP,CMD_PERFORMANCE);
#else
        gauge=control(L"STATIC",L"",SS_OWNERDRAW,0);
        action=control(L"BUTTON",L"Refresh",WS_TABSTOP,CMD_REFRESH);
#endif
        theme(); layout(TRUE); apply_presentation(); refresh();
        ShowWindow(window,hidden?((presentation&1)?SW_SHOWMINNOACTIVE:added?SW_HIDE:SW_SHOWNORMAL):SW_SHOWNORMAL);
#ifdef VX2_ECO
        SetTimer(window,1,2000,NULL);
#else
        SetTimer(window,1,10000,NULL);
#endif
        const GUID *ids[]={&GUID_ACDC_POWER_SOURCE,&GUID_BATTERY_PERCENTAGE_REMAINING,&GUID_POWERSCHEME_PERSONALITY};
        for (size_t i=0;i<ARRAYSIZE(ids);i++)
            subscriptions[i]=RegisterPowerSettingNotification(window,ids[i],DEVICE_NOTIFY_WINDOW_HANDLE);
    }
    MSG m; int ret;
    while ((ret=GetMessageW(&m,NULL,0,0))>0)
        if (diagnostic || !IsDialogMessageW(window,&m)) { TranslateMessage(&m); DispatchMessageW(&m); }
    CloseHandle(mutex);
    if (paper) DeleteObject(paper);
    if (normal) DeleteObject(normal);
    if (large) DeleteObject(large);
    CoUninitialize();
    return ret<0?1:0;
}
