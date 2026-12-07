#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Audit a locally saved NEC catalog and the 20 original, unmodified ZIPs."""
import argparse
import hashlib
from html.parser import HTMLParser
import json
from pathlib import Path
from urllib.parse import urljoin
from zipfile import ZipFile

CATALOG = "https://search.smartupdate.jp/download/pc/module/sabun/win1064_versa_2018.htm"


class Table(HTMLParser):
    def __init__(self):
        super().__init__()
        self.rows = []
        self.row = None
        self.cell = None

    def handle_starttag(self, tag, attrs):
        if tag == "tr":
            self.row = []
        if tag == "td" and self.row is not None:
            self.cell = ["", None]
            self.row.append(self.cell)
        if tag == "a" and self.cell is not None:
            self.cell[1] = dict(attrs).get("href")

    def handle_endtag(self, tag):
        if tag == "td":
            self.cell = None
        elif tag == "tr" and self.row is not None:
            self.rows.append(self.row)
            self.row = self.cell = None

    def handle_data(self, text):
        if self.cell is not None:
            self.cell[0] += text.strip()


def verify(html, directory):
    section = html.split('name="201801_versa"', 1)[1].split("<!-- ■貼り付け位置 終了-->", 1)[0]
    if "PC-V*T16/X-2" not in section:
        raise ValueError("January model list changed")
    table = Table()
    table.feed(section.split("<!-- ■貼り付け位置 開始-->", 1)[1])
    if table.rows[0][3][0] != "タイプVX(第8世代CPUモデル)":
        raise ValueError("Model column changed")
    official = {urljoin(CATALOG, r[3][1]): int(r[3][0].removeprefix("○").removesuffix("bytes").replace(",", ""))
                for r in table.rows[1:] if len(r) == 10 and r[3][1]}
    index = json.loads((Path(__file__).resolve().parents[1] / "compatibility/packages.json").read_text(encoding="utf-8"))
    if official != {r["url"]: r["bytes"] for r in index} or len(index) != len(official):
        raise ValueError("Catalog selection differs from inventory")
    for r in index:
        f = directory / r["file"]
        if f.stat().st_size != r["bytes"]:
            raise ValueError(f"Length mismatch: {f.name}")
        with f.open("rb") as src:
            if hashlib.file_digest(src, "sha256").hexdigest() != r["sha256"]:
                raise ValueError(f"SHA-256 mismatch: {f.name}")
        with ZipFile(f) as archive:
            if archive.testzip() is not None:
                raise ValueError(f"ZIP integrity error: {f.name}")
        print("Verified", f.name)


if __name__ == "__main__":
    args = argparse.ArgumentParser(description=__doc__)
    args.add_argument("catalog", type=Path, help="Original Shift-JIS HTML, saved from the official URL")
    args.add_argument("archives", type=Path, help="Directory containing the ZIPs under their catalog filenames")
    a = args.parse_args()
    verify(a.catalog.read_bytes().decode("cp932"), a.archives)
