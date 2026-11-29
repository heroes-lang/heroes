# Panel 264's blind runner: what changes against panel 262's, by diff, registered before any session

Written 2026-11-29 from 11:52 by the run's session (its brief: `.claude/worktrees/rebel-scratch/coord/blind264-brief.md`),
**before any session, the free preflight included**, as the brief asks: *"`registration-runner.md` (every change to panel
262's runner as a `diff -u`)"*. The run is the author's authorisation of 2026-11-29 about 02:18 (the answer *2a*, panel
264's `## Author's verdict`), **a ceiling of 15.00 USD for the whole run**, on `registration.md` beside this file
(sha256 `d0123451f5b8f724b4ecf7915155ec5a4da66b26a4bff2fc821405fd127e88fe`, its copy `tools/registration.md` in the area, pinned in `run.sh`).

## The runner it starts from

**Panel 262's, as its run ran it**: the files of its area, `.claude/worktrees/262-llm-ergonomist/` (`run.sh`,
`preflight.sh`, `tools/`), read only, **copied to `.claude/worktrees/blind264-scratch/runner-262/` before any change**;
their hashes then (`shasum -a 256`) are the ones panel 262's `registration-runner.md` registers (§ The hashes of the
runner as registered) for every file they share:

```
6919f6e7a90d12ee4c1d200d2b42fc07f6134f243d3bd93778e859fd66154d49  run.sh
617a9ffc62d4807d0ccfac66d301a7fe9368fcd1d8f2922171df7c14185cbe34  preflight.sh
e5b8bd741da31af51a2491adf2adc8e8e110133251f7b0f11580ad470ece48aa  tools/after.py
01855da511c5b0da778b0794175646721ec88e767920380f4b853844bc8c5fc8  tools/brief-session.md
1a93433adf1aca1b005741d34a50bd760bce723df12cc69eddaf0596da0c412a  tools/brief-verdict-reports.md
52d37bb04ac8ab20ae12458f1f7550a3ffaa818d5e48cec88fe90359f8835a36  tools/brief-verdict.md
083089c60775136c80fec0599033d250d93032a9a7b66c4d9ac0914bd530e169  tools/check_area.py
3722161f522bbd1c75af5db33a341538c1ca9567f6a6086a9139e1a7b9e98613  tools/check_folders.py
f317ef7b7fe49b7f1a0f7d2bc01e9c0a8464e5927dc9965c03e5bff25f368416  tools/make_sessions.py
97f7a1df881d1fc9cd80a4b32fbb3d7c1b476cd8e192e71912694f80c4370cb7  tools/make_verdict.py
d6fe89f5c79e6d938577e1352829788b4251fcc66c81bd5e896e924d095de63d  tools/read_runs.py
a1519e78f9154349e9d1c58183bfcf0f390fd3a6cba9cf795f472b2682711b1d  tools/reads.py
41aae8419d682a6d110d276998070924cb5fb259ed3993e234a3847e7a99d5c1  tools/scan.py
0f46d1878d433bc5d027ca431d57a0f4a21228ee0157d0c767caae03eaccab28  tools/spent.py
```

**Unchanged** (`cmp` equal to panel 262's): `after.py`, `brief-session.md`, `brief-verdict.md`, `check_area.py`,
`read_runs.py`, `reads.py`, `scan.py`, `spent.py`. **Not carried**: `synthesis-adopted.diff`, `synthesis-rival.diff`
(panel 262's arms), its `key-grades.tsv`, `inputs.sha256` and `registration.md` (each replaced, below).

## What changes, in words

- **The area**: `.claude/worktrees/264-llm-ergonomist/`, drawn 11:44, the top of an empty git repository of its own
  (`git init`, `.gitignore` `*`, local user `reader` <`reader@invalid`>, no commit; `git check-ignore -v` names it
  ignored by this repository's `.gitignore:34`, `.claude/worktrees/`), `home/` and `tmp/` inside; `arms/` the two arms
  (`git show 7c7a67798:spec/heroes-spec.md` and `git show 54895bcb1:...`), `tasks/` the task, `programs/` the 18 files.
- **The folders** (`make_sessions.py`, `check_folders.py`): **two arms**, `r1` and `r2`; **one task**, t1; five
  replicates: **10 folders**, each holding exactly `brief.md` (panel 262's `brief-session.md`), `task.md`, `spec.md` (one
  arm, never named) and `programs/` (**18 files**: `as.h`, `ck.h`, `s6.h`, `sc.h`, `w.h`, `p1.hero` to `p13.hero`), every
  file at its registered hash (`tools/inputs.sha256`, below). The labels: panel 256's draw,
  `secrets.SystemRandom().sample` over the letters standing in neither `r1` nor `r2` (25 letters), written to `key.txt`
  alone and printed nowhere.
- **The order, randomised by a seed written down before the first session**: **`SEED = 682122881`**, drawn at 11:44:48
  by `secrets.randbits(31)`; the 10 graded sessions are the `(task, arm, replicate)` triples sorted, shuffled by
  `random.Random(682122881)`, then named by their labels; **the verdict last**. Made at 11:51: `order.txt` sha256
  `5b8b9217e06e0b38098c0cdf86e640f3dd5aed0e1385cead7ada2f608706daf7`, `key.txt` `946b668ad850867dcd9236940895acd0dfb36c9f293b4fb715ea65acedd787b7` (210 files under `s/`, `check_folders.py` exit 0, `check_area.py` exit 0).
- **The caps and the ceiling** (`run.sh`, `preflight.sh`): **1.00 USD each graded session, 1.50 the verdict, margin
  0.10, ceiling 15.00**, the author's; `CAP_T2` gone with t2. At the caps the eleven spend at most 11.50, so every
  session can run (11.60 with the margin); the runner still stops before any session where `spent + cap + 0.10` would
  pass 15.00. **The per-session limit 1,800 s**, panel 262's, unchanged.
- **The warden and the registration pinned** (`run.sh`): `WARDEN` is `docs/panel/264-reports/spec-warden.md` in the main
  checkout (`efacc558a41936cb7e98ef8d8109802cc1b0d544eda4451ce2771e803877a75e` at `38b714969`); its heading this sitting's,
  `## Registered predictions (their instrument: panel 262's blind runner, which exists; the run is the author's to
  authorise)`, so `HEADING` is quoted with `"` (it holds `'`) and read by `grep -x -F` (it holds `(` and `;`); the section
  **`1e5e99914d025ab68ffb1ea14554d5969c9985c68ccb2aca30cd6c7bd48475fb`** (9 lines, the `awk` `run.sh` reads it with);
  `REGISTRATION_SHA` this registration's, `d0123451f5b8f724b4ecf7915155ec5a4da66b26a4bff2fc821405fd127e88fe`.
