#!/bin/bash
# lx-run.sh: inside c4, the programs built by the base's and the lane's stage 2 built in the image (/s/lx/<side>),
# into /s/ox, then the band, csh, cshv, xr, held, uwx, td and the canaries, each run bounded (timeout -k 5 20, head -c).
set -u
export TMPDIR=/s/tmp-lx; mkdir -p $TMPDIR /s/ox
B=/s/bin
for side in base lane; do
  C=/s/lx/$side/heroes-next; R=/s/lx/$side/runtime
  for p in alt csh cshv xr xr2 td uwx held wide hm hj; do mkdir -p /s/ox/$p; $B/b4.sh $C $R /s/p/$p $p /s/ox/$p/$p-$side; done
  for spec in "canary:canary4" "canary:canary6" "helper:helper" "dshape:dshape"; do d=${spec%%:*}; p=${spec#*:}; mkdir -p /s/ox/$d; $B/b4.sh $C $R /s/p/$d $p /s/ox/$d/$p-$side; done
done
echo LX-PROGRAMS-BUILT $(date +%T)
echo "== band"
for lv in O2 O0 sO2 sO0; do for side in base lane; do
  $B/depth.sh /s/ox/alt/alt-$side-$lv 256; for n in 0 1; do $B/leave.sh /s/ox/alt/alt-$side-$lv $n; done
done; done
echo "== csh cshv xr xr2 wide td"
for p in csh cshv xr xr2 wide td; do for side in base lane; do for lv in O0 O2 sO2 sO0; do for i in 1 2 3; do $B/r1.sh /s/ox/$p/$p-$side-$lv; done; done; done; done
echo "== held"
for side in base lane; do for lv in O0 O2; do for n in 9000 20000 100000; do $B/r1.sh /s/ox/held/held-$side-$lv HELD_N=$n; done; done; done
echo "== hm hj"
for p in hm hj; do for side in base lane; do for lv in O0 O2 sO2 sO0; do for n in 128 200 20000; do $B/r1.sh /s/ox/$p/$p-$side-$lv HM_N=$n; done; done; done; done
echo "== uwx"
for side in base lane; do for lv in O0 O2 sO2 sO0; do for k in 0 1 2; do echo "uwx $side $lv kind $k: $(UW_KIND=$k timeout -k 5 60 /s/ox/uwx/uwx-$side-$lv 2>&1 | grep -E 'live at exit|panic|ERROR' | head -2 | tr '\n' ' ')"; done; done; done
echo "== canaries"
for side in base lane; do for lv in O0 O2 sO2 sO0; do
  for n in 1500 2000 9000 10000 100000; do $B/r1.sh /s/ox/canary/canary4-$side-$lv CO_N=$n; $B/r1.sh /s/ox/canary/canary6-$side-$lv CO_N=$n; done
  for n in 10000 30000; do $B/r1.sh /s/ox/helper/helper-$side-$lv CO_N=$n; done
  for n in 2500 4000; do $B/r1.sh /s/ox/dshape/dshape-$side-$lv CO_N=$n; done
done; done
left=$(pgrep -f "/s/ox/" || true); [ -n "$left" ] && echo "STILL RUNNING: $left"
echo LX-RUN-DONE $(date +%T)
