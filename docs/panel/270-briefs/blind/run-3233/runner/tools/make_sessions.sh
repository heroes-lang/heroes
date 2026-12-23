#!/bin/bash
# Panel 270's blind reading (feature 3233): makes the area, its inputs and its session folders, and refuses to run over
# any that stand; panel 274's tools/make_sessions.sh, its arms, inputs and order this run's:
# - THE AREA (tools/area.py) is the top of an empty git repository of its own (git init, a .gitignore of `*`, local
#   user `reader` <reader@invalid>, no commit);
# - THE INPUTS: inputs/spec.md is spec/heroes-spec.md at c8d15a51d, inputs/spec-C.md the same document with the one line
#   the sitting's variants/README.md names replaced by the three of variants/task2-C.txt; both are held to
#   runner/inputs.sha256 where that file stands, and written into it where it does not;
# - EACH SESSION'S FOLDER, s/<label>/, is the top of an empty git repository of its own, holding exactly its arm's
#   files as runner/arms.txt lists them; its HOME, TMPDIR and outputs stand beside it in the area;
# - THE LABELS r01.. follow the order random.seed(3233) shuffles, six sessions an arm. It is written to key.txt and
#   never printed, since who runs this scores the answers.
# usage (from runner/): bash tools/make_sessions.sh
set -eu
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
cd "$RUNNER"
BRIEFS="$(cd "$RUNNER/../.." && pwd)"
AREA="$(python3 -I tools/area.py)"
COMMIT=c8d15a51d

for p in "$AREA" "$RUNNER/key.txt" "$RUNNER/order.txt"; do
    [ ! -e "$p" ] || { echo "$p exists: nothing made"; exit 2; }
done
PLAN=$(python3 -I -c '
import random
random.seed(3233); l = [a for a in ("T1-A", "T1-B", "T2-A", "T2-C") for _ in range(6)]; random.shuffle(l)
for i, a in enumerate(l):
    print("r%02d" % (i + 1), a)
')

mkdir -p "$AREA"
git init -q "$AREA"
git -C "$AREA" config user.name reader
git -C "$AREA" config user.email reader@invalid
printf '*\n' > "$AREA/.gitignore"
mkdir -p "$AREA/inputs" "$AREA/s" "$AREA/homes" "$AREA/tmps" "$AREA/out"

git show "$COMMIT:spec/heroes-spec.md" > "$AREA/inputs/spec.md"
python3 -I - "$AREA/inputs" "$BRIEFS/variants/task2-C.txt" <<'PY'
import os, sys
d, variant = sys.argv[1:]
s = open(os.path.join(d, 'spec.md')).read()
old = '  `heroes add json` writes that entry; a program that uses no package has no\n'
new = open(variant).read()
assert s.count(old) == 1 and new.endswith('a program that uses no package has no\n') and new.count('\n') == 3
open(os.path.join(d, 'spec-C.md'), 'w').write(s.replace(old, new))
PY
[ -e "$RUNNER/inputs.sha256" ] || (cd "$AREA/inputs" && shasum -a 256 spec.md spec-C.md > "$RUNNER/inputs.sha256")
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

make_one preflight T1-B
echo "preflight T1-B" > "$RUNNER/key.txt"
: > "$RUNNER/order.txt"
n=0
while read -r label arm; do
    make_one "$label" "$arm"
    echo "$label $arm" >> "$RUNNER/key.txt"
    echo "$label" >> "$RUNNER/order.txt"
    n=$((n + 1))
done <<< "$PLAN"
echo "made the area, s/preflight and $n session folders; key.txt and order.txt in runner/"
