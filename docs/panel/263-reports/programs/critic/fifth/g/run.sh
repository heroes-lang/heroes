#!/bin/bash
# Inside the emulated amd64 container: lane bpp-win's g.c (D) at -O0 and -O2, n 1,000 and 100,000, three runs each;
# then gw.c, the guard's first write by a push, a mov below the stack pointer, and a call, at both levels.
uname -m
for l in O0 O2; do for n in 1000 100000; do for i in 1 2 3; do out=$(timeout 30 /s/g/g-$l $n 2>&1); echo "g $l n $n: exit $? | $out"; done; done; done
for l in O0 O2; do for m in 0 1 2; do out=$(timeout 30 /s/g/gw-$l $m 2>&1); echo "gw $l mode $m: exit $? | $out"; done; done