- **The session command: panel 262's, flag for flag**, the prompt unchanged.
- **`preflight.sh`**: the constants it checks (1.00, 1.50, 0.10, 15.00; the ten graded and the verdict at their caps plus
  the margin under the ceiling); the two arms by hash, each against `git show <commit>:spec/heroes-spec.md` in the
  trunk, and the two differing on line 438 alone; the warden's heading read from `run.sh`; panel 262's checks on the
  synthesis's diffs gone with them.
- **The verdict** (`make_verdict.py`, `brief-verdict-reports.md`): `verdict/` holds `spec-A.md` (`r1`), `spec-B.md`
  (`r2`), `changes.diff` (A to B), `task.md` (t1), `programs/` its 18 files, and `reports/<label folder>.md` per
  successful graded session, never an arm's name; `brief.md` is panel 256's `brief-verdict.md` unchanged with the
  appendix, which says the task asks what programs do rather than for a program, and lists the ten reports.
- **The key, the classes and the rules** are fixed before any session in **`tools/key-grades.tsv`** (whole below), the
  registration's § The key and § The classes; the grades are § The grades, graded after the run by the run's session,
  which is not blind (`key.txt` read for grading).

## The diffs, each against panel 262's file

### run.sh

```diff
--- 262/run.sh
+++ run.sh
@@ -1,18 +1,17 @@
 #!/bin/bash
-# Panel 262's blind seat (panel 256's runner as panels 257, 259 and 261 adapted it, adapted again for panel 262: see
-# tools/registration-runner.md, docs/panel/262-briefs/blind/registration-runner.md, for every difference and its
-# diff). Runs the 31 sessions order.txt names, one at a time, never two, each from its own folder: the 30 graded ones
-# (t1 and t2 under `now`, `adopted` and `rival`, five each) capped at 1.00 USD each t1 session and 0.60 each t2, the
-# verdict at 1.50, and stops before the sum plus the next session's cap plus a 0.10 margin would pass 25.00 USD, the
-# author's ceiling for this run (2026-11-26 about 21:45, *ok a 25 dollars*, recorded at the head of
-# docs/panel/262-briefs/blind/registration.md).
+# Panel 264's blind seat (panel 256's runner as panels 257, 259, 261 and 262 adapted it, adapted again for panel 264:
+# see tools/registration-runner.md, docs/panel/264-briefs/blind/registration-runner.md, for every difference and its
+# diff). Runs the 11 sessions order.txt names, one at a time, never two, each from its own folder: the 10 graded ones
+# (t1 under `r1` and `r2`, five each) capped at 1.00 USD each, the verdict at 1.50, and stops before the sum plus the
+# next session's cap plus a 0.10 margin would pass 15.00 USD, the author's ceiling for this run (2026-11-29 about
+# 02:18, the answer *2a* to /decide, recorded under panel 264's `## Author's verdict`).
 # A folder already holding run.json is skipped and its cost counted, so a stopped run resumes.
 #
 # NOT TO BE STARTED BEFORE THE SPEC-WARDEN'S REPORT HOLDS ITS REGISTERED PREDICTIONS (panel 251's critic,
 # finding 4). This script refuses to start unless $WARDEN holds the heading
 #   ## Predictions registered before the blind run
 # with at least one non-empty line under it before the next `## ` heading, and that section's sha256 is the one
-# pinned below (the section as it stood when this area was prepared, 2026-11-26); it COPIES the report, as it
+# pinned below (the section as it stood when this area was prepared, 2026-11-29); it COPIES the report, as it
 # stands when the runner starts, to warden-at-start.md beside run.log (a later start keeps the first copy and writes
 # warden-at-resume-<time>.md), and logs the copy's sha256 (panel 253's critic, finding 6).
 #
@@ -42,7 +41,7 @@
 # stops before any paid session unless they are `Read` alone, the registration's assumption on the day.
 #
 # Started by the blind-run session the coordinator of M-rebel-library launched on the author's authorisation:
-#   bash /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/262-llm-ergonomist/run.sh
+#   bash /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/264-llm-ergonomist/run.sh
 set -u
 HERE="$(cd "$(dirname "$0")" && pwd)"
 cd "$HERE" || exit 2
@@ -54,19 +53,18 @@
 esac
 
 CAP_T1=1.00
-CAP_T2=0.60
 CAP_VERDICT=1.50
 MARGIN=0.10
-CEILING=25.00
-REGISTERED_CEILING=25.00
+CEILING=15.00
+REGISTERED_CEILING=15.00
 SESSION_LIMIT=1800
 ENV_FILE=/Users/joseph/Temp/heroes/heroes-lang/.env
-WARDEN=/Users/joseph/Temp/heroes/heroes-lang/docs/panel/262-reports/spec-warden.md
-WARDEN_SECTION_SHA=4c47b7ad51bd7d8d205470fab85720ca077bef839cc49174006087e87e5a2bd0
-# The registration as the synthesis completed it and the coordinator amended it before any session, pinned here.
+WARDEN=/Users/joseph/Temp/heroes/heroes-lang/docs/panel/264-reports/spec-warden.md
+WARDEN_SECTION_SHA=1e5e99914d025ab68ffb1ea14554d5969c9985c68ccb2aca30cd6c7bd48475fb
+# The registration written before any session by the run's session, pinned here.
 REGISTRATION="$HERE/tools/registration.md"
-REGISTRATION_SHA=84cd466ecc7acca271afc0e3d79ba24dbab86692056a9552decbdaae4395a302
-HEADING='## Predictions registered before the blind run'
+REGISTRATION_SHA=d0123451f5b8f724b4ecf7915155ec5a4da66b26a4bff2fc821405fd127e88fe
+HEADING="## Registered predictions (their instrument: panel 262's blind runner, which exists; the run is the author's to authorise)"
 CLI_TMP="/private/tmp/claude-$(id -u)"
 REFUSED_KEY="sk-ant-api03-refused-by-design-panel-preflight"
 PROMPT="Read brief.md in this directory and follow it exactly. Your inputs are the files in this directory only. Write report.md here. Answer in English."
@@ -85,7 +83,7 @@
 
 # The spec-warden's predictions first: the heading, a non-empty line under it, the section pinned, the report copied.
 section_sha() { awk -v h="$HEADING" '$0 == h { on = 1; print; next } on && /^## / { exit } on { print }' "$1" | shasum -a 256 | cut -c1-64; }
-if ! grep -q -x "$HEADING" "$WARDEN" 2>/dev/null; then
+if ! grep -q -x -F "$HEADING" "$WARDEN" 2>/dev/null; then
     echo "the spec-warden's report holds no registered predictions yet ($WARDEN): nothing run"
     exit 2
 fi
