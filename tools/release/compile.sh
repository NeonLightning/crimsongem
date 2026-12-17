#!/bin/bash
set -eu
r=$PWD/build/.work/release
python3 tools/release/launcher.py
m=$r/mingw64
inc=(-Ilauncher/tools -Itoolchain/psprism/runtime/src/host)
for name in "$@";do
 if [[ $name == launcher ]];then src=$r/launcher.cpp; else src=tools/release/Build.cpp;fi
 g++ -std=c++20 -O2 -fPIC -s "${inc[@]}" "$src" $(pkg-config --cflags --libs Qt6Widgets) -lSDL2 -lz -o "$r/$name"
 x86_64-w64-mingw32-g++ -std=c++20 -O1 -s -DNOMINMAX "${inc[@]}" -I"$m"/include/qt6 -I"$m"/include/qt6/{QtCore,QtGui,QtWidgets} "$src" "$m"/lib/libQt6{Widgets,Gui,Core}.dll.a -idirafter "$m"/include -lSDL2 "$m"/lib/libz.dll.a -mwindows -o "$r/$name.exe"
done
