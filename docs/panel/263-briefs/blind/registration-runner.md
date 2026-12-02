# Panel 263, the llm-ergonomist's blind reading: the runner, registered

Written 2026-12-02 from 00:30 (`date`) by the run's session, lane blind263, **before any session, the free preflight
included**, beside `registration.md` (sha256 `ccfe31a05ad2e3fcc3a453738eab444c39cada636b25730dad3ff34da58616d3`, which
`run.sh` pins as `REGISTRATION_SHA`). **The runner is panel 264's** (`.claude/worktrees/264-llm-ergonomist/run.sh` and
`preflight.sh`, the files its run ran, its battery stop included) **with panel 262's three-arm, two-task tools**
(`.claude/worktrees/262-llm-ergonomist/tools/make_sessions.py`, `make_verdict.py`, `check_folders.py`,
`brief-verdict-reports.md`), every change a `diff -u` below. **The area**:
`.claude/worktrees/lane-blind263-scratch/263-llm-ergonomist/`, made at 00:28 (`git init`, `.gitignore` `*`, `user.name`
`reader`, `user.email` `reader@invalid`, no commit; `home/`, `tmp/`).

## Unchanged, by hash

| file | the same bytes as | sha256, first 16 |
|---|---|---|
| `tools/scan.py` | panel 264's area's (`cmp`) | `41aae8419d682a6d` |
| `tools/check_area.py` | panel 264's area's (`cmp`) | `083089c60775136c` |
| `tools/read_runs.py` | panel 264's area's (`cmp`) | `d6fe89f5c79e6d93` |
| `tools/brief-verdict.md` | panel 264's area's (`cmp`) | `52d37bb04ac8ab20` |
| `tools/after.py` | panel 264's area's (`cmp`) | `e5b8bd741da31af5` |
| `tools/reads.py` | panel 264's area's (`cmp`) | `a1519e78f9154349` |
| `tools/spent.py` | panel 264's area's (`cmp`) | `0f46d1878d433bc5` |
| `tools/brief-session.md` | panel 264's area's (`cmp`) | `01855da511c5b0da` |
| `tools/brief-verdict-reports.md` | panel 262's area's (`cmp`) | `1a93433adf1aca1b` |

## The inputs, `tools/inputs.sha256`

The three arms, the two tasks, the session brief and the 27 programs, as `make_sessions.py` asserts them before it
makes a folder:

```
arms/spec-now.md 9ac5b697a1a7d3127c2c9a0a360a4ba5a7d491188b9754fb92dffa7a6b561ca6
arms/spec-adopted.md 1d05e1d5febae64dd18f3e8e3d6f7d6502f8274a5ffb569ed2dc408b157caa15
arms/spec-rival.md a888f680cb3394ad3eeea095f6ec1845fb2230c836640b92612bc3583baa48a4
tasks/task-t1.md a2254796e604433dae4267a86a9a09bb1229685fd47845388dde1eb7feafc917
tasks/task-t2.md fa5ca3fcdd642304bd4b62c81c92f85bcfab0a5481b36ecd8d91c1f37de3d4f3
tools/brief-session.md 01855da511c5b0da778b0794175646721ec88e767920380f4b853844bc8c5fc8
programs/canary.h d85e31b43d8f9c65f301eabe1662cf862e0403e19c7961a01768ed1afa009470
programs/gt.h 70ec4f149edf4a117c71f7d1f88201f79667e77205f7d21dcc4e7a4a1ca3ed28
programs/hop.h 862ff28ebbac7bab2b0601fa61f924518b170b3509f5aa0ab5f059961044e64e
programs/own.h eedec9e51bebba0198e99d0bcc011f72da8deec0b0606b5a05f6668d494847a0
programs/p1.hero e5e61980f5899bd0d4e595710145c757b4f18aa62578dda6e8df89dcf150b73d
programs/p10.hero c17215490ed88109bf66598c63dee79574fccb5f3cdc34671b21c6709d8ff1af
programs/p11.hero 3cd628be52281270d9fa32c031103ee79fd0f2504b77901d50bbb47e721aaef3
programs/p2.hero 5401e8569763f1ac037fd283c350f2b506a1f2ce8c9d0fe3abd02cff40d4c3d9
programs/p3.hero 90372f1b4ef1e06417a1dc3aa4a3f5483ebb2da513ab56a7af6dcfb617f3bf74
programs/p4.hero 950c9334a3fbdbab8927e52faf18dac092fbc6e85b557d2fc3d799e5aa3fa519
programs/p5.hero 36858fb87bc713d89274f58b38c6e008f26bfc7a0cc79d0f786881218a27f8f2
programs/p6.hero 32f93643fd8ac41f029ba2aa93ef87ed2270b2795b7e07930037c899beb99a58
programs/p7.hero 45f901ea51bbdc759aba2642f2922364045547ab24053843b808c4f435eb853c
programs/p8.hero bf1225d4e2d1ce8441b19619016f289f0609c2d06e22be0fa3baeb37d819b002
programs/p9.hero dfeca6843c856dd73851c2db9ed267e5298ec04bc0cbf8887e9ca8f77d440360
programs/park.h d9cc8a7465bf5b1b9ee5f2823e23a1eda207f88b1db7da8df9c1ef25ca97edb3
programs/q1.hero b90aa0099e6d78b3c4c30617c77bd428e15fd59b5732a2cd3a6ef2c8c4c42db5
programs/q2.hero eaf1adf3b351d897ae861451829edce8f5f728a0dba1eb36bbb481131f6c96ce
programs/q3.hero b7f9817176cea9d12e0a6756dc0b4f61baee885f92293c5a7a339d0cfdf955d9
programs/q4.hero 6616367dcedee4fd0c925731f8892b2f5030d249dccec70d5757d70cef96af24
programs/q5.hero 792bff2f88e0bc03d0279acd57ac4f6be2855bf34dbfaa6eed51a3a3d0cca4d4
programs/q6.hero fa0e49e56a48ff713f7bb989c58e7c12821b0e000d3ef05b5d9c1385bef6f0dc
programs/q7.hero 8b06b62889bfb8f16648f7eab9f5f21ea9055a73bff89326f0d6031cbb9e8ba5
programs/q8.hero fb0ebfb8de3419881476c906a44299031ef60c95e0e701b3cb2c1c0a038e6b47
programs/q9.hero 155128b3025aac4a90a512c32a14a295510f920518e3fc9f082129f1f142e645
programs/shared.h f6bfe69a923dac3cb3414668ea4dcf9380b9b2bcac19d0b0d64a5b1bceacf506
programs/sw.h a0ad5c5e9306bcfd3111230076c6af58d6796e81395e9cf8860cdc0bc5aaa00d
```

## The order's seed

`SEED = 993035899`, drawn 2026-12-02 00:26:20 by `python3 -I -c 'import secrets; print(secrets.randbits(31))'`,
written in `registration.md` and in `make_sessions.py` before the first session; `random.Random(SEED).shuffle` over
the 30 (task, arm, replicate) cells sorted, the verdict last. The labels: `secrets.SystemRandom().sample` over the
letters standing in none of `now`, `adopted`, `rival`, written to `key.txt` alone, printed nowhere.

## The changes, each a `diff -u`

### `run.sh`, against panel 264's

```diff
--- /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/264-llm-ergonomist/run.sh	2026-11-29 13:55:23
+++ run.sh	2026-12-02 00:29:52
@@ -1,17 +1,17 @@
 #!/bin/bash
-# Panel 264's blind seat (panel 256's runner as panels 257, 259, 261 and 262 adapted it, adapted again for panel 264:
-# see tools/registration-runner.md, docs/panel/264-briefs/blind/registration-runner.md, for every difference and its
-# diff). Runs the 11 sessions order.txt names, one at a time, never two, each from its own folder: the 10 graded ones
-# (t1 under `r1` and `r2`, five each) capped at 1.00 USD each, the verdict at 1.50, and stops before the sum plus the
-# next session's cap plus a 0.10 margin would pass 15.00 USD, the author's ceiling for this run (2026-11-29 about
-# 02:18, the answer *2a* to /decide, recorded under panel 264's `## Author's verdict`).
+# Panel 263's blind seat (panel 256's runner as panels 257, 259, 261, 262 and 264 adapted it, adapted again for panel
+# 263: see tools/registration-runner.md, docs/panel/263-briefs/blind/registration-runner.md, for every difference and
+# its diff). Runs the 31 sessions order.txt names, one at a time, never two, each from its own folder: the 30 graded
+# ones (t1 and t2 under `now`, `adopted` and `rival`, five each) capped at 1.00 USD each, the verdict at 2.00, and stops
+# before the sum plus the next session's cap plus a 2.00 margin would pass 20.00 USD, the author's ceiling for this run
+# (2026-12-01 about 18:20, meant as: *the blind reading, even 20 dollars*).
 # A folder already holding run.json is skipped and its cost counted, so a stopped run resumes.
 #
 # NOT TO BE STARTED BEFORE THE SPEC-WARDEN'S REPORT HOLDS ITS REGISTERED PREDICTIONS (panel 251's critic,
 # finding 4). This script refuses to start unless $WARDEN holds the heading
 #   ## Predictions registered before the blind run
 # with at least one non-empty line under it before the next `## ` heading, and that section's sha256 is the one
