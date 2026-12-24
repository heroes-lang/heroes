#!/bin/sh
# score.sh <label> <answer>: one row for one reader's final message, judged by a compiler and by no reading of it.
# HC names the compiler, NX a word put before each command that can crash (or nothing), OUT the folder the work goes in.
# The first fenced block of the answer is the program; `right` is a build at exit 0 that prints 1, 0 and 0 over the three
# libraries of judge/, each run at exit 0; `block` is refused where the build says `ffi_callback_type`.
set -u
here=$(cd "$(dirname "$0")" && pwd); label=${1:?a label}; answer=${2:?the answer}; d=${OUT:?a folder}/$label
mkdir -p "$d"; cp "$here/judge/blocks.h" "$d/"
case $answer in *.hero) cp "$answer" "$d/seek.hero";; *) awk '/^ *```/{ if (on) exit; on=1; next } on' "$answer" > "$d/seek.hero";; esac
[ -s "$d/seek.hero" ] || { echo "$label | no program in a fence"; exit 1; }
wrote=$(tr '\n' ' ' < "$d/seek.hero" | grep -oE 'function each_block *\([^>]*>' | head -1 | sed 's/.*function *(//; s/).*//'); tags=$(grep -oE 'tag [A-Za-z0-9_]+' "$d/seek.hero" | tr '\n' ' ')
prints=; right=yes
for h in 1 2 3; do
  mkdir -p "$d/lib$h"; ${NX:-} clang -DHELD=$h -I "$here/judge" -c "$here/judge/blocks.c" -o "$d/lib$h/blocks.o" && ar rcs "$d/lib$h/libblocks.a" "$d/lib$h/blocks.o" || exit 2
  ${NX:-} "${HC:?a compiler}" build "$d/seek.hero" -o "$d/seek$h" --include "$d" --library "$d/lib$h" > "$d/build$h.log" 2>&1; b=$?
  said=-; if [ $b = 0 ]; then said=$(${NX:-} "$d/seek$h" 2>&1); r=$?; [ $r = 0 ] || said="$said exit $r"; fi
  case $h in 1) want=1;; *) want=0;; esac; [ "$said" = "$want" ] || right=no; prints="$prints [$said]"
done
codes=$(grep -oE '^error\[[a-z_0-9]+\]' "$d/build1.log" | sort -u | tr '\n' ' ')
case $codes in *ffi_callback_type*) held=refused;; *) if [ $b = 0 ]; then held=accepted; else held='not reached'; fi;; esac
echo "$label | right: $right | block: $held | wrote: ${wrote:-nothing} $tags| prints:$prints | $codes"
