// SPDX-License-Identifier: GPL-2.0-only
/* The MSI engine owns its database and shortcuts. Keep a runnable copy in
 * case rollback is disabled by policy or an engine fails after replacing files. */
static WCHAR recovery[MAX_PATH],backup[2][MAX_PATH];
static void discard_backup(void)
{
    for (int i=0;i<2;i++) if (backup[i][0]) DeleteFileW(backup[i]);
    if (recovery[0]) RemoveDirectoryW(recovery);
}
static DWORD backup_clients(void)
{
    WCHAR local[MAX_PATH],guid[40];GUID id;
    if (FAILED(SHGetFolderPathW(NULL,CSIDL_LOCAL_APPDATA,NULL,0,local)) ||
        FAILED(CoCreateGuid(&id)) || !StringFromGUID2(&id,guid,40) ||
        swprintf(recovery,MAX_PATH,L"%ls\\ExPLIT\\VX-2 Recovery %ls",local,guid)<0)
        return ERROR_BAD_PATHNAME;
    if (!CreateDirectoryW(recovery,NULL)) return GetLastError();
    for (int i=0;i<2;i++) if (previous[i]) {
        if (swprintf(backup[i],MAX_PATH,L"%ls\\%ls",recovery,files[i])<0 ||
            !CopyFileW(paths[i],backup[i],TRUE)) {
            DWORD e=GetLastError();discard_backup();return e?e:ERROR_WRITE_FAULT;
        }
    }
    return 0;
}
static BOOL identical(const WCHAR *a,const WCHAR *b)
{
    HANDLE f=CreateFileW(a,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    HANDLE g=CreateFileW(b,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    BYTE x[4096],y[4096];DWORD n,m;BOOL same=FALSE;
    if (f!=INVALID_HANDLE_VALUE && g!=INVALID_HANDLE_VALUE)
        while (ReadFile(f,x,sizeof x,&n,NULL) && ReadFile(g,y,sizeof y,&m,NULL) && n==m && !memcmp(x,y,n))
            if (!n) {same=TRUE;break;}
    if (g!=INVALID_HANDLE_VALUE) CloseHandle(g);
    if (f!=INVALID_HANDLE_VALUE) CloseHandle(f);
    return same;
}
static BOOL rolled_back(void)
{
    WCHAR v[32];DWORD n=ARRAYSIZE(v);
    if (MsiGetProductInfoW(PRODUCT,INSTALLPROPERTY_VERSIONSTRING,v,&n) || wcscmp(v,version)) return FALSE;
    for (int i=0;i<4;i++)
        if ((MsiQueryFeatureStateW(PRODUCT,features[i])==INSTALLSTATE_LOCAL)!=previous[i]) return FALSE;
    for (int i=0;i<2;i++) if (previous[i] && !identical(paths[i],backup[i])) return FALSE;
    return TRUE;
}
