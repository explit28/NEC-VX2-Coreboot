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
int wmain(int argc,WCHAR **argv)
{
    if (argc!=2 || wcscmp(argv[1],L"--disposable-session")) {
        puts("Requires an empty disposable test account. Pass --disposable-session beside Setup.");return 2;
    }
    WCHAR *local=NULL,*startup=NULL,*programs=NULL, dir[MAX_PATH], keep[MAX_PATH];
    check(SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData,0,NULL,&local)) &&
          SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Startup,0,NULL,&startup)) &&
          SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Programs,0,NULL,&programs)), "user folders");
    check(swprintf(dir,MAX_PATH,L"%ls\\ExPLIT\\VX-2 Windows Tools",local)>0 &&
          swprintf(keep,MAX_PATH,L"%ls\\unrelated-test-file.txt",dir)>0,"test path");
    check(GetFileAttributesW(dir)==INVALID_FILE_ATTRIBUTES &&
          MsiQueryProductStateW(PRODUCT)!=INSTALLSTATE_DEFAULT &&
          !present(startup,L"ExPLIT VX2 Battery.lnk") && !present(startup,L"ExPLIT VX2 ECO.lnk") &&
          !present(programs,L"ExPLIT VX-2"),"no existing application or shortcuts");
    for (int mask=1;mask<=3;mask++) {
        BOOL battery=(mask&1)!=0,eco=(mask&2)!=0,login=mask!=1;
        STARTUPINFOW si={.cb=sizeof si}; PROCESS_INFORMATION pi={0};
        WCHAR cmd[]=L"ExPLIT-VX2-Windows-x64-0.2.0-Setup.exe";
        check(CreateProcessW(cmd,NULL,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi),"launch graphical installer");
        pid=pi.dwProcessId; CloseHandle(pi.hThread); dialog=NULL;
        for (int i=0;!dialog && i<200;i++) { EnumWindows(search,0); Sleep(50); }
        check(dialog && GetDlgItem(dialog,301),"component selection dialog");
        SendDlgItemMessageW(dialog,301,BM_SETCHECK,battery?BST_CHECKED:BST_UNCHECKED,0);
        SendDlgItemMessageW(dialog,302,BM_SETCHECK,eco?BST_CHECKED:BST_UNCHECKED,0);
        SendDlgItemMessageW(dialog,303,BM_SETCHECK,login?BST_CHECKED:BST_UNCHECKED,0);
        PostMessageW(dialog,WM_COMMAND,IDOK,0);
        for (int i=0;i<600 && WaitForSingleObject(pi.hProcess,100)==WAIT_TIMEOUT;i++) {
            dialog=NULL; EnumWindows(search,0);
            if (dialog && !GetDlgItem(dialog,301)) {
                WCHAR title[80]; GetWindowTextW(dialog,title,80);
                if (!wcscmp(title,L"ExPLIT VX-2 Windows Tools Setup")) PostMessageW(dialog,WM_COMMAND,IDOK,0);
            }
        }
        DWORD code=0; GetExitCodeProcess(pi.hProcess,&code); CloseHandle(pi.hProcess);
        if (code) fprintf(stderr,"Setup exit: %lu\n",code);
        check(code==0,"Setup completed");
        feature(L"Battery",battery); feature(L"Eco",eco);
        check(present(dir,L"vx2-battery.exe")==battery && present(dir,L"vx2-eco.exe")==eco,"selected binaries only");
        check(present(startup,L"ExPLIT VX2 Battery.lnk")== (login&&battery) &&
              present(startup,L"ExPLIT VX2 ECO.lnk")== (login&&eco),"startup is opt-in per selected app");
        check(present(programs,L"ExPLIT VX-2\\NEC VX-2 Battery Information.lnk")==battery &&
              present(programs,L"ExPLIT VX-2\\NEC VX-2 ECO Key.lnk")==eco,"Start Menu shortcuts");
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
    CoTaskMemFree(local); CoTaskMemFree(startup); CoTaskMemFree(programs);return 0;
}
