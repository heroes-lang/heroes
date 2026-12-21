# Panel 274, the briefs repaired after the completeness critic's first pass

Begun 2026-12-21 at 01:32:03 CET (`date`), in the sitting's worktree
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-274`, branch `panel-274`, HEAD `6ba5b3d4f`
(`git rev-parse HEAD`: `6ba5b3d4fb774a28bc5edd3370f96fbd0dcce795`; `git status --short` read only
`?? docs/panel/274-briefs/` and `?? docs/panel/274-reports/`, before and at 02:08:31). Input:
`274-reports/critic-briefs.md`, findings F1 to F27, each with its repair. One entry per finding: what changed and
where, or why it was not applied. Every number added to a brief was produced by a command run in this pass, named
beside it; a fact the critic measured and this pass re-ran says so. No seat launched, no paid session, no API
request but the free preflight's refused one, nothing committed or filed. Written up from 02:09 (`date` read
`Mon Dec 21 02:09:26 CET 2026`).

**Count**: 25 applied (F1 to F3, F5 to F26), 2 verified by the critic with nothing to repair (F4, F27, whose
additions are F20's), **0 declined**. Two repairs were applied by one of the alternatives the critic offered, and
the other is said under each (F9, F26).

## Facts this pass read first

- The briefs as the critic read them, `shasum -a 256` at 01:38:53, kept in
  `build/p274-scratch/briefs-before-repair.sha256`: `00-shared.md` `7a9d5007c840e7f5...`, `README-coordinator.md`
  `31021e017fd64925...`, `compiler-engineer.md` `511f6c9d868db725...`, `ffi-pragmatist.md` `e23a701edfa61851...`,
  `historian.md` `93eaa67905283ed9...`, `llm-ergonomist.md` `db3501be2b7cf892...`, `spec-warden.md`
  `f5be5c427745104e...`, `blind/brief-single.md` `7afa5c5a48c2df9d...`, `blind/task1-X.md` `b2eb4e432758234b...`,
  `blind/task1-Y.md` `4415c09b54d68cd7...`, `blind/task2.md` `b9b6ed683b3f9dd0...`.
- After this pass (`shasum -a 256`, 02:11:03): `00-shared.md` `c0d4978b9ab29474...`, `README-coordinator.md`
  `5ba215ef97941c0b...`, `compiler-engineer.md` `e5eb9bc777fd3148...`,
  `ffi-pragmatist.md` `f3bff1c14b0ee8c8...`, `historian.md` `1163a220430bed53...`, `spec-warden.md`
  `e9c4983b469a6690...`, and new, `blind/brief-V-swapped.md` `4b2339cbce2efb97...`. **The five blind inputs
  are unchanged** (`llm-ergonomist.md` and the four under `blind/`, the same digests as before), since the
  critic's F27 found them clean and no repair touches what a reader sees.
- The CLI: `claude --version` printed `2.1.352 (Claude Code)`; `claude` is `/opt/homebrew/bin/claude`, a link
  into `Caskroom/claude-code/2.1.352` (`ls -l`); no managed settings at `/Library/Application Support/ClaudeCode`
  (`ls`). Its flags were read from `claude --help` (`--bare`: hooks skipped, keychain and OAuth never read,
  authentication strictly by `ANTHROPIC_API_KEY` or an `apiKeyHelper`).
- Panel 266's runner, read whole (`wc -l`: `run.sh` 205, `tools/` 8 files) and its `run.log`: the preflight read
  `terminal_reason=api_error cost=0 models=none`, the paid sessions `models=claude-opus-5-5`, every one
  `report.md=no` (`grep -o 'report.md=[a-z]*' ... | sort | uniq -c` printed `11 report.md=no`).
- `count_tokens`' price: Anthropic's page https://platform.claude.com/docs/en/build-with-claude/token-counting,
  § Pricing and rate limits, *"Token counting is **free to use** but subject to requests per minute rate
  limits"*, read 2026-12-21 by a web fetch of that page (no project data sent).

## The repairs

1. **F1, applied** (with F5). Re-ran the critic's probe in `.claude/worktrees/274-critic-scratch/` at 01:34: the
   warm `heroes build` after one bit flipped in `logo.png`, size and time kept (`stat -f '%z %m'` read `11
   1797811828` before and after), exits 1 with `error[package_unread]: ... a file of it was changed, added or
   taken out since it was placed`. 00-shared § 5: the row *read and not run* replaced by the measured row (the
   critic's commands, this re-run), a row with the critic's price (placed `user` 1.70, 1.70, 1.69, 1.78 s against
   `path` 0.66, 0.67, 0.69, 0.65 s, load 5.9 to 7.3, marked a price to plan by), and the second tree hash
   (`module/placed_beside.hero:135`, asked at `packages.hero:131`, read with `sed -n`). 00-shared § 3 new Q5', Q5
   priced on both paths; README item 2's answer; compiler-engineer item 2 rewritten to start from the
   measurement, on a still machine.
2. **F2, applied** (with F17). Re-ran the critic's `k2a` files at 01:34: `heroes test notest.hero` exit 1,
   `heroes test unreached.hero` exit 1, `heroes check notest.hero` exit 0 (stderr kept in
   `build/p274-scratch/rep-notest.err` and `rep-unreached.err`). 00-shared § 1 line 4 now reads *"every module
   holding an `extern` group compiled"*, not *every function reached*; Q8 (a) *"builds every module of the package
   holding an `extern` group"*; § 5 a measured row; README K2a rewritten (premise measured; passes `heroes test
   zmini.hero` or a build, run or test of a program using `zmini`; `check` alone fails); ffi-pragmatist item 3
   (*"a program whose build compiles every module holding an `extern` group"*) and a parameter-width question;
   compiler-engineer item 7 opens on the measurement. One em dash in the quoted compiler message was reworded
   out of § 5.
3. **F3, applied**. Re-ran `git show <c>:compiler/measure/pinned.hero` at `548f8385d~1`, `548f8385d`,
   `2a093e155`, `c6021a1e7`, `5d240d2d2` (14553, 14641, 14677, 14769, 14739), `git log --since=2026-12-08 --
   compiler/measure/pinned.hero`, `grep -n 14,553 docs/panel/270-*.md` (line 418), `python3 -I -c
   'print(14739-14573)'` (166). 00-shared § 5's last paragraph gives the pin history and the two readings, and
   *"passes either reading"* became **"Shape A exceeds +20 under either reading"**; spec-warden item 2
   rewritten the same way (shape C's +201 also exceeds (b)).
4. **F4, verified by the critic, nothing to repair.**
5. **F5, applied**. 00-shared Q5 (each route on both paths, route (b)'s arithmetic on 064's per-pass figures
   marked unrun, route (c) against M-delivered-toolchain's acceptance 3, `sed -n 75,81p
   docs/roadmap/milestones/M-delivered-toolchain.md`, lines 77-79); new Q5' in § 3 (the recheck's purpose
   quoted from `compiler/module/fingerprint.hero:16-18`, `sed -n 14,30p`; `grep -n -i -E 'R7|every
   build|packages\.hero' docs/measurements/064-*.md` printed nothing) and its routes in § 4: (f) a per-file
   listing (`fingerprint.hero:20-29`, `heroes.list`), (g) a size-and-time stamp with the critic's measured hole,
   (h) the full two-hash sum, and the unlisted read-only placement.
