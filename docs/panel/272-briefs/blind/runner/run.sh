#!/bin/bash
# The blind seat of panel 272 (prepared 2026-12-11, not run): panel 270's run.sh (itself panel 266's, itself panel
# 253's), changed only in its inputs, labels, budget and the PENDING inputs below, and with no second stage. Runs the
# sixteen sessions order.txt names, one at a time, never two, each from its own folder s/<label>/, which is the top
# of an empty git repository of its own. The budget, the author's 6a of 2026-12-11, at most 20 USD for the whole
# seat: CAP USD a session (16 x 1.00 = 16.00), and the runner stops before any session where spent + CAP + MARGIN
# would pass CEILING (19.00).
#
# PENDING inputs: task 1 B's build output and status are the built route's, written by tools/fill.sh; until then
# tools/check_area.py exits 3 (PENDING faults alone), which this runner admits for --preflight-only and for nothing
# else.
#
# NOT STARTED BEFORE THE SPEC-WARDEN'S REGISTERED PREDICTION STANDS: it refuses unless its report holds the heading
# the brief names, and COPIES the report, as it stands when it starts, beside run.log, logging its sha256.
#
# Every session takes: standard input from /dev/null; its folder the top of an empty git repository of its own
# (.gitignore `*`, user reader <reader@invalid>, no commit); HOME its own homes/<label>/, TMPDIR and
# CLAUDE_CODE_TMPDIR its own tmps/<label>/, all inside the repository's root; GIT_CEILING_DIRECTORIES the area's s/;
# the skill's flags with --bare and --model claude-opus-5-5 (panel 253's command); a time limit of SESSION_LIMIT s,
# past which it is stopped by its PID. After every session the runner looks under the CLI's temporary folder outside
# the area for a file naming the session's id, and stops at the first.
#
# THE FREE PREFLIGHT first: one session in s/preflight/ (task 2 A's inputs) with the real prompt and every flag, its
# key a string the API refuses and not shaped like a real key: it must cost 0, leave no file naming its id under the
# CLI's temporary folder, and read clean by tools/scan.py; the runner stops otherwise.
# The real key is read from the trunk's .env inside this script's own process, its length alone printed.
#
#   bash run.sh --preflight-only     the preflight alone, free
#   bash run.sh                      the preflight (if not yet run) and every session
set -u
RUNNER="$(cd "$(dirname "$0")" && pwd)"
AREA="$(dirname "$RUNNER")"
cd "$RUNNER" || exit 2

CAP=1.00
MARGIN=0.25
CEILING=19.00
SESSION_LIMIT=900
ENV_FILE=/Users/joseph/Temp/heroes/heroes-lang/.env
WARDEN=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272/docs/panel/272-reports/spec-warden.md
HEADING='## The prediction for the blind reading, registered first'
CLI_TMP="/private/tmp/claude-$(id -u)"
REFUSED_KEY="refused-by-design-this-is-no-key"
PROMPT="Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
log() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*" | tee -a "$RUNNER/run.log"; }

if ! mkdir "$RUNNER/run.lock" 2>/dev/null; then
    echo "another runner holds $RUNNER/run.lock: nothing run"
    exit 2
fi
trap 'rmdir "$RUNNER/run.lock"' EXIT

[ -s order.txt ] && [ -s key.txt ] || { echo "order.txt or key.txt missing: nothing run"; exit 2; }
python3 -I tools/check_area.py > "$RUNNER/check_area.txt"
area_status=$?
tail -n 5 "$RUNNER/check_area.txt" | tee -a "$RUNNER/run.log"
case "$area_status:${1:-}" in
    0:*) ;;
    3:--preflight-only) log "the area holds but for its PENDING inputs, admitted for the free preflight alone" ;;
    3:*) echo "the area holds PENDING inputs (tools/fill.sh): nothing paid is run"; exit 2 ;;
    *) echo "the area does not hold: nothing run"; exit 2 ;;
esac
claude --version | tee -a "$RUNNER/run.log"

