#!/bin/bash
# x64-run.sh: inside the emulated amd64 container (ubuntu:24.04, local, nothing pulled), the x86-64 builds of
# lx64-cross.sh: the band, csh, cshv, xr, xr2, wide, td, held, hm, hj, uwx and the canaries, base against lane.
set -u
B=/s/bin; X=/s/x64
echo "== band"
for lv in O2 O0; do for side in base lane; do
  $B/depth.sh $X/alt-$side-$lv 256; for n in 0 1; do $B/leave.sh $X/alt-$side-$lv $n; done
done; done
echo "== csh cshv xr xr2 wide td"
for p in csh cshv xr xr2 wide td; do for side in base lane; do for lv in O0 O2; do for i in 1 2 3; do $B/r1.sh $X/$p-$side-$lv; done; done; done; done
echo "== held hm hj"
for side in base lane; do for lv in O0 O2; do for n in 9000 20000; do $B/r1.sh $X/held-$side-$lv HELD_N=$n; done; for p in hm hj; do for n in 128 200 20000; do $B/r1.sh $X/$p-$side-$lv HM_N=$n; done; done; done; done
echo "== uwx"
for side in base lane; do for lv in O0 O2; do for k in 0 1 2; do echo "uwx $side $lv kind $k: $(UW_KIND=$k timeout -k 5 120 $X/uwx-$side-$lv 2>&1 | grep -E 'live at exit|panic|jumped' | head -3 | tr '\n' ' ')"; done; done; done
echo "== canaries"
for side in base lane; do for lv in O0 O2; do
  for n in 1500 2000 9000 10000 100000; do $B/r1.sh $X/canary4-$side-$lv CO_N=$n; $B/r1.sh $X/canary6-$side-$lv CO_N=$n; done
  for n in 10000 30000; do $B/r1.sh $X/helper-$side-$lv CO_N=$n; done
  for n in 2500 4000; do $B/r1.sh $X/dshape-$side-$lv CO_N=$n; done
done; done
echo X64-RUN-DONE $(date +%T)