6. **F6, applied**. 00-shared new Q1b (verb, web upload or pointer; the credential's home against
   `.claude/rules/cli-surface.md:124` and `:103`, read with `sed -n`; panel 235's R6, `sed -n 629,633p
   docs/panel/235-*.md`, lines 631-632, and R20, line 801; `grep -n 'Command(' compiler/cli/table.hero`, 17 rows,
   none publishes); spec-warden item 3 asks whether the spec names the publishing verb; compiler-engineer new
   item 9 (the verb's cost, its input class, where R6 and R20 land).
7. **F7, applied**. 00-shared Q7 (d) adds the environment as another index's key's home
   (`cli-surface.md:103`, its falsifier lines 116-122, `sed -n`), `GOSUMDB` as the historian's candidate; Q3 (vi)
   a signed head compiled into each release, with 3218's *2b* tension; historian.md Q7 asks both.
8. **F8, applied**. 00-shared Q6 (d) SLH-DSA, FIPS 205, stateless (`gh issue view 3237 --repo
   heroes-lang/heroes --json body` read at 01:36 and again before 02:05:01, `grep -c -i -E 'slh|sphincs|fips 205'`
   printed 0; the profile's admission the historian's question); § 7 adds a rented cloud HSM or key service and
   SLH-DSA's absence of state; historian.md asks SLH-DSA's status and the profile's admission, and the cloud
   services' LMS/ML-DSA signing; ffi-pragmatist item 4 asks the signer's interface to one.
9. **F9, applied, the line list by its second form**. The runner was ported for real into
   `docs/panel/274-briefs/blind/runner/` (below, *The runner*), and a second reader diffed it against panel 266's
   before the preflight. README § The blind seat, *The runner*, lists every change by file and behaviour; **the
   changed lines themselves are `runner/diff-from-266.txt`** (`diff -ru`, 910 lines, regenerated at 02:01:02
   after the last edit), named there rather than copied into the README, where 910 lines would bury the
   section the seats and the coordinator read. `scan.py`'s names are 274's (`runner/names.txt`, 45, read from
   the briefs; each read 0 in `spec/heroes-spec.md` by `grep -c -F`, run over the list after 02:05:01).
10. **F10, applied**. spec-warden.md § 1: the heading line is exactly the bare string, the clock the first line
    under it; `run.sh` greps it with `grep -q -x -F '## The prediction for the blind reading, registered
    first'`, and `check_area.py` asks `run.sh`'s code for that grep.
11. **F11, applied**. `tools/after.py` writes the answer from `report.md` where one stands, else `run.json`'s
    `result`, to `out/<label>/answer.md`, and copies it; README's *What the synthesis reads* reads
    `274-reports/blind-runs/<label>/answer.md`. `tools/proven.py` (new) stops the runner before every session
    after the first paid one unless a paid session read `claude-opus-5-5` alone and counts: at most 0.80 USD
    spent on the model question. The preflight's own line confirms the critic's premise: `models=none`.
12. **F12, applied**. Two arms in `arms.txt`, `V-Ptoday` and `V-Pproposal`; `blind/brief-V-swapped.md` made by
    a script that swapped the two `sum` blocks and the two task-1 catalogues with an assertion each (`diff
    llm-ergonomist.md blind/brief-V-swapped.md | grep -c '^[<>]'` 20, without `sum` 0, run at 02:05); the draw
    `python3 -I -c 'import random; random.seed(2742); print(sorted(random.sample(["r19","r27","r29","r32"],2)))'`
    printed `['r29', 'r32']` (P today); README's arms table, key and order paragraphs rewritten; the old
    *P is today in all four* draw marked superseded.
13. **F13, applied**. The resolution sentence, with the critic's four Fisher values (re-computed in this pass
    with a two-sided Fisher exact test in `python3 -I`: 0.033, 0.087, 0.057, 0.070), in README § The blind seat
    and spec-warden.md § 1.
