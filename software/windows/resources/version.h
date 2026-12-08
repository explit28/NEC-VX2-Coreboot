// SPDX-License-Identifier: GPL-2.0-only
#define VX2_VERSION "0.3.0"
#define VX2_FILEVERSION 0,3,0,0
#define VX2_PROJECT "ExPLIT"
#if defined(VX2_SETUP)
#define VX2_NAME "ExPLIT VX-2 Windows Tools Setup"
#define VX2_EXE "ExPLIT-VX2-Windows-x64-0.3.0-Setup.exe"
#elif defined(VX2_ECO)
#define VX2_NAME "NEC VX-2 Power Manager"
#define VX2_EXE "vx2-eco.exe"
#else
#define VX2_NAME "NEC VX-2 Battery Gauge"
#define VX2_EXE "vx2-battery.exe"
#endif
#define VX2_BANNER VX2_PROJECT " " VX2_NAME " " VX2_VERSION
