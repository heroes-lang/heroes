#!/bin/bash
# mac-band.sh: the band (the critic's depth.sh and leave.sh, unchanged) at the four builds, base then lane.
S=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic4-scratch; B=$S/bin
for lv in O2 O0 sO2 sO0; do for side in base lane; do
  $B/depth.sh $S/o/alt-$side-$lv 256
  for n in 0 1; do $B/leave.sh $S/o/alt-$side-$lv $n; done
done; done
echo "band done $(date +%T)"
