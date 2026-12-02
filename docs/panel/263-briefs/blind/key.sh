#!/bin/bash
# Panel 263's blind reading, the key (panel 264's key.sh, its program list p1 to p11 and q1 to q9): build each program
# (programs/ as the readers get them) under one compiler and runtime at one level, run it N times, each run bounded at
# 20 s and 64 KiB of output, and print one line per run:
#   <tag> <level> <program> run<i> EXIT <code> :: <the output's lines joined by |>
# usage: key.sh <compiler> <runtime-dir> <tag> <level: -O0 | -O2 | san> <N> <programs dir> <out-dir, absolute>
C=$1; RT=$2; tag=$3; lv=$4; N=$5; P=$6; OUT=$7
case $lv in san) flags="--sanitize -O0";; *) flags="$lv";; esac
mkdir -p "$OUT/src"
cp "$P"/*.h "$P"/*.hero "$OUT/src/" || exit 2
cd "$OUT/src" || exit 2
for prog in p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 q1 q2 q3 q4 q5 q6 q7 q8 q9; do
  b="$OUT/$tag$lv-$prog"
  if ! HEROES_RUNTIME="$RT" "$C" build "$prog.hero" $flags -o "$b" > "$b.build" 2>&1; then
    echo "$tag $lv $prog BUILD-FAILED $(head -c 300 "$b.build" | tr '\n' ' ')"; continue
  fi
  for r in $(seq 1 "$N"); do
    out=$( { timeout 20 "$b" 2>&1; echo "EXIT $?"; } | head -c 65536 )
    code=$(printf '%s\n' "$out" | grep -E '^EXIT ' | tail -1 | cut -d' ' -f2)
    body=$(printf '%s\n' "$out" | grep -vE '^EXIT ' | tr '\n' '|')
    echo "$tag $lv $prog run$r EXIT ${code:-cut} :: $body"
  done
done
