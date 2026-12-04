#!/bin/bash
# The blind seat of panels 266 and 267 (2026-12-04): panel 253's run.sh, changed as the brief of 2026-12-04 asks
# (.claude/worktrees/rebel-scratch/coord/blind-266-267.md) and as the panel skill's step 2 amended 2026-11-19 requires.
# Runs the ten sessions order.txt names, one at a time, never two, each from its own folder s/<label>/, which is the
# top of an empty git repository of its own; panel 267's readers get a second stage where their first try did not
# run exactly the one test: the same session resumed with the try's exact output. The author's budget is 10 USD for
# both sittings together, so the runner stops before any stage where spent + that stage's cap + MARGIN would pass
# CEILING (9.50; MARGIN 0.25 covers a stage that overruns its cap by one turn).
#
# NOT STARTED BEFORE THE SPEC-WARDENS' REGISTERED PREDICTIONS STAND: it refuses unless both reports hold them, and
# COPIES both, as they stand when it starts, beside run.log, logging their sha256.
#
# Every session takes: standard input from /dev/null; its folder the top of an empty git repository of its own
# (.gitignore `*`, user reader <reader@invalid>, no commit); HOME its own homes/<label>/, TMPDIR and
# CLAUDE_CODE_TMPDIR its own tmps/<label>/, all inside the repository's root; GIT_CEILING_DIRECTORIES the area's s/;
# the skill's flags with --bare and --model claude-opus-5-5 (panel 253's command); a time limit of SESSION_LIMIT s,
# past which it is stopped by its PID. After every stage the runner looks under the CLI's temporary folder outside
# the area for a file naming the session's id, and stops at the first.
#
# THE FREE PREFLIGHT first: one session in s/preflight/ (panel 266's inputs) with the real prompt and every flag,
# its key a string the API refuses and not shaped like a real key: it must cost 0, leave no file naming its id under
# the CLI's temporary folder, and read clean by tools/scan.py; the runner stops otherwise.
# The real key is read from the trunk's .env inside this script's own process, its length alone printed.
#
#   bash run.sh --preflight-only     the preflight alone, free
#   bash run.sh                      the preflight (if not yet run) and every session
set -u
RUNNER="$(cd "$(dirname "$0")" && pwd)"
AREA="$(dirname "$RUNNER")"
cd "$RUNNER" || exit 2

CAP_266=0.80
CAP_267=0.80
CAP_SECOND=0.60
MARGIN=0.25
CEILING=9.50
SESSION_LIMIT=900
ENV_FILE=/Users/joseph/Temp/heroes/heroes-lang/.env
ROUND=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/b41-round
WARDEN_266="$ROUND/docs/panel/266-reports/spec-warden.md"
WARDEN_267="$ROUND/docs/panel/267-reports/spec-warden.md"
COMPILER="$AREA/tree/heroes"
CLI_TMP="/private/tmp/claude-$(id -u)"
REFUSED_KEY="refused-by-design-this-is-no-key"
PROMPT="Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
log() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*" | tee -a "$RUNNER/run.log"; }

if ! mkdir "$RUNNER/run.lock" 2>/dev/null; then
    echo "another runner holds $RUNNER/run.lock: nothing run"
    exit 2
fi
trap 'rmdir "$RUNNER/run.lock"' EXIT

# The registered predictions first.
grep -q -F '**Prediction, registered before any blind run.**' "$WARDEN_266" || { echo "266's warden holds no registered prediction: nothing run"; exit 2; }
grep -q -x -F '## The prediction for the blind reading, registered first (05:19, before any code, grep or measurement of this sitting was read by this seat)' "$WARDEN_267" || { echo "267's warden holds no registered prediction: nothing run"; exit 2; }
stamp=$(date '+%Y%m%d-%H%M%S')
for p in 266 267; do
    w=WARDEN_$p
    cp "${!w}" "$RUNNER/warden-$p-at-$stamp.md" || { echo "could not copy ${!w}: nothing run"; exit 2; }
    log "spec-warden $p copied to warden-$p-at-$stamp.md, sha256 $(shasum -a 256 "$RUNNER/warden-$p-at-$stamp.md" | cut -c1-64)"
done

[ -s order.txt ] && [ -s key.txt ] || { echo "order.txt or key.txt missing: nothing run"; exit 2; }
[ -x "$COMPILER" ] || { echo "no compiler at $COMPILER: nothing run"; exit 2; }
python3 -I tools/check_area.py | tail -n 5 | tee -a "$RUNNER/run.log"
[ "${PIPESTATUS[0]}" = 0 ] || { echo "the area does not hold: nothing run"; exit 2; }
claude --version | tee -a "$RUNNER/run.log"
log "compiler $("$COMPILER" --version | tr '\n' ' ')"

