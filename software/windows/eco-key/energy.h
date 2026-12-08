// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_ENERGY_H
#define VX2_ENERGY_H
#include <windows.h>
extern const GUID vx_energy_status,vx_energy_group,vx_energy_threshold;
/* -1 unknown, otherwise SYSTEM_POWER_STATUS.SystemStatusFlag. Notification
 * detail (standard/high) is reported separately; never infer On from a mode. */
int energy_flag(DWORD *error);
DWORD energy_request(void);
DWORD energy_release(void);
void energy_maintain(void);
DWORD energy_problem(void);
BOOL energy_pending(void);
void energy_diag(void);
void diag_wmi(void);
HRESULT effective_snapshot(int *mode);
#endif
