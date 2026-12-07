# SPDX-License-Identifier: GPL-2.0-only
# Independent English hardware guide. Returns objects; never installs a driver.
[CmdletBinding(DefaultParameterSetName='Present')]
param(
    [Parameter(Mandatory=$true,ParameterSetName='Id')][string[]]$HardwareId,
    [Parameter(Mandatory=$true,ParameterSetName='Catalog')][switch]$Catalog
)
$ErrorActionPreference = 'Stop'
$rows = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $PSScriptRoot '../compatibility/packages.json') | ConvertFrom-Json
if ($Catalog) {
    $rows | Select-Object @{n='EnglishName';e={$_.english}},@{n='OriginalName';e={$_.japanese}},version,purpose_dependencies
    return
}
$byId = @{}
foreach ($row in $rows) {
    foreach ($inf in $row.inf) {
        foreach ($id in $inf.model_ids) {
            if (!$byId.ContainsKey($id)) { $byId[$id] = @{} }
            $byId[$id][$row.file] = $row
        }
    }
}
function Show-Match([string[]]$Ids, [string]$State) {
    $found = @{}
    foreach ($id in $Ids) {
        # Two Windows representations of the same ACPI vendor/device pair.
        $key = if ($id -eq 'ACPI\NCT0011') { 'ACPI\VEN_NCT&DEV_0011' } else { $id }
        if ($byId.ContainsKey($key)) {
            foreach ($row in $byId[$key].Values) {
                if (!$found.ContainsKey($row.file)) {
                    $found[$row.file] = $true
                    [pscustomobject]@{EnglishName=$row.english; MatchedId=$id; Status=$State; Guidance=$row.purpose_dependencies}
                }
            }
        }
    }
    if (!$found.Count -and $PSCmdlet.ParameterSetName -eq 'Id') {
        Write-Output 'No exact INF model match in this catalog.'
    }
}
if ($PSCmdlet.ParameterSetName -eq 'Id') { Show-Match $HardwareId 'Offline ID lookup'; return }
if (!(Get-Command Get-PnpDevice -ErrorAction SilentlyContinue)) { throw 'Live inspection requires the Windows PnpDevice module. Use -HardwareId or -Catalog offline.' }
foreach ($dev in Get-PnpDevice -PresentOnly) {
    $prop = Get-PnpDeviceProperty -InstanceId $dev.InstanceId -KeyName DEVPKEY_Device_HardwareIds -ErrorAction SilentlyContinue
    if ($prop.Data) { Show-Match $prop.Data $dev.Status }
}
