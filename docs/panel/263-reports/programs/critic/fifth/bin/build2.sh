#!/bin/bash
# build2.sh: the seed's compiler and stage 2 of the lane at aa97c6b3b (worktree 263-critic5) and of main at 798281fc8 (base/), in turn, under nice -n 19.
set -u
for d in "/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic5" "/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/263-critic5-scratch/base"; do
  cd "$d" || exit 1
  echo "== $d $(date +%T)"
  /usr/bin/time -p nice -n 19 clang -I runtime seed/heroes.c runtime/runtime.c -o heroes 2>&1 | tail -3
  /usr/bin/time -p nice -n 19 ./heroes build selfhost/main.hero -o heroes-next 2>&1 | tail -5
  ./heroes-next --version
  echo "== done $(date +%T)"
done