# One stage of session $1: cap $2, key $3, output name $4 (run or run2), prompt $5, then any further words (--resume
# <id>). Its exit status is the CLI's, 124 where the time limit stopped it.
session() {
    local label=$1 cap=$2 key=$3 name=$4 prompt=$5
    shift 5
    local d="$AREA/s/$label" o="$AREA/out/$label"
    (
        cd "$d" || exit 2
        env -i PATH="$PATH" HOME="$AREA/homes/$label" LANG=en_US.UTF-8 \
            TMPDIR="$AREA/tmps/$label" CLAUDE_CODE_TMPDIR="$AREA/tmps/$label" \
            GIT_CEILING_DIRECTORIES="$AREA/s" ANTHROPIC_API_KEY="$key" \
          claude -p "$prompt" "$@" \
            --bare --restricted --safe-mode --strict-mcp-config --model claude-opus-5-5 \
            --tools "Read,Write" --allowedTools "Read,Write" \
            --disallowedTools "Bash,WebFetch,WebSearch,Glob,Grep,Edit,Task,Agent,ListAgents,SendMessage" \
            --max-budget-usd "$cap" --output-format json < /dev/null > "$o/$name.json" 2> "$o/$name.err" &
        pid=$!
        echo "$pid" > "$o/$name.pid"
        waited=0
        while kill -0 "$pid" 2>/dev/null; do
            if [ "$waited" -ge "$SESSION_LIMIT" ]; then
                kill "$pid"
                sleep 5
                kill -0 "$pid" 2>/dev/null && kill -9 "$pid"
                echo "stopped by the runner at $SESSION_LIMIT s, pid $pid" >> "$o/$name.err"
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
    session preflight "$CAP_266" "$REFUSED_KEY" run "$PROMPT"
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

# The key from the trunk's .env, its length alone printed, never its value.
set -a
. "$ENV_FILE"
set +a
echo "ANTHROPIC_API_KEY length ${#ANTHROPIC_API_KEY}"
[ "${#ANTHROPIC_API_KEY}" -gt 0 ] || { echo "no key: nothing run"; exit 2; }

STOPPED=0
while read -r label <&3; do
    [ -n "$label" ] || continue
    sitting=$(awk -v l="$label" '$1 == l { split($2, a, "-"); print a[1] }' key.txt)
    case "$sitting" in
        266) cap=$CAP_266 ;;
        267) cap=$CAP_267 ;;
        *) log "$label names no sitting: runner stopped"; STOPPED=3; break ;;
    esac
    if [ -f "$AREA/out/$label/run.json" ]; then
        echo "$label already run, its cost counted"
    else
        spent=$(python3 -I tools/spent.py) || { log "spent unreadable: runner stopped"; STOPPED=3; break; }
        if ! fits "$spent" "$cap"; then
            log "stopped before $label: spent $spent, and $cap + $MARGIN more would pass $CEILING"
            STOPPED=1
            break
        fi
        log "$label (spent $spent, cap $cap)"
        session "$label" "$cap" "$ANTHROPIC_API_KEY" run "$PROMPT"
        status=$?
        log "$(python3 -I tools/after.py "$label" run "$status")"
        if left_outside "$(session_id "$AREA/out/$label/run.json")"; then
            log "$label left a file naming its session under $CLI_TMP, outside the repository's root: runner stopped"
            STOPPED=2
            break
        fi
    fi
    [ "$sitting" = 267 ] || continue
    [ -f "$AREA/out/$label/try1.json" ] || log "$(python3 -I tools/try.py "$label" 1 "$COMPILER")"
    t1=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1]))['verdict'])" "$AREA/out/$label/try1.json" 2>/dev/null)
    case "$t1" in
        refused|"accepted, but not exactly the one test") ;;
        *) continue ;;
    esac
    [ -f "$AREA/out/$label/run2.json" ] && { echo "$label second stage already run"; continue; }
    sid=$(session_id "$AREA/out/$label/run.json")
    [ -n "$sid" ] || { log "$label: no session id to resume: its second try is not run"; continue; }
    python3 -I tools/second.py "$label"
    spent=$(python3 -I tools/spent.py) || { log "spent unreadable: runner stopped"; STOPPED=3; break; }
    if ! fits "$spent" "$CAP_SECOND"; then
        log "stopped before $label's second stage: spent $spent, and $CAP_SECOND + $MARGIN more would pass $CEILING"
        STOPPED=1
        break
    fi
    log "$label second stage (spent $spent, cap $CAP_SECOND), resuming $sid"
    session "$label" "$CAP_SECOND" "$ANTHROPIC_API_KEY" run2 "$(cat "$AREA/out/$label/prompt2.txt")" --resume "$sid"
    status=$?
    log "$(python3 -I tools/after.py "$label" run2 "$status")"
    if left_outside "$(session_id "$AREA/out/$label/run2.json")"; then
        log "$label left a file naming its session under $CLI_TMP, outside the repository's root: runner stopped"
        STOPPED=2
        break
    fi
    log "$(python3 -I tools/try.py "$label" 2 "$COMPILER")"
done 3< order.txt
log "spent $(python3 -I tools/spent.py) USD in all"
python3 -I tools/scan.py | tee -a "$RUNNER/run.log"
exit $STOPPED