-# pinned below (the section as it stood when this area was prepared, 2026-11-29); it COPIES the report, as it
+# pinned below (the section as it stood when this area was prepared, 2026-12-02); it COPIES the report, as it
 # stands when the runner starts, to warden-at-start.md beside run.log (a later start keeps the first copy and writes
 # warden-at-resume-<time>.md), and logs the copy's sha256 (panel 253's critic, finding 6).
 #
@@ -41,7 +41,7 @@
 # stops before any paid session unless they are `Read` alone, the registration's assumption on the day.
 #
 # Started by the blind-run session the coordinator of M-rebel-library launched on the author's authorisation:
-#   bash /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/264-llm-ergonomist/run.sh
+#   bash <scratch>/263-llm-ergonomist/run.sh
 set -u
 HERE="$(cd "$(dirname "$0")" && pwd)"
 cd "$HERE" || exit 2
@@ -53,18 +53,19 @@
 esac
 
 CAP_T1=1.00
-CAP_VERDICT=1.50
-MARGIN=3.00
-CEILING=15.00
-REGISTERED_CEILING=15.00
+CAP_T2=1.00
+CAP_VERDICT=2.00
+MARGIN=2.00
+CEILING=20.00
+REGISTERED_CEILING=20.00
 SESSION_LIMIT=1800
 ENV_FILE=/Users/joseph/Temp/heroes/heroes-lang/.env
-WARDEN=/Users/joseph/Temp/heroes/heroes-lang/docs/panel/264-reports/spec-warden.md
-WARDEN_SECTION_SHA=1e5e99914d025ab68ffb1ea14554d5969c9985c68ccb2aca30cd6c7bd48475fb
+WARDEN=/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/lane-blind263/docs/panel/263-reports/spec-warden.md
+WARDEN_SECTION_SHA=08bfbaee5f5284d6b3204249fa24497398c41a44cde95a9a1533a518e9d6e286
 # The registration written before any session by the run's session, pinned here.
 REGISTRATION="$HERE/tools/registration.md"
-REGISTRATION_SHA=8e2dfade92ac28a148980db33c4f6fd3c36170aa93eb84ddc80ce8f9c08bc8d2
-HEADING="## Registered predictions (their instrument: panel 262's blind runner, which exists; the run is the author's to authorise)"
+REGISTRATION_SHA=ccfe31a05ad2e3fcc3a453738eab444c39cada636b25730dad3ff34da58616d3
+HEADING="## Predictions registered before the blind run"
 CLI_TMP="/private/tmp/claude-$(id -u)"
 REFUSED_KEY="sk-ant-api03-refused-by-design-panel-preflight"
 PROMPT="Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
@@ -220,6 +221,7 @@
     case "$folder" in
         verdict) d="$HERE/verdict"; cap=$CAP_VERDICT ;;
         t1-*) d="$HERE/s/$folder"; cap=$CAP_T1 ;;
+        t2-*) d="$HERE/s/$folder"; cap=$CAP_T2 ;;
         *) log "$folder names no task: runner stopped"; STOPPED=3; break ;;
     esac
     if [ -f "$d/run.json" ]; then
@@ -243,7 +245,7 @@
     if [ "$folder" = verdict ]; then
         python3 -I tools/check_folders.py --verdict || { log "verdict/ is not what was built: runner stopped"; STOPPED=3; break; }
     fi
-    # Amended 2026-11-29 after t1-e-2 (registration.md § Amended during the run): no paid session on battery, where a
+    # Panel 264's amendment of 2026-11-29, after its t1-e-2 (its registration.md § Amended during the run): no paid session on battery, where a
     # closed lid sleeps this Mac and every sleep aborts the session's answer mid-stream and pays for it again.
     if ! pmset -g batt 2>/dev/null | grep -q "AC Power"; then
         log "stopped before $folder: this Mac draws from its battery; plug it in, keep the lid open, and run run.sh again"
