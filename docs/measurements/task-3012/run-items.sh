#!/bin/bash
# Task 3012's runs on one machine, from this folder: items 1 and 5 by item1/run1.sh,
# then items 3 and 7, each program built by the compiler `$1` at the four
# builds and run under `timeout 120`. Item 3 is held to its .expected; item
# 7's stdout is read, its words told here. Verdict lines to stdout; README.md
# beside this file says what each item asks and how to read its lines.
set -u
H=$1
T=$(pwd)
echo "start $(date -u +%H:%M:%S) UTC, $($H --version | tr '\n' ' ')"
(cd item1 && ./run1.sh $H)
# item 6's control: the same library built by clang with its frame records kept
(cd item1 && OUT=out-fp LIBFLAGS="-O2 -fno-omit-frame-pointer" ./run1.sh $H | sed 's/^/records-kept /')
(cd item5 && LIB=nf5 ../item1/run1.sh $H)
(cd item5 && LIB=nf5 OUT=out-libO0 LIBFLAGS="-O0 -fomit-frame-pointer" ../item1/run1.sh $H | sed 's/^/lib-O0 /')
for item in item3 item7; do
  cd $T/$item
  mkdir -p out
  for f in t3012-*.hero; do
    n=${f%.hero}
    for b in "-O0" "-O2" "--sanitize -O0" "--sanitize -O2"; do
      tag=$(echo "$b" | tr -d ' -')
      $H build $f $b -o out/$n.$tag > out/$n.$tag.build.txt 2>&1
      rc=$?
      if [ $rc != 0 ]; then echo "BUILD-FAILED $tag $n exit $rc"; continue; fi
      timeout 120 ./out/$n.$tag > out/$n.$tag.stdout 2> out/$n.$tag.stderr
      rc=$?
      if [ -f $n.expected ]; then
        v=right
        cmp -s $n.expected out/$n.$tag.stdout || v=WRONG-STDOUT
        [ $rc = 0 ] || v="$v EXIT-$rc"
        echo "$v $tag exit $rc $n"
      else
        echo "READ $tag exit $rc $n | $(tr '\n' '|' < out/$n.$tag.stdout) | $(head -c 300 out/$n.$tag.stderr | tr '\n' ' ')"
      fi
    done
  done
done
echo "end $(date -u +%H:%M:%S) UTC"
