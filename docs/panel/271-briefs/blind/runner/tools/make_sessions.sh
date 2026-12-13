#!/bin/bash
# Makes panel 271's blind sessions (M-homed-issues, 2026-12-11): panel 270's make_sessions.sh (itself panel 266's),
# changed for three tasks, seven arms and a package folder in task 1. Each session's folder, s/<label>/, is THE TOP OF
# AN EMPTY GIT REPOSITORY OF ITS OWN (git init, a .gitignore of `*`, local user `reader` <reader@invalid>, no commit),
# holding only brief.md, task.md, spec.md and the task's inputs under their reader-facing names. Each session has its
# own HOME (homes/<label>/) and TMPDIR (tmps/<label>/); its run.json and run.err go to out/<label>/, outside the
# folder it reads.
# The 28 sessions (task 1 A x4, B x4, C x4; task 2 A x5, B x5; task 3 A x3, B x3) are shuffled once by the system's
# random source, then labelled r01..r28 in that order; key.txt alone says which is which, and is never in s/. The
# preflight's folder holds task 3 A's inputs.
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
spec_of() { # $1 task, $2 arm: the variant's file, the spec as it stands where the arm adds nothing
    case "$1-$2" in
        1-B | 1-C | 2-B | 3-B) echo "$IN/spec-$1$2.md" ;;
        *) echo "$IN/spec-now.md" ;;
    esac
}
make_one() { # $1 label, $2 task (1|2|3), $3 arm (A|B|C)
    local d="$AREA/s/$1"
    mkdir -p "$d" "$AREA/homes/$1" "$AREA/tmps/$1" "$AREA/out/$1"
    git init -q "$d"
    git -C "$d" config user.name reader
    git -C "$d" config user.email reader@invalid
    printf '*\n' > "$d/.gitignore"
    cp "$IN/brief.md" "$d/brief.md"
    cp "$IN/task$2.md" "$d/task.md"
    cp "$(spec_of "$2" "$3")" "$d/spec.md"
    case "$2" in
        1)
            cp "$IN/t1/u1.hero" "$IN/t1/u2.hero" "$IN/t1/u3.hero" "$IN/t1/heroes.toml" "$d/"
            mkdir -p "$d/slots"
            cp "$IN/t1/slot.h" "$d/slots/slot.h"
            if [ "$3" = C ]; then cp "$IN/t1/slot-C.hero.txt" "$d/slots/slot.hero"; else cp "$IN/t1/slot-A.hero" "$d/slots/slot.hero"; fi
            ;;
        2) cp "$IN/t2/c1.hero" "$IN/t2/c2.hero" "$IN/t2/c3.hero" "$IN/t2/park.h" "$IN/t2/park64.h" "$d/" ;;
        3) cp "$IN/t3/main.hero" "$IN/t3/heroes.toml" "$IN/t3/kbd.hero" "$IN/t3/keys.h" "$d/" ;;
    esac
}
make_one preflight 3 A
python3 -I -c '
import random
s = ["1-A"] * 4 + ["1-B"] * 4 + ["1-C"] * 4 + ["2-A"] * 5 + ["2-B"] * 5 + ["3-A"] * 3 + ["3-B"] * 3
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
