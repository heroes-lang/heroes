#!/bin/sh
# Lane land262, fourth container run: the landing tree merged with main at de57f9129, the compiler built here from its
# seed and then from selfhost/, R1's table re-run (run262.sh) and the run form over family2.txt. Outputs under /s/linux4.
set -u
mkdir -p /w /s/linux4
cd /w
tar -C /src --exclude=./.git --exclude=./build --exclude=./heroes --exclude=./heroes-from-seed --exclude=./site/node_modules --exclude=./.claude/worktrees -cf - . | tar -xf -
export TMPDIR=/w/.tmp; mkdir -p $TMPDIR
{ clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-from-seed && ./heroes-from-seed build selfhost/main.hero -o heroes && ./heroes --version; date -u; } > /s/linux4/build.log 2>&1
rm -rf /w/ev && cp -R /s/ev /w/ev && find /w/ev -name build -type d -prune -exec rm -rf {} + ; find /w/ev -name 'bin-*' -o -name 'o-*' | head -0
sh /s/run262.sh /w/heroes /w/ev /s/linux4/r > /s/linux4/run262.log 2>&1
sh /s/runform.sh /w/heroes /s/family2.txt /s/linux4/rf > /s/linux4/runform.log 2>&1
echo LINUX4-DONE >> /s/linux4/build.log