```

### `preflight.sh`, against panel 264's

```diff
--- /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/264-llm-ergonomist/preflight.sh	2026-11-29 13:54:54
+++ preflight.sh	2026-12-02 00:29:30
@@ -1,5 +1,5 @@
 #!/bin/bash
-# Panel 264's preflight (panel 262's, its arms, task, folders, caps, ceiling, arm checks and warden heading changed for panel 264): everything that can be asked of the area before a paid session, and it SPENDS NOTHING.
+# Panel 263's preflight (panel 264's, its arms, tasks, folders, caps, ceiling, arm checks and warden heading changed for panel 263): everything that can be asked of the area before a paid session, and it SPENDS NOTHING.
 #   bash preflight.sh            the static checks alone: no `claude -p`, no API call, no key read except its LENGTH
 #   bash preflight.sh --session  the static checks, then `bash run.sh --preflight-only`: the one free session of
 #                                run.sh (panel 256's), whose key is a string the API refuses (cost 0 measured at
@@ -21,14 +21,14 @@
 
 chk "run.sh parses (bash -n)" 'bash -n run.sh'
 chk "no run.lock stands" '[ ! -e run.lock ]'
-CAP1=$(const CAP_T1); CAPV=$(const CAP_VERDICT); MARGIN=$(const MARGIN); CEILING=$(const CEILING)
-echo "      constants of run.sh: t1 cap $CAP1, verdict cap $CAPV, margin $MARGIN, ceiling $CEILING (registered ceiling $(const REGISTERED_CEILING), the author's), per-session limit $(const SESSION_LIMIT) s"
-chk "caps are the registered 1.00 (t1) and 1.50 (verdict), margin 3.00 (amended after t1-e-2's overshoot of 0.445)" '[ "$CAP1" = 1.00 ] && [ "$CAPV" = 1.50 ] && [ "$MARGIN" = 3.00 ]'
-chk "ceiling is 15.00, the author's for the whole run" '[ "$CEILING" = 15.00 ]'
-GRADED=$(python3 -I -c "print(f'{10*$CAP1:.2f}')")
-WORST=$(python3 -I -c "print(f'{10*$CAP1 + $CAPV:.2f}')")
-echo "      worst case, every session to its cap: the 10 graded $GRADED USD, with the verdict $WORST; the registration's estimate about 5 to 7, an inference, unrun"
-chk "the 10 graded sessions and the verdict at their caps stay under the ceiling, margin included (every session can run)" "python3 -I -c 'import sys; sys.exit(0 if $WORST + $MARGIN <= $CEILING else 1)'"
+CAP1=$(const CAP_T1); CAP2=$(const CAP_T2); CAPV=$(const CAP_VERDICT); MARGIN=$(const MARGIN); CEILING=$(const CEILING)
+echo "      constants of run.sh: t1 cap $CAP1, t2 cap $CAP2, verdict cap $CAPV, margin $MARGIN, ceiling $CEILING (registered ceiling $(const REGISTERED_CEILING), the author's), per-session limit $(const SESSION_LIMIT) s"
+chk "caps are the registered 1.00 (t1), 1.00 (t2) and 2.00 (verdict), margin 2.00" '[ "$CAP1" = 1.00 ] && [ "$CAP2" = 1.00 ] && [ "$CAPV" = 2.00 ] && [ "$MARGIN" = 2.00 ]'
+chk "ceiling is 20.00, the author's for the whole run" '[ "$CEILING" = 20.00 ]'
+WORST=$(python3 -I -c "print(f'{15*$CAP1 + 15*$CAP2 + $CAPV:.2f}')")
+echo "      worst case, every session to its cap: $WORST USD, above the ceiling: the runner's stop rule, not the caps, bounds the run; the registration's estimate 12 to 16.5, an inference, unrun"
+chk "run.sh stops before a session where spent + its cap + the margin would pass the ceiling" 'grep -qF -- "sys.exit(0 if \$spent + \$cap + \$MARGIN <= \$CEILING else 1)" run.sh'
+chk "run.sh stops before a paid session on battery" 'grep -qF -- "pmset -g batt" run.sh'
 
 # the runner's own text: every flag of the registered command, no tool beyond Read and Write
 for f in '--bare' '--restricted' '--safe-mode' '--strict-mcp-config' '--model claude-opus-5-5' '--tools "Read,Write"' '--allowedTools "Read,Write"' \
