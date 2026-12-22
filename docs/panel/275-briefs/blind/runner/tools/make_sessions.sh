#!/bin/bash
# Panel 275's blind seat (2026-12-21): makes the paid sessions' folders once the arms are final, and refuses to make
# over any that stand. Panel 274's tools/make_sessions.sh, its area and preflight moved to tools/make_area.sh and its
# arms to files (runner/arms/, tools/make_arm.sh):
# - THE PLAN is tools/plan.py's: every arm of runner/arms/ times every task of runner/tasks.txt times REPLICATES
#   (default 12), shuffled by random.Random(SEED) (default 2751), each folder named by eight hex digits from the same
#   generator, so no folder's name carries its arm, its task or its place;
# - EACH FOLDER is tools/make_folder.sh's: s/<folder>/ the top of an empty git repository of its own, holding exactly
#   brief.md, spec.md (its arm's), task.md and its task's other files;
# - key.txt (`<folder> <arm> <task> <replicate>`, the preflight's line first) and order.txt (the folders in run
#   order) stand in runner/, never under the area, and plan.txt records the seed, the replicates, each arm's sha256
#   and the Python that drew them.
# usage (from anywhere): [REPLICATES=12] [SEED=2751] bash tools/make_sessions.sh [--dry-run]
#   --dry-run   prints the plan and its size, and makes nothing
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
BRIEFS="$(cd "$RUNNER/../.." && pwd)"
AREA="$(cat "$RUNNER/area.txt")"
cd "$RUNNER"
REPLICATES="${REPLICATES:-12}"
SEED="${SEED:-2751}"
DRY=0
case "${1:-}" in
    "") ;;
    --dry-run) DRY=1 ;;
    *) echo "usage: [REPLICATES=12] [SEED=2751] bash tools/make_sessions.sh [--dry-run]: nothing made"; exit 2 ;;
esac
[[ "$REPLICATES" =~ ^[1-9][0-9]*$ ]] || { echo "REPLICATES=$REPLICATES is not a count: nothing made"; exit 2; }
[[ "$SEED" =~ ^[0-9]+$ ]] || { echo "SEED=$SEED is not a number: nothing made"; exit 2; }

PLAN=$(python3 -I tools/plan.py "$REPLICATES" "$SEED") || { echo "no plan (above): nothing made"; exit 2; }
N=$(echo "$PLAN" | grep -c .)
echo "seed $SEED, $REPLICATES sessions an arm and a task, $N sessions in all, one at a time"
for f in arms/*.spec.md; do
    echo "  arm $(basename "$f" .spec.md): sha256 $(shasum -a 256 "$f" | cut -c1-64)"
done
echo "$PLAN" | awk '{ c[$2 " " $3]++ } END { for (k in c) print "  " k ": " c[k] }' | sort
echo "  at panel 274's mean, 7.599924 USD over 32 sessions (its run.log), about $(python3 -I -c "import sys; print(round(int(sys.argv[1]) * 7.599924 / 32, 2))" "$N") USD; run.sh stops before a session once 45 USD is spent"
if [ "$DRY" = 1 ]; then
    echo "$PLAN"
    echo "--dry-run: nothing made"
    exit 0
fi

[ -d "$AREA/.git" ] || { echo "no area at $AREA (bash tools/make_area.sh makes it): nothing made"; exit 2; }
[ "$(cat key.txt)" = "preflight S task1 0" ] || { echo "key.txt holds more than the preflight's line: folders were made already; nothing made"; exit 2; }
for p in order.txt plan.txt key.txt.part order.txt.part; do
    [ ! -e "$p" ] || { echo "$p exists: nothing made"; exit 2; }
done
others=$(ls "$AREA/s" | grep -v -x preflight || true)
[ -z "$others" ] || { echo "s/ already holds folders beside the preflight's ($(echo "$others" | head -3 | tr '\n' ' ')...): nothing made"; exit 2; }
(cd "$BRIEFS" && shasum -a 256 -c "$RUNNER/inputs.sha256" > /dev/null) || { echo "a task file is not the bytes inputs.sha256 names: nothing made"; exit 2; }

cp key.txt key.txt.part
: > order.txt.part
while read -r label arm task rep <&3; do
    bash tools/make_folder.sh "$label" "$arm" "$task" < /dev/null
    echo "$label $arm $task $rep" >> key.txt.part
    echo "$label" >> order.txt.part
done 3<<< "$PLAN"
{
    echo "made $(date '+%Y-%m-%d %H:%M:%S %Z') by tools/make_sessions.sh"
    echo "seed $SEED"
    echo "replicates $REPLICATES"
    echo "sessions $N"
    echo "tasks $(awk '{ print $1 }' tasks.txt | tr '\n' ' ')"
    for f in arms/*.spec.md; do
        echo "arm $(basename "$f" .spec.md) sha256 $(shasum -a 256 "$f" | cut -c1-64)"
    done
    echo "drawn by $(python3 -I -c 'import sys; print(sys.version.split()[0])') (random.Random(seed).shuffle, then getrandbits(32) a name)"
} > plan.txt
mv key.txt.part key.txt
mv order.txt.part order.txt
echo "made $N session folders under $AREA/s/; key.txt, order.txt and plan.txt in runner/"
python3 -I tools/check_area.py | tail -n 5
