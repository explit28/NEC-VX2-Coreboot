// SPDX-License-Identifier: GPL-2.0-only
/* Included by the per-user Setup bootstrapper. */
#include <shlobj.h>
#include <tlhelp32.h>
static const WCHAR title[]=L"ExPLIT VX-2 Windows Tools Setup";
static const WCHAR *const features[]={L"Battery",L"Eco",L"BatteryStartup",L"EcoStartup"};
static const WCHAR *const files[]={L"vx2-battery.exe",L"vx2-eco.exe"};
static const WCHAR *const classes[]={L"ExPLIT.VX2.Battery",L"ExPLIT.VX2.EcoKey"};
static WCHAR paths[2][MAX_PATH],version[32];
static BOOL existing,previous[4],starts[2],restart[2];
static WCHAR links[2][MAX_PATH];
static DWORD link_state(int i,const WCHAR *path,const WCHAR *arguments,BOOL *present)
{
    *present=GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES;
    if (!*present) {
        DWORD e=GetLastError();return e==ERROR_FILE_NOT_FOUND || e==ERROR_PATH_NOT_FOUND?0:e;
    }
    IShellLinkW *sl=NULL;IPersistFile *pf=NULL;WCHAR target[MAX_PATH]=L"",args[80]=L"";
    HRESULT hr=CoCreateInstance(&CLSID_ShellLink,NULL,CLSCTX_INPROC_SERVER,&IID_IShellLinkW,(void**)&sl);
    if (SUCCEEDED(hr)) hr=IShellLinkW_QueryInterface(sl,&IID_IPersistFile,(void**)&pf);
    if (SUCCEEDED(hr)) hr=IPersistFile_Load(pf,path,STGM_READ);
    if (SUCCEEDED(hr)) hr=IShellLinkW_GetPath(sl,target,MAX_PATH,NULL,SLGP_RAWPATH);
    if (SUCCEEDED(hr)) hr=IShellLinkW_GetArguments(sl,args,80);
    if (pf) IPersistFile_Release(pf);
    if (sl) IShellLinkW_Release(sl);
    return FAILED(hr) || _wcsicmp(target,paths[i]) || wcscmp(args,arguments)?ERROR_ALREADY_EXISTS:0;
}
static DWORD startup_state(int i,BOOL *present)
{
    return link_state(i,links[i],L"--tray",present);
}
/* Only retire the old menu names if they still point to our installed client. */
static void retire_old_menu(void)
{
    WCHAR base[MAX_PATH],path[MAX_PATH];
    if (FAILED(SHGetFolderPathW(NULL,CSIDL_PROGRAMS,NULL,0,base))) return;
    for (int i=0;i<2;i++) {
        BOOL present;
        if (swprintf(path,MAX_PATH,L"%ls\\ExPLIT VX-2\\NEC VX-2 %ls.lnk",base,i?L"ECO Key":L"Battery Information")>=0
            && !link_state(i,path,L"",&present) && present) DeleteFileW(path);
    }
}
static DWORD keep_startup(int i,BOOL want)
{
    BOOL present;DWORD e=startup_state(i,&present);
    if (e || present==want) return e;
    if (!want) return DeleteFileW(links[i])?0:GetLastError();
    WCHAR dir[MAX_PATH];
    if (FAILED(SHGetFolderPathW(NULL,CSIDL_STARTUP|CSIDL_FLAG_CREATE,NULL,0,dir))) return ERROR_PATH_NOT_FOUND;
    IShellLinkW *sl=NULL;IPersistFile *pf=NULL;
    HRESULT hr=CoCreateInstance(&CLSID_ShellLink,NULL,CLSCTX_INPROC_SERVER,&IID_IShellLinkW,(void**)&sl);
    if (SUCCEEDED(hr)) hr=IShellLinkW_SetPath(sl,paths[i]);
    if (SUCCEEDED(hr)) hr=IShellLinkW_SetArguments(sl,L"--tray");
    if (SUCCEEDED(hr)) hr=IShellLinkW_QueryInterface(sl,&IID_IPersistFile,(void**)&pf);
    if (SUCCEEDED(hr)) hr=IPersistFile_Save(pf,links[i],TRUE);
    if (pf) IPersistFile_Release(pf);
    if (sl) IShellLinkW_Release(sl);
    return FAILED(hr)?ERROR_WRITE_FAULT:0;
}
static DWORD inspect(void)
{
    WCHAR local[MAX_PATH],startup[MAX_PATH];
    if (FAILED(SHGetFolderPathW(NULL,CSIDL_LOCAL_APPDATA,NULL,0,local)) ||
        FAILED(SHGetFolderPathW(NULL,CSIDL_STARTUP|CSIDL_FLAG_CREATE,NULL,0,startup))) return ERROR_PATH_NOT_FOUND;
    for (int i=0;i<2;i++) {
        if (swprintf(paths[i],MAX_PATH,L"%ls\\ExPLIT\\VX-2 Windows Tools\\%ls",local,files[i])<0 ||
            swprintf(links[i],MAX_PATH,L"%ls\\ExPLIT VX2 %ls.lnk",startup,i?L"ECO":L"Battery")<0) return ERROR_BAD_PATHNAME;
        DWORD e=startup_state(i,&starts[i]);if (e) return e;
    }
    existing=MsiQueryProductStateW(PRODUCT)==INSTALLSTATE_DEFAULT;
    if (!existing) return 0;
    DWORD n=ARRAYSIZE(version),e=MsiGetProductInfoW(PRODUCT,INSTALLPROPERTY_VERSIONSTRING,version,&n);
    unsigned major,minor,patch;
    if (e || swscanf(version,L"%u.%u.%u",&major,&minor,&patch)!=3) return ERROR_INVALID_DATA;
    if (major || minor>3 || (minor==3 && patch>0)) return ERROR_PRODUCT_VERSION;
    for (int i=0;i<4;i++) previous[i]=MsiQueryFeatureStateW(PRODUCT,features[i])==INSTALLSTATE_LOCAL;
    return 0;
}
static int legacy_handling=-1;
static void capture_handling(HWND parent)
{
    if (wcscmp(version,L"0.2.0")) return;
    /* 0.2.0 kept this preference only in memory. Its English details view
     * exposes it even when the main window is hidden in the tray. */
    HWND body=FindWindowExW(parent,NULL,L"Edit",NULL);WCHAR text[2048]={0};DWORD_PTR chars;
    if (body && SendMessageTimeoutW(body,WM_GETTEXT,ARRAYSIZE(text),(LPARAM)text,
                                   SMTO_ABORTIFHUNG,500,&chars) && chars)
        legacy_handling=wcsstr(text,L"ECO button: Disabled")?0:
            wcsstr(text,L"ECO button: Enabled") || wcsstr(text,L"ECO button: Waiting")?1:-1;
}
struct client {DWORD pid; int index;};
static BOOL CALLBACK request_exit(HWND h,LPARAM arg)
{
    struct client *c=(struct client *)arg; DWORD pid; WCHAR cls[80];
    GetWindowThreadProcessId(h,&pid);
    if (pid==c->pid && GetClassNameW(h,cls,80) && !wcscmp(cls,classes[c->index])) {
        if (c->index==1) capture_handling(h);
        PostMessageW(h,WM_COMMAND,105,0); /* Exit, also understood by 0.2.0 GUI. */
        PostMessageW(h,WM_CLOSE,0,0); /* diagnostic listener */
    }
    return TRUE;
}
static DWORD close_clients(void)
{
    HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if (snap==INVALID_HANDLE_VALUE) return GetLastError();
    PROCESSENTRY32W proc={.dwSize=sizeof proc};
    DWORD error=0;
    if (!Process32FirstW(snap,&proc)) error=GetLastError();
    else do {
        for (int i=0;i<2;i++) if (!_wcsicmp(proc.szExeFile,files[i])) {
            HANDLE h=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,proc.th32ProcessID);
            if (!h) { if (GetLastError()!=ERROR_INVALID_PARAMETER) error=GetLastError(); continue; }
            WCHAR image[32768];DWORD n=ARRAYSIZE(image);
            if (!QueryFullProcessImageNameW(h,0,image,&n)) error=GetLastError();
            else if (!_wcsicmp(image,paths[i])) {
                struct client c={proc.th32ProcessID,i};EnumWindows(request_exit,(LPARAM)&c);
                if (WaitForSingleObject(h,5000)!=WAIT_OBJECT_0) error=ERROR_BUSY;
                else restart[i]=TRUE;
            }
            CloseHandle(h);
        }
    } while (Process32NextW(snap,&proc));
    CloseHandle(snap);return error;
}
static DWORD launch(int i,const WCHAR *args,BOOL wait)
{
    WCHAR line[MAX_PATH+50]; STARTUPINFOW si={.cb=sizeof si};PROCESS_INFORMATION pi;
    if (swprintf(line,ARRAYSIZE(line),L"\"%ls\" %ls",paths[i],args)<0) return ERROR_BAD_PATHNAME;
    if (!CreateProcessW(paths[i],line,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi)) return GetLastError();
    DWORD code=0;
    if (wait) {WaitForSingleObject(pi.hProcess,INFINITE);GetExitCodeProcess(pi.hProcess,&code);}
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);return code;
}
