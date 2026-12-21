#!/bin/bash
# Panel 274's blind seat (2026-12-21): makes the area, its inputs and its session folders, and refuses to run
# over any that stand. Panel 266's tools/make_sessions.sh (itself panel 253's), adapted on the critic's F9 to F12
# and F26 (docs/panel/274-reports/critic-briefs.md):
# - THE AREA, the path runner/area.txt holds, is made here and is the top of an empty git repository of its own
#   (git init, a .gitignore of `*`, local user `reader` <reader@invalid>, no commit), as the panel skill's step 2
#   amended 2026-11-19 asks; a .git at its top also keeps .claude/hooks/sweep.py's folder rule from removing it
#   (the critic's F26);
# - THE INPUTS are made here: inputs/spec.md is spec/heroes-spec.md at 6ba5b3d4f, inputs/spec-Y.md the same
#   document with its three `sum` lines in shape A, by the code README-coordinator.md § The blind seat names;
#   both are held to runner/inputs.sha256 before any folder is made;
# - EACH SESSION'S FOLDER, s/<label>/, is the top of an empty git repository of its own, holding exactly its
#   arm's files as runner/arms.txt lists them (S-X, S-Y, B, V-Ptoday, V-Pproposal), copied from
#   docs/panel/274-briefs/ and inputs/; its HOME (homes/<label>/), TMPDIR (tmps/<label>/) and outputs
#   (out/<label>/) stand beside it in the area;
# - THE LABELS r01..r32 follow README's seeded order (random.seed(2741)); of the four V sessions, the two that
#   random.seed(2742) draws read P as today's spec and the other two read P as the proposal's (the critic's
#   F12); the preflight's folder holds arm S-X's files.
# key.txt alone says which label is which arm; it and order.txt stand in runner/, never in s/.
# usage (from anywhere): bash tools/make_sessions.sh
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
BRIEFS="$(cd "$RUNNER/../.." && pwd)"
AREA="$(cat "$RUNNER/area.txt")"
REPO=/Users/joseph/Temp/heroes/heroes-lang
COMMIT=6ba5b3d4f
ORDER_WANT="S-X S-X S-X S-X S-X S-Y B B B S-Y S-X S-Y B S-Y B S-Y S-X S-Y V S-X S-Y B S-Y S-Y B S-Y V S-X V B S-X V"

for p in "$AREA" "$RUNNER/key.txt" "$RUNNER/order.txt"; do
    [ ! -e "$p" ] || { echo "$p exists: nothing made"; exit 2; }
done
case "$AREA" in
    "$REPO"/.claude/worktrees/*) ;;
    *) echo "the area $AREA is not under $REPO/.claude/worktrees/: nothing made"; exit 2 ;;
esac

# The order first, so a draw that is not README's makes nothing.
ORDER=$(python3 -I -c 'import random; random.seed(2741); l=["S-X"]*10+["S-Y"]*10+["B"]*8+["V"]*4; random.shuffle(l); print(" ".join(l))')
[ "$ORDER" = "$ORDER_WANT" ] || { echo "the seeded order is not README's: nothing made"; exit 2; }
PLAN=$(python3 -I -c '
import random
random.seed(2741); l = ["S-X"]*10 + ["S-Y"]*10 + ["B"]*8 + ["V"]*4; random.shuffle(l)
labels = ["r%02d" % (i + 1) for i in range(len(l))]
v = [lab for lab, a in zip(labels, l) if a == "V"]
random.seed(2742); today = set(random.sample(v, 2))
for lab, a in zip(labels, l):
    print(lab, ("V-Ptoday" if lab in today else "V-Pproposal") if a == "V" else a)
')

# The area: the top of an empty git repository of its own.
mkdir -p "$AREA"
git init -q "$AREA"
git -C "$AREA" config user.name reader
git -C "$AREA" config user.email reader@invalid
printf '*\n' > "$AREA/.gitignore"
mkdir -p "$AREA/inputs" "$AREA/s" "$AREA/homes" "$AREA/tmps" "$AREA/out"

# The inputs, held to runner/inputs.sha256.
git -C "$REPO" show "$COMMIT:spec/heroes-spec.md" > "$AREA/inputs/spec.md"
python3 -I - "$AREA/inputs" <<'PY'
import hashlib, os, sys
d = sys.argv[1]
s = open(os.path.join(d, 'spec.md')).read()
for name, old in (('json 1.4.2', 'sha256-14a856d668dbbf1a29152de3db55b276e1c29cd5599823335de861c4b97da124'),
                  ('yaml v0.3.1', 'sha256-cdde804c15d59f1c85f133e063479ca5ecaa27304bbfadbff981caa339274ee9'),
                  ('kit 0.1.0', 'sha256-b0edd05953914a1ba4d3be24c2770ae4206b5edf52ed34843bf7323f16405ccb')):
    assert s.count(old) == 1
    b = name.encode()
    s = s.replace(old, 'sha384-' + hashlib.sha384(b).hexdigest() + ' sha3-384-' + hashlib.sha3_384(b).hexdigest())
open(os.path.join(d, 'spec-Y.md'), 'w').write(s)
PY
(cd "$AREA/inputs" && shasum -a 256 -c "$RUNNER/inputs.sha256")

make_one() { # $1 label, $2 arm
    local d="$AREA/s/$1" line pair dest src
    line=$(awk -v a="$2" '$1 == a' "$RUNNER/arms.txt")
    [ -n "$line" ] || { echo "arm $2 is not in arms.txt"; exit 2; }
    mkdir -p "$d" "$AREA/homes/$1" "$AREA/tmps/$1" "$AREA/out/$1"
    git init -q "$d"
    git -C "$d" config user.name reader
    git -C "$d" config user.email reader@invalid
    printf '*\n' > "$d/.gitignore"
    for pair in $(echo "$line" | cut -d' ' -f3-); do
        dest=${pair%%=*}
        src=${pair#*=}
        case "$src" in
            inputs/*) cp "$AREA/$src" "$d/$dest" ;;
            *) cp "$BRIEFS/$src" "$d/$dest" ;;
        esac
    done
}

make_one preflight S-X
echo "preflight S-X" > "$RUNNER/key.txt"
: > "$RUNNER/order.txt"
n=0
while read -r label arm; do
    make_one "$label" "$arm"
    echo "$label $arm" >> "$RUNNER/key.txt"
    echo "$label" >> "$RUNNER/order.txt"
    n=$((n + 1))
done <<< "$PLAN"
echo "made the area $AREA, s/preflight and $n session folders; key.txt and order.txt in runner/"
