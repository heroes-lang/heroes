#!/bin/sh
# Lane land262: panel 262's R2(b), every program of R1's table re-run with one compiler, three runs per row,
# plain and --sanitize, each output classed. Portable to the Linux arm64 image's sh.
# sh run262.sh <compiler> <evidence root, the unpacked archive> <out dir>
# The compiler finds its runtime from the copy's root, so run it from the tree the compiler was built in.
set -u
C=$1; E=$2; O=$3
mkdir -p "$O"
BL=$E/docs/panel/262-briefs/blind/programs
PR=$E/docs/panel/262-briefs/ground/probe
CE=$E/docs/panel/262-reports/programs/compiler-engineer
CR=$E/docs/panel/262-reports/programs/critic
FP=$E/docs/panel/262-reports/programs/ffi-pragmatist
RES=$O/results.txt
: > "$RES"
uname -sm > "$O/env.txt"; "$C" --version >> "$O/env.txt"; date -u >> "$O/env.txt"

cls() { # the class of one output file
    f=$1
    e=$(tail -1 "$f" | sed 's/exit //')
    if grep -q 'ran as a signal handler: the system called it' "$f"; then a=DELIVERED
    elif grep -q 'naming a context that the code the signal interrupted was itself switching' "$f"; then a=SWITCH-STOP
    elif grep -q 'jumped off that stack, leaving the handler' "$f"; then a=PARKED
    elif grep -q 'had not been seen to end: either C called it' "$f"; then a=STANDING
    elif grep -q 'had switched to another context' "$f"; then a=SWITCHED
    elif grep -q 'jumped into stack frames the thread had already left' "$f"; then a=REENTERED
    elif grep -q 'onto a stack a context switch had entered' "$f"; then a=ONSTACK
    elif grep -q 'onto a stack `makecontext` was given' "$f"; then a=HELD
    elif grep -q 'jumped to a buffer this runtime holds no' "$f"; then a=UNFOLLOWED
    elif grep -q 'was called from inside a signal handler: C called it while handling' "$f"; then a=CALLED
    elif grep -q 'ran on a thread this program did not start' "$f"; then a=THREAD
    elif grep -q 'jumped out of the code it interrupted' "$f"; then a=JUMP258
    elif grep -q -e 'entered again before a call into it had finished' -e 'used this runtime' "$f"; then a=GUARD-D
    elif grep -q 'callbacks C called have not returned' "$f"; then a=ROOM
    elif grep -q 'stack exhausted' "$f"; then a=STACK
    elif grep -q 'AddressSanitizer: stack-overflow' "$f"; then a=ASAN-STACKOVERFLOW
    elif grep -q -e 'ERROR: AddressSanitizer' -e 'AddressSanitizer:DEADLYSIGNAL' "$f"; then a=ASAN
    elif [ "$e" = 0 ]; then a=RUN
    else a="EXIT$e"; fi
    if [ "$e" = 0 ] && grep -q -e 'WARNING: ASan' -e 'AddressSanitizer' -e 'runtime error:' "$f"; then a="$a+SANWARN"; fi
    echo "$a"
}

build() { # build <src> <name>: plain and --sanitize into $O/bin-<name>-{plain,sanitize}
    for mode in plain sanitize; do
        flag=; [ $mode = sanitize ] && flag=--sanitize
        b="$O/bin-$2-$mode"
        [ -x "$b" ] && continue
        "$C" build "$1" $flag -o "$b" > "$O/build-$2-$mode.txt" 2>&1 ||
            echo "$2 * $mode BUILD-FAILED $(tail -2 "$O/build-$2-$mode.txt" | tr '\n' '|' | cut -c1-200)" >> "$RES"
    done
}

row() { # row <name> <rowtag> <env assignments...>: three runs of each build, one result line per build
    n=$1; t=$2; shift 2
    for mode in plain sanitize; do
        b="$O/bin-$n-$mode"
        [ -x "$b" ] || continue
        cl=
        for i in 1 2 3; do
            o="$O/out-$n-$t-$mode-$i.txt"
            env "$@" timeout 60 "$b" > "$o" 2>&1
            echo "exit $?" >> "$o"
            cl="$cl $(cls "$o")"
        done
        echo "$n $t $mode$cl" >> "$RES"
    done
}

