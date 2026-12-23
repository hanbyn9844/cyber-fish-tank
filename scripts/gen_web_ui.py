#!/usr/bin/env python3
"""Compress src/web_ui.html into PROGMEM gzip byte array in src/web_ui.h."""
import gzip
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC_HTML = ROOT / "src" / "web_ui.html"
OUT_HDR = ROOT / "src" / "web_ui.h"

raw = SRC_HTML.read_bytes()
# Strip leading indentation per line for even tighter compression while keeping HTML/JS safe
compact = b"\n".join(line.strip() for line in raw.splitlines() if line.strip())
gz = gzip.compress(compact, compresslevel=9, mtime=0)

lines = [
    "#pragma once",
    "#include <stdint.h>",
    "#include <pgmspace.h>",
    "",
    f"// Generated from src/web_ui.html ({len(compact)} bytes -> {len(gz)} bytes gzip)",
    f"static const uint8_t INDEX_HTML_GZ[{len(gz)}] PROGMEM = {{",
]
for i in range(0, len(gz), 16):
    chunk = ", ".join(f"0x{b:02x}" for b in gz[i : i + 16])
    lines.append(f"  {chunk},")
lines.append("};")
lines.append("")

OUT_HDR.write_text("\n".join(lines), encoding="utf-8")
print(f"Generated {OUT_HDR}: {len(raw)} raw -> {len(compact)} compact -> {len(gz)} gzip bytes")
