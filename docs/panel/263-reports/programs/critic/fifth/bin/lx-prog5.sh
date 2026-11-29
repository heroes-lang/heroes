#!/bin/bash
# lx-prog5.sh <prog>...: inside c5, under nice -n 19, each /s/p/<prog>/<prog>.hero built by both sides' stage 2 at the
# four builds into /s/ox/<prog>/<prog>-<side>-<tag>.
set -u
export TMPDIR=/s/tmp-lx; mkdir -p $TMPDIR /s/ox
for p in "$@"; do mkdir -p /s/ox/$p
  for side in base lane; do nice -n 19 /s/bin/b4.sh /s/lx/$side/heroes-next /s/lx/$side/runtime /s/p/$p $p /s/ox/$p/$p-$side; done
done
echo LX-PROGRAMS-BUILT $(date +%T)
