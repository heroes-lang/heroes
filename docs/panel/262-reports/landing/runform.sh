#!/bin/sh
# Lane land262: the `run` form, the gate's own command, narrowed to each substring of family.txt in turn.
# From the tree's root: sh runform.sh <compiler> <family.txt> <out dir>
set -u
C=$1; F=$2; O=$3
mkdir -p "$O"
: > "$O/runform-summary.txt"
while read -r s; do
    [ -n "$s" ] || continue
    "$C" run tests/harness/main.hero -- "$C" run "$s" > "$O/runform-$s.txt" 2>&1
    e=$?
    echo "$s exit $e: $(grep -E '^(run|PASS|FAIL|[0-9]+ passed)|passed|failed' "$O/runform-$s.txt" | tail -2 | tr '\n' ' ')" >> "$O/runform-summary.txt"
done < "$F"
echo RUNFORM-DONE >> "$O/runform-summary.txt"
