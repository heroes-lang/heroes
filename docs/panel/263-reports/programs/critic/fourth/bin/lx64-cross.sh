#!/bin/bash
# lx64-cross.sh: inside c4, each program emitted by each side's stage 2 built in the image (--emit-c), then compiled
# for x86_64-linux-gnu against the sysroot copied from lane bpp-x64's (an amd64 image's, nothing pulled) with that
# side's runtime, at -O0 and -O2, with the compiler's own words for Linux (lane bpp-x64's lx-cross.sh list).
set -u
export TMPDIR=/s/tmp-lx; mkdir -p $TMPDIR /s/x64
SR=/s/sysroot
F=(-std=gnu11 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -Wall -Werror=return-type -Werror=uninitialized
   -Werror=format -Werror=conditional-uninitialized -fno-strict-aliasing -fno-delete-null-pointer-checks
   -fsigned-char -fno-optimize-sibling-calls -Wno-infinite-recursion -fstack-clash-protection -fno-omit-frame-pointer)
for side in base lane; do
  C=/s/lx/$side/heroes-next; R=/s/lx/$side/runtime
  for lvl in O0 O2; do dbg=-g; [ $lvl = O2 ] && dbg=-gline-tables-only
    clang --target=x86_64-linux-gnu --sysroot=$SR "${F[@]}" -$lvl $dbg -c -I $R $R/runtime.c -o /s/x64/rt-$side-$lvl.o > /s/x64/rt-$side-$lvl.txt 2>&1 || { echo "runtime $side $lvl FAILED"; head -5 /s/x64/rt-$side-$lvl.txt; }
  done
  for spec in ${PROGS:-alt:alt csh:csh cshv:cshv xr:xr xr2:xr2 td:td uwx:uwx held:held wide:wide canary:canary4 canary:canary6 helper:helper dshape:dshape hm:hm hj:hj}; do
    d=${spec%%:*}; p=${spec#*:}
    ( cd /s/p/$d && HEROES_RUNTIME=$R $C build $p.hero --emit-c > /s/x64/$p-$side.c 2> /s/x64/$p-$side.emit.txt ) || { echo "emit $p $side failed"; head -3 /s/x64/$p-$side.emit.txt; continue; }
    X=(); grep -q "a C jump's unwind collects this unit's frames" /s/x64/$p-$side.c && X=(-fexceptions)
    for lvl in O0 O2; do dbg=-g; [ $lvl = O2 ] && dbg=-gline-tables-only
      clang --target=x86_64-linux-gnu --sysroot=$SR -fuse-ld=lld "${F[@]}" ${X[@]+"${X[@]}"} -$lvl $dbg -I $R -I /s/p/$d \
        /s/x64/$p-$side.c /s/x64/rt-$side-$lvl.o -rdynamic -lm -lpthread -ldl -o /s/x64/$p-$side-$lvl > /s/x64/$p-$side-$lvl.txt 2>&1 || { echo "build $p $side $lvl failed"; grep -m3 error /s/x64/$p-$side-$lvl.txt; }
    done
  done
done
file /s/x64/alt-lane-O2 2>/dev/null | head -1
echo X64-BUILT $(date +%T)
