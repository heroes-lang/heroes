#!/bin/bash
# Task 3012, items 1 and 5, from the item's folder: lib$LIB.a (default nf3012) built apart by the C
# compiler `$CC` (default clang) with `$LIBFLAGS` (default -O2
# -fomit-frame-pointer; item 6: gcc with -fno-omit-frame-pointer), then each
# program of names.txt built by the compiler `$1` at the four builds and run
# under `timeout 120`, its stdout held to the case's lines and its `!panic:`
# line to the first `panic:` line of its stderr. Verdict lines to stdout;
# each run's output under $OUT (default out/).
set -u
H=$1
CC=${CC:-clang}
LIB=${LIB:-nf3012}
LIBFLAGS=${LIBFLAGS:--O2 -fomit-frame-pointer}
OUT=${OUT:-out}
D=$(pwd)
mkdir -p $OUT/lib
$CC -std=gnu11 $LIBFLAGS -Wno-deprecated-declarations -c $LIB.c -o $OUT/lib/$LIB.o && ${AR:-ar} rcs $OUT/lib/lib$LIB.a $OUT/lib/$LIB.o
echo "library $? by $($CC --version | head -1), $LIBFLAGS"
for b in "-O0" "-O2" "--sanitize -O0" "--sanitize -O2"; do
  tag=$(echo "$b" | tr -d ' -')
  while read -r n; do
    exe=$OUT/$n.$tag
    $H build $n.hero $b --library $D/$OUT/lib -o $exe > $OUT/$n.$tag.build.txt 2>&1
    rc=$?
    if [ $rc != 0 ]; then echo "BUILD-FAILED $tag $n exit $rc"; continue; fi
    timeout 120 ./$exe > $OUT/$n.$tag.stdout 2> $OUT/$n.$tag.stderr
    rc=$?
    if [ ! -f $n.expected ]; then
      echo "READ $tag exit $rc $n | $(tr '\n' '|' < $OUT/$n.$tag.stdout) | $(head -c 300 $OUT/$n.$tag.stderr | tr '\n' ' ')"
      continue
    fi
    grep -v '^!' $n.expected > $OUT/$n.want
    want_panic=$(grep '^!panic: ' $n.expected | sed 's/^!panic: //')
    got_panic=$(grep -m1 '^panic: ' $OUT/$n.$tag.stderr | sed 's/^panic: //')
    v=right
    cmp -s $OUT/$n.want $OUT/$n.$tag.stdout || v=WRONG-STDOUT
    if [ -n "$want_panic" ]; then
      [ "$got_panic" = "$want_panic" ] || v="$v WRONG-PANIC"
    else
      [ $rc = 0 ] || v="$v EXIT-$rc"
    fi
    echo "$v $tag exit $rc $n"
  done < names.txt
done
