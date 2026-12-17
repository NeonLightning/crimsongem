#!/bin/bash
set -e
r=$PWD/build/.work/release
for out in "$r"/{linux,win}; do
 cp recomplauncher.json tools/release/README.txt "$out/"
 cp /usr/share/licenses/spdx/{GPL-2.0-only,LGPL-2.1-only,LGPL-3.0-only,Apache-2.0,GPL-3.0-only}.txt "$out/licenses/"
 cp -r tools/release/. "$out/.support/source/tools/release/"
done
cd "$r"
for f in SDL2_*/LICENSE.txt;do cp "$f" "win/licenses/${f%/*}.txt";done
cp -r /usr/share/licenses/{7zip,mingw-w64-sdl2} win/licenses/
cp ffmpeg-*/LICENSE.txt win/licenses/FFmpeg.txt
printf '%s\n' mingw-*.zst SDL2_*tgz ffmpeg-*/ >win/windows-packages.txt
echo 'CGS-native-20261216-r3' >linux/release-id
cat >linux/crimsongem.desktop <<'DESK'
[Desktop Entry]
Type=Application
Name=Crimson Gem Saga
Exec=AppRun
Icon=crimsongem
Terminal=false
Categories=Game;RolePlaying;
DESK
cat >linux/crimsongem.svg <<'SVG'
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 128 128" width="128" height="128">
<rect x="4" y="4" width="120" height="120" rx="26" fill="#281936" stroke="#f8cc76" stroke-width="4"/>
<path d="M64 13 105 50 64 116 23 50Z" fill="#a72144" stroke="#ffe3a0" stroke-width="4"/>
<path d="M64 16 80 49 64 111 48 49Z" fill="#f54b56"/><path d="M26 49 64 16 48 49Z" fill="#ff9974"/>
<path d="M26 50H103M48 49 64 16 80 49 64 111Z" fill="none" stroke="#ffd597" stroke-width="2"/>
</svg>
SVG
