#!/bin/bash
# The blind seat of panel 278 (2026-12-24): 16 sessions, one at a time, never two. Panel 253's run.sh
# (docs/panel/253-reports/evidence.tar.xz) with the repairs panel 274's port of it carries, and the command and the
# prompt of .claude/skills/panel/SKILL.md as task 3350 corrected them (66d6b0e95).
#
#   bash run.sh --preflight        one session with a key the API refuses: free, run once
#   bash run.sh --paid             the preflight if it has not run, then every session that has not
#   bash run.sh --void rNN 'why'   puts a session's run aside (its answer says something else reached it, say), so
#                                  that the next --paid runs that session again; it spends nothing itself
#
# THE BOUNDS (the author, 2026-12-24, through the coordinator): 16 sessions and no more; 20.00 USD for everything
# the run spends, the repeats of a failed session and any count included. So before every session the runner adds
# what every run.json reports, the runs put aside included, the session's own cap (--max-budget-usd, 0.80), 0.25 for
# a session that overruns its cap by a turn and 1.00 held for the spec-warden's counts, and stops by itself where
# the sum passes 20.00. A session that does not count (subtype success, is_error false, terminal_reason completed)
# is put aside and run once more; where the second does not count either the runner stops.
#
# NOTHING IS PAID before the spec-warden's report holds `## The prediction for the blind reading, registered first`
# with a line under it; the report is copied into the area and hashed as the paid part starts.
#
# After every session, and of every session already run when the runner starts again: an id of a UUID's shape, no file
# naming it outside the area, and a transcript tools/scan.py reads clean, the tools sent being `Read` alone. The
# first that does not hold stops the runner, and the stop holds. No line printed or logged names a session's arm:
# that stands in the area's key.txt alone, which the scorer opens once its rows are written.
set -u
RUNNER="$(cd "$(dirname "$0")" && pwd)"
cd "$RUNNER" || exit 2
ROOT="$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")"
AREA="$ROOT/$(cat area.txt)"
WARDEN="$RUNNER/../../../278-reports/spec-warden.md"
HEADING='## The prediction for the blind reading, registered first'
CAP=0.80
MARGIN=0.25
COUNTS=1.00
CEILING=20.00
SESSION_LIMIT=900
MODEL=claude-opus-5-5
PROMPT="$(cat prompt.txt)"
REFUSED_KEY="refused-by-design-this-is-no-key"
REAL_HOME="$HOME"
CLI_TMP="/private/tmp/claude-$(id -u)"
SYS_TMP="$(getconf DARWIN_USER_TEMP_DIR 2>/dev/null)"
log() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*" | tee -a "$AREA/run.log"; }

MODE="${1:-}"
case "$MODE" in
    --preflight|--paid) [ $# = 1 ] || MODE=usage ;;
    --void) [ $# = 3 ] && [ -n "$3" ] || MODE=usage ;;
    *) MODE=usage ;;
