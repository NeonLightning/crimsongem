#!/usr/bin/env bash
# Run from the repository root after both packers finish.
set -euo pipefail
stage=build/.work/release
linux=CrimsonGemSaga-Linux-x86_64
windows=CrimsonGemSaga-Windows-x64
for tree in linux win; do python3 tools/release/verify.py "$stage/$tree"; done
tar -xOzf "dist/$linux.tar.gz" "$linux/recomplauncher.json" | cmp recomplauncher.json -
unsquashfs -offset "$(stat -c%s "$stage/runtime")" -cat "dist/$linux.AppImage" recomplauncher.json | cmp recomplauncher.json -
7z x -so "dist/$windows.zip" recomplauncher.json | cmp recomplauncher.json -
7z x -so "$stage/tools.7z" recomplauncher.json | cmp recomplauncher.json -
python3 - "dist/$windows.exe" "$stage" <<'PY'
from pathlib import Path
import struct
import sys

stage = Path(sys.argv[2])
with open(sys.argv[1], "rb") as package:
    for filename in ("setup.exe", "7zr.exe", "tools.7z"):
        with (stage / filename).open("rb") as component:
            while block := component.read(1024 * 1024):
                if package.read(len(block)) != block:
                    sys.exit("Unexpected EXE payload in " + filename)
    sizes = [(stage / name).stat().st_size for name in ("7zr.exe", "tools.7z")]
    if package.read() != struct.pack("<QQ", *sizes):
        sys.exit("Unexpected EXE trailer")
PY
cd dist
sha256sum "$linux.AppImage" "$linux.tar.gz" "$windows.exe" "$windows.zip" > SHA256SUMS.tmp
sha256sum -c SHA256SUMS.tmp
mv SHA256SUMS.tmp SHA256SUMS
