#!/bin/bash
# mac-build.sh <dir:prog>...: p/<dir>/<prog>.hero built at the run form's four builds by main's stage 2
# (base/heroes-next, its runtime base/runtime) and the lane's (../263-critic4/heroes-next, its runtime), into
# o/<prog>-<side>-<tag>.
S=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic4-scratch
W=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic4
mkdir -p $S/o
for spec in "$@"; do d=${spec%%:*}; p=${spec#*:}
  $S/bin/b4.sh $S/base/heroes-next $S/base/runtime $S/p/$d $p $S/o/$p-base
  $S/bin/b4.sh $W/heroes-next $W/runtime $S/p/$d $p $S/o/$p-lane
done
echo "built $(date +%T)"
