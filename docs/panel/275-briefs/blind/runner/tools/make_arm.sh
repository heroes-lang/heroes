#!/bin/bash
# Panel 275's blind seat (2026-12-21): makes one arm, the file runner/arms/<arm>.spec.md that every session of that
# arm reads as its spec.md, beside its provenance, runner/arms/<arm>.source. New for this sitting: panel 274's arms
# were made inside tools/make_sessions.sh; here they are files the coordinator adds once the seats have reported
# (docs/panel/275-briefs/llm-ergonomist.md, section The arms), so every file in arms/ named <arm>.spec.md IS an arm that
# runs, and nothing else is.
#
#   bash tools/make_arm.sh S                       arm S: spec/heroes-spec.md at be08d4de6, as `git show` prints it
#   bash tools/make_arm.sh <arm> <diff>            arm S with <diff> applied, written to arms/<arm>.spec.md, the
#                                                  diff copied to arms/<arm>.diff
#   bash tools/make_arm.sh --check <arm> <diff>    the same in a temporary copy, writing nothing under arms/
#
# A diff applies only if ALL of these hold, and the script fails loudly, writing nothing, on the first that does not:
# - it is a diff of the one file spec/heroes-spec.md (no other path, no new, deleted, renamed or binary file);
# - its `index <a>..<b>` line names a preimage blob <a> that is arm S's own blob (`git hash-object`), so it was made
#   against the very bytes it is applied to;
# - `git apply --check` and then `git apply` take it in a temporary copy outside any git repository (default
#   options: no fuzz, every context line matching, the whole diff or nothing);
# - tools/apply_exact.py, an independent applier, takes every hunk at exactly the line its header names (no offset,
#   no fuzz), and its result is byte for byte `git apply`'s;
# - the result differs from arm S and from every arm already in arms/.
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
REPO=/Users/joseph/Temp/heroes/heroes-lang
S_COMMIT=be08d4de6
S_PATH=spec/heroes-spec.md
ARMS="$RUNNER/arms"
usage() { echo "usage: bash tools/make_arm.sh S | bash tools/make_arm.sh [--check] <arm> <diff>: nothing made"; exit 2; }

CHECK=0
if [ "${1:-}" = --check ]; then
    CHECK=1
    shift
fi
arm="${1:-}"
diff="${2:-}"
[ $# -le 2 ] || usage
[[ "$arm" =~ ^[A-Za-z0-9][A-Za-z0-9_-]*$ ]] || usage
[ "$arm" != preflight ] || { echo "'preflight' names the free session, never an arm: nothing made"; exit 2; }
sha() { shasum -a 256 "$1" | cut -c1-64; }
now() { date '+%Y-%m-%d %H:%M:%S %Z'; }

# Arm S.
if [ "$arm" = S ]; then
    [ -z "$diff" ] && [ "$CHECK" = 0 ] || { echo "arm S takes no diff and no --check: nothing made"; exit 2; }
    [ ! -e "$ARMS/S.spec.md" ] && [ ! -e "$ARMS/S.source" ] || { echo "arms/S.spec.md or arms/S.source exists: nothing made"; exit 2; }
    mkdir -p "$ARMS"
    git -C "$REPO" show "$S_COMMIT:$S_PATH" > "$ARMS/.S.spec.md.part"
    [ -s "$ARMS/.S.spec.md.part" ] || { rm -f "$ARMS/.S.spec.md.part"; echo "git show printed nothing: nothing made"; exit 2; }
    blob=$(git hash-object "$ARMS/.S.spec.md.part")
    want=$(git -C "$REPO" rev-parse "$S_COMMIT:$S_PATH")
    [ "$blob" = "$want" ] || { rm -f "$ARMS/.S.spec.md.part"; echo "the copy's blob $blob is not $want: nothing made"; exit 2; }
    mv "$ARMS/.S.spec.md.part" "$ARMS/S.spec.md"
    {
        echo "arm S"
        echo "from git -C $REPO show $S_COMMIT:$S_PATH"
        echo "blob $blob"
        echo "lines $(wc -l < "$ARMS/S.spec.md" | tr -d ' ')"
        echo "sha256 $(sha "$ARMS/S.spec.md")"
        echo "made $(now)"
    } > "$ARMS/S.source"
    cat "$ARMS/S.source"
    exit 0
fi

# Any other arm: arm S with one diff applied.
[ -n "$diff" ] && [ -f "$diff" ] || usage
diff="$(cd "$(dirname "$diff")" && pwd)/$(basename "$diff")"
[ -s "$ARMS/S.spec.md" ] && [ -s "$ARMS/S.source" ] || { echo "arm S is not made (bash tools/make_arm.sh S): nothing made"; exit 2; }
S_SHA=$(sha "$ARMS/S.spec.md")
[ "$(sed -n 's/^sha256 //p' "$ARMS/S.source")" = "$S_SHA" ] || { echo "arms/S.spec.md is not the bytes arms/S.source names: nothing made"; exit 2; }
S_BLOB=$(git hash-object "$ARMS/S.spec.md")
[ "$S_BLOB" = "$(git -C "$REPO" rev-parse "$S_COMMIT:$S_PATH")" ] || { echo "arms/S.spec.md is not $S_PATH at $S_COMMIT: nothing made"; exit 2; }
if [ "$CHECK" = 0 ]; then
    for f in "$ARMS/$arm.spec.md" "$ARMS/$arm.source" "$ARMS/$arm.diff"; do
        [ ! -e "$f" ] || { echo "$f exists: nothing made"; exit 2; }
    done
fi
DIFF_SHA=$(sha "$diff")
echo "arm $arm: $diff (sha256 $DIFF_SHA) onto arms/S.spec.md (sha256 $S_SHA, blob $S_BLOB)"

# The diff names the one file, and was made against arm S's own blob.
paths=$(grep -E '^(\+\+\+|---) ' "$diff" | sed -E 's#^(\+\+\+|---) (a/|b/)?##' | sort -u)
[ "$paths" = "$S_PATH" ] || { echo "FAILS: the diff names $(echo "$paths" | tr '\n' ' ')and not $S_PATH alone: nothing made"; exit 1; }
! grep -q -E '^(new file mode|deleted file mode|rename from|rename to|copy from|copy to|Binary files|GIT binary patch)' "$diff" ||
    { echo "FAILS: the diff creates, deletes, renames or copies a file, or is binary: nothing made"; exit 1; }
pre=$(sed -n -E 's/^index ([0-9a-f]+)\.\.[0-9a-f]+.*$/\1/p' "$diff")
[ "$(echo "$pre" | grep -c .)" = 1 ] || { echo "FAILS: the diff holds $(echo "$pre" | grep -c .) index lines, not one naming its preimage: nothing made"; exit 1; }
case "$S_BLOB" in
    "$pre"*) echo "preimage: the diff's index line names $pre, arm S's own blob" ;;
    *) echo "FAILS: the diff was made against blob $pre, and arm S is $S_BLOB: nothing made"; exit 1 ;;
