#!/bin/bash
# Makes the area of panel 278's blind run and its session folders, or, with `--again`, brings the texts of an area
# where no paid session has run up to blind/ (brief.md, task.md, variant_y.py), the draw left as it is.
# The area is the top of an empty git repository of its own, and so is each s/<label>/; homes/<label>/, tmps/<label>/
# and out/<label>/ stand beside it. The draw of the arms, eight and eight, is made from the system's own randomness and
# written in the area's key.txt and nowhere else: no seed exists, and nothing printed here names an arm.
# usage: bash tools/make_sessions.sh [--again]
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
BRIEFS="$(cd "$RUNNER/../.." && pwd)"
ROOT="$(dirname "$(git -C "$RUNNER" rev-parse --path-format=absolute --git-common-dir)")"
AREA="$ROOT/$(cat "$RUNNER/area.txt")"
SPEC_AT=5a4cda5f1

repo() {
    mkdir -p "$1"
    git init -q "$1"
    git -C "$1" config user.name reader
    git -C "$1" config user.email reader@invalid
    printf '*\n' > "$1/.gitignore"
}
if [ "${1:-}" = --again ]; then
    [ -f "$AREA/key.txt" ] || { echo "no area to bring up to date: nothing made"; exit 2; }
    for f in "$AREA"/out/r*/run.json; do
        [ ! -e "$f" ] || { echo "a paid session has run: its texts are what it read, nothing made"; exit 2; }
    done
elif [ $# -gt 0 ]; then
    echo "usage: bash tools/make_sessions.sh [--again]"
    exit 2
else
    case "$AREA" in "$ROOT"/.claude/worktrees/?*) ;; *) echo "the area is not under .claude/worktrees/: nothing made"; exit 2 ;; esac
    [ ! -e "$AREA" ] || { echo "the area stands already: nothing made"; exit 2; }
    repo "$AREA"
    mkdir -p "$AREA/inputs" "$AREA/s" "$AREA/homes" "$AREA/tmps" "$AREA/out"
    python3 -I - "$AREA" <<'PY'
import os, random, sys
arms = ['X'] * 8 + ['Y'] * 8
random.SystemRandom().shuffle(arms)
labels = ['r%02d' % (i + 1) for i in range(16)]
open(os.path.join(sys.argv[1], 'key.txt'), 'w').write('preflight X\n' + ''.join(f'{l} {a}\n' for l, a in zip(labels, arms)))
open(os.path.join(sys.argv[1], 'order.txt'), 'w').write('\n'.join(labels) + '\n')
PY
fi
git -C "$RUNNER" show "$SPEC_AT:spec/heroes-spec.md" > "$AREA/inputs/spec.md"
[ "$(shasum -a 256 < "$AREA/inputs/spec.md" | cut -c1-64)" = "$(cut -c1-64 "$RUNNER/spec-X.sha256")" ] || { echo "the specification at $SPEC_AT is not spec-X.sha256's"; exit 2; }
python3 -I "$BRIEFS/blind/variant_y.py" "$AREA/inputs/spec.md" "$AREA/inputs/spec-Y.md"
while read -r label arm; do
    d="$AREA/s/$label"
    [ -d "$d" ] || repo "$d"
    mkdir -p "$AREA/homes/$label" "$AREA/tmps/$label" "$AREA/out/$label"
    for pair in $(awk -v a="$arm" '$1 == a { $1 = ""; print }' "$RUNNER/arms.txt"); do
        case "${pair#*=}" in
            inputs/*) cp "$AREA/${pair#*=}" "$d/${pair%%=*}" ;;
            *) cp "$BRIEFS/${pair#*=}" "$d/${pair%%=*}" ;;
        esac
    done
done < "$AREA/key.txt"
echo "the area holds $(ls "$AREA/s" | wc -l | tr -d ' ') session folders; the draw is in its key.txt"
