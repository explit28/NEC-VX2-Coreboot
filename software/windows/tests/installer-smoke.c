// SPDX-License-Identifier: GPL-2.0-only
// Drives the real setup dialog in a disposable, *empty* Windows user profile.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <msi.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#define PRODUCT L"{2E748E30-8899-48DD-BF2F-D9741BA11CD0}"
static DWORD pid;
static HWND dialog;
static BOOL CALLBACK search(HWND h, LPARAM unused)
{
    (void)unused;
    DWORD owner; WCHAR cls[64]; GetWindowThreadProcessId(h,&owner);
    GetClassNameW(h,cls,64);
    if (owner==pid && IsWindowVisible(h) && !wcscmp(cls,L"#32770")) { dialog=h; return FALSE; }
    return TRUE;
}
static void check(int ok,const char *s)
{
    if (!ok) { fprintf(stderr,"FAIL: %s (error %lu)\n",s,GetLastError()); exit(1); }
    printf("PASS: %s\n",s); fflush(stdout);
}
static BOOL present(const WCHAR *dir,const WCHAR *leaf)
{
    WCHAR path[MAX_PATH];
    return swprintf(path,MAX_PATH,L"%ls\\%ls",dir,leaf)>0 && GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES;
}
static void feature(const WCHAR *name,BOOL expected)
{
    INSTALLSTATE state=MsiQueryFeatureStateW(PRODUCT,name);
    check(expected?state==INSTALLSTATE_LOCAL:state==INSTALLSTATE_ABSENT,"selected MSI feature state");
}
static void setup(const WCHAR *cmd,int mask,int select,BOOL login,BOOL upgrade,DWORD refuse)
{
    BOOL battery=!!(select&1),eco=!!(select&2);
        STARTUPINFOW si={.cb=sizeof si}; PROCESS_INFORMATION pi={0};

        check(CreateProcessW(cmd,NULL,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi),"launch graphical installer");
        pid=pi.dwProcessId; CloseHandle(pi.hThread); dialog=NULL;
        for (int i=0;!dialog && i<200;i++) { EnumWindows(search,0); Sleep(50); }
        if (!refuse || refuse==ERROR_INSTALL_FAILURE) {
        check(dialog && GetDlgItem(dialog,301),"component selection dialog");
        if (upgrade) check((IsDlgButtonChecked(dialog,301)==BST_CHECKED)==!!(mask&1) &&
                          (IsDlgButtonChecked(dialog,302)==BST_CHECKED)==!!(mask&2),"previous components preselected");
        SendDlgItemMessageW(dialog,301,BM_SETCHECK,battery?BST_CHECKED:BST_UNCHECKED,0);
        SendDlgItemMessageW(dialog,302,BM_SETCHECK,eco?BST_CHECKED:BST_UNCHECKED,0);
        SendDlgItemMessageW(dialog,303,BM_SETCHECK,login?BST_CHECKED:BST_UNCHECKED,0);
        PostMessageW(dialog,WM_COMMAND,IDOK,0);
        }
        for (int i=0;i<600 && WaitForSingleObject(pi.hProcess,100)==WAIT_TIMEOUT;i++) {
            dialog=NULL; EnumWindows(search,0);
            if (dialog && !GetDlgItem(dialog,301)) {
                WCHAR title[80]; GetWindowTextW(dialog,title,80);
                if (!wcscmp(title,L"ExPLIT VX-2 Windows Tools Setup") ||
                    (refuse==ERROR_INSTALL_FAILURE && !wcscmp(title,L"Error"))) PostMessageW(dialog,WM_COMMAND,IDOK,0);
            }
        }
        DWORD code=0; GetExitCodeProcess(pi.hProcess,&code); CloseHandle(pi.hProcess);
        if (code && !refuse) fprintf(stderr,"Setup exit: %lu\n",code);
        check(refuse?code==refuse:code==0,refuse?"expected refusal; no replacement":"Setup completed");
}
int wmain(int argc,WCHAR **argv)
{
    BOOL migrate=argc==3 && !wcscmp(argv[2],L"--upgrade");
    BOOL rollback=argc==3 && !wcscmp(argv[2],L"--rollback");
    if ((argc!=2 && !migrate && !rollback) || wcscmp(argv[1],L"--disposable-session")) {
        puts("Requires an empty disposable test account. Pass --disposable-session beside Setup.");return 2;
    }
    WCHAR *local=NULL,*startup=NULL,*programs=NULL, dir[MAX_PATH], keep[MAX_PATH];
    check(SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData,0,NULL,&local)) &&
          SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Startup,KF_FLAG_CREATE,NULL,&startup)) &&
          SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Programs,0,NULL,&programs)), "user folders");
    check(swprintf(dir,MAX_PATH,L"%ls\\ExPLIT\\VX-2 Windows Tools",local)>0 &&
          swprintf(keep,MAX_PATH,L"%ls\\unrelated-test-file.txt",dir)>0,"test path");
    check(GetFileAttributesW(dir)==INVALID_FILE_ATTRIBUTES &&
          MsiQueryProductStateW(PRODUCT)!=INSTALLSTATE_DEFAULT &&
          !present(startup,L"ExPLIT VX2 Battery.lnk") && !present(startup,L"ExPLIT VX2 ECO.lnk") &&
          !present(programs,L"ExPLIT VX-2"),"no existing application or shortcuts");
    for (int mask=1;mask<=3;mask++) {
        BOOL battery=(mask&1)!=0,eco=(mask&2)!=0,login=mask!=1;
        const WCHAR *now=L"ExPLIT-VX2-Windows-x64-0.3.0-Setup.exe",*old=L"ExPLIT-VX2-Windows-x64-0.2.2-Setup.exe";
        setup((migrate || rollback)?old:now,mask,mask,login,FALSE,FALSE);
        if (rollback) {
            MsiSetInternalUI(INSTALLUILEVEL_NONE,NULL);
            setup(L"rollback-test-setup.exe",1,1,FALSE,TRUE,ERROR_INSTALL_FAILURE);
            WCHAR v[32],path[MAX_PATH];DWORD n=32;
            BOOL restored=!MsiGetProductInfoW(PRODUCT,INSTALLPROPERTY_VERSIONSTRING,v,&n) && !wcscmp(v,L"0.2.2");
            if (restored) swprintf(path,MAX_PATH,L"%ls\\vx2-battery.exe",dir);
            else {
                WCHAR pattern[MAX_PATH];WIN32_FIND_DATAW fd;
                swprintf(pattern,MAX_PATH,L"%ls\\ExPLIT\\VX-2 Recovery *",local);
                HANDLE find=FindFirstFileW(pattern,&fd);check(find!=INVALID_HANDLE_VALUE,"incomplete MSI rollback retained recovery folder");FindClose(find);
                swprintf(path,MAX_PATH,L"%ls\\ExPLIT\\%ls\\vx2-battery.exe",local,fd.cFileName);
            }
            DWORD z=GetFileVersionInfoSizeW(path,NULL);void *buf=malloc(z);VS_FIXEDFILEINFO *info;UINT len;
            check(buf && GetFileVersionInfoW(path,0,z,buf) && VerQueryValueW(buf,L"\\",(void**)&info,&len)
                  && info->dwFileVersionMS==2 && info->dwFileVersionLS==131072,restored?"rollback restored 0.2.2 executable":"previous executable retained for recovery");free(buf);
            STARTUPINFOW si={.cb=sizeof si};PROCESS_INFORMATION pi;
            check(CreateProcessW(path,NULL,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi),"launch previous executable after failed upgrade");
            HWND h=NULL;for (int j=0;j<150 && !(h=FindWindowW(L"ExPLIT.VX2.Battery",NULL));j++) Sleep(50);
            check(h!=NULL,"previous app window available after failure");PostMessageW(h,WM_COMMAND,105,0);
            CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
            return 0;
        }
        if (migrate) {
            /* Each migration scenario starts with 0.2.2, with default handling. */
            RegDeleteKeyValueW(HKEY_CURRENT_USER,L"Software\\ExPLIT\\VX2\\Eco",L"Handling");
            HWND apps[2]={0}; HANDLE procs[2]={0};
            const WCHAR *cls[]={L"ExPLIT.VX2.Battery",L"ExPLIT.VX2.EcoKey"};
            for (int i=0;i<2;i++) if (mask&(1<<i)) {
                WCHAR path[MAX_PATH];swprintf(path,MAX_PATH,L"%ls\\vx2-%ls.exe",dir,i?L"eco":L"battery");
                STARTUPINFOW si={.cb=sizeof si};PROCESS_INFORMATION pi;
                check(CreateProcessW(path,NULL,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi),"start installed 0.2.2 client");
                CloseHandle(pi.hThread);procs[i]=pi.hProcess;
                for (int j=0;j<150 && !(apps[i]=FindWindowW(cls[i],NULL));j++) Sleep(50);
                check(apps[i]!=NULL,"old app running");
            }
            if (mask==1) {
                WCHAR collision[MAX_PATH];swprintf(collision,MAX_PATH,L"%ls\\ExPLIT VX2 ECO.lnk",startup);
                HANDLE file=CreateFileW(collision,GENERIC_WRITE,0,NULL,CREATE_NEW,0,NULL);
                check(file!=INVALID_HANDLE_VALUE,"simulate conflicting unrelated startup file");CloseHandle(file);
                setup(now,mask,mask,login,FALSE,ERROR_ALREADY_EXISTS);
                check(IsWindow(apps[0]) && GetFileAttributesW(collision)!=INVALID_FILE_ATTRIBUTES,"failed preflight preserved running old app and unrelated file");
                DeleteFileW(collision);
            }
            if (mask==3) {
                SendMessageW(apps[0],WM_COMMAND,103,0);
                check(!present(startup,L"ExPLIT VX2 Battery.lnk"),"0.2.2 disabled battery sign-in before upgrade");
                SendMessageW(apps[1],WM_COMMAND,108,0);
            }
            setup(now,mask,mask,login,TRUE,FALSE);
            WCHAR v[32];DWORD n=32;
            check(!MsiGetProductInfoW(PRODUCT,INSTALLPROPERTY_VERSIONSTRING,v,&n) && !wcscmp(v,L"0.3.0"),"installed version 0.3.0");
            for (int i=0;i<2;i++) if (procs[i]) {
                check(WaitForSingleObject(procs[i],0)==WAIT_OBJECT_0,"old client exited gracefully");
                CloseHandle(procs[i]); HWND h=NULL;
                for (int j=0;j<150 && !(h=FindWindowW(cls[i],NULL));j++) Sleep(50);
                check(h!=NULL,"installed client restarted");
                WCHAR path[MAX_PATH];swprintf(path,MAX_PATH,L"%ls\\vx2-%ls.exe",dir,i?L"eco":L"battery");
                DWORD z=GetFileVersionInfoSizeW(path,NULL);void *buf=malloc(z);VS_FIXEDFILEINFO *info;UINT len;
                check(buf && GetFileVersionInfoW(path,0,z,buf) && VerQueryValueW(buf,L"\\",(void**)&info,&len)
                      && info->dwFileVersionMS==3 && info->dwFileVersionLS==0,"installed executable has 0.3.0 metadata");
                free(buf);
                PostMessageW(h,WM_COMMAND,105,0);
                for (int j=0;j<100 && IsWindow(h);j++) Sleep(50);
            }
            if (mask==3) {
                DWORD v=99,n=sizeof v;
                check(!RegGetValueW(HKEY_CURRENT_USER,L"Software\\ExPLIT\\VX2\\Eco",L"Handling",RRF_RT_REG_DWORD,NULL,&v,&n) && !v,"migrated disabled handling");
            }
            setup(now,mask,mask,login,TRUE,FALSE);
            if (mask==1) {
                setup(now,mask,3,login,TRUE,FALSE);feature(L"Eco",TRUE);
                setup(now,3,mask,login,TRUE,FALSE);feature(L"Eco",FALSE);
            }
            setup(old,mask,mask,login,FALSE,ERROR_PRODUCT_VERSION);
            WCHAR other[39];check(MsiEnumRelatedProductsW(L"{F943FA82-AF0A-43A7-8A8C-644C6F9BB368}",0,1,other)==ERROR_NO_MORE_ITEMS,"one installed product");
        }
        feature(L"Battery",battery); feature(L"Eco",eco);
        check(present(dir,L"vx2-battery.exe")==battery && present(dir,L"vx2-eco.exe")==eco,"selected binaries only");
        check(present(startup,L"ExPLIT VX2 Battery.lnk")== (login&&battery&&!(migrate&&mask==3)) &&
              present(startup,L"ExPLIT VX2 ECO.lnk")== (login&&eco),"startup is opt-in per selected app");
        check(present(programs,L"ExPLIT VX-2\\NEC VX-2 Battery Gauge.lnk")==battery &&
              present(programs,L"ExPLIT VX-2\\NEC VX-2 Power Manager.lnk")==eco,"Start Menu shortcuts");
        if (!login && battery) {
            WCHAR late[MAX_PATH];
            check(swprintf(late,MAX_PATH,L"%ls\\ExPLIT VX2 Battery.lnk",startup)>0,"late shortcut path");
            HANDLE link=CreateFileW(late,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
            check(link!=INVALID_HANDLE_VALUE,"fixture for startup enabled after installation");
            CloseHandle(link);
        }
        HANDLE h=CreateFileW(keep,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
        check(h!=INVALID_HANDLE_VALUE,"create unrelated file");CloseHandle(h);
        MsiSetInternalUI(INSTALLUILEVEL_NONE,NULL);
        check(!MsiConfigureProductExW(PRODUCT,INSTALLLEVEL_DEFAULT,INSTALLSTATE_ABSENT,L"REBOOT=ReallySuppress"),"Windows Installer uninstall");
        check(!present(dir,L"vx2-battery.exe") && !present(dir,L"vx2-eco.exe") &&
              !present(startup,L"ExPLIT VX2 Battery.lnk") && !present(startup,L"ExPLIT VX2 ECO.lnk") &&
              !present(programs,L"ExPLIT VX-2"),"installed files and links removed");
        check(GetFileAttributesW(keep)!=INVALID_FILE_ATTRIBUTES,"unrelated file preserved");
        DeleteFileW(keep); RemoveDirectoryW(dir);
    }
    puts("PASS: all three component selections complete");
    CoTaskMemFree(local); CoTaskMemFree(startup); CoTaskMemFree(programs);return 0;
}
