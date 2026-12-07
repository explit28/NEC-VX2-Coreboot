# SPDX-License-Identifier: GPL-2.0-only
# Run interactively; no install, registry changes, or output uploads.
[CmdletBinding()]
param([ValidateRange(0,168)][int]$EventHours = 0)
if ($env:OS -ne 'Windows_NT') { throw 'Run this hardware inspection in Windows.' }
$ErrorActionPreference = 'Continue'
Get-CimInstance Win32_ComputerSystem | Select-Object Manufacturer,Model | Format-List
Get-CimInstance Win32_BIOS | Select-Object SMBIOSBIOSVersion | Format-List
Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,BuildNumber | Format-List
'Present battery, keyboard and OEM interface nodes:'
Get-PnpDevice -PresentOnly | Where-Object {
    $_.Class -in @('Battery','Keyboard') -or $_.InstanceId -match '^ACPI\\(LEN0268|NCT0011|LEN0168|LEN0068|IBM0068|IBM0055)'
} | ForEach-Object {
    $id = $_.InstanceId
    [pscustomobject]@{
        Device = $_.FriendlyName
        Status = $_.Status
        HardwareIDs = ((Get-PnpDeviceProperty -InstanceId $id -KeyName DEVPKEY_Device_HardwareIds -ErrorAction SilentlyContinue).Data -join ', ')
        DriverINF = (Get-PnpDeviceProperty -InstanceId $id -KeyName DEVPKEY_Device_DriverInfPath -ErrorAction SilentlyContinue).Data
        UpperFilters = ((Get-PnpDeviceProperty -InstanceId $id -KeyName DEVPKEY_Device_UpperFilters -ErrorAction SilentlyContinue).Data -join ', ')
        Problem = (Get-PnpDeviceProperty -InstanceId $id -KeyName DEVPKEY_Device_ProblemCode -ErrorAction SilentlyContinue).Data
    }
} | Format-List
'Installed OEM services and kernel drivers (presence is not proof of function):'
Get-CimInstance Win32_SystemDriver | Where-Object Name -in @('Ps2Led','Ps2LedIF','MFKGTKEY','IBMPMDRV') | Select-Object Name,State,StartMode | Format-Table
Get-Service -Name 'IBMPMSVC','LPlatSvc','TPHKLOAD' -ErrorAction SilentlyContinue | Select-Object Name,Status | Format-Table
'Running OEM programs:'
Get-Process -Name NECMFK,NPSpeed,nbMain,nbSched -ErrorAction SilentlyContinue | Select-Object ProcessName | Format-Table
'Power plans:'
powercfg /list
powercfg /getactivescheme
'For the failure time, inspect Application (MsiInstaller/Application Error/SideBySide), Microsoft-Windows-CodeIntegrity/Operational, and setupapi.dev.log locally.'

# Read existing logs only. Limit output to records naming the relevant stack.
if ($EventHours -gt 0) {
    $since = (Get-Date).AddHours(-$EventHours)
    foreach ($log in @('Application','Microsoft-Windows-CodeIntegrity/Operational')) {
        "Recent matching events: $log"
        try {
            Get-WinEvent -FilterHashtable @{LogName=$log; StartTime=$since} -ErrorAction Stop |
                Where-Object Message -match 'NPSpeed|EcoMode|NECMFK|Ps2Led|MFKGTKEY|nbMain|nbSetup|battdev|IBMPMDRV|NECPwrIF|TPPWR|PeakShift' |
                Select-Object TimeCreated,Id,ProviderName,Message | Format-List
        } catch {
            Write-Output ("No readable matching log query: " + $_.Exception.Message)
        }
    }
}
