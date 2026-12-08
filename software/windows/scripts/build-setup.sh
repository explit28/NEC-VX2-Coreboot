#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
# Build the actual 64-bit graphical bootstrapper and embedded x64 MSI.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
out=${1:?absolute directory containing both application EXEs}
cc=${WINCC:-x86_64-w64-mingw32-gcc}
res=${WINDRES:-x86_64-w64-mingw32-windres}
mkdir -p "$out/installer"
cd "$out/installer"
cp "$root/PROVISIONING.md" "$out"/vx2-{battery,eco}.exe "$root"/{README,ACCEPTANCE,TELEMETRY,TASKBAR,ENERGY-SAVER}.md "$root"/licenses/{GPL-2.0,gcc-runtime-exception,mingw-w64-notices}.txt "$root/installer/product.wxs" .
# CAB DOS timestamps come from its input files.
export TZ=UTC
touch -t 200001010000.00 vx2-*.exe *.txt *.md
wixl -a x64 -o vx2.msi product.wxs
msibuild vx2.msi -q "UPDATE \`RemoveFile\` SET \`DirProperty\` = 'MenuDir' WHERE \`FileKey\` = 'CleanMenu'"
# wixl 0.103 does not author RemoveFile XML. Add two exact login shortcuts
# for removal even when the user enabled startup after installation.
msibuild vx2.msi -q "INSERT INTO \`RemoveFile\` (\`FileKey\`,\`Component_\`,\`FileName\`,\`DirProperty\`,\`InstallMode\`) VALUES ('BatteryUserStartup','BatteryApp','VX2BAT.LNK|ExPLIT VX2 Battery.lnk','StartupFolder',2)"
msibuild vx2.msi -q "INSERT INTO \`RemoveFile\` (\`FileKey\`,\`Component_\`,\`FileName\`,\`DirProperty\`,\`InstallMode\`) VALUES ('EcoUserStartup','EcoApp','VX2ECO.LNK|ExPLIT VX2 ECO.lnk','StartupFolder',2)"
python3 "$root/scripts/normalize-msi.py" vx2.msi
bash "$root/scripts/embed-setup.sh" "$out/installer" "$out/ExPLIT-VX2-Windows-x64-0.3.1-Setup.exe"
