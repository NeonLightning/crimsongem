#!/bin/sh
set -eu
base=${0%/*}
while [ ! -e "$base/.support/sdk/usr/lib/ld-linux-x86-64.so.2" ]; do
  case "$base" in */*) base=${base%/*} ;; *) exit 126;; esac
done
base=$(cd "$base" && pwd -P)
export CGS_PACKAGE_ROOT="$base"
libs="$base/.support/sdk/usr/lib"
program="$0.elf"
if [ "${0##*/}" = Play ];then program="${RECOMPLAUNCHER_DATA:-$base}/crimsongem";fi
exec "$libs/ld-linux-x86-64.so.2" --library-path "$libs:$base/.support/lib" --argv0 "${program%.elf}" "$program" "$@"
