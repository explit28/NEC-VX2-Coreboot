#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
set -euo pipefail
cd "$(dirname "$0")/.."
out=${1:?absolute output directory}
mkdir -p "$out"
cc=${WINCC:-x86_64-w64-mingw32-gcc}
res=${WINDRES:-x86_64-w64-mingw32-windres}
flags=(-std=c11 -Os -Wall -Wextra -Werror -D_WIN32_WINNT=0x0A00 -DUNICODE -D_UNICODE -municode -mwindows -Wl,--no-insert-timestamp -s)
for app in battery eco; do
    define=(); extra=()
    case $app in
        battery) source=battery-diagnostics/battery.c;;
        eco) define=(-DVX2_ECO); extra=(eco-key/schemes.c eco-key/modes.c eco-key/energy.c eco-key/diag.c); source=eco-key/eco.c;;
    esac
    "$res" --preprocessor="$cc" --preprocessor-arg=-DRC_INVOKED --preprocessor-arg=-E --preprocessor-arg=-xc-header -Iresources "${define[@]}" -O coff resources/application.rc "$out/$app.res.o"
    "$cc" "${flags[@]}" "${define[@]}" "${extra[@]}" "$out/$app.res.o" gui/shell.c gui/startup.c "$source" -o "$out/vx2-$app.exe" \
        -lsetupapi -luuid -lpowrprof -lole32 -lcomctl32 -lshell32 -lgdi32 -ldwmapi -ladvapi32 -lwbemuuid -loleaut32
done
