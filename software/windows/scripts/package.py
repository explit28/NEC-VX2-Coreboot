#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Package the portable apps and tracked project sources; never OEM downloads."""
import hashlib
from pathlib import Path
import sys
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
out = Path(sys.argv[1]).resolve()
apps = ["vx2-battery.exe", "vx2-eco.exe"]
base = "ExPLIT-VX2-Windows-x64-0.3.0"
# This explicit source list also permits reproducing from an unpacked ZIP without Git.
files = (root / "scripts/source-files.txt").read_text().splitlines()
assert len(set(files)) == len(files)
for rel in files:
    if Path(rel).is_absolute() or ".." in Path(rel).parts or not (root/rel).is_file():
        raise ValueError(rel)
with ZipFile(out / (base+".zip"), "w") as archive:
    for rel in sorted(files + apps):
        info = ZipInfo(rel, (2000, 1, 1, 0, 0, 0))
        info.create_system = 3
        info.external_attr = (0o100755 if rel.endswith((".exe",".sh")) else 0o100644) << 16
        archive.writestr(info, ((out if rel in apps else root) / rel).read_bytes(),
                         compress_type=ZIP_DEFLATED, compresslevel=9)
names = [base + ".zip", base + "-Setup.exe"] + apps
sums = "".join(f"{hashlib.sha256((out / name).read_bytes()).hexdigest()}  {name}\n" for name in names)
(out/"SHA256SUMS.txt").write_bytes(sums.encode("ascii"))
print(sums, end="")