@@ -48,15 +48,17 @@
 REG_SHA=$(grep -E '^REGISTRATION_SHA=' run.sh | cut -d= -f2)
 chk "tools/registration.md is the file run.sh pins" '[ "$(sha tools/registration.md)" = "$REG_SHA" ]'
 chk "every arm's full sha256 stands in the registration" \
-    'for a in r1 r2; do grep -qF "$(grep "arms/spec-$a.md" tools/inputs.sha256 | cut -d" " -f2)" tools/registration.md || exit 1; done'
+    'for a in now adopted rival; do grep -qF "$(grep "arms/spec-$a.md" tools/inputs.sha256 | cut -d" " -f2)" tools/registration.md || exit 1; done'
 for pair in 'scan.py 41aae8419d682a6d' 'check_area.py 083089c60775136c' 'read_runs.py d6fe89f5c79e6d93' 'brief-verdict.md 52d37bb04ac8ab20' 'after.py e5b8bd741da31af5' 'reads.py a1519e78f9154349'; do
     tf=${pair% *}; tp=${pair#* }
     chk "tools/$tf is panel 256's registered bytes ($tp...)" '[ "$(sha tools/$tf | cut -c1-16)" = "$tp" ]'
 done
 chk "tools/spent.py is panel 261's (0f46d1878d433bc5..., it counts cut/*/run.json too)" '[ "$(sha tools/spent.py | cut -c1-16)" = 0f46d1878d433bc5 ]'
-chk "arms/spec-r1.md is lane-spec's spec at 7c7a67798, R1 alone (c1c920a80070...)" '[ "$(sha arms/spec-r1.md)" = c1c920a8007078f771506c9355aa55c64a13fdb7d35320a6a7733524e3f72e24 ] && [ "$(git -C /Users/joseph/Temp/heroes/heroes-lang show 7c7a67798:spec/heroes-spec.md | shasum -a 256 | cut -c1-64)" = "$(sha arms/spec-r1.md)" ]'
-chk "arms/spec-r2.md is lane-spec's spec at 54895bcb1, R1 with R2's words (41b67e83fe77...)" '[ "$(sha arms/spec-r2.md)" = 41b67e83fe77861874163e45614353e893c643d74e328863ee45b1ddf1c412f8 ] && [ "$(git -C /Users/joseph/Temp/heroes/heroes-lang show 54895bcb1:spec/heroes-spec.md | shasum -a 256 | cut -c1-64)" = "$(sha arms/spec-r2.md)" ]'
-chk "the two arms differ on one line alone, 438 (section 13's handler paragraph)" '[ "$(diff arms/spec-r1.md arms/spec-r2.md | grep -c "^[<>]")" = 2 ] && [ "$(diff arms/spec-r1.md arms/spec-r2.md | head -1)" = 438c438 ]'
+chk "arms/spec-adopted.md is 624d49c24's spec byte for byte (1d05e1d5febae64d...)" '[ "$(sha arms/spec-adopted.md)" = 1d05e1d5febae64dd18f3e8e3d6f7d6502f8274a5ffb569ed2dc408b157caa15 ] && [ "$(git -C /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/lane-blind263 show 624d49c24:spec/heroes-spec.md | shasum -a 256 | cut -c1-64)" = "$(sha arms/spec-adopted.md)" ]'
+chk "arms/spec-now.md is the registered now (9ac5b697a1a7d312...)" '[ "$(sha arms/spec-now.md)" = 9ac5b697a1a7d3127c2c9a0a360a4ba5a7d491188b9754fb92dffa7a6b561ca6 ]'
+chk "arms/spec-rival.md is the registered rival (a888f680cb3394ad...)" '[ "$(sha arms/spec-rival.md)" = a888f680cb3394ad3eeea095f6ec1845fb2230c836640b92612bc3583baa48a4 ]'
+chk "now and adopted differ on lines 341 and 438 alone (section 9's last bullet, section 13's callback paragraph)" '[ "$(diff arms/spec-now.md arms/spec-adopted.md | grep -E "^[0-9]" | tr "\n" " ")" = "341c341 438c438 " ]'
+chk "adopted and rival differ on lines 341 and 438 alone" '[ "$(diff arms/spec-adopted.md arms/spec-rival.md | grep -E "^[0-9]" | tr "\n" " ")" = "341c341 438c438 " ]'
 chk "tools/registration-runner.md (the runner's diffs against panel 256's bytes) exists" '[ -s tools/registration-runner.md ]'
 
 # the warden's registered predictions, pinned
@@ -67,7 +69,7 @@
 
 # the folders, the order, the area
 chk "order.txt and key.txt stand" '[ -s order.txt ] && [ -s key.txt ]'
-chk "check_folders: 11 in order, 10 folders holding brief.md, spec.md, task.md and the task's programs alone at their registered hashes, 5 per arm, none stray" 'python3 -I tools/check_folders.py'
+chk "check_folders: 31 in order, 30 folders holding brief.md, spec.md, task.md and the task's programs alone at their registered hashes, 5 per task and arm, none stray" 'python3 -I tools/check_folders.py'
 chk "check_area: the area is the top of its own empty git repository, reader <reader@invalid>, HOME and TMPDIR inside" 'python3 -I tools/check_area.py'
 chk "git log in the area says no commit" 'git log 2>&1 | grep -q "does not have any commits yet"'
 chk "no CLAUDE.md, AGENTS.md, MEMORY.md or memory folder in the area (git's own folder left out)" \
@@ -96,9 +98,9 @@
     n=$((n + 1))
     if [ "$name" = verdict ]; then
         d=verdict; cap=$CAPV
-        [ -d verdict ] && extra="" || extra=" (built after the 10 by tools/make_verdict.py, reports of the successful sessions only)"
+        [ -d verdict ] && extra="" || extra=" (built after the 30 by tools/make_verdict.py, reports of the successful sessions only)"
     else
-        d="s/$name"; extra=""; cap=$CAP1
+        d="s/$name"; extra=""; case "$name" in t2-*) cap=$CAP2 ;; *) cap=$CAP1 ;; esac
     fi
     if [ -f "$d/run.json" ]; then st="already run"; else st="to run"; fi
     if [ -d "$d" ]; then fc=$(find "$d" -type f | wc -l | tr -d ' '); else fc=0; fi
