# SPDX-License-Identifier: GPL-2.0-only
# Select the vendor's English installer UI without patching the installer or MUI.
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Archive, [switch]$Launch, [switch]$LicensedUseInJapan)
$ErrorActionPreference = 'Stop'
$file = Get-Item -LiteralPath $Archive
if ($file.Name -ne '18q1_t6_grp_11.zip') { throw 'Expected the January 2018 VX eighth-generation Intel display ZIP.' }
& (Join-Path $PSScriptRoot '../scripts/Verify-NECPackage.ps1') $file.FullName
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zip = [IO.Compression.ZipFile]::OpenRead($file.FullName)
try {
    foreach ($name in 'INTELHDG/Setup.exe','INTELHDG/Lang/en-US/setup.exe.mui','INTELHDG/Installation_Readme.txt') {
        if (!$zip.GetEntry($name)) { throw "Required vendor file absent: $name" }
    }
} finally { $zip.Dispose() }
Write-Output 'English (United States), LCID 0x0409: INTELHDG\Setup.exe -l0x0409'
if (!$Launch) { Write-Output 'Preview only. No files extracted and no installer launched.'; return }
if (!$LicensedUseInJapan) { throw 'Launch requires an eligible licensed Windows 10 NEC machine in Japan.' }
if ($env:OS -ne 'Windows_NT') { throw 'Launch requires Windows 10.' }
$os = Get-CimInstance Win32_OperatingSystem
if ($os.ProductType -ne 1 -or $os.Version -notlike '10.0.*' -or [int]$os.BuildNumber -ge 22000) {
    throw 'Launch is restricted to Windows 10 clients; this is not a Windows 11 driver.'
}
$model = (Get-CimInstance Win32_ComputerSystem).Model
if ($model -notmatch 'PC-VKT16XZG2') { throw "Unverified system model: $model" }
$dir = Join-Path ([IO.Path]::GetTempPath()) ('ExPLIT-display-' + [guid]::NewGuid())
$null = New-Item -ItemType Directory -Path $dir
[IO.Compression.ZipFile]::ExtractToDirectory($file.FullName, $dir)
$work = Join-Path $dir 'INTELHDG'
Write-Output "Original files extracted to $dir. After setup exits, remove that folder when no longer needed."
Start-Process -FilePath (Join-Path $work 'Setup.exe') -WorkingDirectory $work -ArgumentList '-l0x0409' -Wait
