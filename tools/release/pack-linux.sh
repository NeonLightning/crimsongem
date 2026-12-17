#!/bin/bash
set -euo pipefail
root=$PWD
out=$root/dist
mkdir -p "$out"
cd build/.work/release
python3 "$root/tools/release/verify.py" linux
name=CrimsonGemSaga-Linux-x86_64
tar --owner=0 --group=0 --sort=name --mode='u+rwX,go+rX' --transform="s,^linux,$name," -cf - linux |gzip -4 >"$name.tar.gz"
gzip -t "$name.tar.gz"
cp runtime "$name.AppImage"
mksquashfs linux "$name.AppImage" -offset "$(stat -c%s runtime)" -noappend -no-xattrs -all-root -force-dir-mode 0755 -force-file-mode 'a+rX' -comp zstd -Xcompression-level 9 -processors 4 -b 1M -no-progress
dd if=runtime of="$name.AppImage" conv=notrunc status=none
chmod +x "$name.AppImage"
"./$name.AppImage" --appimage-version
tar -tzf "$name.tar.gz" >tar.list
unsquashfs -offset "$(stat -c%s runtime)" -ls "$name.AppImage" >app.list
python3 - <<'PY'
from pathlib import Path as P
wanted={f.relative_to('linux').as_posix() for f in P('linux').rglob('*')}
for f in ('app.list','tar.list'):
 got={line.rstrip('/').partition('/')[2] for line in P(f).read_text().splitlines()}-{''}
 assert got==wanted,(f,len(got),len(wanted),list(got^wanted)[:5])
 print(f,len(got),'entries match')
PY
mv "$name.tar.gz" "$name.AppImage" "$out/"
ls -lh "$out"
