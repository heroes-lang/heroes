#!/bin/bash
# The blind seat of panel 275 (2026-12-21): panel 274's run.sh (docs/panel/274-briefs/blind/runner/run.sh, itself
# panel 266's and panel 253's), ported to this sitting's design (docs/panel/275-briefs/llm-ergonomist.md) and the
# coordinator's brief of 2026-12-21. What changed from 274's, and what was kept byte for byte, is README.md's.
#
# Runs the sessions order.txt names, one at a time, never two (274's concurrency), each from its own folder
# s/<folder>/ in the area area.txt names (.claude/worktrees/275-blind/), which is the top of an empty git repository
# of its own, as is each s/<folder>/. A folder's name is eight hex digits and carries no arm and no task; key.txt,
# here in runner/ and never under the area, says which is which. Every session has the one cap CAP (1.00 USD,
# --max-budget-usd). The author's yes of 2026-12-21 is for up to 50 USD: the runner stops BEFORE a session once the
# sum of total_cost_usd over every run.json has reached STOP_AT (45.00), saying so, and before any session whose
# CAP + MARGIN (0.25, a session that overruns its cap by one turn) would take the sum past AUTHORISED (50.00).
#
# NO PAID SESSION BEFORE THE FREE PREFLIGHT HAS BEEN READ: `bash run.sh` (the paid run) refuses unless
# preflight.result, which only `bash run.sh --preflight-only` writes and only where the preflight holds, exists and
# reads `clean`, and names the claude this run finds (`claude --version`); and it asks the preflight's three
# questions again before it pays for anything.
#
# NOR BEFORE THE SPEC-WARDEN'S REGISTERED PREDICTIONS STAND: the paid run refuses unless 275-reports/spec-warden.md
# holds the line HEADING exactly once, with text under it; it copies that section's text, as it stands when the
# paid part starts, to warden-predictions-at-<stamp>.md and the whole report to warden-at-<stamp>.md, beside
# run.log, logging the time and both sha256; and it refuses where the section differs from the first copy it made,
# so predictions edited after the reading began stop it.
#
# Every session takes: standard input from /dev/null; its folder the top of an empty git repository of its own
# (.gitignore `*`, user reader <reader@invalid>, no commit); HOME its own homes/<folder>/, TMPDIR and
# CLAUDE_CODE_TMPDIR its own tmps/<folder>/, all inside the repository's root; GIT_CEILING_DIRECTORIES the area's s/;
# the skill's flags with --bare and --model claude-opus-5-5 (panel 253's command); no credential on any command line
# (the environment is built by unsetting every exported variable and exporting these, not by `env -i`, whose
# argv `ps` reads); a time limit of SESSION_LIMIT s, past which it is stopped by its PID, and a live session is
# stopped on any exit of the runner. After every session the runner asks three things, and stops on the first
# that does not hold (`holds`): a session id of a UUID's shape; no file naming it outside the area, under the
# CLI's temporary folder, the system's temporary folders or the real home's .claude/; a transcript that reads
# clean, a git status naming reader seen in it. Started again, it asks the same of every session already run
# before it pays for another, so a stop holds; a run.json of any size, an empty one included, is a session run.
#
# THE FREE PREFLIGHT: one session in s/preflight/ (arm S, task1's files) with the real prompt and every flag, its
# key a string the API refuses and not shaped like a real key: it must cost 0, leave no file naming its id outside
# the area, and read clean by tools/scan.py; then preflight.result is written, and the runner stops.
#
# THE MODEL, after the first paid session (panel 274's critic, F11): a refused key never reaches model selection,
# so the first paid session is the first answer to whether this claude serves claude-opus-5-5; before every later
# session tools/proven.py asks that some paid session read that model alone and `counts`, so the runner stops after
# the first unless it did, at most one cap spent learning it.
#
# The real key is read from the trunk's .env inside this script's own process, its length alone printed, and only
# in the paid run, after the preflight's questions and the predictions.
#
#   bash run.sh --preflight-only     the preflight alone, free; writes preflight.result where it holds
#   bash run.sh --preflight-again    moves the earlier preflight aside (area's old-preflights/<stamp>/), then as above
#   bash run.sh                      the paid run: every session of order.txt not yet run
set -u
RUNNER="$(cd "$(dirname "$0")" && pwd)"
cd "$RUNNER" || exit 2
AREA="$(cat "$RUNNER/area.txt")"
REPORTS="$(cd "$RUNNER/../../.." && pwd)/275-reports"

CAP=1.00
MARGIN=0.25
STOP_AT=45.00
AUTHORISED=50.00
SESSION_LIMIT=900
MODEL=claude-opus-5-5
ENV_FILE=/Users/joseph/Temp/heroes/heroes-lang/.env
WARDEN="$REPORTS/spec-warden.md"
HEADING='## Predictions registered before the blind reading'
REAL_HOME="$HOME"
CLI_TMP="/private/tmp/claude-$(id -u)"
SYS_TMP="$(getconf DARWIN_USER_TEMP_DIR 2>/dev/null)"
REFUSED_KEY="refused-by-design-this-is-no-key"
PROMPT="Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
log() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*" | tee -a "$RUNNER/run.log"; }