session() { # $1 label, $2 cap, $3 key; its exit status is the CLI's, 124 where the time limit stopped it
    local label=$1 cap=$2 key=$3
    local d="$AREA/s/$label" o="$AREA/out/$label"
    (
        cd "$d" || exit 2
        env -i PATH="$PATH" HOME="$AREA/homes/$label" LANG=en_US.UTF-8 \
            TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label" \
            GIT_CEILING_DIRECTORIES="$AREA/s" ANTHROPIC_API_KEY="$key" \
          claude -p "$PROMPT" \
            --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 \
            --tools "Read,Write" --allowedTools "Read,Write" \
            --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" \
            --max-budget-usd "$cap" --output-format json < /dev/null > "$o/run.json" 2> "$o/run.err" &
        pid=$!
        echo "$pid" > "$o/run.pid"
        waited=0
        while kill -0 "$pid" 2>/dev/null; do
            if [ "$waited" -ge "$SESSION_LIMIT" ]; then
                kill "$pid"
                sleep 5
                kill -0 "$pid" 2>/dev/null && kill -9 "$pid"
                echo "stopped by the runner at $SESSION_LIMIT s, pid $pid" >> "$o/run.err"
                exit 124
            fi
            sleep 2
            waited=$((waited + 2))
        done
        wait "$pid"
    )
}
session_id() { python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get('session_id',''))" "$1" 2>/dev/null; }
left_outside() { [ -n "$1" ] && [ -d "$CLI_TMP" ] && [ -n "$(find "$CLI_TMP" -maxdepth 4 -name "*$1*" 2>/dev/null | head -1)" ]; }
fits() { python3 -I -c "import sys; sys.exit(0 if $1 + $2 + $MARGIN <= $CEILING else 1)"; }

# THE FREE PREFLIGHT, once.
if [ ! -f "$AREA/out/preflight/run.json" ]; then
    ls -la "$CLI_TMP" > "$AREA/out/preflight/cli-tmp-before.txt" 2>&1
    session preflight "$CAP" "$REFUSED_KEY"
    status=$?
    ls -la "$CLI_TMP" > "$AREA/out/preflight/cli-tmp-after.txt" 2>&1
    diff "$AREA/out/preflight/cli-tmp-before.txt" "$AREA/out/preflight/cli-tmp-after.txt" > "$AREA/out/preflight/cli-tmp-diff.txt"
    log "preflight: $(python3 -I tools/after.py preflight run "$status")"
    log "preflight: $CLI_TMP listing before and after differ in $(grep -c '^[<>]' "$AREA/out/preflight/cli-tmp-diff.txt") lines (other sessions on this Mac write there too)"
fi
pre_cost=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get('total_cost_usd', 'unreadable'))" "$AREA/out/preflight/run.json" 2>/dev/null)
pre_id=$(session_id "$AREA/out/preflight/run.json")
log "preflight: cost $pre_cost, session $pre_id"
if [ "$pre_cost" != "0" ] && [ "$pre_cost" != "0.0" ]; then
    echo "the preflight cost $pre_cost, not 0: nothing more run"
    exit 2
fi
if left_outside "$pre_id"; then
    log "preflight: a file naming its session stands under $CLI_TMP: nothing more run"
    exit 2
fi
pre_scan=$(python3 -I tools/scan.py preflight | head -n 1)
log "preflight scan: ${pre_scan:-nothing read}"
case "$pre_scan" in
    *"prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0"*) ;;
    *) echo "the preflight's transcript does not read clean: nothing more run"; exit 2 ;;
esac
if [ "${1:-}" = --preflight-only ]; then
    log "preflight only: stopped before any paid session"
    exit 0
fi

# The registered prediction, before any paid session.
grep -q -F "$HEADING" "$WARDEN" 2>/dev/null || { echo "the spec-warden's report holds no registered prediction: nothing run"; exit 2; }
stamp=$(date '+%Y%m%d-%H%M%S')
cp "$WARDEN" "$RUNNER/warden-at-$stamp.md" || { echo "could not copy $WARDEN: nothing run"; exit 2; }
log "spec-warden copied to warden-at-$stamp.md, sha256 $(shasum -a 256 "$RUNNER/warden-at-$stamp.md" | cut -c1-64)"

# The key from the trunk's .env, its length alone printed, never its value.
set -a
. "$ENV_FILE"
set +a
echo "ANTHROPIC_API_KEY length ${#ANTHROPIC_API_KEY}"
[ "${#ANTHROPIC_API_KEY}" -gt 0 ] || { echo "no key: nothing run"; exit 2; }

STOPPED=0
while read -r label <&3; do
    [ -n "$label" ] || continue
    if [ -f "$AREA/out/$label/run.json" ]; then
        echo "$label already run, its cost counted"
        continue
    fi
    spent=$(python3 -I tools/spent.py) || { log "spent unreadable: runner stopped"; STOPPED=3; break; }
    if ! fits "$spent" "$CAP"; then
        log "stopped before $label: spent $spent, and $CAP + $MARGIN more would pass $CEILING"
        STOPPED=1
        break
    fi
    log "$label (spent $spent, cap $CAP)"
    session "$label" "$CAP" "$ANTHROPIC_API_KEY"
    status=$?
    log "$(python3 -I tools/after.py "$label" run "$status")"
    if left_outside "$(session_id "$AREA/out/$label/run.json")"; then
        log "$label left a file naming its session under $CLI_TMP, outside the repository's root: runner stopped"
        STOPPED=2
        break
    fi
done 3< order.txt
log "spent $(python3 -I tools/spent.py) USD in all"
python3 -I tools/scan.py | tee -a "$RUNNER/run.log"
exit $STOPPED
