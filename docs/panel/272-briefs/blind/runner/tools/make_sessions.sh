#!/bin/bash
# Makes panel 272's blind sessions (prepared 2026-12-11): panel 270's make_sessions.sh (itself panel 266's), changed
# for one sitting of two tasks of two variants each. Each session's folder, s/<label>/, is THE TOP OF AN EMPTY GIT
# REPOSITORY OF ITS OWN (git init, a .gitignore of `*`, local user `reader` <reader@invalid>, no commit), holding only
# brief.md, task.md, spec.md and the task's inputs under their reader-facing names. Each session has its own HOME
# (homes/<label>/) and TMPDIR (tmps/<label>/); its run.json and run.err go to out/<label>/, outside the folder it reads.
# The sixteen sessions (task 1 A x4, B x4; task 2 A x4, B x4) are shuffled once by the system's random source, then
# labelled r01..r16 in that order; key.txt alone says which is which, and is never in s/. The preflight's folder holds
# task 2 A's inputs, which stand whole when the area is made; task 1 B's two inputs are PENDING-FILL until
# tools/fill.sh writes them (the built route's output), and check_area.py says so.
#   task 1: brief.md, task.md (task1-<V>.md), spec.md (spec-A.md), printers.hero, build-output.txt (build-output-<V>.txt)
#   task 2: brief.md, task.md (task2.md), spec.md (spec-<V>.md), clock.hero, printers.hero
# usage (from runner/): bash tools/make_sessions.sh
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
AREA="$(dirname "$RUNNER")"
IN="$AREA/inputs"
cd "$AREA"
for p in s homes tmps out "$RUNNER/key.txt" "$RUNNER/order.txt"; do
    [ ! -e "$p" ] || { echo "$p exists: nothing made"; exit 2; }
done
mkdir -p s homes tmps out
make_one() { # $1 label, $2 task (1|2), $3 variant (A|B)
    local d="$AREA/s/$1"
    mkdir -p "$d" "$AREA/homes/$1" "$AREA/tmps/$1" "$AREA/out/$1"
    git init -q "$d"
    git -C "$d" config user.name reader
    git -C "$d" config user.email reader@invalid
    printf '*\n' > "$d/.gitignore"
    cp "$IN/brief.md" "$d/brief.md"
    cp "$IN/printers.hero" "$d/printers.hero"
    if [ "$2" = 1 ]; then
        cp "$IN/task1-$3.md" "$d/task.md"
        cp "$IN/spec-A.md" "$d/spec.md"
        cp "$IN/build-output-$3.txt" "$d/build-output.txt"
    else
        cp "$IN/task2.md" "$d/task.md"
        cp "$IN/spec-$3.md" "$d/spec.md"
        cp "$IN/clock.hero" "$d/clock.hero"
    fi
}
make_one preflight 2 A
python3 -I -c '
import random
s = ["1-A"] * 4 + ["1-B"] * 4 + ["2-A"] * 4 + ["2-B"] * 4
random.SystemRandom().shuffle(s)
print("\n".join(s))' > "$RUNNER/shuffled.txt"
: > "$RUNNER/key.txt"
: > "$RUNNER/order.txt"
n=0
while read -r tv; do
    n=$((n + 1))
    label=$(printf 'r%02d' "$n")
    make_one "$label" "${tv%-*}" "${tv#*-}"
    echo "$label $tv" >> "$RUNNER/key.txt"
    echo "$label" >> "$RUNNER/order.txt"
done < "$RUNNER/shuffled.txt"
rm "$RUNNER/shuffled.txt"
echo "made s/preflight and $n session folders; key.txt and order.txt in runner/"
