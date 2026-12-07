// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_MODES_H
#define VX2_MODES_H
#include <windows.h>
#include "../gui/policy.h"
typedef struct {
    enum plan configured[2]; /* AC, DC */
    DWORD error[2];
    int source; /* 0 AC, 1 DC, -1 unknown */
} ModeState;
BOOL mode_api(void);
BOOL mode_unsupported(DWORD e);
void read_modes(ModeState *s);
enum plan on_source(const ModeState *s);
DWORD write_modes(enum plan target);
void watch_effective(HWND hwnd);
void stop_effective(void);
const WCHAR *effective_name(int value);
#endif
