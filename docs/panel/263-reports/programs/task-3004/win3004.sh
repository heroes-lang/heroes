#!/bin/sh
# Task 3004 on the box: the tracer and its calibration, then wcost.hero at -O2 three ways, each counted three
# times and once by function: base (991f06a12's stage 2 and runtime), before (the lane's stage 3 (heroes-n2) with today's
# runtime less task 3004's recovery, cbstack.c's one hunk reversed) and after (the lane's stage 3 and runtime).
# cbstack-before.c is round 274's runtime/parts/cbstack.c with dbc306cc1's hunk reversed (checked by cmp, 2026-12-11).
# As run on the box, 2026-12-11, its paths the box's; wtrace.c, calibrate.c and wcost.* are this folder's.
set -u
W=/c/w/w-box-3004; cd $W || exit 1
clang -O1 wtrace.c -o wtrace.exe -ldbghelp > wtrace.build.txt 2>&1; echo "wtrace build exit $?"
clang -O2 -g calibrate.c -o cal.exe > cal.build.txt 2>&1; echo "cal build exit $?"
for k in 1 2 3; do echo "calibration run $k: $(./wtrace.exe -- ./cal.exe | tr -d '\r' | grep -E '^(calibration|wtrace: exit)' | tr '\n' ' ')"; done
rm -rf rt-before && mkdir rt-before && cp -r /c/w/w-box/runtime rt-before/runtime && cp cbstack-before.c rt-before/runtime/parts/cbstack.c
HEROES_RUNTIME=$W/base/runtime $W/base/heroes-next.exe build wcost.hero -O2 -o wcost-base.exe > wcost-base.build.txt 2>&1; echo "build base exit $?: $(tail -1 wcost-base.build.txt | tr -d '\r')"
HEROES_RUNTIME=$W/rt-before/runtime /c/w/w-box/heroes-n2.exe build wcost.hero -O2 -o wcost-before.exe > wcost-before.build.txt 2>&1; echo "build before exit $?: $(tail -1 wcost-before.build.txt | tr -d '\r')"
HEROES_RUNTIME=/c/w/w-box/runtime /c/w/w-box/heroes-n2.exe build wcost.hero -O2 -o wcost-after.exe > wcost-after.build.txt 2>&1; echo "build after exit $?: $(tail -1 wcost-after.build.txt | tr -d '\r')"
for k in 1 2 3; do
  for side in base before after; do
    echo "$side run $k: $(./wtrace.exe -- ./wcost-$side.exe | tr -d '\r' | grep -E '^(pair|per callback|wtrace: exit)' | tr '\n' ' ')"
  done
done
for side in base before after; do echo "=== $side by function"; ./wtrace.exe -by -- ./wcost-$side.exe | tr -d '\r'; done
echo COUNT-DONE