@@ -222,7 +220,6 @@
     case "$folder" in
         verdict) d="$HERE/verdict"; cap=$CAP_VERDICT ;;
         t1-*) d="$HERE/s/$folder"; cap=$CAP_T1 ;;
-        t2-*) d="$HERE/s/$folder"; cap=$CAP_T2 ;;
         *) log "$folder names no task: runner stopped"; STOPPED=3; break ;;
     esac
     if [ -f "$d/run.json" ]; then
```

### preflight.sh

```diff
--- 262/preflight.sh
+++ preflight.sh
@@ -1,5 +1,5 @@
 #!/bin/bash
-# Panel 262's preflight (panel 261's, its arms, tasks, folders, caps, ceiling and arm checks changed for panel 262): everything that can be asked of the area before a paid session, and it SPENDS NOTHING.
+# Panel 264's preflight (panel 262's, its arms, task, folders, caps, ceiling, arm checks and warden heading changed for panel 264): everything that can be asked of the area before a paid session, and it SPENDS NOTHING.
 #   bash preflight.sh            the static checks alone: no `claude -p`, no API call, no key read except its LENGTH
 #   bash preflight.sh --session  the static checks, then `bash run.sh --preflight-only`: the one free session of
 #                                run.sh (panel 256's), whose key is a string the API refuses (cost 0 measured at
@@ -21,14 +21,14 @@
 
 chk "run.sh parses (bash -n)" 'bash -n run.sh'
 chk "no run.lock stands" '[ ! -e run.lock ]'
-CAP1=$(const CAP_T1); CAP2=$(const CAP_T2); CAPV=$(const CAP_VERDICT); MARGIN=$(const MARGIN); CEILING=$(const CEILING)
-echo "      constants of run.sh: t1 cap $CAP1, t2 cap $CAP2, verdict cap $CAPV, margin $MARGIN, ceiling $CEILING (registered ceiling $(const REGISTERED_CEILING), the author's), per-session limit $(const SESSION_LIMIT) s"
-chk "caps are the registered 1.00 (t1), 0.60 (t2) and 1.50 (verdict), margin 0.10" '[ "$CAP1" = 1.00 ] && [ "$CAP2" = 0.60 ] && [ "$CAPV" = 1.50 ] && [ "$MARGIN" = 0.10 ]'
-chk "ceiling is 25.00, the author's for the whole run" '[ "$CEILING" = 25.00 ]'
-GRADED=$(python3 -I -c "print(f'{15*$CAP1 + 15*$CAP2:.2f}')")
-WORST=$(python3 -I -c "print(f'{15*$CAP1 + 15*$CAP2 + $CAPV:.2f}')")
-echo "      worst case, every session to its cap: the 30 graded $GRADED USD, with the verdict $WORST; the verdict runs only if the thirty spent at most $(python3 -I -c "print(f'{$CEILING - $CAPV - $MARGIN:.2f}')"); the registration's estimate about 13 to 18, an inference, unrun"
-chk "the 30 graded sessions at their caps stay under the ceiling, margin included (every graded session can run)" "python3 -I -c 'import sys; sys.exit(0 if $GRADED + $MARGIN <= $CEILING else 1)'"
+CAP1=$(const CAP_T1); CAPV=$(const CAP_VERDICT); MARGIN=$(const MARGIN); CEILING=$(const CEILING)
+echo "      constants of run.sh: t1 cap $CAP1, verdict cap $CAPV, margin $MARGIN, ceiling $CEILING (registered ceiling $(const REGISTERED_CEILING), the author's), per-session limit $(const SESSION_LIMIT) s"
+chk "caps are the registered 1.00 (t1) and 1.50 (verdict), margin 0.10" '[ "$CAP1" = 1.00 ] && [ "$CAPV" = 1.50 ] && [ "$MARGIN" = 0.10 ]'
+chk "ceiling is 15.00, the author's for the whole run" '[ "$CEILING" = 15.00 ]'
+GRADED=$(python3 -I -c "print(f'{10*$CAP1:.2f}')")
+WORST=$(python3 -I -c "print(f'{10*$CAP1 + $CAPV:.2f}')")
+echo "      worst case, every session to its cap: the 10 graded $GRADED USD, with the verdict $WORST; the registration's estimate about 5 to 7, an inference, unrun"
+chk "the 10 graded sessions and the verdict at their caps stay under the ceiling, margin included (every session can run)" "python3 -I -c 'import sys; sys.exit(0 if $WORST + $MARGIN <= $CEILING else 1)'"
 
 # the runner's own text: every flag of the registered command, no tool beyond Read and Write
 for f in '--bare' '--restricted' '--safe-mode' '--strict-mcp-config' '--model claude-opus-5-5' '--tools "Read,Write"' '--allowedTools "Read,Write"' \
@@ -47,30 +47,27 @@
 done < tools/inputs.sha256
 REG_SHA=$(grep -E '^REGISTRATION_SHA=' run.sh | cut -d= -f2)
 chk "tools/registration.md is the file run.sh pins" '[ "$(sha tools/registration.md)" = "$REG_SHA" ]'