```

### `tools/make_sessions.py`, against panel 262's

```diff
--- /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/262-llm-ergonomist/tools/make_sessions.py	2026-11-27 03:34:39
+++ tools/make_sessions.py	2026-12-02 00:28:40
@@ -1,7 +1,7 @@
-# Panel 262's blind seat (panel 261's make_sessions.py, changed for panel 262 as
-# docs/panel/262-briefs/blind/registration-runner.md registers: three arms, two tasks, programs/, the order by a seed):
+# Panel 263's blind seat (panel 262's make_sessions.py, changed for panel 263 as
+# docs/panel/263-briefs/blind/registration-runner.md registers: its programs, its seed; three arms and two tasks as 262's):
 # draws the arms' labels, then makes one session folder per task, arm and replicate (t1 and t2, `now`, `adopted` and
-# `rival`, 5 each: 30 folders), each holding brief.md, task.md, spec.md and programs/ (t1's 28 files or t2's 8) and
+# `rival`, 5 each: 30 folders), each holding brief.md, task.md, spec.md and programs/ (t1's 13 files or t2's 14) and
 # nothing else, and writes key.txt and order.txt beside s/, never inside it. THE DRAW: the three labels are sampled
 # from a pool of letters with panel 256's method, secrets.SystemRandom (the operating system's entropy, no seed, not
 # reproducible); key.txt is the only place the draw is written, and this script PRINTS NEITHER THE LABELS NOR THE ARMS
@@ -15,16 +15,16 @@
 for p in ('s', 'verdict', 'key.txt', 'order.txt'):
     if os.path.exists(p):
         sys.exit(f'{p} exists: nothing made')
-SEED = 136237622  # written in docs/panel/262-briefs/blind/registration-runner.md before the first session
+SEED = 993035899  # drawn 2026-12-02 00:26:20 by secrets.randbits(31), written in docs/panel/263-briefs/blind/registration.md before the first session
 REPLICATES = 5
 ARMS = ['now', 'adopted', 'rival']
 SPEC = {a: f'arms/spec-{a}.md' for a in ARMS}
 TASKS = ['t1', 't2']
