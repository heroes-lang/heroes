#!/bin/sh
# Task 3004 on the box: the base compiler, 991f06a12, its four directories taken by `git archive` from the box's
# repository, the seed's compiler and stage 2 built (lane wincost's line).
set -u
W=/c/w/w-box-3004; B=$W/base; rm -rf $B; mkdir -p $B
git -C /c/w/heroes.git archive 991f06a12 seed runtime selfhost vendor | tar -x -C $B || exit 1
cd $B
t0=$(date +%s); clang -I runtime seed/heroes.c runtime/runtime.c -Wl,/STACK:67108864 -o heroes-from-seed.exe > seed.txt 2>&1
echo "base seed exit $? $(( $(date +%s) - t0 )) s"
t0=$(date +%s); ./heroes-from-seed.exe build selfhost/main.hero -o heroes-next.exe > stage2.txt 2>&1
echo "base stage2 exit $? $(( $(date +%s) - t0 )) s"; tail -2 stage2.txt | tr -d '\r'
./heroes-next.exe --version | tr -d '\r'
echo BASE-DONE
