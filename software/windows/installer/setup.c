// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <objbase.h>
#include <msi.h>
#include <stdio.h>
#include <wchar.h>

#define PRODUCT L"{2E748E30-8899-48DD-BF2F-D9741BA11CD0}"
static BOOL battery,eco,login;
static INT_PTR CALLBACK options(HWND h,UINT m,WPARAM w,LPARAM l)
{
    (void)l;
    if (m==WM_INITDIALOG) {
        SendMessageW(h,WM_SETICON,ICON_BIG,(LPARAM)LoadIconW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(100)));
        CheckDlgButton(h,301,BST_CHECKED); CheckDlgButton(h,302,BST_CHECKED); return TRUE;
    }
    if (m==WM_CLOSE) { EndDialog(h,IDCANCEL); return TRUE; }
    if (m!=WM_COMMAND) return FALSE;
    battery=IsDlgButtonChecked(h,301)==BST_CHECKED; eco=IsDlgButtonChecked(h,302)==BST_CHECKED;
    login=IsDlgButtonChecked(h,303)==BST_CHECKED;
    EnableWindow(GetDlgItem(h,IDOK),battery||eco);
    if (LOWORD(w)==IDCANCEL || (LOWORD(w)==IDOK && (battery||eco))) EndDialog(h,LOWORD(w));
    return TRUE;
}

static DWORD install(HINSTANCE instance)
{
    WCHAR tmp[MAX_PATH],dir[MAX_PATH],path[MAX_PATH],guid[40]; GUID id;
    DWORD n=GetTempPathW(MAX_PATH,tmp);
    if (!n || n>=MAX_PATH || FAILED(CoCreateGuid(&id)) || !StringFromGUID2(&id,guid,40) ||
        swprintf(dir,MAX_PATH,L"%lsVX2-%ls",tmp,guid)<0 ||
        swprintf(path,MAX_PATH,L"%ls\\VX2.msi",dir)<0) return ERROR_BAD_PATHNAME;
    HRSRC resource=FindResourceW(instance,MAKEINTRESOURCEW(200),RT_RCDATA);
    if (!resource) return GetLastError();
    DWORD size=SizeofResource(instance,resource);
    void *data=LockResource(LoadResource(instance,resource));
    if (!size || !data) return ERROR_RESOURCE_DATA_NOT_FOUND;
    if (!CreateDirectoryW(dir,NULL)) return GetLastError();
    HANDLE out=CreateFileW(path,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    DWORD result=ERROR_SUCCESS,written=0;
    if (out==INVALID_HANDLE_VALUE) result=GetLastError();
    else {
        if (!WriteFile(out,data,size,&written,NULL) || written!=size) result=ERROR_WRITE_FAULT;
        CloseHandle(out);
        if (!result) {
            WCHAR args[128]=L"ADDLOCAL=Common";
            if (battery) wcscat(args,L",Battery");
            if (eco) wcscat(args,L",Eco");
            if (login && battery) wcscat(args,L",BatteryStartup");
            if (login && eco) wcscat(args,L",EcoStartup");
            MsiSetInternalUI(INSTALLUILEVEL_BASIC,NULL);
            result=MsiInstallProductW(path,args);
        }
        DeleteFileW(path);
    }
    RemoveDirectoryW(dir);
    return result;
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE prev,LPWSTR args,int show)
{
    (void)prev;(void)args;(void)show;
    const WCHAR *title=L"ExPLIT VX-2 Windows Tools Setup";
    if (MsiQueryProductStateW(PRODUCT)==INSTALLSTATE_DEFAULT) {
        MessageBoxW(NULL,L"Version 0.2.0 is already installed. To change components, exit both apps, remove this version in Settings > Apps > Installed apps, then run Setup again.",title,MB_OK);
        return ERROR_PRODUCT_VERSION;
    }
    INT_PTR choice=DialogBoxParamW(instance,MAKEINTRESOURCEW(300),NULL,options,0);
    if (choice!=IDOK) return choice==-1?1:ERROR_INSTALL_USEREXIT;
    DWORD result=install(instance);
    if (result==ERROR_SUCCESS || result==ERROR_SUCCESS_REBOOT_REQUIRED)
        MessageBoxW(NULL,L"Installation complete. Open your selected apps from Start > ExPLIT VX-2.",title,MB_OK|MB_ICONINFORMATION);
    else if (result!=ERROR_INSTALL_USEREXIT) {
        WCHAR msg[180]; swprintf(msg,180,L"Installation failed (Windows Installer error %lu). No security settings need to be changed.",result);
        MessageBoxW(NULL,msg,title,MB_OK|MB_ICONERROR);
    }
    return (int)result;
}
