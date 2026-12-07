# Panel 268: the evidence kept (2026-12-07, about 17:50)

`evidence.tar.xz` (125,216 bytes, 1,119 files) holds every text file under 2 MiB of
the folders the reports cite, paths relative to `.claude/worktrees/`:

- `panel-268-compiler-engineer/probes` and `panel-268-compiler-engineer/tmp`, the
  compiler-engineer's programs (`q2a`, `q2b`, `q2c`, `q2e`, `q2f`, `q2tls`, `q3c`,
  `q8`, ...) and its censuses (`census_all.sh`, `wall_census.tsv`, `lib_census.tsv`);
- `panel-268-ffi-pragmatist/p268`, the ffi-pragmatist's programs (`final`, `q1own`,
  `q2a`, `q2b`, `q2c`, `q2r`, `q3`, `q6`, `q7`, `sq`, ...);
- `panel-268-critic/probes` and `panel-268-critic/census`, the critic's re-runs and
  its own probes (`k-ctor`, `k-putchar`, `k-sqrt`, `k-sqrt2`, `k-reduce`,
  `k-constcast`, `k-ident`, `k-samename`, `k-uncalled`, ...) and its census's
  scripts and results;
- `panel-268`, the coordinator's measurements for the briefs (`measures.txt`,
  `hdrs.txt`, `pkg-hdrs.txt`), the duplicate searches made before filing, and the
  nine defect drafts as filed (`defects/*.kept.md`) with what `file` printed.

Chosen by a walk of those folders keeping a file only if it is under 2 MiB, holds
no NUL byte and decodes as UTF-8 (the list, `panel-268/evidence-list2.txt`, is the
one file of the walk not inside the archive; `tar -tJf` lists the same 1,119 paths). Scanned for keys before packing (`grep -lE
'sk-ant-|ghp_|github_pat_'`: 0 files), and read back by extracting the archive and
comparing every file with `cmp`: no difference.

**Left out**: every compiler cache and build folder (`build/`, `tu-*`, `init-*`),
every binary, every unit of C a build wrote (`unit-*.c`), the copies of `runtime/`,
`compiler/` and `seed/` the worktrees hold, and the critic's 76 census build
folders, `panel-268-critic/census/b/` (`ls | wc -l`; the other 32 of its 108 root
builds being package roots only the compiler-engineer's list held, the critic's
finding 4) (90,943 text files, programs copied and the
units built from them; its scripts and its results, `census.txt` among them, are
kept). The seats' and the critic's detached worktrees,
`.claude/worktrees/panel-268-{compiler-engineer,ffi-pragmatist,critic}`, are the
author's to remove once this sitting is committed.
