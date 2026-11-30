#!/bin/sh
# Lane land262, third container run: the landing tree merged with main at f9f42fcc4, the compiler built here from its
# seed and then from selfhost/, R1's table re-run (run262.sh) and the run form over family2.txt. Outputs under /s/linux3.
set -u
mkdir -p /w /s/linux3
cd /w
tar -C /src --exclude=./.git --exclude=./build --exclude=./heroes --exclude=./heroes-from-seed --exclude=./site/node_modules --exclude=./.claude/worktrees -cf - . | tar -xf -
export TMPDIR=/w/.tmp; mkdir -p $TMPDIR
{ clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-from-seed && ./heroes-from-seed build selfhost/main.hero -o heroes && ./heroes --version; date -u; } > /s/linux3/build.log 2>&1
rm -rf /w/ev && cp -R /s/ev /w/ev && find /w/ev -name build -type d -prune -exec rm -rf {} + ; find /w/ev -name 'bin-*' -o -name 'o-*' | head -0
sh /s/run262.sh /w/heroes /w/ev /s/linux3/r > /s/linux3/run262.log 2>&1
sh /s/runform.sh /w/heroes /s/family2.txt /s/linux3/rf > /s/linux3/runform.log 2>&1
echo LINUX3-DONE >> /s/linux3/build.log
