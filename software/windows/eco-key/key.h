// SPDX-License-Identifier: GPL-2.0-only
#ifndef VX2_KEY_H
#define VX2_KEY_H
#include <wchar.h>
#include <wctype.h>
/* Match the enumerated PnP device component, not an arbitrary substring. */
static inline int vx2_prefix(const wchar_t *s, const wchar_t *prefix)
{
    for (unsigned i = 0; prefix[i]; i++)
        if (!s[i] || towupper(s[i]) != (wint_t)prefix[i]) return 0;
    return 1;
}
static inline int vx2_keyboard(const wchar_t *s)
{
    return vx2_prefix(s, L"\\\\?\\ACPI#NCT0011#") || vx2_prefix(s, L"\\\\?\\ACPI#VEN_NCT&DEV_0011#");
}
static inline int eco_press(unsigned make, unsigned flags, int *held)
{
    /* Windows RAWKEYBOARD: RI_KEY_BREAK=1, RI_KEY_E0=2, RI_KEY_E1=4. */
    if (make != 0x17 || (flags & 6) != 2) return 0;
    if (flags & 1) { *held = 0; return 0; }
    if (*held) return 0;
    *held = 1;
    return 1;
}
#endif