case "${1:-}" in
    "") MODE=paid ;;
    --preflight-only) MODE=preflight ;;
    --preflight-again) MODE=again ;;
    *) echo "usage: bash run.sh [--preflight-only | --preflight-again]; '$1' is none of them: nothing run"; exit 2 ;;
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

for f in key.txt tasks.txt names.txt inputs.sha256 arms/S.spec.md arms/S.source; do
    [ -s "$f" ] || { echo "$f missing or empty (README.md says which tool makes it): nothing run"; exit 2; }
done
[ -d "$AREA/.git" ] || { echo "no area at $AREA (bash tools/make_area.sh makes it): nothing run"; exit 2; }
command -v claude > /dev/null || { echo "no claude on PATH: nothing run"; exit 2; }
if [ "$MODE" = paid ]; then
    [ -s preflight.result ] || { echo "no preflight.result: run 'bash run.sh --preflight-only' first and read it; nothing run"; exit 2; }
    [ "$(head -n 1 preflight.result)" = clean ] || { echo "preflight.result does not read clean: nothing run"; exit 2; }
    [ -s order.txt ] || { echo "no order.txt: the paid folders are not made (bash tools/make_sessions.sh); nothing run"; exit 2; }
fi

# --preflight-again: the earlier preflight's outputs are moved aside, never removed, and its folder left as made.
if [ "$MODE" = again ]; then
    keep="$AREA/old-preflights/$(date '+%Y%m%d-%H%M%S')"
    mkdir -p "$keep" || exit 2
    for k in out homes tmps; do
        if [ -d "$AREA/$k/preflight" ]; then
            mv "$AREA/$k/preflight" "$keep/$k" && mkdir "$AREA/$k/preflight" || { echo "could not move $k/preflight aside: nothing run"; exit 2; }
        fi
    done
    [ ! -f "$AREA/s/preflight/report.md" ] || mv "$AREA/s/preflight/report.md" "$keep/report.md" || exit 2
    [ ! -f preflight.result ] || mv preflight.result "$keep/preflight.result" || exit 2
    log "the earlier preflight moved aside to $keep"
fi

python3 -I tools/check_area.py | tail -n 8 | tee -a "$RUNNER/run.log"
[ "${PIPESTATUS[0]}" = 0 ] || { echo "the area does not hold: nothing run"; exit 2; }
CLAUDE_VERSION="$(claude --version < /dev/null)"
log "claude $CLAUDE_VERSION"
if [ "$MODE" = paid ] && [ "$(sed -n 's/^claude //p' preflight.result)" != "$CLAUDE_VERSION" ]; then
    log "the preflight was read with claude '$(sed -n 's/^claude //p' preflight.result)', and this claude is '$CLAUDE_VERSION': 'bash run.sh --preflight-again' first; nothing paid run"
    exit 2
fi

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
# reached SPENT LIMIT: the sum has reached the limit. fits SPENT: one more session, at its cap and the margin,
# stays within what the author authorised.
reached() { python3 -I -c "import sys; sys.exit(0 if float(sys.argv[1]) >= float(sys.argv[2]) else 1)" "$1" "$2"; }
fits() { python3 -I -c "import sys; s, c, m, a = map(float, sys.argv[1:]); sys.exit(0 if s + c + m <= a else 1)" "$1" "$CAP" "$MARGIN" "$AUTHORISED"; }

# THE FREE PREFLIGHT, once: a run.json of any size means it ran, an empty one reading as an unreadable cost. The
# paid run never starts it: it reads what the preflight left.
if [ "$MODE" != paid ] && [ ! -e "$AREA/out/preflight/run.json" ]; then
    ls -la "$CLI_TMP" > "$AREA/out/preflight/cli-tmp-before.txt" 2>&1
    session preflight "$CAP" "$REFUSED_KEY"
    status=$?
    ls -la "$CLI_TMP" > "$AREA/out/preflight/cli-tmp-after.txt" 2>&1
    diff "$AREA/out/preflight/cli-tmp-before.txt" "$AREA/out/preflight/cli-tmp-after.txt" > "$AREA/out/preflight/cli-tmp-diff.txt"
    line=$(python3 -I tools/after.py preflight "$status") || { log "preflight: after.py failed (its copy into $REPORTS/blind-runs/): nothing more run"; exit 2; }
    log "preflight: $line"
    log "preflight: $CLI_TMP listing before and after differ in $(grep -c '^[<>]' "$AREA/out/preflight/cli-tmp-diff.txt") lines (other sessions on this Mac write there too)"
