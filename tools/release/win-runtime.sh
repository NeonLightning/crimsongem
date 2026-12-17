#!/bin/bash
set -eu
cd "$(dirname "$0")/../.."
r=$PWD/build/.work/release
src=$PWD/toolchain/psprism/runtime
mkdir -p "$r/obj-msys"
cd "$r/obj-msys"
export src r
printf '%s\n' "$src"/src/{runtime,utility_data,psp_sdk_bridge,host/{audio_engine,common,windows,linux_frontend},stubs/mpeg/media_engine}.cpp "$src"/third_party/at3_standalone/{atrac,atrac3,atrac3plus,atrac3plusdec,atrac3plusdsp,get_bits,compat,fft,mem}.cpp | xargs -P5 -n1 bash -ec '
 obj=$(basename "$1" .cpp).o
 if [[ $obj -nt $1 && $obj -nt "$src/src/host/terminal.hpp" ]]; then exit;fi
 x86_64-w64-mingw32-g++ -std=c++20 -nostdinc -nostdinc++ \
   -isystem "$r"/win/.support/sdk/include/c++/16.2.0 \
   -isystem "$r"/win/.support/sdk/include/c++/16.2.0/x86_64-w64-mingw32 \
   -isystem "$r"/win/.support/sdk/lib/gcc/x86_64-w64-mingw32/16.2.0/include \
   -isystem "$r"/win/.support/sdk/lib/gcc/x86_64-w64-mingw32/16.2.0/include-fixed \
   -isystem "$r"/win/.support/sdk/include \
   -idirafter /usr/x86_64-w64-mingw32/include -O2 -DNDEBUG -DNOMINMAX -I/usr/x86_64-w64-mingw32/include/SDL2 -DRGL_HAS_FFMPEG=1 -I"$src"/{include,include/pspsdk,src,../include,third_party/at3_standalone} -I "$r"/ffmpeg-*/include -I "$r"/SDL2_image-*/x86*/include -I "$r"/SDL2_ttf-*/x86*/include -c "$1" -o "$obj"
' _
x86_64-w64-mingw32-ar rcs ../runtime-msys.a *.o
