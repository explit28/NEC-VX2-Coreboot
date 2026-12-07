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
cp "$out"/vx2-{battery,eco}.exe "$root"/{README,ACCEPTANCE}.md "$root"/licenses/{GPL-2.0,gcc-runtime-exception,mingw-w64-notices}.txt "$root/installer/product.wxs" .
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
"$res" --preprocessor="$cc" --preprocessor-arg=-DRC_INVOKED --preprocessor-arg=-E --preprocessor-arg=-xc-header -DVX2_SETUP -I. -I"$root/resources" -O coff "$root/installer/setup.rc" setup.o
"$cc" -std=c11 -Os -Wall -Wextra -Werror -municode -mwindows -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -Wl,--no-insert-timestamp -s setup.o "$root/installer/setup.c" -lmsi -lole32 -o "$out/ExPLIT-VX2-Windows-x64-0.2.0-Setup.exe"
