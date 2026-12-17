#!/bin/bash
set -e
r=$PWD/build/.work/release
out=$r/linux
s=$out/.support
cp -L /usr/lib/lib{resolv,dl,pthread,rt,util,nss_files}.so.* "$s/sdk/usr/lib/"
cp -L /usr/lib/libSDL3.so.0 "$s/lib/"
cp -r /usr/share/licenses/sdl3 "$out/licenses/"
cp tools/release/AppRun "$out/AppRun"
cp tools/release/loader.sh "$out/Play"
cp "$r/launcher" "$out/Crimson Gem Saga Launcher.elf"
cp "$r/Build" "$out/Build.elf"
for f in "$out/Crimson Gem Saga Launcher" "$out/Build" "$s"/bin/{pspdecrypt,psprism} "$s"/sdk/bin/{g++,ld,as} "$s"/sdk/lib/gcc/*/*/{cc1plus,collect2};do
 if ! test -f "$f.elf";then mv "$f" "$f.elf";fi
 install -m755 tools/release/loader.sh "$f"
done
chmod +x "$out/Play" "$out/AppRun"
