#!/bin/sh
# Task 3004's counts on Darwin arm64, as run on 2026-12-11: `wcost` and
# `wcost2` built at -O2 against two copies of the runtime, before and after
# the recovery, each counted three times by `mcount.py` and once tallied.
# Usage: mac3004.sh <this folder> <compiler> <runtime before> <runtime after>
set -u
here=$1
compiler=$2
cd "$here"
for tag in before after; do
  if [ "$tag" = before ]; then runtime=$3; else runtime=$4; fi
  for prog in wcost wcost2; do
    HEROES_RUNTIME=$runtime "$compiler" build $prog.hero -O2 -o mac-$prog-$tag > mac-$prog-$tag-build.txt 2>&1 || { echo "build $prog $tag failed"; continue; }
    for i in 1 2 3; do
      lldb --batch -o "command script import mcount.py" -o "mcount" ./mac-$prog-$tag 2>&1 | grep -E '^(pair|per|no |launch)' > mac-$prog-$tag-run$i.txt
    done
    lldb --batch -o "command script import mcount.py" -o "mcount by" ./mac-$prog-$tag 2>&1 | grep -E '^(pair|per|  )' > mac-$prog-$tag-by.txt
  done
done