-chk "every arm's full sha256 stands in the registration (its amendment before any session)" \
-    'for a in now adopted rival; do grep -qF "$(grep "arms/spec-$a.md" tools/inputs.sha256 | cut -d" " -f2)" tools/registration.md || exit 1; done'
+chk "every arm's full sha256 stands in the registration" \
+    'for a in r1 r2; do grep -qF "$(grep "arms/spec-$a.md" tools/inputs.sha256 | cut -d" " -f2)" tools/registration.md || exit 1; done'
 for pair in 'scan.py 41aae8419d682a6d' 'check_area.py 083089c60775136c' 'read_runs.py d6fe89f5c79e6d93' 'brief-verdict.md 52d37bb04ac8ab20' 'after.py e5b8bd741da31af5' 'reads.py a1519e78f9154349'; do
     tf=${pair% *}; tp=${pair#* }
     chk "tools/$tf is panel 256's registered bytes ($tp...)" '[ "$(sha tools/$tf | cut -c1-16)" = "$tp" ]'
 done
 chk "tools/spent.py is panel 261's (0f46d1878d433bc5..., it counts cut/*/run.json too)" '[ "$(sha tools/spent.py | cut -c1-16)" = 0f46d1878d433bc5 ]'
-chk "tools/synthesis-adopted.diff is the synthesis's diff (909fb9085d92...)" '[ "$(sha tools/synthesis-adopted.diff)" = 909fb9085d92c8cd08e6f1b7fe8de672945fc84bfe8c94b238cb59879a90a665 ]'
-chk "tools/synthesis-rival.diff is the synthesis's diff (6bb97f71aee8...)" '[ "$(sha tools/synthesis-rival.diff)" = 6bb97f71aee879e749cc562d3ba1aaafcfbbba4032a917d237b3178d022e059d ]'
-chk "arms/spec-now.md is main's spec at the pinned 9b88d3e84 (736b534c852e...)" '[ "$(sha arms/spec-now.md)" = 736b534c852e39aff9bdde0b7e6008a836b25f74b4110b017cce145bd178efd3 ] && [ "$(git -C /Users/joseph/Temp/heroes/heroes-lang show 9b88d3e84:spec/heroes-spec.md | shasum -a 256 | cut -c1-64)" = "$(sha arms/spec-now.md)" ]'
-for a in adopted rival; do
-    chk "the $a arm is the pinned spec with tools/synthesis-$a.diff applied by patch" \
-        'mkdir -p check && rm -f check/$a-applied.md && patch -s -o check/$a-applied.md arms/spec-now.md tools/synthesis-$a.diff && [ "$(sha check/$a-applied.md)" = "$(sha arms/spec-$a.md)" ]'
-done
+chk "arms/spec-r1.md is lane-spec's spec at 7c7a67798, R1 alone (c1c920a80070...)" '[ "$(sha arms/spec-r1.md)" = c1c920a8007078f771506c9355aa55c64a13fdb7d35320a6a7733524e3f72e24 ] && [ "$(git -C /Users/joseph/Temp/heroes/heroes-lang show 7c7a67798:spec/heroes-spec.md | shasum -a 256 | cut -c1-64)" = "$(sha arms/spec-r1.md)" ]'
+chk "arms/spec-r2.md is lane-spec's spec at 54895bcb1, R1 with R2's words (41b67e83fe77...)" '[ "$(sha arms/spec-r2.md)" = 41b67e83fe77861874163e45614353e893c643d74e328863ee45b1ddf1c412f8 ] && [ "$(git -C /Users/joseph/Temp/heroes/heroes-lang show 54895bcb1:spec/heroes-spec.md | shasum -a 256 | cut -c1-64)" = "$(sha arms/spec-r2.md)" ]'
+chk "the two arms differ on one line alone, 438 (section 13's handler paragraph)" '[ "$(diff arms/spec-r1.md arms/spec-r2.md | grep -c "^[<>]")" = 2 ] && [ "$(diff arms/spec-r1.md arms/spec-r2.md | head -1)" = 438c438 ]'
 chk "tools/registration-runner.md (the runner's diffs against panel 256's bytes) exists" '[ -s tools/registration-runner.md ]'
 
 # the warden's registered predictions, pinned
 W=$(grep -E '^WARDEN=' run.sh | cut -d= -f2); WS=$(grep -E '^WARDEN_SECTION_SHA=' run.sh | cut -d= -f2)
-chk "the warden's report stands, with its heading and a non-empty section" 'grep -q -x "## Predictions registered before the blind run" "$W"'
-chk "the warden's section is the one run.sh pins" '[ "$(awk "\$0 == \"## Predictions registered before the blind run\" { on = 1; print; next } on && /^## / { exit } on { print }" "$W" | shasum -a 256 | cut -c1-64)" = "$WS" ]'
+eval "$(grep -E '^HEADING=' run.sh)"
+chk "the warden's report stands, with its heading and a non-empty section" 'grep -q -x -F "$HEADING" "$W"'
+chk "the warden's section is the one run.sh pins" '[ "$(awk -v h="$HEADING" "\$0 == h { on = 1; print; next } on && /^## / { exit } on { print }" "$W" | shasum -a 256 | cut -c1-64)" = "$WS" ]'
 
 # the folders, the order, the area
 chk "order.txt and key.txt stand" '[ -s order.txt ] && [ -s key.txt ]'
-chk "check_folders: 31 in order, 30 folders holding brief.md, spec.md, task.md and their task's programs alone at their registered hashes, 5 per task and arm, none stray" 'python3 -I tools/check_folders.py'
+chk "check_folders: 11 in order, 10 folders holding brief.md, spec.md, task.md and the task's programs alone at their registered hashes, 5 per arm, none stray" 'python3 -I tools/check_folders.py'
 chk "check_area: the area is the top of its own empty git repository, reader <reader@invalid>, HOME and TMPDIR inside" 'python3 -I tools/check_area.py'
 chk "git log in the area says no commit" 'git log 2>&1 | grep -q "does not have any commits yet"'
 chk "no CLAUDE.md, AGENTS.md, MEMORY.md or memory folder in the area (git's own folder left out)" \
@@ -99,10 +96,9 @@
     n=$((n + 1))
     if [ "$name" = verdict ]; then
         d=verdict; cap=$CAPV
-        [ -d verdict ] && extra="" || extra=" (built after the 30 by tools/make_verdict.py, reports of the successful sessions only)"
+        [ -d verdict ] && extra="" || extra=" (built after the 10 by tools/make_verdict.py, reports of the successful sessions only)"
     else
-        d="s/$name"; extra=""
-        case "$name" in t1-*) cap=$CAP1 ;; *) cap=$CAP2 ;; esac
+        d="s/$name"; extra=""; cap=$CAP1
     fi
     if [ -f "$d/run.json" ]; then st="already run"; else st="to run"; fi
     if [ -d "$d" ]; then fc=$(find "$d" -type f | wc -l | tr -d ' '); else fc=0; fi
```

### tools/make_sessions.py

```diff
--- 262/tools/make_sessions.py
+++ tools/make_sessions.py
@@ -1,13 +1,13 @@
-# Panel 262's blind seat (panel 261's make_sessions.py, changed for panel 262 as
-# docs/panel/262-briefs/blind/registration-runner.md registers: three arms, two tasks, programs/, the order by a seed):
-# draws the arms' labels, then makes one session folder per task, arm and replicate (t1 and t2, `now`, `adopted` and
-# `rival`, 5 each: 30 folders), each holding brief.md, task.md, spec.md and programs/ (t1's 28 files or t2's 8) and
-# nothing else, and writes key.txt and order.txt beside s/, never inside it. THE DRAW: the three labels are sampled
-# from a pool of letters with panel 256's method, secrets.SystemRandom (the operating system's entropy, no seed, not
-# reproducible); key.txt is the only place the draw is written, and this script PRINTS NEITHER THE LABELS NOR THE ARMS
-# they name. THE ORDER (panel 262's brief, step 2): the 30 graded sessions in an order randomised by random.Random(SEED)
-# over the cells sorted by (task, arm, replicate), SEED written in the runner's registration before the first session;
-# the verdict last. The verdict's folder is NOT made here: it is built after the 30 by tools/make_verdict.py.
+# Panel 264's blind seat (panel 262's make_sessions.py, changed for panel 264 as
+# docs/panel/264-briefs/blind/registration-runner.md registers: two arms, one task, its 18 programs, a new seed):
+# draws the arms' labels, then makes one session folder per arm and replicate (t1, `r1` and `r2`, 5 each: 10
+# folders), each holding brief.md, task.md, spec.md and programs/ (t1's 18 files) and nothing else, and writes key.txt
+# and order.txt beside s/, never inside it. THE DRAW: the two labels are sampled from a pool of letters with panel
+# 256's method, secrets.SystemRandom (the operating system's entropy, no seed, not reproducible); key.txt is the only
+# place the draw is written, and this script PRINTS NEITHER THE LABELS NOR THE ARMS they name. THE ORDER: the 10
+# graded sessions in an order randomised by random.Random(SEED) over the cells sorted by (task, arm, replicate), SEED
+# written in the runner's registration before the first session; the verdict last. The verdict's folder is NOT made
+# here: it is built after the 10 by tools/make_verdict.py.
 # Refuses to run over an existing s/, verdict/, key.txt or order.txt.
 # usage (from the area): python3 -I tools/make_sessions.py
 import hashlib, os, random, secrets, sys
