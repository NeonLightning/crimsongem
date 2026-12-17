#!/usr/bin/env bash
set -euo pipefail
umask 077
cd "$(dirname "$0")/.."
work=$(mktemp -d "$PWD/logs/video.XXXXXX")
echo "$work"
# Keep screenshots and diagnostics only.
trap 'rm -rf -- "$work/.support" "$work/crimsongem" "$work/slot1.rgs" "$work/slot1.rgs.bmp"' EXIT
cp build/linux/crimsongem "$work/"
mkdir -p "$work/.support/game/"{ms0,states}
cp build/linux/.support/{guest_image.bin,relocations.bin,complete} "$work/.support/"
cp build/linux/.support/game/project.toml "$work/.support/game/"
ln -s "$PWD"/build/linux/.support/game/{disc,original} "$work/.support/game/"
cp "logs/${1:-dialog}/slot1.rgs"* "$work/"
export scene=${1:-dialog} window=${2:-fullscreen}
cd "$work"
export SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy LIBGL_ALWAYS_SOFTWARE=1
# A legacy preference must not override native rendering.
echo 4 >.support/game/render-scale.txt
xvfb-run -a -s "-screen 0 1920x1080x24" bash -eu <<'TEST'
args=()
if [[ $window == fullscreen ]]; then args+=(--fullscreen); fi
./crimsongem "${args[@]}" --load-state "$PWD/slot1.rgs" --mute >game.log 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true; wait "$pid" || true' EXIT
target(){
 [[ $(readlink /proc/$pid/exe) == "$PWD/crimsongem" ]]
 w=$(xdotool search --all --onlyvisible --pid "$pid" --name "^Crimson Gem Saga( [|] .*)?$")
 [[ $(xdotool getwindowpid "$w") == "$pid" ]]
}
key(){
 target
 xdotool key --window "$w" "$1"
 sleep .35
}
shot(){
 sleep .6
 target
 import -window "$w" "$1.png"
 magick "$1.png" -resize 480x272! -crop 480x180+0+80 +repage "$1-crop.png"
 magick "$1-crop.png" -format "$1 %k colors mean=%[fx:mean]\n" info:
}
sleep 3
if [[ $window == windowed ]]; then
 target
 xdotool windowsize "$w" 1280 720
fi
shot before
for k in Escape Down Return Down Down; do key "$k"; done
key Right
shot smoothing
[[ $(cat .support/game/smoothing-percent.txt) == 10 ]]
key Left
key Down
shot fullscreen
key Down
shot filter
key Escape
key Escape
key F10
key F9
shot after
grep -F '[terminal] resumed' game.log
grep -F 'render=480x272 scaling=fit' game.log
[[ $(grep -cF '[display]' game.log) == 2 ]]
if [[ $scene == dialog ]]; then
 error=$(magick before-crop.png after-crop.png -compose difference -composite -format '%[fx:mean]' info:)
 echo "After resume mean absolute difference $error"
 awk -v error="$error" 'BEGIN {exit !(error < 0.015)}'
fi
key F11
grep -F 'render=480x272 scaling=integer' game.log
key F12
[[ $(cat .support/game/filter.txt) == 1 ]]
TEST