esac

# Both appliers, in a temporary copy inside the runner, removed on any exit. GIT_CEILING_DIRECTORIES stops git from
# finding the lane's repository above it, so `git apply` reads the copy as plain files: inside a repository it would
# take the diff's paths from that repository's top and could apply nothing and still succeed.
work=$(mktemp -d "$RUNNER/.make-arm.XXXXXX")
trap 'rm -rf "$work"' EXIT
mkdir -p "$work/git/spec"
cp "$ARMS/S.spec.md" "$work/git/$S_PATH"
(
    cd "$work/git"
    export GIT_CEILING_DIRECTORIES="$work"
    unset GIT_DIR GIT_WORK_TREE
    git rev-parse --git-dir > /dev/null 2>&1 && { echo "FAILS: git finds a repository at $work/git"; exit 1; }
    git apply --check "$diff" || { echo "FAILS: git apply --check refuses the diff: nothing made"; exit 1; }
    git apply "$diff" || { echo "FAILS: git apply refuses the diff: nothing made"; exit 1; }
) || exit 1
echo "git apply: applies"
python3 -I "$RUNNER/tools/apply_exact.py" "$ARMS/S.spec.md" "$diff" "$work/exact.md" ||
    { echo "FAILS: tools/apply_exact.py does not take every hunk at its stated line: nothing made"; exit 1; }
cmp -s "$work/git/$S_PATH" "$work/exact.md" || { echo "FAILS: git apply's result and apply_exact.py's differ: nothing made"; exit 1; }
echo "the two appliers: the same bytes"
RESULT="$work/exact.md"
R_SHA=$(sha "$RESULT")
[ "$R_SHA" != "$S_SHA" ] || { echo "FAILS: the result is arm S's bytes: nothing made"; exit 1; }
for other in "$ARMS"/*.spec.md; do
    [ -f "$other" ] || continue
    o=$(basename "$other" .spec.md)
    [ "$o" != "$arm" ] || continue
    [ "$(sha "$other")" != "$R_SHA" ] || { echo "FAILS: the result is arm $o's bytes: nothing made"; exit 1; }
done
stat=$(git diff --no-index --numstat "$ARMS/S.spec.md" "$RESULT" | awk '{print "+" $1 " -" $2}' || true)
echo "result: sha256 $R_SHA, $(wc -l < "$RESULT" | tr -d ' ') lines, $stat against arm S"

if [ "$CHECK" = 1 ]; then
    echo "--check: applies cleanly; nothing written under arms/"
    exit 0
fi
cp "$RESULT" "$ARMS/.$arm.spec.md.part"
cp "$diff" "$ARMS/$arm.diff"
mv "$ARMS/.$arm.spec.md.part" "$ARMS/$arm.spec.md"
{
    echo "arm $arm"
    echo "from arms/S.spec.md (sha256 $S_SHA) with $diff applied (sha256 $DIFF_SHA), copied to arms/$arm.diff"
    echo "applies: preimage blob $pre is arm S's; git apply and tools/apply_exact.py agree byte for byte; $stat"
    echo "lines $(wc -l < "$ARMS/$arm.spec.md" | tr -d ' ')"
    echo "sha256 $(sha "$ARMS/$arm.spec.md")"
    echo "made $(now)"
} > "$ARMS/$arm.source"
cat "$ARMS/$arm.source"
