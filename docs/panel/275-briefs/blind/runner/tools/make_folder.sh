#!/bin/bash
# Panel 275's blind seat (2026-12-21): makes ONE session's folder, s/<label>/, the top of an empty git repository of
# its own (.gitignore `*`, local user reader <reader@invalid>, no commit), holding exactly its task's files
# (runner/tasks.txt, copied from docs/panel/275-briefs/) and its arm's spec as spec.md (runner/arms/<arm>.spec.md),
# with its HOME (homes/<label>/), TMPDIR (tmps/<label>/) and outputs (out/<label>/) beside it in the area. Panel
# 274's make_one() of tools/make_sessions.sh, made a script of its own because tools/make_area.sh (the preflight's
# folder) and tools/make_sessions.sh (the paid folders) both call it. Refuses to make over anything that stands.
# usage: bash tools/make_folder.sh <label> <arm> <task>
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
BRIEFS="$(cd "$RUNNER/../.." && pwd)"
AREA="$(cat "$RUNNER/area.txt")"
[ $# = 3 ] || { echo "usage: bash tools/make_folder.sh <label> <arm> <task>: nothing made"; exit 2; }
label=$1
arm=$2
task=$3
[ -d "$AREA/.git" ] || { echo "no area at $AREA (bash tools/make_area.sh makes it): nothing made"; exit 2; }
for k in s homes tmps out; do
    [ ! -e "$AREA/$k/$label" ] || { echo "$AREA/$k/$label exists: nothing made"; exit 2; }
done
line=$(awk -v t="$task" '$1 == t' "$RUNNER/tasks.txt")
[ -n "$line" ] || { echo "task $task is not in tasks.txt: nothing made"; exit 2; }
[ -s "$RUNNER/arms/$arm.spec.md" ] || { echo "arm $arm has no arms/$arm.spec.md: nothing made"; exit 2; }

d="$AREA/s/$label"
mkdir -p "$d" "$AREA/homes/$label" "$AREA/tmps/$label" "$AREA/out/$label"
git init -q "$d"
git -C "$d" config user.name reader
git -C "$d" config user.email reader@invalid
printf '*\n' > "$d/.gitignore"
for pair in $(echo "$line" | cut -d' ' -f2-); do
    dest=${pair%%=*}
    src=${pair#*=}
    [ "$dest" != spec.md ] || { echo "tasks.txt gives $task a spec.md; the arm gives it: stopped"; exit 2; }
    cp "$BRIEFS/$src" "$d/$dest"
done
cp "$RUNNER/arms/$arm.spec.md" "$d/spec.md"