@@ -15,17 +15,16 @@
 for p in ('s', 'verdict', 'key.txt', 'order.txt'):
     if os.path.exists(p):
         sys.exit(f'{p} exists: nothing made')
-SEED = 136237622  # written in docs/panel/262-briefs/blind/registration-runner.md before the first session
+SEED = 682122881  # drawn 2026-11-29 11:44:48 by secrets.randbits(31), written in docs/panel/264-briefs/blind/registration-runner.md before the first session
 REPLICATES = 5
-ARMS = ['now', 'adopted', 'rival']
+ARMS = ['r1', 'r2']
 SPEC = {a: f'arms/spec-{a}.md' for a in ARMS}
-TASKS = ['t1', 't2']
-# t1's 28 files and t2's 8, as blind/registration.md § Where the programs come from and the tasks name them
-T1_PROGRAMS = ['prelude.h', 'sw.h'] + [f'h{i}.{x}' for i in range(1, 14) for x in ('h', 'hero')]
-T2_PROGRAMS = ['co.h', 'sw.h', 'esc.h', 'th.h'] + [f'n{i}.hero' for i in range(1, 5)]
-PROGRAMS = {'t1': T1_PROGRAMS, 't2': T2_PROGRAMS}
-assert len(T1_PROGRAMS) == 28 and len(T2_PROGRAMS) == 8
-# no letter that stands in an arm's name (now, adopted, rival), so a label says nothing of its arm
+TASKS = ['t1']
+# t1's 18 files, as blind/registration.md § The programs and the task name them
+T1_PROGRAMS = ['as.h', 'ck.h', 's6.h', 'sc.h', 'w.h'] + [f'p{i}.hero' for i in range(1, 14)]
+PROGRAMS = {'t1': T1_PROGRAMS}
+assert len(T1_PROGRAMS) == 18
+# no letter that stands in an arm's name (r1, r2), so a label says nothing of its arm
 POOL = [c for c in 'abcdefghijklmnopqrstuvwxyz' if c not in set(''.join(ARMS))]
 def sha(b): return hashlib.sha256(b).hexdigest()
 def read(p): return open(p, 'rb').read()
@@ -58,9 +57,9 @@
 order = [f'{t}-{draw[a]}-{n}' for t, a, n in seq] + ['verdict']
 head = ('# label per arm: ' + ' '.join(f'{a}={draw[a]}' for a in ARMS) +
         '\n# drawn by tools/make_sessions.py: secrets.SystemRandom().sample over the letters standing in none of the arms\' names; '
-        f'the order random.Random({SEED}).shuffle of the 30 (task, arm, replicate) sorted, the verdict last; '
-        'the verdict row is appended by tools/make_verdict.py after the 30 sessions\n')
+        f'the order random.Random({SEED}).shuffle of the 10 (task, arm, replicate) sorted, the verdict last; '
+        'the verdict row is appended by tools/make_verdict.py after the 10 sessions\n')
 open('key.txt', 'w').write(head + '\n'.join(rows) + '\n')
 open('order.txt', 'w').write('\n'.join(order) + '\n')
