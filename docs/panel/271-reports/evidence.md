# Panel 271: the evidence kept (2026-12-11, packed 14:12:43 to 14:12:45)

`evidence.tar.xz` holds every text file under 2 MiB of the folders the reports cite, with paths relative to
`.claude/worktrees/`. It is 381,720 bytes and holds 1,570 files. Its sha256 is
`63c3a4dd9c38ac858fb4bad76fc81db09d6df124812673becf4992fa67cd5a1e` (`stat`, `shasum -a 256`, read again at
14:20:53). The roots, with the files kept from each (`tar -tJf`, counted by first component):

- `271-compiler-engineer/.tmp/` (223): the seat's scratch. It holds every route's output on each reproducer and
  shape (`o-<arm>-<program>-<route>.txt`, `o-shape-field-*`, `o-shape-ring-*`), the census's tables and scripts
  (`census-*`, `mains-*`, `o-zall*`), the instruction counts (`o-instr.txt`), the (W) runs (`o-leakW-*`), and the
  question 3 probes (`q3probe/`). The copy's tracked files are left out, and its uncommitted work is kept as a patch
  instead (below).
- `271-ffi-pragmatist/.tmp/` (641): question 2's three routes in C with their callgrind outputs, on this Mac and in
  `linux/`. Question 3's 66 probes, question 4's reproducers and `eat.hero`, the SQLite binding of question 1, and
  the twin check.
- `271-spec-warden/.tmp/` (53): the candidate texts (`cands/`) and the scripts that wrote them (`tools/`), the nine
  `--refresh` outputs (`refresh-*.txt`), and `reuse/`, `own-MINDIV/`, `own-OBJECT/` and `q5/`.
- `271-critic2/.tmp/` (76): the critic's second pass. It holds the prototype's runs in `proto/`, defect 3244's
  programs in `spell/`, and the conservative 2298 text it measured in `one/`.
- `271-critic-scratch/` (171): the critics' scratch. It holds the first pass's re-runs (`r2298/`, `r3006/`), and the
  second pass's `c2/`: `q3/`, `rc/`, the blind answers split per session by `split.py` into `ans/`, the
  prototype's build log and the defect draft's check. It also holds the repair agent's `repair/` with `t3fetched/`,
  and this synthesis's own `synth/`.
- `271-blind/` (406): the runner, its key and the warden's two hashed copies (`runner/`), the inputs as prepared
  (`inputs/`), and each reader's folder as the session left it (`s/<label>/`). It also holds each session's
  `out/<label>/run.json`, `run.err` and `run.pid`, with `out/notes.txt`, `out/preflight/` and the runner's own
  outputs. **The 29 session transcripts are not in it.** They are `.jsonl` files under `271-blind/homes/<label>/.claude/projects/`
  (`find`: 29, the largest 204 KiB), left out with the homes as the coordinator's brief asked, since a home holds
  account state (`.claude.json`). Each reader's answer is its `run.json`'s `result`, which `llm-ergonomist.md`
  quotes whole, and the runner's scan of the transcripts is `runner/run.log`'s last line.

**Patches, in `271-critic-scratch/synth/`**, since a copy's tracked files are not archived:

- `271-compiler-engineer-prototype.diff`, 812 lines, 13 `diff --git` blocks. It is `git -C 271-compiler-engineer
  diff` (eleven `compiler/` modules and (W) in `runtime/parts/alloc.c`) plus the new
  `compiler/check/moved_mark.hero` as a `--no-index` diff.
- `271-critic2-prototype.diff`, 691 lines, 12 blocks. It is the critic's uncommitted copy of the same prototype,
  `git -C 271-critic2 diff` plus `moved_mark.hero`. Its `compiler/` part and its `moved_mark.hero` equal the
  engineer's (`cmp`).
- `271-compiler-engineer-rebel-marks.diff`. It is `git diff --no-index` of the frozen `rebel/library/` against the
  seat's marked copy: 13 files differ (`diff -rq`), 20 lines gain `consumes`.
- `271-ffi-pragmatist-route-{W,T,P}-alloc.diff`, 103, 70 and 78 lines. Only `runtime/parts/alloc.c` differs in each
  route's runtime copy, and the Linux copies equal this Mac's.
- `prep/make_variants.py`, a copy (`cp -p`, `cmp` equal) of the prep's script. At 14:12:34 it still stood in the
  prep session's scratchpad, outside the repository's root, and this agent left it there unmoved.

