// SPDX-License-Identifier: GPL-2.0-only
#define COBJMACROS
#include "app.h"
#include <shlobj.h>

/* The link uses the same per-user Startup folder/name as Windows Installer. */
static HRESULT location(WCHAR *lnk, size_t n, WCHAR *exe)
{
    WCHAR *dir=NULL;
    HRESULT hr=SHGetKnownFolderPath(&FOLDERID_Startup,KF_FLAG_CREATE,NULL,&dir);
    if (FAILED(hr)) return hr;
    DWORD len=GetModuleFileNameW(NULL,exe,MAX_PATH);
    if (!len || len>=MAX_PATH || swprintf(lnk,n,L"%ls\\%ls.lnk",dir,run_name)<0)
        hr=HRESULT_FROM_WIN32(ERROR_FILENAME_EXCED_RANGE);
    CoTaskMemFree(dir);
    return hr;
}
static HRESULT link_state(BOOL toggle, BOOL *checked)
{
    *checked=FALSE;
    WCHAR path[MAX_PATH],exe[MAX_PATH];
    HRESULT hr=location(path,ARRAYSIZE(path),exe);
    if (FAILED(hr)) return hr;
    IShellLinkW *link=NULL;
    IPersistFile *file=NULL;
    hr=CoCreateInstance(&CLSID_ShellLink,NULL,CLSCTX_INPROC_SERVER,&IID_IShellLinkW,(void **)&link);
    if (SUCCEEDED(hr)) hr=IShellLinkW_QueryInterface(link,&IID_IPersistFile,(void **)&file);
    if (SUCCEEDED(hr) && GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES) {
        WCHAR target[MAX_PATH]=L"", args[64]=L"";
        hr=IPersistFile_Load(file,path,STGM_READ);
        if (SUCCEEDED(hr)) hr=IShellLinkW_GetPath(link,target,ARRAYSIZE(target),NULL,SLGP_RAWPATH);
        if (SUCCEEDED(hr)) hr=IShellLinkW_GetArguments(link,args,ARRAYSIZE(args));
        if (SUCCEEDED(hr)) *checked=!_wcsicmp(target,exe) && !wcscmp(args,L"--tray");
        if (toggle && SUCCEEDED(hr)) {
            if (!*checked) hr=HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS);
            else if (!DeleteFileW(path)) hr=HRESULT_FROM_WIN32(GetLastError());
        }
    } else if (SUCCEEDED(hr) && toggle) {
        hr=IShellLinkW_SetPath(link,exe);
        if (SUCCEEDED(hr)) hr=IShellLinkW_SetArguments(link,L"--tray");
        if (SUCCEEDED(hr)) hr=IPersistFile_Save(file,path,TRUE);
    }
    if (file) IPersistFile_Release(file);
    if (link) IShellLinkW_Release(link);
    return hr;
}
BOOL startup_owned(void)
{
    BOOL checked; return SUCCEEDED(link_state(FALSE,&checked)) && checked;
}
void toggle_startup(void)
{
    BOOL checked;
    if (FAILED(link_state(TRUE,&checked)))
        notice(L"Cannot change the Startup shortcut. Check permissions or remove the shortcut belonging to another copy first.",TRUE);
}