14. **F14, applied**. 00-shared § 8 new bullet (stage 2 `real 214.66`, 00:46:01 to 00:49:36, and stage 3 `real
    258.28`, 00:49:46 to 00:54:05, from `cat build/p274-scratch/stage2.log stage3.log`; the 600 s watchdog of the
    skill's step 3c; each stage its own command, in the background); the same in the headers of
    compiler-engineer.md and ffi-pragmatist.md; § 5 a row.
15. **F15, applied**. No brief cites `.claude/worktrees/m-dt-plan/plan.md` any more (`grep -n 'plan\.md\|m-dt-plan'`
    over the briefs prints nothing); 00-shared Q1 quotes 3224's body (*"written by a program outside
    `compiler/`"*, `gh issue view 3224 --repo heroes-lang/heroes --json body`, read 01:36) and the plan's
    sentence of 2026-12-20 inline (*"its home is not decided"*), § 7 the custody sentence inline, each marked as
    from a git-ignored file no clone holds (`git check-ignore -v` named `.gitignore:43`; the file's lines 49 and
    142 read with `sed -n`).
16. **F16, applied**. Outside the two bullets of 00-shared § 2, every label now names its list: *3237's 3a*,
    *3237's 5c*, *3218's 2b*, *3218's 4c* (panel 270), *3218's 5a*, in 00-shared, compiler-engineer.md,
    ffi-pragmatist.md and README's list for the critic (`grep -n -o -E '.{0,24}\*[1-7][a-c]\*'` over the briefs,
    the remaining bare ones inside § 2's bullets or after their list's name on the line before).
