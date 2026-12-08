// SPDX-License-Identifier: GPL-2.0-only
#define COBJMACROS
#include <windows.h>
#include <wbemidl.h>
#include <stdio.h>
/* Run only for an explicit snapshot, never on keyboard input or GUI polling. */
static void query(IWbemLocator *loc,const WCHAR *ns,const WCHAR *sql,const WCHAR *field)
{
    BSTR path=SysAllocString(ns),lang=SysAllocString(L"WQL"),q=SysAllocString(sql);
    IWbemServices *svc=NULL;IEnumWbemClassObject *rows=NULL;
    HRESULT hr=path && lang && q?IWbemLocator_ConnectServer(loc,path,NULL,NULL,NULL,WBEM_FLAG_CONNECT_USE_MAX_WAIT,NULL,NULL,&svc):E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) hr=CoSetProxyBlanket((IUnknown*)svc,RPC_C_AUTHN_WINNT,RPC_C_AUTHZ_NONE,NULL,
        RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,NULL,EOAC_NONE);
    if (SUCCEEDED(hr)) hr=IWbemServices_ExecQuery(svc,lang,q,WBEM_FLAG_FORWARD_ONLY|WBEM_FLAG_RETURN_IMMEDIATELY,NULL,&rows);
    ULONG count=0;
    if (SUCCEEDED(hr)) for (int i=0;i<16;i++) {
        IWbemClassObject *row=NULL;ULONG n=0;
        hr=IEnumWbemClassObject_Next(rows,1000,1,&row,&n);
        if (FAILED(hr) || !n) break;
        VARIANT v;VariantInit(&v);hr=IWbemClassObject_Get(row,field,0,&v,NULL,NULL);
        if (SUCCEEDED(hr) && V_VT(&v)==VT_BSTR) {wprintf(L"%ls: %ls\n",field,V_BSTR(&v));count++;}
        if (SUCCEEDED(hr) && V_VT(&v)==VT_UI1 && V_UI1(&v)<=100) {wprintf(L"Active display %d current brightness: %u%% (provider)\n",i+1,V_UI1(&v));count++;}
        VariantClear(&v);IWbemClassObject_Release(row);
        if (FAILED(hr)) break;
    }
    wprintf(L"WMI %ls: HRESULT 0x%08lx; %ls\n",field,(unsigned long)hr,count?L"reported":L"Unavailable");
    if(rows) IEnumWbemClassObject_Release(rows);
    if(svc) IWbemServices_Release(svc);
    SysFreeString(path);SysFreeString(lang);SysFreeString(q);
}
void diag_wmi(void)
{
    IWbemLocator *loc=NULL;HRESULT hr=CoCreateInstance(&CLSID_WbemLocator,NULL,CLSCTX_INPROC_SERVER,&IID_IWbemLocator,(void**)&loc);
    if (FAILED(hr)){wprintf(L"OS version/build and display brightness unavailable (WMI HRESULT 0x%08lx)\n",(unsigned long)hr);return;}
    query(loc,L"ROOT\\CIMV2",L"SELECT Version FROM Win32_OperatingSystem",L"Version");
    query(loc,L"ROOT\\CIMV2",L"SELECT BuildNumber FROM Win32_OperatingSystem",L"BuildNumber");
    query(loc,L"ROOT\\WMI",L"SELECT CurrentBrightness FROM WmiMonitorBrightness WHERE Active=TRUE",L"CurrentBrightness");
    IWbemLocator_Release(loc);
}
