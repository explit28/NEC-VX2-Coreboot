#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Normalize volatile summary metadata in our own unsigned MSI before embedding."""
import hashlib
import struct
import sys
import uuid
from pathlib import Path
import olefile

path = Path(sys.argv[1])
stream = "\x05SummaryInformation"
with olefile.OleFileIO(path, write_mode=True) as doc:
    data = bytearray(doc.openstream(stream).read())
    section, = struct.unpack_from("<I", data, 44)
    _, count = struct.unpack_from("<II", data, section)
    props = dict(struct.iter_unpack("<II", data[section + 8:section + 8 + count * 8]))
    for key in (12, 13):  # created and last-saved FILETIMEs
        where = section + props[key]
        assert struct.unpack_from("<I", data, where)[0] == 64
        struct.pack_into("<Q", data, where + 4, 125911584000000000)  # 2000-01-01 UTC
    where = section + props[9]
    assert struct.unpack_from("<II", data, where) == (30, 39)
    pos = where + 8
    data[pos:pos + 38] = b"0" * 38
    doc.write_stream(stream, bytes(data))
# A different payload must receive a different package code. Do not replace
# the ProductCode/UpgradeCode or sign any payload in this normalization step.
identity = uuid.UUID(bytes=hashlib.sha256(path.read_bytes()).digest()[:16], version=5)
data[pos:pos + 38] = ("{" + str(identity).upper() + "}").encode("ascii")
with olefile.OleFileIO(path, write_mode=True) as doc:
    doc.write_stream(stream, bytes(data))