17. **F17, applied** (with F2). Re-ran the critic's `zapp` at 01:34: `heroes check` 0, `heroes build` 1,
    `error[ffi_return_type]` at `heroes.packages/zb@1.0.0-2446b22894ee763e/zb.hero:2:5`. 00-shared Q8 gives it as a
    measured reading, *WHEN and WHERE, not WHETHER*, and keeps the question of what clang does not check, spec
    § 13's exemption quoted from `spec/heroes-spec.md:418-419` (`sed -n 416,420p`); the same reading in
    compiler-engineer item 7 and ffi-pragmatist item 3.
18. **F18, applied**. Re-ran `grep -n -i 'nothing else' spec/heroes-spec.md` (186, 351, 482, none about the
    catalogue) and `grep -n -i -w index spec/heroes-spec.md` (362, 367, 393, each an array's index; 393's read
    whole with a `python3 -I` slice). 00-shared Q3 (ii) attributes *"and nothing else"* to `cli-surface.md:103-107`
    alone (`sed -n 103,107p`); spec-warden item 3 says the spec never names the index and that *"the index is
    signed"* would bring the word in for the first time, its price including its definition; README's *What the
    synthesis reads* carries the one line on the blind tasks' *"published to an index"*.
19. **F19, applied, item by item**. The 50 USD: README § The budget now says it is a relay and the synthesis
    quotes the author's own words with the clock. Stage 1's 14.93 s: `ls build/p274-scratch/` lists no log of
    it, so README says so and no brief uses it. 064's numbers: no command re-reads them; the briefs already
    mark them *read, not re-run*, unchanged. `count_tokens`: three requests a run
    (`compiler/cli/refresh.hero:185-236`, `grep -n 'request\|probe'`: `probed()` counts two probes, then the
    document), so README and spec-warden.md say *3 to 5 runs, 9 to 15 requests*, and quote the pricing page
    (above). The real counts stay the spec-warden's paid half.
20. **F20, applied**. compiler-engineer item 3: `compiler/cli/sha256.hero` (292 lines, `wc -l`; header lines 8-17
    read with `sed -n`, the 32-in-`i64` trick and *"1,686, 1,692 and 1,695"* at `-O0`, defect 383), its three
    users (`git grep -n 'use cli/sha256' -- compiler`: `cli/check_json.hero:40`, `module/fingerprint.hero:33`,
    `module/placed.hero:11`), `compiler/mutate/sha1.hero` (169, the same trick, `grep -n`), Rebel's
    `crypto/internal/rounds512.hero` lines 4-5 on 64-bit words (`sed -n 1,8p`), and route (c)'s floor; item 4
    `compiler/fetch/made_index.hero` (69) and its three users (`git grep -l 'use fetch/made_index' --
    compiler`: `fetch/add.hero`, `fetch/fetch_all.hero`, `fetch/index_source.hero`); item 2
    `placed_beside.hero:135`. ffi-pragmatist item 2: `runtime/hero_crypto_pbkdf2.h` (107, lines 65-70 read with
    `sed -n 60,72p`) and `runtime/hero_crypto.h:41` (`sed -n 39,43p`). spec-warden: F3's and F18's facts
    (items 3 and 18 here).
