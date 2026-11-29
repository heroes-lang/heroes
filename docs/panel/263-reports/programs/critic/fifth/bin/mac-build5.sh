#!/bin/bash
# mac-build5.sh <dir:prog[:tags]>...: p/<dir>/<prog>.hero built under nice -n 19 by main's stage 2 (base/heroes-next,
# base/runtime, 798281fc8) and the lane's (../263-critic5/heroes-next and its runtime, aa97c6b3b), into
# o/<prog>-<side>-<tag>, at the run form's four builds unless tags are given (O0 O2 sO2 sO0, comma-separated).
S=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic5-scratch
W=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic5
mkdir -p $S/o
for spec in "$@"; do d=${spec%%:*}; rest=${spec#*:}; p=${rest%%:*}; tags=""; [ "$rest" != "$p" ] && tags=$(echo ${rest#*:} | tr ',' ' ')
  nice -n 19 $S/bin/b4.sh $S/base/heroes-next $S/base/runtime $S/p/$d $p $S/o/$p-base $tags
  nice -n 19 $S/bin/b4.sh $W/heroes-next $W/runtime $S/p/$d $p $S/o/$p-lane $tags
done
echo "built $(date +%T)"
