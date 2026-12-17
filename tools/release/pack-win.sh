#!/bin/bash
set -euo pipefail
root=$PWD
out=$root/dist
mkdir -p "$out"
cd build/.work/release
cp "$root"/tools/release/{pack-win.sh,launcher.py,setup.cpp} win/.support/source/tools/release/
python3 "$root/tools/release/verify.py" win
name=CrimsonGemSaga-Windows-x64.exe
rm -f tools.7z
(cd win && 7z a -t7z -mx=3 -mmt=4 -ms=32m ../tools.7z .)
7z t tools.7z
7z l -slt tools.7z >win.list
python3 - "$name" <<'PY'
from pathlib import Path as P
import struct,sys,shutil
want={p.relative_to('win').as_posix() for p in P('win').rglob('*')}
got={l[7:] for l in P('win.list').read_text().splitlines() if l.startswith('Path = ')}-{'tools.7z'}
assert got==want,(len(got),len(want),list(got^want)[:5])
print(len(got),'Windows entries match')
with open(sys.argv[1],'wb') as out:
 for f in ['setup.exe','7zr.exe','tools.7z']:
  with open(f,'rb') as stream:shutil.copyfileobj(stream,out)
 out.write(struct.pack('<QQ',P('7zr.exe').stat().st_size,P('tools.7z').stat().st_size))
PY
mv "$name" "$out/"
zip=CrimsonGemSaga-Windows-x64.zip
rm -f "$zip"
(cd win && 7z a -tzip -mx=5 -mmt=4 "../$zip" .)
7z t "$zip"
mv "$zip" "$out/"