esac
[ "$MODE" != usage ] || { echo "usage: bash run.sh --preflight | --paid | --void rNN 'why': nothing run"; exit 2; }
[ -d "$AREA" ] || { echo "no area (bash tools/make_sessions.sh makes it): nothing run"; exit 2; }
command -v claude > /dev/null || { echo "no claude on PATH: nothing run"; exit 2; }
mkdir "$AREA/run.lock" 2>/dev/null || { echo "another runner holds the area's run.lock: nothing run"; exit 2; }
# On any exit a session still running is stopped before the lock goes, so a second runner never meets it.
cleanup() {
    local f p
    for f in "$AREA"/out/*/run.pid; do
        [ -f "$f" ] || continue
        p=$(cat "$f")
        if [ -n "$p" ] && ps -p "$p" -o command= 2>/dev/null | grep -q 'claude -p'; then
            kill "$p"; sleep 2; kill -0 "$p" 2>/dev/null && kill -9 "$p"
            log "the runner's exit stopped a live session ($(basename "$(dirname "$f")"))"
        fi
    done
    rmdir "$AREA/run.lock"
}
trap cleanup EXIT
trap 'exit 130' INT TERM HUP

# Puts the run of session $1 aside as out/$1.try<n>, its cost still counted, and gives it empty folders again.
aside() {
    local label=$1 n=1 kind
    while [ -e "$AREA/out/$label.try$n" ]; do n=$((n + 1)); done
    for kind in out homes tmps; do
        mv "$AREA/$kind/$label" "$AREA/$kind/$label.try$n" && mkdir "$AREA/$kind/$label" || return 1
    done
    ASIDE="$AREA/out/$label.try$n"
}
if [ "$MODE" = --void ]; then
    grep -q -x "$2" "$AREA/order.txt" || { echo "$2 is no session of order.txt: nothing done"; exit 2; }
    [ -e "$AREA/out/$2/run.json" ] || { echo "$2 has not run: nothing done"; exit 2; }
    aside "$2" || exit 2
    printf '%s\n' "$3" > "$ASIDE/void.txt"
    log "$2 put aside by hand ($3); the next --paid runs it again"
    exit 0
fi

python3 -I tools/check_area.py | tail -n 8 | tee -a "$AREA/run.log"
[ "${PIPESTATUS[0]}" = 0 ] || { echo "the area does not hold: nothing run"; exit 2; }
log "claude $(claude --version)"
caffeinate -i -w $$ &

# One session $1 with key $2. Its exit status is the CLI's, 124 where the time limit stopped it. Its environment holds
# the variables exported below and no other, and no command line carries the key.
session() {
    local label=$1 key=$2
    local d="$AREA/s/$label" o="$AREA/out/$label"
    (
        cd "$d" || exit 2
        keep_path="$PATH"
        while IFS= read -r v; do unset "$v" 2>/dev/null; done < <(compgen -e)
        export PATH="$keep_path" HOME="$AREA/homes/$label" LANG=en_US.UTF-8
        export TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label"
        export GIT_CEILING_DIRECTORIES="$AREA/s" ANTHROPIC_API_KEY="$key"
        claude -p "$PROMPT" \
            --bare --restricted --safe-mode --strict-mcp-config --model "$MODEL" \
            --tools "Read" --allowedTools "Read" \
            --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Write,Task,Agent,ListAgents,SendMessage" \
            --max-budget-usd "$CAP" --output-format json < /dev/null > "$o/run.json" 2> "$o/run.err" 3<&- &
        pid=$!
        unset ANTHROPIC_API_KEY key
        echo "$pid" > "$o/run.pid"
        waited=0
        while kill -0 "$pid" 2>/dev/null; do
            if [ "$waited" -ge "$SESSION_LIMIT" ]; then
                kill "$pid"; sleep 5; kill -0 "$pid" 2>/dev/null && kill -9 "$pid"
                echo "stopped by the runner at $SESSION_LIMIT s" >> "$o/run.err"
                exit 124
            fi
            sleep 2
            waited=$((waited + 2))
        done
        wait "$pid"
    )
}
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
        [ -z "$hit" ] || { echo "$hit"; return 0; }
    done
    return 1
}
holds() {
    local label=$1 sid scan scan_status
    sid=$(session_id "$AREA/out/$label/run.json")
    [ -n "$sid" ] || { log "$label: no session id of a UUID's shape in its run.json"; return 1; }
    if left_outside "$sid" > /dev/null; then
        log "$label: a file naming its session stands outside the area"
        return 1
    fi
    scan=$(python3 -I tools/scan.py --clean "$label")
    scan_status=$?
    log "scan: $(echo "$scan" | head -n 1)"
    [ "$scan_status" = 0 ] || { log "$label: the transcript does not read clean, or none was read"; return 1; }
}

# THE FREE PREFLIGHT, once.
if [ ! -e "$AREA/out/preflight/run.json" ]; then
    session preflight "$REFUSED_KEY"
    log "$(python3 -I tools/after.py preflight "$?")"
fi
pre_cost=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get('total_cost_usd', 'unreadable'))" "$AREA/out/preflight/run.json" 2>/dev/null)
[ "$pre_cost" = 0 ] || [ "$pre_cost" = 0.0 ] || { log "preflight: the cost is ${pre_cost:-unreadable}, not 0: nothing more run"; exit 2; }
holds preflight || { log "preflight: does not hold: nothing more run"; exit 2; }
log "preflight: holds: cost 0, no file naming its session outside the area, a clean scan"
[ "$MODE" = --paid ] || exit 0

# The registered prediction, before any spend.
if ! awk -v h="$HEADING" '$0 == h { on = 1; next } on && /^## / { exit } on && /[^[:space:]]/ { found = 1 } END { exit found ? 0 : 1 }' "$WARDEN" 2>/dev/null; then
    log "the spec-warden's report holds no prediction under its heading: nothing paid run"
    exit 2
fi
copy="$AREA/warden-at-$(date '+%Y%m%d-%H%M%S').md"
cp "$WARDEN" "$copy" || { log "could not copy the spec-warden's report: nothing paid run"; exit 2; }
log "spec-warden's report copied, sha256 $(shasum -a 256 "$copy" | cut -c1-64)"

# Read in a process of its own, so nothing else of the file enters this one; never printed.
KEY="$( . "$ROOT/.env" > /dev/null 2>&1; printf %s "${ANTHROPIC_API_KEY:-}" )"
[ -n "$KEY" ] || { log "no key: nothing paid run"; exit 2; }

STOPPED=0
while read -r label <&3 && [ "$STOPPED" = 0 ]; do
    while :; do
        read -r state failed <<< "$(python3 -I tools/state.py "$label")"
        if [ "$state" = counts ]; then
            [ "${ran:-}" = "$label" ] || holds "$label" || { log "$label, already run, does not hold: runner stopped"; STOPPED=2; }
            break
        fi
        if [ "$state" = not ]; then
            if [ "$failed" -ge 1 ]; then
                log "$label did not count twice: runner stopped; the coordinator decides"
                STOPPED=4; break
            fi
            aside "$label" || { log "$label could not be put aside: runner stopped"; STOPPED=3; break; }
            log "$label did not count: put aside, its cost counted, and run once more"
        elif [ "$state" != none ]; then
            log "$label: its state cannot be read: runner stopped"; STOPPED=3; break
        fi
        spent=$(python3 -I tools/spent.py) || { log "spent unreadable: runner stopped"; STOPPED=3; break; }
        if ! python3 -I -c "import sys; sys.exit(0 if $spent + $CAP + $MARGIN + $COUNTS <= $CEILING else 1)"; then
            log "stopped before $label: spent $spent, and $CAP + $MARGIN + $COUNTS more would pass $CEILING"
            STOPPED=1; break
        fi
        log "$label (spent $spent, cap $CAP)"
        session "$label" "$KEY"
        line=$(python3 -I tools/after.py "$label" "$?") || { log "$label: after.py failed: runner stopped"; STOPPED=2; break; }
        log "$line"
        ran=$label
        holds "$label" || { log "$label does not hold: runner stopped"; STOPPED=2; break; }
        if [ "$(python3 -I tools/state.py "$label" | cut -d' ' -f1)" = counts ]; then
            proof=$(python3 -I tools/proven.py "$MODEL") || { log "$proof: runner stopped"; STOPPED=4; break; }
        fi
    done
done 3< "$AREA/order.txt"
log "spent $(python3 -I tools/spent.py) USD in all; $(for l in $(cat "$AREA/order.txt"); do python3 -I tools/state.py "$l"; done | grep -c '^counts') of 16 sessions count"
exit $STOPPED
