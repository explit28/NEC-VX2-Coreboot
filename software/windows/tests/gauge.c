// SPDX-License-Identifier: GPL-2.0-only
/* Exercise the production painter and per-pack view without a battery device. */
#include "../gui/shell.c"
#include "../battery-diagnostics/battery.c"
#include <assert.h>
int wmain(void)
{
    struct battery_sample s={.live=1,.full=100,.design=120,.remaining=68,.charging=1,.online=1};
    for (int step=0;step<4;step++) {
        View v={.percent=-1};
        packs=0;display=&v;show_pack(1,&s,0);
        if (step==0) assert(wcsstr(v.indicator,L"Charging") && wcsstr(v.indicator,L"AC") && v.percent==68);
        if (step==1) assert(wcsstr(v.indicator,L"Discharging") && wcsstr(v.indicator,L"Battery") && wcsstr(v.details,L"relative units"));
        if (step==2) assert(wcsstr(v.indicator,L"Fully charged") && v.percent==100);
        if (step==3) assert(v.percent==-1 && wcsstr(v.indicator,L"Unknown"));
        if (step==0) {s.online=s.charging=0;s.discharging=s.relative=1;}
        if (step==1) {s.discharging=0;s.online=1;s.remaining=100;}
        if (step==2) s.live=0;
    }
    HDC screen=GetDC(NULL),dc=CreateCompatibleDC(screen);
    HBITMAP bmp=CreateCompatibleBitmap(screen,420,68);
    HGDIOBJ old=SelectObject(dc,bmp);
    int p[]={-1,0,9,10,29,30,49,50,74,75,100};
    for (int darkmode=0;darkmode<2;darkmode++) for (int scale=1;scale<=2;scale++) {
        RECT r={0,0,210*scale,34*scale};
        bg=darkmode?RGB(28,32,36):RGB(255,255,255);
        fg=darkmode?RGB(240,240,240):RGB(0,0,0);
        paper=CreateSolidBrush(bg);
        for (unsigned i=0;i<ARRAYSIZE(p);i++) {
            view.percent=p[i];wcscpy(view.indicator,L"Test");
            paint_indicator(dc,r,96*scale);
            unsigned c=charge_rgb(p[i]);
            assert(GetPixel(dc,5,5)==(p[i]>0?RGB(c>>16,(c>>8)&255,c&255):bg));
            if (p[i]>=0 && p[i]<100) assert(GetPixel(dc,r.right-10*scale,5)==bg);
        }
        DeleteObject(paper);
    }
    SelectObject(dc,old);DeleteObject(bmp);DeleteDC(dc);ReleaseDC(NULL,screen);
    RECT work={-1920,0,0,1080};
    POINT p1=widget_origin(work,210,34,8,FALSE,FALSE,FALSE),p2=widget_origin(work,210,34,8,FALSE,FALSE,TRUE);
    assert(p1.x==-218 && p1.y==1038 && p2.y+34<p1.y);
    p1=widget_origin(work,420,68,16,TRUE,TRUE,FALSE);
    assert(p1.x==-1904 && p1.y==16);
    puts("PASS: charge/AC transitions, relative capacity, missing and full charge; GDI pixels at all boundaries on light/dark 96/192 DPI; secondary-monitor and auto-hide insets");
    return 0;
}
