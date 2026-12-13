#!/bin/bash
# Panel 272's blind area (prepared 2026-12-11): writes an input that was PENDING-FILL when the area was made, into
# inputs/ and into every session folder whose task and variant read it, before any of those sessions has run.
#
#   bash tools/fill.sh check-B <stderr-file> <exit-status>
#       task 1 B: the built route's `heroes build printers.hero -o printers`, run from a folder holding `runtime/` (a
#       copy whose platform/hero_printing.c is cut at 65,536 bytes, `head -c 65536`) and the area's printers.hero,
#       with HEROES_RUNTIME=runtime, as variant A's output was made: its stderr verbatim becomes build-output-B.txt,
#       and task1-B.md becomes task1-A.md with that exit status in place of 2.
#   bash tools/fill.sh spec-B <spec-file>
#       task 2 B: the specification with the sentence the sitting prices, if the spec-warden words it otherwise than
#       the prepared candidate.
#
# Refuses: a session of that variant already run (out/<label>/run.json); a file naming the machine or the project
# (a home folder, `.claude`, `worktree`, `panel`); an empty file. Logs each file's sha256 to fill.log, then runs
# tools/check_area.py. usage (from runner/).
set -u
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
AREA="$(dirname "$RUNNER")"
IN="$AREA/inputs"
cd "$RUNNER" || exit 2
what=${1:-}
src=${2:-}
[ -s "$src" ] || { echo "usage: fill.sh check-B <stderr-file> <status> | spec-B <spec-file>; $src is missing or empty"; exit 2; }
if grep -n -E '/Users/|/home/|\.claude|worktree|panel' "$src" | head -3 | grep -q .; then
    echo "$src names the machine or the project (shown above): nothing filled"
    grep -n -E '/Users/|/home/|\.claude|worktree|panel' "$src" | head -3
    exit 2
fi
case "$what" in
    check-B) tv=1-B ;;
    spec-B) tv=2-B ;;
    *) echo "fill.sh: check-B or spec-B"; exit 2 ;;
esac
labels=$(awk -v tv="$tv" '$2 == tv { print $1 }' key.txt)
[ -n "$labels" ] || { echo "key.txt names no session of $tv: make the sessions first"; exit 2; }
for l in $labels; do
    [ ! -f "$AREA/out/$l/run.json" ] || { echo "$l ($tv) has already run: nothing filled"; exit 2; }
done
if [ "$what" = check-B ]; then
    status=${3:-}
    case "$status" in ''|*[!0-9]*) echo "check-B needs the build's exit status, a number"; exit 2 ;; esac
    cp "$src" "$IN/build-output-B.txt"
    python3 -I - "$IN/task1-A.md" "$IN/task1-B.md" "$status" <<'PY'
import sys
a = open(sys.argv[1]).read()
old = "and exited with status 2. No file `printers` was written."
assert a.count(old) == 1
open(sys.argv[2], 'w').write(a.replace(old, f"and exited with status {sys.argv[3]}. No file `printers` was written."))
PY
    for l in $labels; do
        cp "$IN/build-output-B.txt" "$AREA/s/$l/build-output.txt"
        cp "$IN/task1-B.md" "$AREA/s/$l/task.md"
    done
    echo "$(date '+%Y-%m-%d %H:%M:%S') check-B from $src, status $status: build-output-B.txt $(shasum -a 256 "$IN/build-output-B.txt" | cut -c1-64), task1-B.md $(shasum -a 256 "$IN/task1-B.md" | cut -c1-64), into $(echo $labels)" | tee -a "$RUNNER/fill.log"
else
    cp "$src" "$IN/spec-B.md"
    for l in $labels; do
        cp "$IN/spec-B.md" "$AREA/s/$l/spec.md"
    done
    echo "$(date '+%Y-%m-%d %H:%M:%S') spec-B from $src: spec-B.md $(shasum -a 256 "$IN/spec-B.md" | cut -c1-64), into $(echo $labels)" | tee -a "$RUNNER/fill.log"
fi
python3 -I tools/check_area.py | tail -n 5
