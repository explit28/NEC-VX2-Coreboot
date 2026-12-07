# SPDX-License-Identifier: GPL-2.0-only
[CmdletBinding()]
param([Parameter(Mandatory=$true, Position=0)][string]$Path)
$ErrorActionPreference = 'Stop'
$file = Get-Item -LiteralPath $Path
if ($file.PSIsContainer) { throw 'Specify a single NEC ZIP, not a folder.' }
$index = Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $PSScriptRoot '../compatibility/packages.json') | ConvertFrom-Json
$rows = @($index | Where-Object { $_.file -eq $file.Name })
if ($rows.Count -ne 1) { throw 'Unknown filename for this VX-2 catalog column.' }
if (-not $rows[0].sha256) { throw 'This archive has no verified reference digest yet.' }
if ($file.Length -ne $rows[0].bytes) { throw 'Size mismatch. Do not install this download.' }
$actual = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash
if ($actual -ne $rows[0].sha256) { throw 'SHA-256 mismatch. Do not install this download.' }
Write-Output ("Verified archive: {0} ({1}). This does not certify Windows 11 compatibility or Windows driver trust." -f $file.Name,$actual)
