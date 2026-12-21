#!/bin/bash
# The blind seat of panel 274 (2026-12-21): panel 266's run.sh (itself panel 253's), ported on the critic's F9 to F12
# and F26 (docs/panel/274-reports/critic-briefs.md) and as the panel skill's step 2 amended 2026-11-19 requires.
# What changed from panel 266's is listed whole in README-coordinator.md § The blind seat, *The runner*, and the
# diff is diff-from-266.txt beside this file.
#
# Runs the 32 sessions order.txt names, one at a time, never two, each from its own folder s/<label>/ in the area
# area.txt names (.claude/worktrees/274-llm-ergonomist/), which is the top of an empty git repository of its own,
# as is each s/<label>/. The arms and their caps are arms.txt's: S-X, S-Y and B at 0.80 USD a session, V-Ptoday and
# V-Pproposal (two sessions each, the critic's F12) at 1.50. The author authorised 50 USD for the sitting's paid
# runs (README-coordinator.md § The budget); this runner's share is 30.00: it stops before any session where
# spent + that session's cap + MARGIN would pass CEILING (MARGIN 0.25 covers a session that overruns its cap by
# one turn).
#
# NOT STARTED BEFORE THE SPEC-WARDEN'S REGISTERED PREDICTIONS STAND: a paid run refuses unless its report holds the
# line `## The prediction for the blind reading, registered first` exactly (spec-warden.md § 1, the clock on the
# line below it; the critic's F10), and COPIES the report as it stands when the paid part starts, beside run.log,
# logging its sha256. The free preflight does not wait for it.
#
# Every session takes: standard input from /dev/null; its folder the top of an empty git repository of its own
# (.gitignore `*`, user reader <reader@invalid>, no commit); HOME its own homes/<label>/, TMPDIR and
# CLAUDE_CODE_TMPDIR its own tmps/<label>/, all inside the repository's root; GIT_CEILING_DIRECTORIES the area's s/;
# the skill's flags with --bare and --model claude-opus-5-5 (panel 253's command); no credential on any command line
# (the environment is built by unsetting every exported variable and exporting these, not by `env -i`, whose
# argv `ps` reads); a time limit of SESSION_LIMIT s, past which it is stopped by its PID, and a live session is
# stopped on any exit of the runner. After every session the runner asks three things, and stops on the first
# that does not hold (`holds`): a session id of a UUID's shape; no file naming it outside the area, under the
# CLI's temporary folder, the system's temporary folders or the real home's .claude/; a transcript that reads
# clean, a git status naming reader seen in it. Started again, it asks the same of every session already run
# before it pays for another, so a stop holds; a run.json of any size, an empty one included, is a session run.
#
# THE FREE PREFLIGHT first: one session in s/preflight/ (arm S-X's files) with the real prompt and every flag, its
# key a string the API refuses and not shaped like a real key: it must cost 0, leave no file naming its id outside
# the area, and read clean by tools/scan.py; the runner stops otherwise.
#
# THE MODEL, after the first paid session (the critic's F11): a refused key never reaches model selection (panel
# 266's preflight read models=none), so the first paid session is the first answer to whether this claude serves
# claude-opus-5-5; before every later session tools/proven.py asks that some paid session read that model alone and
# `counts`, so the runner stops after the first unless it did, at most one cap spent learning it.
#
# The real key is read from the trunk's .env inside this script's own process, its length alone printed, and only
# after the preflight.
#
#   bash run.sh --preflight-only     the preflight alone, free
#   bash run.sh                      the preflight (if not yet run) and every session
set -u
RUNNER="$(cd "$(dirname "$0")" && pwd)"
cd "$RUNNER" || exit 2
AREA="$(cat "$RUNNER/area.txt")"
REPORTS="$(cd "$RUNNER/../../.." && pwd)/274-reports"

MARGIN=0.25
CEILING=30.00
SESSION_LIMIT=900
MODEL=claude-opus-5-5
ENV_FILE=/Users/joseph/Temp/heroes/heroes-lang/.env
WARDEN="$REPORTS/spec-warden.md"
REAL_HOME="$HOME"
CLI_TMP="/private/tmp/claude-$(id -u)"
SYS_TMP="$(getconf DARWIN_USER_TEMP_DIR 2>/dev/null)"
REFUSED_KEY="refused-by-design-this-is-no-key"
PROMPT="Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
log() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*" | tee -a "$RUNNER/run.log"; }

case "${1:-}" in
    ""|--preflight-only) ;;
    *) echo "usage: bash run.sh [--preflight-only]; '$1' is neither: nothing run"; exit 2 ;;
esac

if ! mkdir "$RUNNER/run.lock" 2>/dev/null; then
    echo "another runner holds $RUNNER/run.lock: nothing run"
    exit 2
