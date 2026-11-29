#!/bin/bash
# lx-build5.sh: inside c5, under nice -n 19, the seed's compiler and stage 2 of /s/lx/lane (aa97c6b3b) then /s/lx/base (main 798281fc8).
set -u
export TMPDIR=/s/tmp-lx; mkdir -p $TMPDIR
for t in lane base; do
  cd /s/lx/$t || exit 2
  echo "== $t seed $(date +%T)"; ( time nice -n 19 clang -I runtime seed/heroes.c runtime/runtime.c -o heroes ) 2>&1 | tail -3
  echo "== $t stage 2 $(date +%T)"; ( time nice -n 19 ./heroes build selfhost/main.hero -o heroes-next ) 2>&1 | tail -4
  ./heroes-next --version
done
echo LX-BUILT $(date +%T)
