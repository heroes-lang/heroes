#!/bin/bash
# build2.sh: the seed's compiler and stage 2 of the lane at aabd61009 (worktree) and of main at 4c0ba27a0 (base/), in turn.
set -u
W=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic4
S=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic4-scratch
for d in "$W" "$S/base"; do
  cd "$d" || exit 1
  echo "== $d $(date +%T)"
  /usr/bin/time -p clang -I runtime seed/heroes.c runtime/runtime.c -o heroes 2>&1 | tail -3
  /usr/bin/time -p ./heroes build selfhost/main.hero -o heroes-next 2>&1 | tail -5
  ./heroes-next --version
  echo "== done $(date +%T)"
done