fi
# On any exit, a session still running is stopped before the lock goes, so a second runner never meets it.
cleanup() {
    local f p
    for f in "$AREA"/out/*/run.pid; do
        [ -f "$f" ] || continue
        p=$(cat "$f")
        if [ -n "$p" ] && kill -0 "$p" 2>/dev/null && ps -p "$p" -o command= 2>/dev/null | grep -q 'claude -p'; then
            kill "$p"
            sleep 2
            kill -0 "$p" 2>/dev/null && kill -9 "$p"
            echo "$(date '+%Y-%m-%d %H:%M:%S') the runner's exit stopped a live session, pid $p ($f)" >> "$RUNNER/run.log"
        fi
    done
    rmdir "$RUNNER/run.lock"
}
trap cleanup EXIT
trap 'exit 130' INT TERM HUP

[ -s order.txt ] && [ -s key.txt ] && [ -s arms.txt ] && [ -s names.txt ] || { echo "order.txt, key.txt, arms.txt or names.txt missing: nothing run"; exit 2; }
[ -d "$AREA" ] || { echo "no area at $AREA (bash tools/make_sessions.sh makes it): nothing run"; exit 2; }
command -v claude > /dev/null || { echo "no claude on PATH: nothing run"; exit 2; }
python3 -I tools/check_area.py | tail -n 8 | tee -a "$RUNNER/run.log"
[ "${PIPESTATUS[0]}" = 0 ] || { echo "the area does not hold: nothing run"; exit 2; }
log "claude $(claude --version)"

# One session $1: cap $2, key $3. Its exit status is the CLI's, 124 where the time limit stopped it.
# Its environment holds exactly the variables exported below: every exported variable of the runner is unset first,
# which `env -i` would also give, but `env -i ... ANTHROPIC_API_KEY=<key>` puts the key on env's command line for an
# instant, where `ps` reads it; here no command line carries it.
session() {
    local label=$1 cap=$2 key=$3
    local d="$AREA/s/$label" o="$AREA/out/$label"
    (
        cd "$d" || exit 2
        keep_path="$PATH"
        while IFS= read -r v; do unset "$v" 2>/dev/null; done < <(compgen -e)
        export PATH="$keep_path" HOME="$AREA/homes/$label" LANG=en_US.UTF-8
        export TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"
        export GIT_CEILING_DIRECTORIES="$AREA/s" ANTHROPIC_API_KEY="$key"
        claude -p "$PROMPT" \
            --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 \
            --tools "Read,Write" --allowedTools "Read,Write" \
            --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" \
            --max-budget-usd "$cap" --output-format json < /dev/null > "$o/run.json" 2> "$o/run.err" 3<&- &
        pid=$!
        unset ANTHROPIC_API_KEY key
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
# The session's id from its run.json, printed only where it has a UUID's shape: null, empty or unreadable prints
# nothing, which every caller reads as a stop.
session_id() {
    local id
    id=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get('session_id') or '')" "$1" 2>/dev/null)
    [[ "$id" =~ ^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$ ]] && echo "$id"
}
# Prints the first file outside the area whose name holds the id $1, and succeeds, or prints nothing and fails.
left_outside() {
    local id=$1 root depth hit
    for root in "$CLI_TMP:6" "$SYS_TMP:5" "/private/tmp:3" "$REAL_HOME/.claude:6"; do
        depth=${root##*:}
        root=${root%:*}
        [ -n "$root" ] && [ -d "$root" ] || continue
        hit=$(find "$root" -maxdepth "$depth" -name "*$id*" -not -path "$AREA/*" 2>/dev/null | head -1)
        if [ -n "$hit" ]; then
            echo "$hit"
            return 0
        fi
    done
    return 1
}
# The three questions every session's reading must answer before another is paid for, asked of a session just run
# and again of every session already run when the runner starts again: an id of the right shape, no file naming it
# outside the area, a transcript that reads clean. Logs, and fails on the first that does not hold.
holds() {
    local label=$1 sid hit scan scan_status
    sid=$(session_id "$AREA/out/$label/run.json")
    if [ -z "$sid" ]; then
        log "$label: no session id of a UUID's shape in its run.json to look for"
        return 1
    fi
    if hit=$(left_outside "$sid"); then
        log "$label: a file naming its session stands outside the area, $hit"
        return 1
    fi
    scan=$(python3 -I tools/scan.py --clean "$label")
    scan_status=$?
    log "$label scan: $(echo "$scan" | head -n 1)"
    if [ "$scan_status" != 0 ]; then
        log "$label: the transcript does not read clean, or none was read"
        return 1
    fi
    return 0
}
fits() { python3 -I -c "import sys; sys.exit(0 if $1 + $2 + $MARGIN <= $CEILING else 1)"; }
cap_of() { awk -v a="$1" '$1 == a { print $2 }' arms.txt; }

# THE FREE PREFLIGHT, once: a run.json of any size means it ran, an empty one reading as an unreadable cost.
if [ ! -e "$AREA/out/preflight/run.json" ]; then
    ls -la "$CLI_TMP" > "$AREA/out/preflight/cli-tmp-before.txt" 2>&1
    session preflight "$(cap_of S-X)" "$REFUSED_KEY"
    status=$?
    ls -la "$CLI_TMP" > "$AREA/out/preflight/cli-tmp-after.txt" 2>&1
    diff "$AREA/out/preflight/cli-tmp-before.txt" "$AREA/out/preflight/cli-tmp-after.txt" > "$AREA/out/preflight/cli-tmp-diff.txt"
    line=$(python3 -I tools/after.py preflight "$status") || { log "preflight: after.py failed (its copy into $REPORTS/blind-runs/): nothing more run"; exit 2; }
    log "preflight: $line"
    log "preflight: $CLI_TMP listing before and after differ in $(grep -c '^[<>]' "$AREA/out/preflight/cli-tmp-diff.txt") lines (other sessions on this Mac write there too)"
fi
pre_cost=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get('total_cost_usd', 'unreadable'))" "$AREA/out/preflight/run.json" 2>/dev/null)
log "preflight: cost ${pre_cost:-unreadable}, session $(session_id "$AREA/out/preflight/run.json")"
if [ "$pre_cost" != "0" ] && [ "$pre_cost" != "0.0" ]; then
    log "preflight: the cost is ${pre_cost:-unreadable}, not 0: nothing more run"
    exit 2
fi
holds preflight || { log "preflight: does not hold: nothing more run"; exit 2; }
log "preflight: holds: cost 0, no file naming its session under $CLI_TMP, $SYS_TMP, /private/tmp or $REAL_HOME/.claude, a clean scan"
if [ "${1:-}" = --preflight-only ]; then
    log "preflight only: stopped before any paid session"
    exit 0
fi

# The registered predictions, before any spend.
grep -q -x -F '## The prediction for the blind reading, registered first' "$WARDEN" || { log "the spec-warden's report holds no registered prediction under its heading: nothing paid run"; exit 2; }
stamp=$(date '+%Y%m%d-%H%M%S')
cp "$WARDEN" "$RUNNER/warden-at-$stamp.md" || { log "could not copy $WARDEN: nothing paid run"; exit 2; }
log "spec-warden copied to warden-at-$stamp.md, sha256 $(shasum -a 256 "$RUNNER/warden-at-$stamp.md" | cut -c1-64)"

# The sessions already run, asked again: a stop holds when the runner is started again.
while read -r label <&3; do
    [ -n "$label" ] && [ -e "$AREA/out/$label/run.json" ] || continue
    holds "$label" || { log "$label, already run, does not hold: nothing paid run; the coordinator decides"; exit 2; }
done 3< order.txt

# The key from the trunk's .env, its length alone printed, never its value.
set -a
. "$ENV_FILE"
set +a
echo "ANTHROPIC_API_KEY length ${#ANTHROPIC_API_KEY}"
[ "${#ANTHROPIC_API_KEY}" -gt 0 ] || { log "no key: nothing paid run"; exit 2; }

STOPPED=0
while read -r label <&3; do
    [ -n "$label" ] || continue
    arm=$(awk -v l="$label" '$1 == l { print $2 }' key.txt)
    cap=$(cap_of "$arm")
    [ -n "$cap" ] || { log "$label names no arm with a cap ($arm): runner stopped"; STOPPED=3; break; }
    if [ -e "$AREA/out/$label/run.json" ]; then
        echo "$label already run, its cost counted"
        continue
    fi
    proof=$(python3 -I tools/proven.py "$MODEL")
    proof_status=$?
    if [ "$proof_status" != 0 ] && [ "$proof_status" != 2 ]; then
        log "stopped before $label: $proof; the coordinator decides"
        STOPPED=4
        break
    fi
    spent=$(python3 -I tools/spent.py) || { log "spent unreadable: runner stopped"; STOPPED=3; break; }
    if ! fits "$spent" "$cap"; then
        log "stopped before $label: spent $spent, and $cap + $MARGIN more would pass $CEILING"
        STOPPED=1
        break
    fi
    log "$label $arm (spent $spent, cap $cap)"
    session "$label" "$cap" "$ANTHROPIC_API_KEY"
    status=$?
    line=$(python3 -I tools/after.py "$label" "$status") || { log "$label: after.py failed (its copy into $REPORTS/blind-runs/): runner stopped"; STOPPED=2; break; }
    log "$line"
    holds "$label" || { log "$label does not hold: runner stopped"; STOPPED=2; break; }
    [ "$proof_status" = 0 ] || log "$label: $(python3 -I tools/proven.py "$MODEL")"
done 3< order.txt
log "spent $(python3 -I tools/spent.py) USD in all"
python3 -I tools/scan.py | tee -a "$RUNNER/run.log"
exit $STOPPED
