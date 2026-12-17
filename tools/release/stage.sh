#!/bin/bash
set -euo pipefail
umask 022
root=$PWD
r=$root/build/.work/release
mode=${1:?}
out=$r/$mode
test "$mode" = win || test "$mode" = linux
test ! -e "$out" || exit 2
s=$out/.support
sdk=$s/sdk
mkdir -p "$s"/{lib,bin,fonts,source/tools} "$sdk"/bin "$out/licenses"
rsync -a --exclude=.git --exclude=.github --exclude='*.o' --exclude='*.exe' launcher toolchain "$s/source/"
mkdir -p "$s/source/game/platform"
cp game/{CMakeLists.txt,project.toml} "$s/source/game/"
cp -r game/platform/linux "$s/source/game/platform/"
cp -r tools/release "$s/source/tools/"
cp /usr/share/fonts/TTF/DejaVuSansCondensed.ttf "$s/fonts/"
cp /usr/share/licenses/ttf-dejavu/LICENSE "$out/licenses/DejaVu.txt"
cp toolchain/psprism/{LICENSE,LICENSING.md,THIRD_PARTY_NOTICES.md} "$out/"
cd "$r"
if [[ $mode == win ]];then
 cp launcher.exe "$out/Crimson Gem Saga Launcher.exe"
 cp Build.exe "$out/"
 cp prism/bin/psprism.exe "$s/bin/"
 cp testdec.exe "$s/bin/pspdecrypt.exe"
 mkdir -p "$out/platforms"
 cp mingw64/share/qt6/plugins/platforms/qwindows.dll "$out/platforms/"
 cp mingw64/bin/Qt6{Core,Gui,Widgets}.dll "$out/"
 cp -r mingw64/share/licenses/* "$out/licenses/"
 cp extra/License.txt "$out/licenses/7zip-extra.txt"
 cp /usr/x86_64-w64-mingw32/bin/SDL2.dll SDL2_*/x86*/bin/*.dll ffmpeg-*/bin/{avcodec,avformat,avutil,swscale,swresample}-*.dll "$out/"
 cp /usr/x86_64-w64-mingw32/lib/libSDL2.dll.a SDL2_*/x86*/lib/libSDL2_*.dll.a ffmpeg-*/lib/{avcodec,avformat,avutil,swscale}.lib "$s/lib/"
 cp mingw64/bin/{g++,as,ld}.exe "$sdk/bin/"
 mkdir -p "$sdk"/{lib,include}
 for pkg in crt headers winpthreads libwinpthread;do
   tar xf mingw-w64-x86_64-$pkg-[0-9]*zst -C "$sdk" --strip-components=1 mingw64
 done
 cp -r mingw64/lib/gcc "$sdk/lib/"
 rm -f "$sdk"/lib/gcc/*/*/{cc1.exe,lto1.exe,g++-mapper-server.exe}
 cp -r mingw64/include/c++ "$sdk/include/"
 cp mingw64/lib/{libstdc++.dll.a,libgcc_s.a,default-manifest.o} "$sdk/lib/"
 (cd "$root" && bash tools/release/win-runtime.sh)
 cp runtime-msys.a "$s/lib/runtime.a"
 python3 "$root/tools/release/dll.py" "$out"
else
 cp launcher "$out/Crimson Gem Saga Launcher"
 cp Build "$out/"
 cp "$root"/build/linux/.support/bin/{psprism,pspdecrypt} "$s/bin/"
 cp "$root"/build/linux/.support/game/build/linux/runtime/*.a "$s/lib/"
 mkdir -p "$out/platforms" "$sdk"/{usr/include,usr/lib,lib/gcc/x86_64-pc-linux-gnu/16}
 cp /usr/lib/qt6/plugins/platforms/libq{xcb,offscreen}.so "$out/platforms/"
 cp /usr/bin/{g++,as,ld} "$sdk/bin/"
 gccdir=/usr/lib/gcc/x86_64-pc-linux-gnu/16
 cp -r "$gccdir"/{cc1plus,collect2,include,crt*.o,libgcc.a,libgcc_eh.a,libatomic.a,libatomic_asneeded.a,libgcc_s.so,liblto_plugin.so} "$sdk/lib/gcc/x86_64-pc-linux-gnu/16/"
 mkdir -p "$sdk/include"
 cp -r /usr/include/c++ "$sdk/include/"
 cp -r /usr/include/{bits,sys,gnu,asm,asm-generic,linux,arpa,netinet,net,scsi,netpacket,protocols,rpc} "$sdk/usr/include/"
 pacman -Qlq glibc linux-api-headers gcc |grep -E '^/usr/include/[^/]+[.]h$' |xargs cp -L -t "$sdk/usr/include/"
 cp -L /usr/lib/libatomic.so.1 "$s/lib/"
 cp /usr/lib/{*crt*.o,libc_nonshared.a,libc.so,libm.so} "$sdk/usr/lib/"
 for name in SDL2 SDL2_image SDL2_ttf GL avformat avcodec avutil swscale stdc++;do
  f=/usr/lib/lib$name.so
  soname=$(objdump -p "$f"|awk '/SONAME/{print $2}')
  cp -L "$f" "$s/lib/$soname"
  echo "INPUT ( $soname )" >"$s/lib/lib$name.so"
 done
 python3 "$root/tools/release/elf.py" "$out"
 (cd "$root" && bash tools/release/clean-linux.sh && bash tools/release/linux-loaders.sh)
fi
