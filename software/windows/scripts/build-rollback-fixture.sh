#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
# Test-only MSI that deliberately aborts an update. Never distribute as Setup.
set -eu
src=${1:?path to the built installer/vx2.msi}
out=${2:?disposable test directory}
root=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$out/rollback-fixture"
cp "$src" "$out/rollback-fixture/vx2.msi"
msibuild "$out/rollback-fixture/vx2.msi" -q "INSERT INTO \`CustomAction\` (\`Action\`,\`Type\`,\`Target\`) VALUES ('TestAbort',19,'Intentional rollback test')" \
 -q "INSERT INTO \`InstallExecuteSequence\` (\`Action\`,\`Sequence\`) VALUES ('InstallExecute',6500)" \
 -q "INSERT INTO \`InstallExecuteSequence\` (\`Action\`,\`Sequence\`) VALUES ('TestAbort',6550)"
bash "$root/embed-setup.sh" "$out/rollback-fixture" "$out/rollback-test-setup.exe"