21. **F21, applied**. 00-shared Q2 asks which objects are mutable, with 3224's comment quoted (*"Publishing adds
    objects and never replaces the whole."*, `gh issue view 3224 --json comments`, kept in
    `build/p274-scratch/comment-7894709817.txt`) and a cache's stale head; Q4 the strict `versions` line under
    shape A (`index_source.hero:96-114`, `sed -n 96,115p`); compiler-engineer item 6 asks the second.
22. **F22, applied**. README: the critic's answer to item 1 says the `HOME` paraphrase was wider than its grep,
    `compiler/cli/doctor_asks.hero:52` reading `USERPROFILE` (with `TMP` and `TEMP`) as a temporary folder on
    `.exe` (`sed -n 50,53p`); 00-shared Q3 (i) is marked a route against the proposal's line 2; Q2 adds
    `index_source.hero:109`.
23. **F23, applied**. historian.md quotes 064's line 44 sentence whole (`sed -n 44p docs/measurements/064-*.md`)
    in place of *"none does"*, names Portage and apt as the nearest precedents to verify, and quotes 3237's *5c*
    reason from its body (`gh issue view 3237 --json body`, line 13, read before 02:05:01).
24. **F24, applied**. 00-shared Q1 (c) is marked as standing against the choice of 2026-11-17, with the words it
    must answer (`M-package-index.md:44-45`, `sed -n 38,47p`).
25. **F25, applied**. 00-shared Q1, *where the program runs*: compute beside the bucket listed with the three, a
    question, unread.
26. **F26, applied by its first alternative and one more guard**. The area is the top of an empty git repository
    (`.claude/hooks/sweep.py`'s folder rule keeps a folder that *"holds no `.git` of its own"* out of its
    removals); `tools/after.py` copies `run.json`, `run.err` and the answer into
    `274-reports/blind-runs/<label>/` as each session lands, `run.json` and `run.err` even when unreadable (the
    preflight's three files stand there, `ls -la`). The second alternative, committing the briefs on
    `panel-274` before the runner starts, is the coordinator's: this pass commits nothing, by its brief. **Left
    open**: `274-reports/` and `274-briefs/` are untracked, so the copies survive a sweep of the area but not a
    removal of this worktree; the worktree holds uncommitted files, which the sweep's worktree rule keeps.
27. **F27, verified by the critic**; its additions are F20's, applied (item 20).

## The runner

`docs/panel/274-briefs/blind/runner/`, every file written in this pass (`wc -l`): `run.sh` 260, `tools/make_sessions.sh`
103, `tools/check_area.py` 130, `tools/scan.py` 106, `tools/after.py` 46, `tools/spent.py` 25, `tools/proven.py` 26
(new); `area.txt`, `arms.txt`, `names.txt` (45 lines), `inputs.sha256`, `key.txt` and `order.txt` (33 labels, the
preflight first), `diff-from-266.txt` (910 lines), `run.log` (8 lines after the preflight). README-coordinator.md
§ The blind seat, *The runner*, says what changed from panel 266's, file by file.

**The area**, `.claude/worktrees/274-llm-ergonomist/`, made at 01:47 by `bash tools/make_sessions.sh` from the
runner: `git init`, `.gitignore` of `*`, local user `reader` <reader@invalid>, no commit; the inputs held by
`shasum -a 256 -c inputs.sha256` (`spec.md` `9b8e50ff...2962239`, `spec-Y.md` `9cc15410...0a44a244`, both OK);
33 folders, each its own empty repository with its arm's files. `python3 -I tools/check_area.py` read *"check_area:
the area and 33 folders, 9 texts sessions read, 45 names, 0 faults"*, exit 0, at 01:47, before 02:00:51 after the
last tool edit, at 02:07:15 before the preflight, and after it (before 02:08:31).

**The second reader**: a fresh general-purpose agent, given both runners, the skill's step 2 and the critic's
F9 to F12 and F26, read the port and reported at 01:56:10. Its eight defects and four smaller points, and the
repair of each, are README's *The runner* paragraph; three of the repairs (the scan's required git status, the
needles on code lines alone, the copy before the parse) came after its reading and were checked by `bash -n
run.sh`, `ast.parse` of every tool and `check_area.py`, not read again by it.

