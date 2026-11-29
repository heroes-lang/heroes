#!/bin/bash
# Panel 264's blind reading, the key: build each of p1 to p13 (programs/ as the readers get them) under one runtime
# at one level, run it N times, each run bounded at 20 s and 64 KiB of output, and print one line per run:
#   <tag> <level> <program> run<i> EXIT <code> :: <the output's lines joined by |, pid and addresses kept>
# usage: key.sh <compiler> <runtime-dir> <tag> <level: -O0 | -O2 | san> <N> <out-dir, absolute>
# The programs are copied into <out-dir>/src and built there, so programs/ never holds a build folder.
C=$1; RT=$2; tag=$3; lv=$4; N=$5; OUT=$6
case $lv in san) flags="--sanitize -O0";; *) flags="$lv";; esac
mkdir -p "$OUT/src"
cp programs/*.h programs/*.hero "$OUT/src/" || exit 2
cd "$OUT/src" || exit 2
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13; do
  b="$OUT/$tag$lv-p$i"
  if ! HEROES_RUNTIME="$RT" "$C" build "p$i.hero" $flags -o "$b" > "$b.build" 2>&1; then
    echo "$tag $lv p$i BUILD-FAILED $(head -c 300 "$b.build" | tr '\n' ' ')"; continue
  fi
  for r in $(seq 1 "$N"); do
    out=$( { timeout 20 "$b" 2>&1; echo "EXIT $?"; } | head -c 65536 )
    code=$(printf '%s\n' "$out" | grep -E '^EXIT ' | tail -1 | cut -d' ' -f2)
    body=$(printf '%s\n' "$out" | grep -vE '^EXIT ' | tr '\n' '|')
    echo "$tag $lv p$i run$r EXIT ${code:-cut} :: $body"
  done
done
