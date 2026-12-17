#!/bin/bash
set -eu
cd build/.work/release
lib=linux/.support/lib
sdk=linux/.support/sdk
cp -L ocl/usr/lib/libOpenCL.so.1 "$lib/"
cp -r ocl/usr/share/licenses/* linux/licenses/
sed -i '/^cuda /d' linux/linux-packages.txt
echo "ocl-icd 2.3.5-1.1" >>linux/linux-packages.txt
python3 - <<'PY'
from pathlib import Path as P
import subprocess as sp,shutil
include=P('linux/.support/sdk/usr/include')
keep=set(sp.check_output(['pacman','-Qlq','glibc','linux-api-headers','gcc'],text=True).split())
for f in include.glob('*.h'):
 if '/usr/include/'+f.name not in keep:f.unlink()
for name in P('linux/linux-packages.txt').read_text().splitlines():
 f=P('/usr/share/licenses')/name.split()[0]
 if f.is_dir():shutil.copytree(f,P('linux/licenses')/f.name,dirs_exist_ok=True,ignore_dangling_symlinks=True)
PY
cp -L /usr/lib/{libc.so.6,libm.so.6,libmvec.so.1,ld-linux-x86-64.so.2} "$sdk/usr/lib/"
cp /usr/lib/lib{pthread,dl,rt}.a "$sdk/usr/lib/"
# Use only the bundled GCC system headers and GCC startup files.
:
