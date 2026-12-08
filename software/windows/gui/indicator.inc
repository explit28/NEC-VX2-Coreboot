// SPDX-License-Identifier: GPL-2.0-only
/* Shared presentation only: drawing never changes power policy. */
static DWORD presentation=3, extended;
static HWND widget;
static ITaskbarList3 *buttons;
static BOOL button_ready;
static UINT button_created;
static const WCHAR prefs[] =
#ifdef VX2_ECO
    L"Software\\ExPLIT\\VX2\\Eco";
#else
    L"Software\\ExPLIT\\VX2\\Battery";
#endif

static void paint_indicator(HDC dc,RECT r,UINT dpi)
{
    FillRect(dc,&r,paper);
    if (r.right-r.left<8 || r.bottom-r.top<8) return;
    InflateRect(&r,-2,-2);
#ifdef VX2_ECO
    int side=r.bottom-r.top;
    HICON icon=LoadImageW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(view.icon),IMAGE_ICON,side,side,LR_SHARED);
    DrawIconEx(dc,r.left,r.top,icon,side,side,0,NULL,DI_NORMAL);
    r.left+=side;
#else
    /* Draw the text twice, clipping the dark foreground to the colored fill. */
    int tip=max(2,MulDiv(4,dpi,96));
    r.right-=tip;
    RECT nub={r.right,r.top+(r.bottom-r.top)/3,r.right+tip,r.bottom-(r.bottom-r.top)/3};
    HBRUSH edge=CreateSolidBrush(fg);
    FillRect(dc,&nub,edge);FrameRect(dc,&r,edge);DeleteObject(edge);
    InflateRect(&r,-2,-2);
    RECT fill=r; fill.right=r.left;
    if (view.percent>=0) {
        fill.right=r.left+MulDiv(r.right-r.left,view.percent,100);
        unsigned rgb=charge_rgb(view.percent);
        HBRUSH b=CreateSolidBrush(RGB(rgb>>16,(rgb>>8)&255,rgb&255));
        FillRect(dc,&fill,b);DeleteObject(b);
    }
#endif
    HFONT font=CreateFontW(-MulDiv(13,dpi,96),0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,
                           0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
    HGDIOBJ old=SelectObject(dc,font);
    SetBkMode(dc,TRANSPARENT);SetBkColor(dc,bg);SetTextColor(dc,fg);
    DrawTextW(dc,view.indicator,-1,&r,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX);
#ifndef VX2_ECO
    int saved=SaveDC(dc);
    if (saved) {
        IntersectClipRect(dc,fill.left,fill.top,fill.right,fill.bottom);
        SetTextColor(dc,RGB(0,0,0));
        DrawTextW(dc,view.indicator,-1,&r,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX);
        RestoreDC(dc,saved);
    }
#endif
    SelectObject(dc,old);DeleteObject(font);
}

static LRESULT CALLBACK widget_proc(HWND h,UINT m,WPARAM w,LPARAM l)
{
    if (m==WM_PAINT) {
        RECT r;PAINTSTRUCT ps;GetClientRect(h,&r);HDC dc=BeginPaint(h,&ps);
        paint_indicator(dc,r,GetDpiForWindow(h));EndPaint(h,&ps);return 0;
    }
    if (m==WM_LBUTTONUP) {reveal();return 0;}
    if (m==WM_CONTEXTMENU) {POINT p;GetCursorPos(&p);menu(p);return 0;}
    if (m==WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h,m,w,l);
}
static POINT widget_origin(RECT r,int width,int height,int gap,BOOL top,BOOL left,BOOL second)
{
    POINT p={left?r.left+gap:r.right-width-gap,top?r.top+gap:r.bottom-height-gap};
    if (second) p.y+=top?height+gap:-(height+gap);
    return p;
}

static void align_widget(void)
{
    if (!widget || !extended) return;
    MONITORINFO mi={.cbSize=sizeof mi};
    if (!GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&mi)) return;
    UINT dpi=GetDpiForWindow(window);
    int width=MulDiv(210,dpi,96),height=MulDiv(34,dpi,96),gap=MulDiv(8,dpi,96);
    /* Work area excludes a docked taskbar. Leave the auto-hide reveal edge free. */
    RECT r=mi.rcWork;

    BOOL top=r.top>mi.rcMonitor.top,left=r.left>mi.rcMonitor.left;
    APPBARDATA ab={.cbSize=sizeof ab,.rc=mi.rcMonitor,.uEdge=ABE_TOP};
    if (SHAppBarMessage(ABM_GETAUTOHIDEBAREX,&ab)) top=TRUE;
    ab.uEdge=ABE_LEFT;
    if (SHAppBarMessage(ABM_GETAUTOHIDEBAREX,&ab)) left=TRUE;

#ifdef VX2_ECO
    BOOL second=TRUE;
#else
    BOOL second=FALSE;
#endif
    POINT origin=widget_origin(r,width,height,gap,top,left,second);
    int x=origin.x,y=origin.y;
    RECT old;GetWindowRect(widget,&old);
    if (IsWindowVisible(widget) && old.left==x && old.top==y && old.right==x+width && old.bottom==y+height) return;
    SetWindowPos(widget,HWND_TOPMOST,x,y,width,height,SWP_NOACTIVATE|SWP_SHOWWINDOW);
}

static void apply_button(void)
{
    HICON small=tray.hIcon;
    SendMessageW(window,WM_SETICON,ICON_SMALL,(LPARAM)small);
    HICON big=LoadImageW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(view.icon),IMAGE_ICON,
                         GetSystemMetricsForDpi(SM_CXICON,GetDpiForWindow(window)),0,LR_SHARED);
    SendMessageW(window,WM_SETICON,ICON_BIG,(LPARAM)big);
    WCHAR title[190];
    swprintf(title,ARRAYSIZE(title),L"%ls  |  %ls",view.indicator,TITLE);
    SetWindowTextW(window,title);
    if (buttons && button_ready && (presentation&1)) {
        ITaskbarList3_SetOverlayIcon(buttons,window,small,view.tip);
#ifndef VX2_ECO
        if (view.percent>=0) {
            ITaskbarList3_SetProgressState(buttons,window,TBPF_NORMAL);
            ITaskbarList3_SetProgressValue(buttons,window,view.percent,100);
        } else ITaskbarList3_SetProgressState(buttons,window,TBPF_NOPROGRESS);
#endif
    }
}

static void apply_presentation(void)
{
    BOOL visible=IsWindowVisible(window),iconic=IsIconic(window);
    LONG_PTR ex=GetWindowLongPtrW(window,GWL_EXSTYLE);
    LONG_PTR next=(ex&~(WS_EX_TOOLWINDOW|WS_EX_APPWINDOW))|
                  ((presentation&1)?WS_EX_APPWINDOW:WS_EX_TOOLWINDOW);
    if (next!=ex) {
        ShowWindow(window,SW_HIDE); SetWindowLongPtrW(window,GWL_EXSTYLE,next);
        SetWindowPos(window,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED|SWP_NOACTIVATE);
        if (visible && !iconic) ShowWindow(window,SW_SHOWNOACTIVATE);
        else if (presentation&1) ShowWindow(window,SW_SHOWMINNOACTIVE);
    }
    if (widget && !extended) ShowWindow(widget,SW_HIDE);
    align_widget();
}
