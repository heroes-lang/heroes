#!/bin/sh
# Task 3004's Linux arm64 counts, run inside heroes-linux-arm64 with the lane's
# tree at /w (read-only) and the lane's scratch at /s. Each tree is copied to
# /tmp and built in three stages there, so nothing is written in the lane.
# Usage: linux3004.sh <tree name> <compiler folder> <recover: yes|no>
# The lane scratch held the program, the header and mcount.py under /s/wcost,
# and /s/recover3004.py, which made in the copy the one edit task 3004's
# commit makes in runtime/parts/cbstack.c (hero_cb_give always_inline).
set -u
name=$1
cdir=$2
recover=$3
out=/s/wcost/linux/$name
mkdir -p $out
t=/tmp/$name
rm -rf $t && mkdir -p $t
if [ "$name" = base991 ]; then
    cp -R /s/base991/seed /s/base991/runtime /s/base991/selfhost /s/base991/vendor $t/
else
    cp -R /w/seed /w/runtime /w/compiler /w/vendor $t/
fi
cd $t
export TMPDIR=/tmp
{
    date
    clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-s1 || exit 1
    ./heroes-s1 build $cdir/main.hero -o heroes-s2 || exit 1
    ./heroes-s2 build $cdir/main.hero -o heroes-s3 || exit 1
    ./heroes-s3 --version
    date
} > $out/build.log 2>&1
count() {
    tag=$1
    cp /s/wcost/wcost.h /s/wcost/wcost.hero /s/wcost/wcost2.h /s/wcost/wcost2.hero $t/
    ./heroes-s3 build wcost.hero -O2 -o wcost-$tag > $out/wcost-$tag-build.txt 2>&1 || return 1
    for i in 1 2 3; do
        lldb --batch -o "command script import /s/wcost/mcount.py" -o "mcount" ./wcost-$tag 2>&1 | grep -E '^(pair|per|no |launch)' > $out/wcost-$tag-run$i.txt
    done
    lldb --batch -o "command script import /s/wcost/mcount.py" -o "mcount by" ./wcost-$tag 2>&1 | grep -E '^(pair|per|  )' > $out/wcost-$tag-by.txt
    if [ "$name" != base991 ]; then
        ./heroes-s3 build wcost2.hero -O2 -o wcost2-$tag > $out/wcost2-$tag-build.txt 2>&1 || return 1
        for i in 1 2 3; do
            lldb --batch -o "command script import /s/wcost/mcount.py" -o "mcount" ./wcost2-$tag 2>&1 | grep -E '^(pair|per|no |launch)' > $out/wcost2-$tag-run$i.txt
        done
        lldb --batch -o "command script import /s/wcost/mcount.py" -o "mcount by" ./wcost2-$tag 2>&1 | grep -E '^(pair|per|  )' > $out/wcost2-$tag-by.txt
    fi
}
count before
if [ "$recover" = yes ]; then
    python3 /s/recover3004.py $t > $out/recover.txt 2>&1
    count after
fi
date >> $out/build.log