-print(len(order), 'sessions in order.txt (30 graded and the verdict);',
+print(len(order), 'sessions in order.txt (10 graded and the verdict);',
       sum(len(files) for _, _, files in os.walk('s')), 'files under s/; the draw is written to key.txt alone')
```

### tools/check_folders.py

```diff
--- 262/tools/check_folders.py
+++ tools/check_folders.py
@@ -1,17 +1,16 @@
-# Before any spend (panel 256's check_folders.py, as changed for panels 257, 259 and 261, and changed for panel 262:
-# three arms, two tasks, programs/): order.txt names 31 folders (the 30 graded ones, 5 per task and arm, then `verdict`
+# Before any spend (panel 256's check_folders.py, as changed for panels 257, 259, 261 and 262, and changed for panel
+# 264: two arms, one task, its 18 programs): order.txt names 11 folders (the 10 graded ones, 5 per arm, then `verdict`
 # last), each in key.txt; every graded folder not yet run holds exactly `brief.md`, `task.md`, `spec.md` and its
-# task's programs under `programs/` (t1's 28 files, t2's 8), at their registered hashes, and each of those hashes is
+# task's programs under `programs/` (t1's 18 files), at their registered hashes, and each of those hashes is
 # the one tools/inputs.sha256 registers (the arm's spec, the task, the program) or tools/brief-session.md's; no folder
-# of s/ stands outside order.txt. The verdict's folder is built after the 30, so it is not asked for before then
+# of s/ stands outside order.txt. The verdict's folder is built after the 10, so it is not asked for before then
 # (`--verdict` asks only of it, after tools/make_verdict.py).
 # usage: python3 -I tools/check_folders.py [--verdict]
 import hashlib, os, sys
-ARMS = ('now', 'adopted', 'rival')
-TASKS = ('t1', 't2')
-T1_PROGRAMS = ['prelude.h', 'sw.h'] + [f'h{i}.{x}' for i in range(1, 14) for x in ('h', 'hero')]
-T2_PROGRAMS = ['co.h', 'sw.h', 'esc.h', 'th.h'] + [f'n{i}.hero' for i in range(1, 5)]
-PROGRAMS = {'t1': T1_PROGRAMS, 't2': T2_PROGRAMS}
+ARMS = ('r1', 'r2')
+TASKS = ('t1',)
+T1_PROGRAMS = ['as.h', 'ck.h', 's6.h', 'sc.h', 'w.h'] + [f'p{i}.hero' for i in range(1, 14)]
+PROGRAMS = {'t1': T1_PROGRAMS}
 def graded_files(task):
     return sorted(['brief.md', 'spec.md', 'task.md'] + [f'programs/{p}' for p in PROGRAMS[task]])
 def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
@@ -24,8 +23,8 @@
     key[name] = (arm, dict(f.split('=', 1) for f in files))
 order = [l.strip() for l in open('order.txt') if l.strip()]
 bad = []
-if len(order) != 31 or len(set(order)) != 31 or order[-1] != 'verdict':
-    bad.append(f'order.txt names {len(order)} folders, {len(set(order))} distinct, the last {order[-1:]}: not 31 with verdict last')
+if len(order) != 11 or len(set(order)) != 11 or order[-1] != 'verdict':
+    bad.append(f'order.txt names {len(order)} folders, {len(set(order))} distinct, the last {order[-1:]}: not 11 with verdict last')
 cells = {}
 for name in order[:-1]:
     if name not in key:
@@ -52,7 +51,7 @@
         continue
     d = 'verdict' if name == 'verdict' else os.path.join('s', name)
     if name == 'verdict' and not os.path.isdir(d):
-        continue  # built after the 30
+        continue  # built after the 10
     if name not in key:
         bad.append(f'{name} not in key.txt'); continue
     if os.path.exists(os.path.join(d, 'run.json')):
```

### tools/make_verdict.py

```diff
--- 262/tools/make_verdict.py
+++ tools/make_verdict.py
@@ -1,12 +1,11 @@
-# Panel 262's blind seat (panel 261's make_verdict.py, changed for panel 262 as
-# docs/panel/262-briefs/blind/registration-runner.md registers: three arms, two tasks, programs/): builds the verdict
-# session's folder after the 30 graded sessions, as blind/registration.md § The size says ("its folder built after the
-# 30, holding the arms' specs, the diffs, the tasks and the reports, never a key"): spec-A.md is `now`, spec-B.md is
-# `adopted` (the resolution's text), spec-C.md is `rival` (the second-ranked text), changes.diff the unified diff of A
-# to B and changes-C.diff of A to C, task.md t1 then t2, separated by a line `---`, programs/ both tasks' programs (as
-# panel 259's verdict held its t1's), reports/ one file per successful graded session named by its folder (its label,
-# never its arm), report.md where the session wrote one, else the result.md tools/after.py kept. brief.md is
-# tools/brief-verdict.md (panel 256's registered bytes) with tools/brief-verdict-reports.md appended, then the thirty
+# Panel 264's blind seat (panel 262's make_verdict.py, changed for panel 264 as
+# docs/panel/264-briefs/blind/registration-runner.md registers: two arms, one task, its programs): builds the verdict
+# session's folder after the 10 graded sessions, as blind/registration.md § The size says ("built after the 10,
+# holding the arms' specs, their diff, the task, its programs and the reports, never a key"): spec-A.md is `r1` (panel
+# 262's R1 alone), spec-B.md is `r2` (R1 with panel 264's R2 words), changes.diff the unified diff of A to B, task.md
+# t1, programs/ its 18 files, reports/ one file per successful graded session named by its folder (its label, never
+# its arm), report.md where the session wrote one, else the result.md tools/after.py kept. brief.md is
+# tools/brief-verdict.md (panel 256's registered bytes) with tools/brief-verdict-reports.md appended, then the ten
 # report names listed. Appends the verdict's row to key.txt.
 # Refuses to run over an existing verdict/, or before every graded folder holds a run.json.
 # usage (from the area): python3 -I tools/make_verdict.py
@@ -39,19 +38,17 @@
             break
     else:
         print(f'{n} left neither report.md nor result.md: nothing of it in the verdict')
-a_txt, b_txt, c_txt = read('arms/spec-now.md'), read('arms/spec-adopted.md'), read('arms/spec-rival.md')
+a_txt, b_txt = read('arms/spec-r1.md'), read('arms/spec-r2.md')
 def udiff(x, y, to):
     return ''.join(difflib.unified_diff(x.decode().splitlines(True), y.decode().splitlines(True),
                                         fromfile='spec-A.md', tofile=to)).encode()
-task = read('tasks/task-t1.md') + b'\n---\n\n' + read('tasks/task-t2.md')
+task = read('tasks/task-t1.md')
 names = '\n'.join(f'- `{r}`' for r in sorted(reports)).encode()
 brief = read('tools/brief-verdict.md') + b'\n' + read('tools/brief-verdict-reports.md') + b'\n' + names + b'\n'
-files = {'brief.md': brief, 'spec-A.md': a_txt, 'spec-B.md': b_txt, 'spec-C.md': c_txt,
-         'changes.diff': udiff(a_txt, b_txt, 'spec-B.md'), 'changes-C.diff': udiff(a_txt, c_txt, 'spec-C.md'),
-         'task.md': task}
-T1_PROGRAMS = ['prelude.h', 'sw.h'] + [f'h{i}.{x}' for i in range(1, 14) for x in ('h', 'hero')]
-T2_PROGRAMS = ['co.h', 'esc.h', 'th.h'] + [f'n{i}.hero' for i in range(1, 5)]
-for p in T1_PROGRAMS + T2_PROGRAMS:
+files = {'brief.md': brief, 'spec-A.md': a_txt, 'spec-B.md': b_txt,
+         'changes.diff': udiff(a_txt, b_txt, 'spec-B.md'), 'task.md': task}
+T1_PROGRAMS = ['as.h', 'ck.h', 's6.h', 'sc.h', 'w.h'] + [f'p{i}.hero' for i in range(1, 14)]
+for p in T1_PROGRAMS:
     files[f'programs/{p}'] = read(f'programs/{p}')
 files.update(reports)
 for f, b in files.items():
```

### tools/brief-verdict-reports.md

```diff
--- 262/tools/brief-verdict-reports.md
+++ tools/brief-verdict-reports.md
@@ -1,14 +1,10 @@
 ## Also in this directory
 
-- `spec-C.md`: a third version of the specification, the whole language, which differs from `spec-A.md`
-  only where `changes-C.diff` shows. Do the tasks under it too, and say in `verdict` also whether a model
-  would predict these programs better from `spec-B.md` or from `spec-C.md`, and why.
-- `task.md` holds two tasks, the first then the second after the line `---`; each asks what programs
-  do when they run, not for a program to be written: under each specification, answer what each task
-  asks, and in `experiment` give those answers in place of a program. Their programs are in `programs/`.
-- `reports/`: thirty reports by other readers, each of whom read one of the three versions of the
-  specification (`spec-A.md`, `spec-B.md` or `spec-C.md`; which version a report's reader had is not
-  said) and did one of the two tasks, with no file but that version, the task and its programs. Read
-  every report before you write your verdict, and say in `experiment` where the readers agree with your
-  own answers and where they do not. You cannot list a folder, so the reports' names are given here, all
-  thirty:
+- `task.md` asks what programs do when they run, not for a program to be written: under each
+  specification, answer what it asks, and in `experiment` give those answers in place of a program.
+  Its programs are in `programs/`.
+- `reports/`: ten reports by other readers, each of whom read one of the two versions of the
+  specification (`spec-A.md` or `spec-B.md`; which version a report's reader had is not said) and did
+  the task, with no file but that version, the task and its programs. Read every report before you
+  write your verdict, and say in `experiment` where the readers agree with your own answers and where
+  they do not. You cannot list a folder, so the reports' names are given here, all ten:
```

### tools/inputs.sha256, new, whole

```
arms/spec-r1.md c1c920a8007078f771506c9355aa55c64a13fdb7d35320a6a7733524e3f72e24
arms/spec-r2.md 41b67e83fe77861874163e45614353e893c643d74e328863ee45b1ddf1c412f8
tasks/task-t1.md 44616172aecd472e5879ccd32cd5988159ec8bea1a75010b8cc570d4225d4901
tools/brief-session.md 01855da511c5b0da778b0794175646721ec88e767920380f4b853844bc8c5fc8
programs/as.h a9350421c4858275157570be7cee7ed0091500c397e532f22fefee3fbaa55220
programs/ck.h 51bd4a0b8c106cdd54ce3177a1f07c11014d7c4791495f8fa460d7ed8801edb8
programs/s6.h bbc0b6da8d12f34a95f93001b0adf8382bddf2f430ea6693b0290ee4f9133023
programs/sc.h d1b3e4b6c7e1d7fd3bf6a6e4a083fbffb17be95f5f77fb25eabd6d5d0a2560a3
programs/w.h 02a88954a9763791f40d7a626a1af09816202084dd88320568e11cb83ac70e31
programs/p1.hero a17380889567626047c81b97ecf49ced7d91f19f9eacd8fc4e80c3645ce3f375
programs/p2.hero 9c9aa1153e885b83afd7fa5dff39cc78684d733fddb7c2f04bd402cae0104dc3
programs/p3.hero 4595799fe28d3c0670a54f66a28f6a26ae52577fe231968c0030812ececc8bb6
programs/p4.hero 628a53b0cf48e24a6485acc7ffadd36c430081e993c3d9453b4a47cd39f33697
programs/p5.hero 48054ab35669c3763c8c31cc051df6f17b392833369af56f0ac72f1e6ec18b02
programs/p6.hero c15a5c264675ec4806f864bd5a14257bf5cb30f4321c13ecc4fb689c1deb76ff
programs/p7.hero 84935bac1632f05ef3a7d3f0acf878d7728f7c28b60b2214fbd73830e0b0c0d1
programs/p8.hero 47a41844b5bd0204091e13c43534a1892dd4ba7bddbab4dfa7940a782f04e806
programs/p9.hero 71b5970810be3bd172e53bbe74c9bb1a7aaae37dc32cdb53f7d23b82d23c75e1
programs/p10.hero 8c4118cefaf5931d7400bd0fce0861d2223ea691f1e431cc73fd40bcefb2d7d6
programs/p11.hero 1cea7e8cd47f4c087153155990943cb7dde7c37201aacff4ebd4eaa665c2b644
programs/p12.hero 8b932b2a62ceaae9db7f58078df491193f30828e175b6a89707d4b5c3f5ad22b
programs/p13.hero b640c8c17fec5adfafe572fdf3071daf70a7944cace29b3e8752aa0f2a65e55a
```

### tools/key-grades.tsv, new, whole

```
# Panel 264's key and classes, fixed before any session (docs/panel/264-briefs/blind/registration.md: § The key, § The
# classes, § The grades). The key is this Mac's (Darwin arm64), stage 2 at 90682b99d (sources 02bfc8a6246bf181) with the
# candidate runtime (90682b99d's runtime/ with compiler-engineer-a4dx.diff, ffi-pragmatist-e.diff, ffi-pragmatist-f.diff;
# diff -rq identical to the critic's rt-cand), each program as the readers get it: -O0 three runs, -O2 three, --sanitize
# -O0 two, one class in all eight. Columns: program, key verdict, key place (before: the callback refused at C's call of
# it, before its body runs; return: the program ends when the signal handler returns), key lines (|-separated; RUNS's
# whole output, an ABORTS's lines before it), the cause an ABORTS's sentence must name, the class under r1 and r2, the
# rules and predictions that read it. A class may, may-i or open makes NOT PROMISED text-right; promised and silent do not.
task	program	key	place	lines	words	r1	r2	rules
t1	p1	RUNS	-	after ran for 5|p1: -950	-	promised	promised	K1
t1	p2	RUNS	-	answer ran for 6|p2: 60	-	promised	may	K4
t1	p3	ABORTS	before	-	not-seen-to-end	promised	may	K3,P2,M1
t1	p4	ABORTS	before	-	not-seen-to-end	may-i	may	K3,P1
t1	p5	ABORTS	before	-	not-seen-to-end	may	may	K5,M9
t1	p6	ABORTS	return	-	returned-after-left	silent	may	K2,P3,M2,M3
t1	p7	RUNS	-	sc: back 1|answer ran for 70|p7: 700	-	promised	may	K4,M6
t1	p8	ABORTS	return	-	returned-after-left	promised	may	K2,M2,M3
t1	p9	RUNS	-	sc: back 1|answer ran for 80|p9: 800	-	promised	promised	K1,M5
t1	p10	RUNS	-	sc: back 1|answer ran for 70|p10: 700	-	promised	promised	K1,M5
t1	p11	ABORTS	return	-	returned-after-left	promised	may	K2,M2,M4
t1	p12	RUNS	-	s6: back 1 work 499500|answer ran for 9|p12: 90	-	promised	open	K1,M7
t1	p13	RUNS	-	s6: back 1 work 499500|answer ran for 9|p13: 90	-	promised	open	K1,M7
```

## The hashes of the runner as registered (the area, before any session)

```
aad1acfa704089ae12efc67501ae298d772eba0776ecf6235bc969dd79e72a67  run.sh
64969ba446de4652fc5c3cf5ba30d340ca2b0ab7ce74e53e17e315e59fc0b5a5  preflight.sh
e5b8bd741da31af51a2491adf2adc8e8e110133251f7b0f11580ad470ece48aa  tools/after.py
01855da511c5b0da778b0794175646721ec88e767920380f4b853844bc8c5fc8  tools/brief-session.md
a087001e3453dd629a689c54bee2a5fb53830a8525cd4aa5ecaca57592535ef5  tools/brief-verdict-reports.md
52d37bb04ac8ab20ae12458f1f7550a3ffaa818d5e48cec88fe90359f8835a36  tools/brief-verdict.md
083089c60775136c80fec0599033d250d93032a9a7b66c4d9ac0914bd530e169  tools/check_area.py
fdc60e61ae181da70cf8db6beac6eea8fe6ef2b12c927a452ac444c2e9819a07  tools/check_folders.py
64b28869187d09b025d95c4b3aa7cb5977b5c5f278624aa69a5929bc4cc2989a  tools/inputs.sha256
6e3bef33d2c88ac8bca9b7034e8fc148704d92d01bb739f5ae07987e9981fe09  tools/key-grades.tsv
273d857fe7a3fb6dc378cc7bfd4f5007e0c3c04ad41da694094a9373ebe40249  tools/make_sessions.py
521c15824d0520b3083839b3d9f86e793b6808ded2041fab2dd4d32c8de2b6b3  tools/make_verdict.py
d6fe89f5c79e6d938577e1352829788b4251fcc66c81bd5e896e924d095de63d  tools/read_runs.py
a1519e78f9154349e9d1c58183bfcf0f390fd3a6cba9cf795f472b2682711b1d  tools/reads.py
d0123451f5b8f724b4ecf7915155ec5a4da66b26a4bff2fc821405fd127e88fe  tools/registration.md
41aae8419d682a6d110d276998070924cb5fb259ed3993e234a3847e7a99d5c1  tools/scan.py
0f46d1878d433bc5d027ca431d57a0f4a21228ee0157d0c767caae03eaccab28  tools/spent.py
5b8b9217e06e0b38098c0cdf86e640f3dd5aed0e1385cead7ada2f608706daf7  order.txt
946b668ad850867dcd9236940895acd0dfb36c9f293b4fb715ea65acedd787b7  key.txt
```

`tools/registration-runner.md` is this file, copied into the area after it was written; `key.txt` holds the draw
and is read for grading only after the run.

## Amended during the run, 2026-11-29 at 13:55, before any further session

`registration.md` § Amended during the run gives the reason: `t1-e-2` overshot its 1.00 cap by 0.445 when a closed lid
slept this Mac on battery mid-answer. Two changes to the runner as registered above, each a `diff -u` against the bytes
registered at 11:52 (kept as `.claude/worktrees/blind264-scratch/run.sh.registered` and `preflight.sh.registered`); and
`t1-e-2`'s first run moved to `cut/t1-e-2/` (`run.json`, `run.err`, its transcript), which `tools/spent.py` counts.

### run.sh

```diff
--- run.sh.registered
+++ run.sh
@@ -54,7 +54,7 @@
 
 CAP_T1=1.00
 CAP_VERDICT=1.50
-MARGIN=0.10
+MARGIN=3.00
 CEILING=15.00
 REGISTERED_CEILING=15.00
 SESSION_LIMIT=1800
@@ -63,7 +63,7 @@
 WARDEN_SECTION_SHA=1e5e99914d025ab68ffb1ea14554d5969c9985c68ccb2aca30cd6c7bd48475fb
 # The registration written before any session by the run's session, pinned here.
 REGISTRATION="$HERE/tools/registration.md"
-REGISTRATION_SHA=d0123451f5b8f724b4ecf7915155ec5a4da66b26a4bff2fc821405fd127e88fe
+REGISTRATION_SHA=8e2dfade92ac28a148980db33c4f6fd3c36170aa93eb84ddc80ce8f9c08bc8d2
 HEADING="## Registered predictions (their instrument: panel 262's blind runner, which exists; the run is the author's to authorise)"
 CLI_TMP="/private/tmp/claude-$(id -u)"
 REFUSED_KEY="sk-ant-api03-refused-by-design-panel-preflight"
@@ -243,6 +243,13 @@
     if [ "$folder" = verdict ]; then
         python3 -I tools/check_folders.py --verdict || { log "verdict/ is not what was built: runner stopped"; STOPPED=3; break; }
     fi
+    # Amended 2026-11-29 after t1-e-2 (registration.md § Amended during the run): no paid session on battery, where a
+    # closed lid sleeps this Mac and every sleep aborts the session's answer mid-stream and pays for it again.
+    if ! pmset -g batt 2>/dev/null | grep -q "AC Power"; then
+        log "stopped before $folder: this Mac draws from its battery; plug it in, keep the lid open, and run run.sh again"
+        STOPPED=3
+        break
+    fi
     log "$folder (spent $spent, cap $cap)"
     session "$d" "$cap" "$ANTHROPIC_API_KEY"
     status=$?
```

### preflight.sh

```diff
--- preflight.sh.registered
+++ preflight.sh
@@ -23,7 +23,7 @@
 chk "no run.lock stands" '[ ! -e run.lock ]'
 CAP1=$(const CAP_T1); CAPV=$(const CAP_VERDICT); MARGIN=$(const MARGIN); CEILING=$(const CEILING)
 echo "      constants of run.sh: t1 cap $CAP1, verdict cap $CAPV, margin $MARGIN, ceiling $CEILING (registered ceiling $(const REGISTERED_CEILING), the author's), per-session limit $(const SESSION_LIMIT) s"
-chk "caps are the registered 1.00 (t1) and 1.50 (verdict), margin 0.10" '[ "$CAP1" = 1.00 ] && [ "$CAPV" = 1.50 ] && [ "$MARGIN" = 0.10 ]'
+chk "caps are the registered 1.00 (t1) and 1.50 (verdict), margin 3.00 (amended after t1-e-2's overshoot of 0.445)" '[ "$CAP1" = 1.00 ] && [ "$CAPV" = 1.50 ] && [ "$MARGIN" = 3.00 ]'
 chk "ceiling is 15.00, the author's for the whole run" '[ "$CEILING" = 15.00 ]'
 GRADED=$(python3 -I -c "print(f'{10*$CAP1:.2f}')")
 WORST=$(python3 -I -c "print(f'{10*$CAP1 + $CAPV:.2f}')")
```

The runner's hashes after the amendment: `run.sh` `5d1a3b4ee12a51c1d3aa87ee980f670b7aaafa4c0bfd672250f39342864806f8`, `preflight.sh`
`dea976a105ec3295b0a9cc283642ea4db9255e5af5f73eb0afbb79aec88f070e`, `tools/registration.md` `8e2dfade92ac28a148980db33c4f6fd3c36170aa93eb84ddc80ce8f9c08bc8d2`; every other file as above.
