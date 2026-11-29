#!/bin/bash
# lx-sig5.sh <binary> <runs>: inside c5, each run bounded by GNU timeout (a parent's clock: the program's own
# setitimer replaces any alarm set before exec), four at a time; each run's end classed by its words.
b=$1; n=$2
one() { out=$(timeout -k 5 60 "$1" 2>&1 | head -c 20000; echo "EXIT=${PIPESTATUS[0]}")
  if echo "$out" | grep -q "starting fiber switch while in fiber switch"; then echo "open-switch"
  elif echo "$out" | grep -q "allocator was entered again"; then echo "stopped-at-allocator"
  elif echo "$out" | grep -q "was not seen to end\|from inside one"; then echo "refused-handler"
  elif echo "$out" | grep -qE "jumped out of callbacks 20000 times"; then echo "ran-$(echo "$out" | grep -c 'jumped out of callbacks 20000 times')-of-2"
  elif echo "$out" | grep -q "EXIT=124"; then echo "timeout"
  else echo "other: $(echo "$out" | grep -m1 -E 'panic|ERROR|EXIT' | cut -c1-120)"; fi; }
export -f one
seq 1 $n | xargs -P 4 -I{} bash -c "one $b" | sort | uniq -c | sed "s|^|$(basename $b): |"
