// SPDX-License-Identifier: GPL-2.0-only
/* Profile selection never depends on the translated friendly name. */
#ifndef VX2_SCHEMES_H
#define VX2_SCHEMES_H
#include <windows.h>
extern GUID selected[3];
extern BOOL verified;
extern WCHAR scheme_status[320];
BOOL scheme_exists(const GUID *id);
DWORD prepare_schemes(void);
DWORD activate_checked(const GUID *id);
DWORD handling_setting(BOOL write, DWORD value);
#endif