fi
[ -e "$AREA/out/preflight/run.json" ] || { log "preflight: no run.json, the preflight has not run: nothing run"; exit 2; }
pre_cost=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get('total_cost_usd', 'unreadable'))" "$AREA/out/preflight/run.json" 2>/dev/null)
pre_sid=$(session_id "$AREA/out/preflight/run.json")
log "preflight: cost ${pre_cost:-unreadable}, session $pre_sid"
if [ "$pre_cost" != "0" ] && [ "$pre_cost" != "0.0" ]; then
    log "preflight: the cost is ${pre_cost:-unreadable}, not 0: nothing more run"
    exit 2
fi
holds preflight || { log "preflight: does not hold: nothing more run"; exit 2; }
log "preflight: holds: cost 0, no file naming its session under $CLI_TMP, $SYS_TMP, /private/tmp or $REAL_HOME/.claude, a clean scan"
if [ "$MODE" != paid ]; then
    if [ ! -e preflight.result ]; then
        {
            echo clean
            echo "session $pre_sid"
            echo "cost $pre_cost"
            echo "scan $(python3 -I tools/scan.py preflight | head -n 1)"
            echo "claude $CLAUDE_VERSION"
            echo "at $(date '+%Y-%m-%d %H:%M:%S %Z')"
        } > preflight.result
        log "preflight: preflight.result written, clean"
    elif [ "$(sed -n 's/^claude //p' preflight.result)" != "$CLAUDE_VERSION" ]; then
        log "preflight: preflight.result was written with claude '$(sed -n 's/^claude //p' preflight.result)', and this claude is '$CLAUDE_VERSION': the paid run will refuse it; 'bash run.sh --preflight-again'"
    fi
    log "preflight only: stopped before any paid session"
    exit 0
fi
[ "$(sed -n 's/^session //p' preflight.result)" = "$pre_sid" ] || { log "preflight.result names another session than out/preflight/run.json: nothing paid run"; exit 2; }

# The registered predictions, before any spend: the section's text copied, hashed and timed, and held to the first copy.
[ "$(grep -c -x -F "$HEADING" "$WARDEN" 2>/dev/null)" = 1 ] || { log "the spec-warden's report does not hold the line '$HEADING' exactly once: nothing paid run"; exit 2; }
stamp=$(date '+%Y%m%d-%H%M%S')
at=$(date '+%Y-%m-%d %H:%M:%S %Z')
awk -v h="$HEADING" '$0 == h { on = 1; print; next } on && /^## / { exit } on { print }' "$WARDEN" > "$RUNNER/warden-predictions-at-$stamp.md"
[ "$(grep -c '[^[:space:]]' "$RUNNER/warden-predictions-at-$stamp.md")" -gt 1 ] || { log "the section '$HEADING' holds no text under its heading: nothing paid run"; exit 2; }
cp "$WARDEN" "$RUNNER/warden-at-$stamp.md" || { log "could not copy $WARDEN: nothing paid run"; exit 2; }
log "the spec-warden's registered predictions copied at $at to warden-predictions-at-$stamp.md, sha256 $(shasum -a 256 "$RUNNER/warden-predictions-at-$stamp.md" | cut -c1-64); the whole report to warden-at-$stamp.md, sha256 $(shasum -a 256 "$RUNNER/warden-at-$stamp.md" | cut -c1-64)"
first=$(ls "$RUNNER"/warden-predictions-at-*.md | sort | head -n 1)
if ! cmp -s "$first" "$RUNNER/warden-predictions-at-$stamp.md"; then
    log "the registered predictions differ from their first copy, $(basename "$first"): nothing paid run; the coordinator decides"
    exit 2
fi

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
    entry=$(awk -v l="$label" '$1 == l { print $2 " " $3 " #" $4 }' key.txt)
    [ -n "$entry" ] || { log "$label is not in key.txt: runner stopped"; STOPPED=3; break; }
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
    if reached "$spent" "$STOP_AT"; then
        log "stopped before $label: $spent USD spent, which has reached $STOP_AT USD; no further session starts (the author's yes of 2026-12-21 is for up to $AUTHORISED USD)"
        STOPPED=1
        break
    fi
    if ! fits "$spent"; then
        log "stopped before $label: $spent USD spent, and its cap $CAP + $MARGIN more would pass $AUTHORISED"
        STOPPED=1
        break
    fi
    log "$label $entry (spent $spent, cap $CAP)"
    session "$label" "$CAP" "$ANTHROPIC_API_KEY"
    status=$?
    line=$(python3 -I tools/after.py "$label" "$status") || { log "$label: after.py failed (its copy into $REPORTS/blind-runs/): runner stopped"; STOPPED=2; break; }
    log "$line"
    holds "$label" || { log "$label does not hold: runner stopped"; STOPPED=2; break; }
    [ "$proof_status" = 0 ] || log "$label: $(python3 -I tools/proven.py "$MODEL")"
done 3< order.txt
log "spent $(python3 -I tools/spent.py) USD in all"
python3 -I tools/scan.py | tee -a "$RUNNER/run.log"
exit $STOPPED
