#!/usr/bin/env bash
set -euo pipefail
umask 077
support="$(cd -- "$(dirname -- "$0")/.." && pwd -P)"
cd "$support"
mkdir -p logs
exec 9>logs/build.lock
flock -n 9 || { echo "Another build is running."; exit 1; }
if (( $# )); then
    echo "Checking the US 1.00 image…"
    image="$(realpath -- "$1")"
    if [[ "${image,,}" == *.cso ]]; then
        echo "Expanding CSO to a temporary ISO…"
        scratch=$(mktemp -d "$support/.cso-XXXXXXXX")
        trap 'rm -f -- "$scratch/disc.iso"; rmdir -- "$scratch"' EXIT
        bin/unpack-cso "$image" "$scratch/disc.iso"
        image="$scratch/disc.iso"
    fi
    [[ -f "$image" && "$(sha256sum < "$image" | cut -d' ' -f1)" == 5cab0a721bb149ba4c5662628b2a5a10428e179b38171e8f32ad7d5a067c62b6 ]] || exit 3
fi
if [[ ! -f game/project.toml ]]; then
    : "${image:?Select a Crimson Gem Saga ISO or CSO first}"
    export PSPRECOMP_TOOLCHAIN_ROOT="$support/toolchain/psprism"
    export PSPRECOMP_PSPDECRYPT="$support/bin/pspdecrypt"
    bin/psprism init "$image" --display-name 'Crimson Gem Saga' --project-name crimsongem --output game --extract-disc -y
fi
test -s game/disc/PSP_GAME/USRDIR/asto2.dat
test -s game/original/disc.iso
rsync -a --checksum templates/ game/
rsync -a --checksum toolchain/psprism/runtime/ game/runtime/
cmake -S game -B game/build/linux -G Ninja -DCMAKE_BUILD_TYPE=Release -DRGL_DESKTOP_DIALOGS=OFF
cmake --build game/build/linux --target crimsongem --parallel "${JOBS:-8}"
test -x ../crimsongem
for data in guest_image.bin relocations.bin; do
    cmake -E copy_if_different "game/src/generated/$data" "$data"
done
test -s guest_image.bin
test -s relocations.bin
echo ULUS10400 >complete.tmp
mv -f complete.tmp complete
