#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
dir=${1:?directory with vx2.msi}
dest=${2:?absolute output executable}
cc=${WINCC:-x86_64-w64-mingw32-gcc}; res=${WINDRES:-x86_64-w64-mingw32-windres}
cd "$dir"
"$res" --preprocessor="$cc" --preprocessor-arg=-DRC_INVOKED --preprocessor-arg=-E --preprocessor-arg=-xc-header -DVX2_SETUP -I. -I"$root/resources" -O coff "$root/installer/setup.rc" setup.o
"$cc" -std=c11 -Os -Wall -Wextra -Werror -municode -mwindows -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -Wl,--no-insert-timestamp -s setup.o "$root/installer/setup.c" -lmsi -lole32 -luuid -lshell32 -o "$dest"
