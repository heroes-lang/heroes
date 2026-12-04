#!/bin/bash
# Makes the blind seat's session folders for panels 266 and 267, and refuses to run over any that stand.
# Each session's folder, s/<label>/, is THE TOP OF AN EMPTY GIT REPOSITORY OF ITS OWN (git init, a .gitignore of `*`,
# local user `reader` <reader@invalid>, no commit), holding only brief.md, task.md, spec.md and the task's inputs.
# Each session has its own HOME (homes/<label>/) and TMPDIR (tmps/<label>/), and its run.json, run.err and tries go
# to out/<label>/, outside the folder it reads. The preflight's folder holds panel 266's inputs.
# The labels k01..k10 alternate the sittings, 266 first; key.txt alone says which is which, and is never in s/.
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
make_one() { # $1 label, $2 sitting
    local d="$AREA/s/$1"
    mkdir -p "$d" "$AREA/homes/$1" "$AREA/tmps/$1" "$AREA/out/$1"
    git init -q "$d"
    git -C "$d" config user.name reader
    git -C "$d" config user.email reader@invalid
    printf '*\n' > "$d/.gitignore"
    cp "$RUNNER/briefs/brief-$2.md" "$d/brief.md"
    cp "$RUNNER/briefs/task-$2.md" "$d/task.md"
    cp "$IN/spec.md" "$d/spec.md"
    if [ "$2" = 266 ]; then
        cp "$IN/clock.hero" "$IN/build-output.txt" "$d/"
    else
        cp "$IN/args.hero" "$IN/help.txt" "$d/"
    fi
}
make_one preflight 266
: > "$RUNNER/key.txt"
: > "$RUNNER/order.txt"
n=0
for i in 1 2 3 4 5; do
    for p in 266 267; do
        n=$((n + 1))
        label=$(printf 'k%02d' "$n")
        make_one "$label" "$p"
        echo "$label $p-$i" >> "$RUNNER/key.txt"
        echo "$label" >> "$RUNNER/order.txt"
    done
done
echo "made s/preflight and $n session folders; key.txt and order.txt in runner/"
