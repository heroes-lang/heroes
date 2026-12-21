# Panel 273: the evidence kept (2026-12-20, packed at 23:42)

`evidence.tar.xz` (3,106,264 bytes, 1,360 files, sha256 `dbf7efba3d28c52b...`) holds every text file under 2 MiB
of the folders the reports cite, paths relative to `.claude/worktrees/`:

- `273-compiler-engineer/build/p273-ce` (418 files): the compiler-engineer's shapes and scripts under `rv/` (the
  review's `c-nocfi` and its neighbours, and its own `s-stale`, `j-jump`, `t-spawn`, `cb-nest`, `co-one`, `co-two`,
  `e-null-nocfi`, the Darwin `m-nocfi-*` and `m-strip-two`), every run's output (`arm64/shapes-*.txt`,
  `amd64/shapes-control-and-c.txt`, `mac-shapes-tree.txt`, `mac-shapes-c.txt`), the gates' count lines
  (`{mac,arm64,amd64}/gates/`), the build logs, the instruction counts (`insn/`), route (a)'s `route-a/apply.py`, the
  case as built (`case/`), the three patches and `route-c-wip.patch`;
- `273-ffi-pragmatist/build/p273-ffi` (376 files): its shapes (`shapes/`, `review/`), `stale/stale.c` with its
  results, `tls/` (the binding and its disassemblies), `price/` (callgrind), the control and route runs
  (`{arm64,amd64}/*.txt`), the harness and watchdog runs (`*/route-harness/`, `*/route2-harness/`,
  `arm64/route-watchdog/`, `arm64/route2-watchdog/`, `mac-harness/`, `mac-v2/`), and its scripts;
- `panel-273/build/p273-prep` (549 files): the briefs' preparer's copies of the review of `619479345`
  (`review-r3321/`) and of lane r-3321's report (`fix-r3321/`), defect 3324 as read (`issue-3324.json`,
  `issue-3324-coordinator.md`), `emission-counts.txt`, `numbers.txt` and the compiler's `build.log`;
- `panel-273/build/p273-synth` (2 files): the walk that chose these files (`walk.py`) and
  `rt-ad-against-rt-tree.diff`, the compiler-engineer's debug runtime as a diff against the tree's runtime, since that
  runtime's readings (`co-two`'s `sp`, `lo`, `hi`, `rec`) are quoted in its report and kept in no file;
- `panel-273/build/drafts` (5 files) and `panel-273/build/{draft,file}-*.out` (10 files): the four defect drafts and
  the decision draft as filed (`*.kept.md`, copied before `file` removed each draft), with what `draft` printed and what
  `file` answered (defects 3327 to 3330, decision 3331).

The walk keeps a file only if it is under 2 MiB, holds no NUL byte and decodes as UTF-8; its list,
`panel-273/build/p273-synth/evidence-list.txt`, is the one file of the walk not inside the archive, and `tar -tJf`
lists the same 1,360 paths. Scanned for keys before packing (`grep -l -E
'sk-ant-|ghp_|github_pat_|gho_|AKIA[0-9A-Z]{16}'`: 0 files), and read back by extracting the archive into
`panel-273/build/evidence-check/` and comparing every file with `cmp`: 1,360 compared, 0 differing.

**Left out**: every binary and every file of 2 MiB or more (the compiler's own C, `self-tree.c`, `self-c.c` and
`self-a.c`, 45 MB each, whose `cmp` and counts the compiler-engineer's § 5.2 and § 6 report); every copy of the
repository or of a part of it (`tree-a/`, 1.0 GB; `tree-4ff91abde.tar`, `tree-a.tar`, `tree-c.tar`; `patchbase/`;
the six runtime copies `rt-tree`, `rt-a`, `rt-ad`, `rt-b1`, `rt-b2`, `rt-c`, which the three patches and the diff above
describe); every build scratch folder (`tmp/`, 163 MB of the review's `build.sh` scratch, `build/`, `tu-*`, `init-*`);
the stopped blind seat's files (`panel-273/build/p273-prep/stopped-blind/`), which belong to no report of this
sitting; and this synthesis' own progress notes (`panel-273/build/synthesis-progress.md`), which changed while the
archive was made. The seats' worktrees, `.claude/worktrees/273-compiler-engineer/` (route (c) applied and uncommitted)
and `.claude/worktrees/273-ffi-pragmatist/`, and the four containers `273-compiler-engineer-{arm64,amd64}` and
`273-ffi-pragmatist-{arm64,amd64}` (all four `Exited (137)` by `docker ps -a` at about 23:17), with
`273-llm-ergonomist-arm64` of the stopped blind seat, are the author's to remove once this sitting is committed.