rate() { # rate <name> <runs>: WD_US over 17 delays, each run classed, the counts per build
    n=$1; N=$2
    for mode in plain sanitize; do
        b="$O/bin-$n-$mode"
        [ -x "$b" ] || continue
        i=0; : > "$O/rate-$n-$mode.txt"
        while [ $i -lt "$N" ]; do
            us=$(echo "300 700 1100 1500 2000 2600 3300 4100 5000 6200 7600 9000 11000 13500 16000 20000 25000" | tr ' ' '\n' | sed -n "$((i % 17 + 1))p")
            o="$O/out-$n-rate$i-$mode.txt"
            WD_US=$us timeout 60 "$b" > "$o" 2>&1
            echo "exit $?" >> "$o"
            echo "$us $(cls "$o")" >> "$O/rate-$n-$mode.txt"
            i=$((i + 1))
        done
        echo "$n rate$N $mode $(cut -d' ' -f2 "$O/rate-$n-$mode.txt" | sort | uniq -c | awk '{printf " %s:%s", $2, $1}')" >> "$RES"
    done
}

echo "start $(date +%H:%M:%S)" > "$O/progress.txt"
# The blind key: h1 to h13 (h13 as amended), n1 to n4
for n in h1 h2 h3 h4 h5 h6 h7 h8 h9 h10 h11 h12 h13 n1 n2 n3 n4; do build "$BL/$n.hero" "$n"; row "$n" - ; done
echo "key $(date +%H:%M:%S)" >> "$O/progress.txt"
# The ground's probes
for n in escape_carved escape_heap mj_carved; do build "$PR/$n.hero" "$n"; row "$n" - ; done
# The compiler-engineer's
for n in p4s p4x p4j fm_top fm_zero uw; do build "$CE/$n.hero" "$n"; row "$n" - ; done
build "$CE/p4d.hero" p4d; for pad in 0 1024 4096 5120 8192 65536; do row p4d "pad$pad" PAD=$pad; done
build "$CE/so.hero" so; for k in thread malloc mmap; do row so "$k" SO_KIND=$k; done
build "$CE/wide.hero" wide; for w in 7 8 9 21; do row wide "n$w" WIDE_N=$w; done
# The critic's
for n in same other watched; do build "$CR/$n.hero" "$n"; row "$n" - ; done
build "$CR/ck.hero" ck
for on in 0 1; do for how in 0 1; do for to in 0 1; do row ck "on${on}how${how}to${to}" CK_ON=$on CK_HOW=$how CK_TO=$to; done; done; done
echo "ce+critic $(date +%H:%M:%S)" >> "$O/progress.txt"
# The watchdogs, 34 runs per build
build "$CE/wd.hero" wd; rate wd 34
build "$CR/wdc.hero" wdc; rate wdc 34
build "$CR/wdr.hero" wdr; rate wdr 34
echo "watchdogs $(date +%H:%M:%S)" >> "$O/progress.txt"
# The ffi-pragmatist's: its own drivers, from its folder, into our out dir
( cd "$FP" && sh cells.sh "$C" "$O/fp" > "$O/fp-cells.txt" 2>&1 )
( cd "$FP" && sh sst-s.sh "$C" "$O/fp-sst-s" > "$O/fp-sst-s.txt" 2>&1 )
( cd "$FP" && sh gtc-run.sh "$C" "$O/fp-gtc" > "$O/fp-gtc.txt" 2>&1 )
for d in fp fp-sst-s fp-gtc; do
    for f in "$O/$d"/o-*.txt; do
        [ -f "$f" ] || continue
        # the drivers print `exit` on their summary line, not in the file; read it from the summary
        :
    done
done
echo "ffi $(date +%H:%M:%S)" >> "$O/progress.txt"
echo DONE >> "$O/progress.txt"
