#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
set -euo pipefail
cd "$(dirname "$0")/.."
out=${1:?absolute test output path}
mkdir -p "$out"
for name in windows-smoke installer-smoke; do
    "${WINCC:-x86_64-w64-mingw32-gcc}" -std=c11 -Wall -Wextra -Werror -Os -municode -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -Wl,--no-insert-timestamp -s "tests/$name.c" -o "$out/$name.exe" -lshell32 -lmsi -lole32 -luuid -lversion
done

"${WINCC:-x86_64-w64-mingw32-gcc}" -std=c11 -Os -Wall -Wextra -Werror -DUNICODE -D_UNICODE -Wl,--no-insert-timestamp -s tests/provision.c -o "$out/provision.exe" -luuid -lole32 -lpowrprof
"${WINCC:-x86_64-w64-mingw32-gcc}" -std=c11 -Os -Wall -Wextra -Werror -DUNICODE -D_UNICODE -Wl,--no-insert-timestamp -s tests/modes.c -o "$out/modes.exe"
"${WINCC:-x86_64-w64-mingw32-gcc}" -std=c11 -Os -Wall -Wextra -Werror -DVX2_ECO -DUNICODE -D_UNICODE -Wl,--no-insert-timestamp -s tests/eco-cycle.c -o "$out/eco-cycle.exe" -lpowrprof -lole32 -lshell32 -luuid

"${WINCC:-x86_64-w64-mingw32-gcc}" -std=c11 -Os -Wall -Wextra -Werror -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -municode -Wl,--no-insert-timestamp -s tests/gauge.c gui/startup.c -o "$out/gauge.exe" -lsetupapi -luuid -lpowrprof -lole32 -lcomctl32 -lshell32 -lgdi32 -ldwmapi -ladvapi32

"${WINCC:-x86_64-w64-mingw32-gcc}" -std=c11 -Os -Wall -Wextra -Werror -DUNICODE -D_UNICODE -Wl,--no-insert-timestamp -s tests/energy.c -o "$out/energy.exe" -lpowrprof -lole32 -luuid