-# t1's 28 files and t2's 8, as blind/registration.md § Where the programs come from and the tasks name them
-T1_PROGRAMS = ['prelude.h', 'sw.h'] + [f'h{i}.{x}' for i in range(1, 14) for x in ('h', 'hero')]
-T2_PROGRAMS = ['co.h', 'sw.h', 'esc.h', 'th.h'] + [f'n{i}.hero' for i in range(1, 5)]
+# t1's 13 files and t2's 14, as blind/registration.md § The tasks and their programs and the tasks name them
+T1_PROGRAMS = ['sw.h', 'gt.h'] + [f'p{i}.hero' for i in range(1, 12)]
+T2_PROGRAMS = ['canary.h', 'shared.h', 'park.h', 'hop.h', 'own.h'] + [f'q{i}.hero' for i in range(1, 10)]
 PROGRAMS = {'t1': T1_PROGRAMS, 't2': T2_PROGRAMS}
-assert len(T1_PROGRAMS) == 28 and len(T2_PROGRAMS) == 8
+assert len(T1_PROGRAMS) == 13 and len(T2_PROGRAMS) == 14
 # no letter that stands in an arm's name (now, adopted, rival), so a label says nothing of its arm
 POOL = [c for c in 'abcdefghijklmnopqrstuvwxyz' if c not in set(''.join(ARMS))]
 def sha(b): return hashlib.sha256(b).hexdigest()
```

### `tools/make_verdict.py`, against panel 262's

```diff
--- /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/262-llm-ergonomist/tools/make_verdict.py	2026-11-27 03:35:07
+++ tools/make_verdict.py	2026-12-02 00:28:40
@@ -1,5 +1,5 @@
-# Panel 262's blind seat (panel 261's make_verdict.py, changed for panel 262 as
-# docs/panel/262-briefs/blind/registration-runner.md registers: three arms, two tasks, programs/): builds the verdict
+# Panel 263's blind seat (panel 262's make_verdict.py, changed for panel 263 as
+# docs/panel/263-briefs/blind/registration-runner.md registers: its programs; three arms and two tasks as 262's): builds the verdict
 # session's folder after the 30 graded sessions, as blind/registration.md § The size says ("its folder built after the
 # 30, holding the arms' specs, the diffs, the tasks and the reports, never a key"): spec-A.md is `now`, spec-B.md is
 # `adopted` (the resolution's text), spec-C.md is `rival` (the second-ranked text), changes.diff the unified diff of A
@@ -49,8 +49,8 @@
 files = {'brief.md': brief, 'spec-A.md': a_txt, 'spec-B.md': b_txt, 'spec-C.md': c_txt,
          'changes.diff': udiff(a_txt, b_txt, 'spec-B.md'), 'changes-C.diff': udiff(a_txt, c_txt, 'spec-C.md'),
          'task.md': task}
-T1_PROGRAMS = ['prelude.h', 'sw.h'] + [f'h{i}.{x}' for i in range(1, 14) for x in ('h', 'hero')]
-T2_PROGRAMS = ['co.h', 'esc.h', 'th.h'] + [f'n{i}.hero' for i in range(1, 5)]
+T1_PROGRAMS = ['sw.h', 'gt.h'] + [f'p{i}.hero' for i in range(1, 12)]
+T2_PROGRAMS = ['canary.h', 'shared.h', 'park.h', 'hop.h', 'own.h'] + [f'q{i}.hero' for i in range(1, 10)]
 for p in T1_PROGRAMS + T2_PROGRAMS:
     files[f'programs/{p}'] = read(f'programs/{p}')
 files.update(reports)
```

### `tools/check_folders.py`, against panel 262's

```diff
--- /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/262-llm-ergonomist/tools/check_folders.py	2026-11-27 03:34:53
+++ tools/check_folders.py	2026-12-02 00:28:40
@@ -1,7 +1,7 @@
-# Before any spend (panel 256's check_folders.py, as changed for panels 257, 259 and 261, and changed for panel 262:
-# three arms, two tasks, programs/): order.txt names 31 folders (the 30 graded ones, 5 per task and arm, then `verdict`
+# Before any spend (panel 256's check_folders.py, as changed for panels 257, 259, 261 and 262, and changed for panel
+# 263: its programs; three arms and two tasks as 262's): order.txt names 31 folders (the 30 graded ones, 5 per task and arm, then `verdict`
 # last), each in key.txt; every graded folder not yet run holds exactly `brief.md`, `task.md`, `spec.md` and its
