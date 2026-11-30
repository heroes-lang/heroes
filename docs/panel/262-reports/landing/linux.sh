#!/bin/sh
# Lane land262 inside heroes-linux-arm64 (container l262): the lane's tree copied from /src (read-only), the
# compiler built from its seed and then from selfhost/, R1's table re-run (run262.sh) and the `run` form narrowed
# to the handler family (runform.sh). Outputs under /s/linux.
set -u
mkdir -p /w /s/linux
cd /w
tar -C /src --exclude=./.git --exclude=./build --exclude=./heroes --exclude=./heroes-from-seed --exclude=./heroes-stage3 --exclude=./.claude/worktrees -cf - . | tar -xf -
{
  date -u
  clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-from-seed && echo seed-ok
  ./heroes-from-seed build selfhost/main.hero -o heroes && echo stage2-ok
  ./heroes --version
  date -u
} > /s/linux/build.log 2>&1
export TMPDIR=/w/.tmp; mkdir -p $TMPDIR
rm -rf /w/ev && cp -R /s/ev /w/ev && find /w/ev -name build -type d -prune -exec rm -rf {} + ; sh /s/run262.sh /w/heroes /w/ev /s/linux/r > /s/linux/run262.log 2>&1
sh /s/runform.sh /w/heroes /s/family.txt /s/linux/rf > /s/linux/runform.log 2>&1
echo LINUX-DONE >> /s/linux/build.log
