#!/bin/bash
# mac-run5.sh <section>...: the runs of this reading on this Mac, base (798281fc8) against lane (aa97c6b3b), every
# run bounded by r1.sh (timeout -k 5 20, output cut at 64 KiB); output to stdout.
S=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic5-scratch; B=$S/bin; O=$S/o
for sec in "$@"; do case $sec in
csh) for p in csh cshv; do for side in base lane; do for lv in O0 O2 sO2 sO0; do for i in 1 2 3; do $B/r1.sh $O/$p-$side-$lv; done; done; done; done ;;
xr) for p in xr xr2 xe; do for side in base lane; do for lv in O0 O2 sO2 sO0; do for i in 1 2 3; do $B/r1.sh $O/$p-$side-$lv; done; done; done; done ;;
hm) for p in hm hj hmc hjc; do for side in base lane; do for lv in O0 O2 sO2 sO0; do for n in 128 200 20000; do $B/r1.sh $O/$p-$side-$lv HM_N=$n; done; done; done; done ;;
csy) for side in base lane; do for lv in O0 O2 sO2 sO0; do $B/r1.sh $O/csy-$side-$lv CSY_N=1000; done; done ;;
room) for side in base lane; do for lv in O2 O0; do for i in $(seq 1 30); do timeout -k 5 60 $O/room-$side-$lv 2>&1 | grep -oE "while [0-9]+ callbacks C called have not returned(, [0-9]+ stacks?)?" | head -1; done | sort | uniq -c | sed "s/^/room $side $lv: /"; done; done ;;
band) for lv in O2 O0 sO2 sO0; do for side in base lane; do $B/depth.sh $O/alt-$side-$lv 256; for n in 0 1; do $B/leave.sh $O/alt-$side-$lv $n; done; done; done ;;
uwx) for side in base lane; do for lv in O0 O2 sO2 sO0; do for k in 0 1 2; do echo "uwx $side $lv kind $k: $(UW_KIND=$k timeout -k 5 60 $O/uwx-$side-$lv 2>&1 | grep -E 'live at exit|panic|ERROR|jumped' | head -3 | tr '\n' ' ')"; done; done; done ;;
esac; done
echo "mac-run5 $* done $(date +%T)"
