# Panel 264, the completeness critic's second reading: the reports (2026-11-29, from 00:34)

Written by the coordinator for a fresh agent, since the first reading's agent holds a long context (CLAUDE.md § 3, agents
kept short). **Read first, whole**: `critic.md` beside this file (your charter, its second paragraph is this reading),
`00-shared.md` (as repaired), your first reading `docs/panel/264-reports/critic-briefs.md`, and the four seats' reports in
`docs/panel/264-reports/`: `compiler-engineer.md` (with its route diffs), `ffi-pragmatist.md` (with `-e.diff`, `-f.diff`
and `programs/ffi-pragmatist/`), `spec-warden.md` (with its `spec-*.diff`), `historian.md`.

**Where the sitting stands, as the reports say it** (check every line against the report, never take it from here):
today's runtime crashes and corrupts on Q3's run (the compiler-engineer's `q3c`, the ffi-pragmatist's Boost preemption
program); (a) is vetoed; R-d alone is vetoed; the compiler-engineer recommends R-d'' with (a4) and the ffi-pragmatist
vetoes it on two correct programs over Boost.Context (`swback_alt_lj`, `swback_carve_lj`) and a second-tick race
(`ljback_alt`, `wd_main_alt`), and approves it **with its two narrow fixes (e) and (f)**, provisionally: **the Linux arm64
run form under (e)+(f) is unrun**; the spec-warden drafted words for each route and has not seen (e)+(f); R-d's refusal of
`as_6` (no Heroes code in the signal) stands under every R-d route, objected to by two seats, vetoed by none.

**What to do**, besides the charter's reading:
1. **Build the candidate the sitting would adopt, R-d'' with (a4) plus (e) and (f)**, in your own copy of `90682b99d`
   (`.claude/worktrees/264-critic2`, scratch `264-critic2-scratch/`), and run what no seat ran on it: the run form of the
   signal family and of `coroutine` and `callback` in Linux arm64 and on this Mac, plain and `--sanitize -O0`; the
   compiler-engineer's 21 shapes and its `q3c` in Linux; the ffi-pragmatist's Boost programs on both (its hand copy of
   Boost's switch for Linux, `bkfctx_elf.S`); every 2919 shape, refused before the function runs or not.
2. **The spec-warden's words against that route**: which of its drafts (`spec-d.diff`, `spec-dn.diff`, `spec-ad.diff`,
   `spec-adn.diff`) is true on these runs, word by word, and what `as_6` needs said.
3. **What is still nobody's**: `c2918` (the compiler-engineer's hole: 2918's program with its coroutine stack carved from
   the runner's frame runs at `90682b99d`), `as_8`, `ljback_own`, and the sanitizer's *fiber switch while in fiber switch*
   deaths the ffi-pragmatist saw under every route (lane sigdoor repaired d-lane-sig4-2 on its own branch, `6d195905e`:
   say whether these are that defect, by its cause).

Write `docs/panel/264-reports/critic-reports.md` as you go, ending with **`## What the synthesis must settle`**: each seat's
veto, lifted on these runs, lifted once a named condition stands, or standing, with the command that settled each.

**How**: `00-shared.md`'s *How every seat works* binds you, with these changes: the push's gate has ended, so `nice` is
not asked; the Docker VM's disk filled this evening, so one container (`264-critic2`), no build cache left, removed when
idle; lane route-int works beside you on another worktree. **Final message, short**: each veto and its state, by run;
what the synthesis must settle.
