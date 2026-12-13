# Panel 272: the evidence kept (2026-12-11, packed 12:03, written 14:02 by `date`)

`evidence.tar.xz` (336,304 bytes, 1,890 files, sha256
`ae3c17e6ff02a99fcedb7dc38fa649950a9823f93f02666b50fba9a87b39fe9d`) holds every text
file under 2 MiB of the folders the reports cite, paths relative to
`.claude/worktrees/`:

- `272-compiler-engineer/build/p272-ce` (492 files) and `272-compiler-engineer/.tmp`
  (1), the compiler-engineer's scripts, programs, planted members and every run's
  `.err`, `.out` and exit file behind its §§ 4 to 15: the route's stage 1, the holes'
  table, the counts, variant B's message, the item 4 table, the swap shape in Linux
  arm64, Swift left out, the false *defines*, the `linked_program` assert;
- `272-ffi-pragmatist/.tmp` (1,160), the ffi-pragmatist's per-question folders: `q1`
  (1,056, the members compiled on every machine and image of its § 1, musl's
  included), `q2` (51, the C-alone links and the tree compiler's in Linux), `q3` (23,
  the edges), `q6` (6, the silent `CPATH` termios, defect 3242), `q7` (23, `foo: 142`,
  defect 3241);
- `272-spec-warden/.tmp` (14), the spec-warden's measurements of the candidate and its
  three shorter sentences;
- `272-blind` (139), the blind runner (`runner/`, its tools and `run.log`), the
  sixteen sessions' answers and inputs as their scans read them (`s/r01` to `s/r16`),
  and the preflights; its `homes/` and `tmps/`, the sessions' own homes and temporary
  folders, are left out whole;
- `272-critic-scratch` (44), the critic's first-pass runs (`base/`, `cut/`,
  `projbug/`, `ev/`, `repair/`), the two defect drafts' checks
  (`d-272-*.draft.out`), and `evidence/` itself: `collect.py`, its output
  `collect.out`, `list.txt` (the 1,890 paths kept) and `copies.tsv`;
- `272-critic-scratch/evidence/patches/`, since the seats' copies of the tree are left
  out: `ce-route-tracked.patch` (480 lines, `git diff 792b884f2 -- compiler/` of the
  compiler-engineer's copy, 5 files), `ce-route-new.patch` (397 lines, its three new
  modules `layer_compiled.hero`, `layer_left.hero`, `layer_member.hero`) and
  `ffi-p272-probe.patch` (24 lines, the ffi-pragmatist's `compiler/p272_probe.hero`);
  `git -C panel-272 apply --check` passes for all three on `792b884f2`;
- `panel-272/build/p272-prep` (40), the coordinator's measurements behind the shared
  brief (the planted members, the base and `#error` runs, the foreign `termios.h`, the
  project's-bug member, the layout counts, `repro.sh`). Not on the coordinator's list;
  added because the briefs and the critic's first pass cite it.

Chosen by `272-critic-scratch/evidence/collect.py`, run from `.claude/worktrees/` with
`python3 -I`: a walk of those roots keeping a file only if it is under 2 MiB, holds no
NUL byte, decodes as UTF-8, is no copy of a file git holds at `792b884f2` (its git blob
hash is none of that tree's), stands outside every `build/` folder but the roots'
own (except the trace records `supplied-*.txt` and the omission records
`*.left-N.txt` the reports cite), outside every `.git/`, and holds no key's mark.
`copies.tsv` lists, one row per folder, how many repository copies each folder held and
the folders git holds them in (one row per file made it 2,878,001 bytes, itself over
the limit; its docstring still says one row per file).

**Read back** at 14:02: the archive extracted again into
`272-critic-scratch/evidence/readback/` gives 1,890 files, equal to `list.txt`; `cmp`
of every one against its original: 0 differ; 0 files of 2 MiB or more. **Scanned for
keys** (`grep -rlE 'sk-ant|ghp_|gho_|github_pat_|PRIVATE KEY'` and `grep -rnE
'ANTHROPIC_API_KEY='` over the extraction): the first finds one file, `collect.py`,
which names the marks; the second finds `collect.py`'s pattern and two copies of the
blind runner's `run.sh` passing `ANTHROPIC_API_KEY="$key"`, a variable and not a
value. No credential is in the archive.

**Left out** (`collect.out`): 19,288 copies of files git holds at `792b884f2` (the
seats' worktrees and the runtime copies their runs planted beside); 20,043 files inside
`build/` folders (the compilers, the cache, the archives and objects every run made);
168 binaries (a NUL byte); 5 files of 2 MiB or more; 17 `.git` entries; the blind
sessions' `homes/` and `tmps/`; this collector's own `readback/` and `tmp/`.

**Already gone before the walk: `272-critic2`**, the critic's second-pass worktree
with its `build/c2`, where its re-runs of the vetoes, of defects 3241 and 3242 on both
machines and of the ffi-pragmatist's condition 2 stood (`critic-reports.md` §§ 1, 2,
4b, 4c). At 12:02, `ls .claude/worktrees/272-critic2` answered *No such file or
directory* and `git worktree list` no longer listed it; the sweep's stamp then read
11:16, so the sweep (`.claude/hooks/sweep.py`) is the likely remover, an inference not
checked against its log. What survives of those runs is the critic's report, which
quotes each command and its answer, the first pass's scratch above, and the two defect
issues, 3241 and 3242, whose bodies describe each reproduction and its outcome on both machines
(`gh issue view`, read between 14:08 and 14:11).

The seats' detached worktrees, `.claude/worktrees/272-{compiler-engineer,
ffi-pragmatist,spec-warden,blind}`, and `272-critic-scratch` are the author's to remove
once this sitting is committed.
