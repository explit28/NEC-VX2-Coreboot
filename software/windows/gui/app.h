// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_APP_H
#define VX2_APP_H
#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include "../resources/version.h"
#define WIDEN2(x) L##x
#define WIDEN(x) WIDEN2(x)
#define TITLE WIDEN(VX2_NAME)
enum { CMD_SHOW=101, CMD_REFRESH, CMD_STARTUP, CMD_ABOUT, CMD_EXIT,
       CMD_BALANCED, CMD_SAVER, CMD_HANDLING, CMD_REPAIR, CMD_PERFORMANCE, CMD_SETTINGS, CMD_TASKBAR, CMD_TRAY, CMD_BOTH, CMD_WIDGET };
typedef struct {
    WCHAR indicator[100], heading[140], tip[128], details[12000];
    int icon, percent, mode;
    BOOL switching, handling;
} View;
int model_backend(void);
int model_energy_level(void);
void model_energy_change(const POWERBROADCAST_SETTING *s);
void model_energy_tick(void);
void model_effective(int mode);
void model_stop(void);
extern HWND window;
extern BOOL diagnostic;
BOOL startup_owned(void);
void toggle_startup(void);
void refresh(void);
void notice(const WCHAR *text, BOOL error);
void append(WCHAR *buf, size_t n, const WCHAR *format, ...);
BOOL model_start(HWND hwnd);
void model_update(View *view);
void model_command(int id);
void model_input(UINT msg, WPARAM wp, LPARAM lp);
void model_resume(void);
int model_cli(int argc, WCHAR **argv); /* -1: continue to event loop */
extern const WCHAR app_class[], app_mutex[], run_name[];
#endif
