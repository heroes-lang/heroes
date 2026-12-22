#!/bin/bash
# Panel 275's blind seat (2026-12-21): makes the area and the free preflight's folder, before any arm but S is known.
# Panel 274's tools/make_sessions.sh made the area, its inputs and every folder in one go; this sitting's arms are
# decided after the seats report, so the area and the preflight come first (this script) and the paid folders later
# (tools/make_sessions.sh). Refuses to make over anything that stands.
# - THE AREA, the path runner/area.txt holds, under .claude/worktrees/, is the top of an empty git repository of its
#   own (git init, a .gitignore of `*`, local user `reader` <reader@invalid>, no commit), as the panel skill's step 2
#   amended 2026-11-19 asks; its .git also keeps .claude/hooks/sweep.py's folder rule from removing it (panel 274's
#   critic, F26). It is no git worktree.
# - THE TASK FILES, every source runner/tasks.txt names under docs/panel/275-briefs/, must be tracked and unchanged
#   at the lane's HEAD (frozen by e1944ba9f), and their sha256 are written to runner/inputs.sha256, which
#   tools/check_area.py holds them to before any session.
# - THE PREFLIGHT'S FOLDER, s/preflight/, holds arm S and task1's files, as panel 274's held arm S-X's; key.txt's
#   first line, `preflight S task1 0`, says so.
# usage (from anywhere): bash tools/make_area.sh
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
BRIEFS="$(cd "$RUNNER/../.." && pwd)"
AREA="$(cat "$RUNNER/area.txt")"
REPO=/Users/joseph/Temp/heroes/heroes-lang

for p in "$AREA" "$RUNNER/key.txt" "$RUNNER/order.txt" "$RUNNER/inputs.sha256"; do
    [ ! -e "$p" ] || { echo "$p exists: nothing made"; exit 2; }
done
case "$AREA" in
    "$REPO"/.claude/worktrees/*) ;;
    *) echo "the area $AREA is not under $REPO/.claude/worktrees/: nothing made"; exit 2 ;;
esac
[ -s "$RUNNER/arms/S.spec.md" ] && [ -s "$RUNNER/arms/S.source" ] || { echo "arm S is not made (bash tools/make_arm.sh S): nothing made"; exit 2; }
[ "$(sed -n 's/^sha256 //p' "$RUNNER/arms/S.source")" = "$(shasum -a 256 "$RUNNER/arms/S.spec.md" | cut -c1-64)" ] ||
    { echo "arms/S.spec.md is not the bytes arms/S.source names: nothing made"; exit 2; }

# The task files: tracked, and unchanged at the lane's HEAD.
srcs=$(awk '{ for (i = 2; i <= NF; i++) { sub(/^[^=]*=/, "", $i); print $i } }' "$RUNNER/tasks.txt" | sort -u)
[ -n "$srcs" ] || { echo "tasks.txt names no file: nothing made"; exit 2; }
for s in $srcs; do
    git -C "$BRIEFS" ls-files --error-unmatch -- "$s" > /dev/null 2>&1 || { echo "$s is not tracked in the lane: nothing made"; exit 2; }
    git -C "$BRIEFS" diff --quiet HEAD -- "$s" || { echo "$s differs from the lane's HEAD: nothing made"; exit 2; }
done
: > "$RUNNER/inputs.sha256.part"
for s in $srcs; do
    (cd "$BRIEFS" && shasum -a 256 "$s") >> "$RUNNER/inputs.sha256.part"
done
mv "$RUNNER/inputs.sha256.part" "$RUNNER/inputs.sha256"

# The area: the top of an empty git repository of its own.
mkdir -p "$AREA"
git init -q "$AREA"
git -C "$AREA" config user.name reader
git -C "$AREA" config user.email reader@invalid
printf '*\n' > "$AREA/.gitignore"
mkdir -p "$AREA/s" "$AREA/homes" "$AREA/tmps" "$AREA/out"

bash "$RUNNER/tools/make_folder.sh" preflight S task1
echo "preflight S task1 0" > "$RUNNER/key.txt"
echo "made the area $AREA and s/preflight (arm S, task1); key.txt and inputs.sha256 in runner/"