## The free preflight, verbatim

Run at 02:07:28 with `bash run.sh --preflight-only` from the runner, the real prompt and every flag, the key
`refused-by-design-this-is-no-key` (a string the API refuses, not shaped like a key); exit 0 at 02:07:36.
`runner/run.log`:

```
check_area: the area and 33 folders, 9 texts sessions read, 45 names, 0 faults
2026-12-21 02:07:28 claude 2.1.352 (Claude Code)
2026-12-21 02:07:32 preflight: preflight run exit=1 subtype=success is_error=True terminal_reason=api_error cost=0 models=none turns=1 denials=0 report.md=no answer=result session=ca2819c8-163d-485f-bc69-b65fb9059eb7 does not count
2026-12-21 02:07:32 preflight: /private/tmp/claude-501 listing before and after differ in 0 lines (other sessions on this Mac write there too)
2026-12-21 02:07:33 preflight: cost 0, session ca2819c8-163d-485f-bc69-b65fb9059eb7
2026-12-21 02:07:36 preflight scan: preflight ca2819c8 prompt-alone=yes git-status=reader, no commit claude-md-or-memory=no prompts=ok names=0 cwd-path=seen
2026-12-21 02:07:36 preflight: holds: cost 0, no file naming its session under /private/tmp/claude-501, /var/folders/4d/plq81gbs77g3wb7zx_rf66lc0000gn/T/, /private/tmp or /Users/joseph/.claude, a clean scan
2026-12-21 02:07:36 preflight only: stopped before any paid session
```

Read after it: `run.json` `total_cost_usd` 0, `duration_ms` 251, `result` *"Invalid API key · Fix external API
key"*; `run.err` empty; `tools/spent.py` `0.000000`; `tools/proven.py claude-opus-5-5` exit 2, *"no paid session
has run: the next one is the proof"*. A wider search than the runner's, `find /Users/joseph/.claude /private/tmp
/private/var/folders/4d -maxdepth 10 -name "*<id>*"` outside the area, found nothing; the one file named by the id
is the transcript inside the area, `homes/preflight/.claude/projects/.../ca2819c8-....jsonl`. A search of
contents, `grep -rl <id>` over `~/.claude` (worktrees left out) and `/private/tmp/claude-501`, found one file:
**the repair session's own transcript**, because the runner's log printed the id into this conversation; no file
of the preflight session's own stands outside the area.

## Beyond the critic's list

- **A breach of this pass's, said once**: at 02:01 one command wrote the regenerated diff first into `/tmp/x`,
  outside the repository's root, which CLAUDE.md § Hard stops forbids (author, 2026-10-08); the same command
  printed its first three lines and removed it. The file was rewritten into the runner's folder by the next
  command. Every other working file of this pass stands in `build/p274-scratch/` (git-ignored).
- **What stays unverified**: the real token counts of shapes A and C (the spec-warden's paid half); whether
  `claude` 2.1.352 serves `claude-opus-5-5` (the first paid session, `tools/proven.py`); every historian fact and
  every platform fact the new questions raise (SLH-DSA in the profile, cloud key services, compute beside the
  bucket, a parameter's width on three platforms); the recheck's price on a still machine; and the author's 50
  USD, a relay. The working directory the CLI writes into each transcript names the area,
  `274-llm-ergonomist`, which the scan reports as `cwd-path=seen` and does not count, as panel 266's did.
