#!/bin/bash
# Panel 275's blind seat (2026-12-21): after the paid run, lists every paid folder in run order (its arm, task,
# replicate, the three success fields, cost, models, the `context` line of its answer) and extracts task1's fenced
# programs into <area>/scoring/<folder>/main.hero beside counter.h. Extraction only: it runs no compiler and no
# session. The work is tools/collect.py's; this runs it from runner/, as every tool of the runner is run.
# usage (from anywhere): bash tools/collect.sh
set -u
RUNNER="$(cd "$(dirname "$0")/.." && pwd)"
cd "$RUNNER" || exit 2
python3 -I tools/collect.py