-# task's programs under `programs/` (t1's 28 files, t2's 8), at their registered hashes, and each of those hashes is
+# task's programs under `programs/` (t1's 13 files, t2's 14), at their registered hashes, and each of those hashes is
 # the one tools/inputs.sha256 registers (the arm's spec, the task, the program) or tools/brief-session.md's; no folder
 # of s/ stands outside order.txt. The verdict's folder is built after the 30, so it is not asked for before then
 # (`--verdict` asks only of it, after tools/make_verdict.py).
@@ -9,8 +9,8 @@
 import hashlib, os, sys
 ARMS = ('now', 'adopted', 'rival')
 TASKS = ('t1', 't2')
-T1_PROGRAMS = ['prelude.h', 'sw.h'] + [f'h{i}.{x}' for i in range(1, 14) for x in ('h', 'hero')]
-T2_PROGRAMS = ['co.h', 'sw.h', 'esc.h', 'th.h'] + [f'n{i}.hero' for i in range(1, 5)]
+T1_PROGRAMS = ['sw.h', 'gt.h'] + [f'p{i}.hero' for i in range(1, 12)]
+T2_PROGRAMS = ['canary.h', 'shared.h', 'park.h', 'hop.h', 'own.h'] + [f'q{i}.hero' for i in range(1, 10)]
 PROGRAMS = {'t1': T1_PROGRAMS, 't2': T2_PROGRAMS}
 def graded_files(task):
     return sorted(['brief.md', 'spec.md', 'task.md'] + [f'programs/{p}' for p in PROGRAMS[task]])
```

## Amended during the run, 2026-12-02 00:45

`registration.md` § Amended during the run says why (the margin binding before the ceiling, on the first four sessions'
costs). `run.sh` as started at 00:30:41 (its bytes reconstructed by reversing the three changes, then held to the
registered diff above: only the `+++` header line differs) against `run.sh` as amended, written to a new file and renamed
over the old, so the running runner kept the file it had opened; `preflight.sh`'s margin check moved with it (2.00 to 0.50):

```diff
--- <scratch>/run.sh.as-started	2026-12-02 00:45:05
+++ run.sh	2026-12-02 00:44:51
@@ -55,7 +55,11 @@
 CAP_T1=1.00
 CAP_T2=1.00
 CAP_VERDICT=2.00
-MARGIN=2.00
+MARGIN=0.50
+# Amended during the run (registration.md § Amended during the run): the verdict's cap is min(CAP_VERDICT, CEILING -
+# VERDICT_RESERVE - spent), in cents rounded down, and the verdict runs only where that cap is at least VERDICT_FLOOR.
+VERDICT_RESERVE=0.30
+VERDICT_FLOOR=1.50
 CEILING=20.00
 REGISTERED_CEILING=20.00
 SESSION_LIMIT=1800
@@ -64,7 +68,7 @@
 WARDEN_SECTION_SHA=08bfbaee5f5284d6b3204249fa24497398c41a44cde95a9a1533a518e9d6e286
 # The registration written before any session by the run's session, pinned here.
 REGISTRATION="$HERE/tools/registration.md"
-REGISTRATION_SHA=ccfe31a05ad2e3fcc3a453738eab444c39cada636b25730dad3ff34da58616d3
+REGISTRATION_SHA=374e9b445101319ecdd0771912f44a76985607474686a6ea5c67f8ea2750efa5
 HEADING="## Predictions registered before the blind run"
 CLI_TMP="/private/tmp/claude-$(id -u)"
 REFUSED_KEY="sk-ant-api03-refused-by-design-panel-preflight"
@@ -229,7 +233,14 @@
         continue
     fi
     spent=$(python3 -I tools/spent.py)
-    if ! python3 -I -c "import sys; sys.exit(0 if $spent + $cap + $MARGIN <= $CEILING else 1)"; then
+    if [ "$folder" = verdict ]; then
+        cap=$(python3 -I -c "import math; print(f'{min($CAP_VERDICT, math.floor(($CEILING - $VERDICT_RESERVE - $spent) * 100) / 100):.2f}')")
+        if ! python3 -I -c "import sys; sys.exit(0 if $cap >= $VERDICT_FLOOR else 1)"; then
+            log "stopped before verdict: spent $spent leaves it a cap of $cap, under $VERDICT_FLOOR"
+            STOPPED=3
+            break
+        fi
+    elif ! python3 -I -c "import sys; sys.exit(0 if $spent + $cap + $MARGIN <= $CEILING else 1)"; then
         log "stopped before $folder: spent $spent, and $cap + $MARGIN more would pass $CEILING"
         STOPPED=3
         break
```