**How it was chosen.** `271-critic-scratch/synth/collect.py` (in the archive, with its output `collect.out`) walks
the six roots. It keeps a file only if it is under 2 MiB, holds no NUL byte, decodes as UTF-8, and holds none of the
key marks, which it spells in pieces. It left out:

- 7 files of 2 MiB or more: `271-compiler-engineer/.tmp/trunk-heroes`, `route-heroes` and `rt-O2.s`, and
  `271-ffi-pragmatist/.tmp/q2/obj/rt-today.s`, `rt-T.s`, `rt-P.s` and `rt-W.s`.
- 109 files holding a NUL byte (binaries and objects).
- 0 files that are not UTF-8, and 0 files with a key mark.
- 137 directories whole:
  - 5 copies of the repository: `271-compiler-engineer/.tmp/pristine`, `271-ffi-pragmatist/.tmp/linux/src`,
    `271-critic-scratch/t7706`, `repair/t7706` and `repair/t792`.
  - 9 copies of `runtime/`: `marked/runtime`, and the four route copies under `q2/rt/` on this Mac and in `linux/`.
  - 2 copies of Rebel's library and generators, and 50 entries of a copy of Rebel's examples (`marked/rebel/`).
  - 6 named out: `271-critic-scratch/e266` and `e270`, which are extractions of panels 266's and 270's own
    archives, tracked beside their sittings. Also `271-blind/homes` and `tmps`, and
    `271-blind/out/r25-terminated-0201/home` and `tmp`, a session's home with its account state.
  - 65 caches and `.git` directories.

The walk's list is `271-critic-scratch/synth/evidence-list.txt`, the one file of the walk not in the archive.

**Read back and scanned.** `tar -tJf` lists exactly the walk's list. The archive was extracted into
`271-critic-scratch/synth/readback/` and every file compared with its original by `cmp`: 1,570 compared, 0 differing. The
extracted tree was scanned for `sk-ant`, `ghp_`, `gho_`, `github_pat_`, `PRIVATE KEY` and `ANTHROPIC_API_KEY=` with a
value: 0 files. The comparison and the scan ended at 14:12:55 (`date`), and the readback was then removed.

## What was already gone

**`.claude/worktrees/271-prep-scratch/` was removed by the sweep** before this archive. It was absent at 12:02 by the
critic's `ls -d` (`critic-reports.md` § 5) and at 14:12:34 by this agent's `ls`. Two things went with it:

- the key's own transcripts and outputs: `t1key/`, `r3006/`, and `t3key/viapath/` and `t3key/fetched/`, with the
  hand-placed `heroes.packages/kbd@1.0.0-<key>/`;
- the paths `runner/key-answers.md` cites, which now resolve nowhere.

**What rested on it, and where each outcome stands re-run** (critic § 5): task 1's `u1`, `u2` and `u3` by the shared
brief from `271-briefs/reproducer/2298/`, by the first critic (`271-critic-scratch/r2298/`, kept), by every route
column of the compiler-engineer's table, and `u1` by the second critic. Task 2's `c1`, `c2` and `c3` by the first
critic (`271-critic-scratch/r3006/`, kept) and by the ffi-pragmatist on Linux arm64. Task 3's fetched build by the
shared brief from `271-briefs/reproducer/2358/fetched/`, by both seats with a shell, and by the repair agent's copy.
No grade rests on the lost folder alone.

**Corrected here, 2026-12-11:** critic § 5 says `271-critic-scratch/repair/t3fetched/` was *"not present now"*. It is
present: `ls -la`, run by this agent between 14:06:41 and 14:09:23, and it is in the archive. It holds `b.out`, four
`error[ffi_constant_type]` at `kbd.hero:2`, `:3`, `:4` and `:11`. `diff -r -x build` against
`271-briefs/reproducer/2358/fetched/` differs by `b.out` alone. So the repair agent's claim that a moved
`t3key/fetched/` built to the same four lines rests on a tree that survives. Whether that tree equals the key's own
`t3key/fetched/` byte for byte nothing can now check, as the critic says.

**r25's first run** was terminated at about 02:01, when its runner ended with the coordinator's session. It was set
aside in `271-blind/out/r25-terminated-0201/`: its empty `run.json`, `run.err` and `run.pid` are in the archive, and
its `home/` and `tmp/` are left out. Its cost is unread (`271-blind/out/notes.txt`). r25 ran again, and its second
run's answer is the one graded.

The worktrees and scratch folders named above are the author's to remove once the sitting is ratified. The sweep
removes such a folder only after six idle hours where no tracked file names it, and the reports that name them are
not yet tracked.
