// SPDX-License-Identifier: GPL-2.0-only
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include <windows.h>
#include <objbase.h>
#include <msi.h>
#include <stdio.h>
#include <wchar.h>

#define PRODUCT L"{2E748E30-8899-48DD-BF2F-D9741BA11CD0}"
#include "upgrade.h"
#include "recovery.h"
static BOOL battery,eco,login;
static INT_PTR CALLBACK options(HWND h,UINT m,WPARAM w,LPARAM l)
{
    (void)l;
    if (m==WM_INITDIALOG) {
        SendMessageW(h,WM_SETICON,ICON_BIG,(LPARAM)LoadIconW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(100)));
        CheckDlgButton(h,301,!existing||previous[0]?BST_CHECKED:BST_UNCHECKED);
        CheckDlgButton(h,302,!existing||previous[1]?BST_CHECKED:BST_UNCHECKED);
        if (existing) {
            WCHAR label[96];swprintf(label,96,L"Installed: %ls   |   Update to 0.3.1",version);
            SetDlgItemTextW(h,304,label);SetDlgItemTextW(h,IDOK,L"Update");
            SetDlgItemTextW(h,303,L"Keep each application's sign-in preference");
            EnableWindow(GetDlgItem(h,303),FALSE);
        }
        return TRUE;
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
            BOOL selected[]={battery,eco,battery&&(existing?starts[0]:login),eco&&(existing?starts[1]:login)};
            WCHAR args[512]=L"REBOOT=ReallySuppress ADDLOCAL=Common",remove[100]=L"",again[100]=L"Common";
            for (int i=0;i<4;i++) {
                if (selected[i]) {wcscat(args,L",");wcscat(args,features[i]);}
                if (existing && previous[i] && selected[i]) {wcscat(again,L",");wcscat(again,features[i]);}
                if (existing && previous[i] && !selected[i]) {
                    if (*remove) wcscat(remove,L",");
                    wcscat(remove,features[i]);
                }
            }
            if (existing) {
                wcscat(args,L" REINSTALLMODE=vamus REINSTALL=");wcscat(args,again);
                if (*remove) {wcscat(args,L" REMOVE=");wcscat(args,remove);}
            }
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
    CoInitialize(NULL);
    DWORD result=inspect();
    if (result) {
        MessageBoxW(NULL,result==ERROR_PRODUCT_VERSION?L"A newer version is installed. Setup will not downgrade it.":
            result==ERROR_ALREADY_EXISTS?L"A Startup shortcut belongs to another copy. Disable startup in that copy before installing.":
            L"Setup could not verify the installed version or user folders.",title,MB_ICONWARNING);
        return (int)result;
    }
    INT_PTR choice=DialogBoxParamW(instance,MAKEINTRESOURCEW(300),NULL,options,0);
    if (choice!=IDOK) return choice==-1?1:ERROR_INSTALL_USEREXIT;
    if (existing) while ((result=close_clients())!=0) {
        if (MessageBoxW(NULL,L"Setup could not close a running VX-2 application safely. Exit it, then choose Retry, or cancel the upgrade.",title,MB_RETRYCANCEL|MB_ICONWARNING)!=IDRETRY) {result=ERROR_INSTALL_USEREXIT;break;}
    }
    BOOL protected=FALSE;
    if (!result && existing) {result=backup_clients();protected=!result;}
    if (!result) result=install(instance);
    BOOL success=!result || result==ERROR_SUCCESS_REBOOT_REQUIRED;
    BOOL rescue=protected && !success && !rolled_back();
    if (protected && !rescue) discard_backup();
    if (rescue) for (int i=0;i<2;i++) if (previous[i]) wcscpy(paths[i],backup[i]);
    DWORD repair=0,reopen=0,start_error=0;
    if (success && existing) retire_old_menu();
    if (success && existing) for (int i=0;i<2;i++)
        if (keep_startup(i,starts[i] && (i?eco:battery))) start_error=1;
    if (success && legacy_handling>=0) {
        const WCHAR pref[]=L"Software\\ExPLIT\\VX2\\Eco";
        DWORD v=(DWORD)legacy_handling,n=sizeof v,prior;
        if (RegGetValueW(HKEY_CURRENT_USER,pref,L"Handling",RRF_RT_REG_DWORD,NULL,&prior,&n)==ERROR_FILE_NOT_FOUND)
            RegSetKeyValueW(HKEY_CURRENT_USER,pref,L"Handling",REG_DWORD,&v,sizeof v);
    }
    if (success && eco && !restart[1]) repair=launch(1,L"--provision",TRUE);
    for (int i=0;i<2;i++) if (restart[i] && (success?(i?eco:battery):previous[i]))
        if (launch(i,L"--tray",FALSE)) reopen=1;
    if (success)
        MessageBoxW(NULL,start_error?L"Installation complete. A sign-in shortcut could not be preserved. Check Start with Windows in each application.":
            repair?L"Installation complete. Open Power Manager and choose Reinitialize power integration to review Windows power support.":
            reopen?L"Installation complete. An application could not restart. Open it from Start > ExPLIT VX-2.":
            L"Installation complete. Open your selected apps from Start > ExPLIT VX-2.",title,MB_OK|MB_ICONINFORMATION);
    else if (rescue) {
        WCHAR msg[700];swprintf(msg,700,L"Setup failed (error %lu) and Windows Installer did not confirm rollback. The previous apps are available in:\n\n%ls\n\nRun them there if needed, then rerun Setup to repair the installed copy.",result,recovery);
        MessageBoxW(NULL,msg,title,MB_OK|MB_ICONWARNING);
    }
    else if (result!=ERROR_INSTALL_USEREXIT) {
        WCHAR msg[180]; swprintf(msg,180,L"Setup did not complete (error %lu). Check Installed apps before retrying.",result);
        MessageBoxW(NULL,msg,title,MB_OK|MB_ICONERROR);
    }
    CoUninitialize();return (int)result;
}
