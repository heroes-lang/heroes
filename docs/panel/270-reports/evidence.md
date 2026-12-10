# Panel 270: the evidence kept (2026-12-10, about 00:50)

`evidence.tar.xz` (1,065,708 bytes, 2,975 files) holds every text file under 2 MiB of
the folders the reports cite, paths relative to `.claude/worktrees/`:

- `toolchain-open-scratch`, the coordinator's: the measurements behind the briefs
  (`measure/`, `r-run/`, `c-tls/`, `g-index/`, `w-windows/`, `k-blind/`, `prov/`), the
  timed runs of 2026-12-10 (`timed/prep.sh`, `timed/run.sh`, `timed/timed.log`, each
  run's output under `timed/out/`, `timed/rtt.txt`, `timed/rtt-reuse.txt`, and the
  `heroes.toml` each run wrote under `timed/apps/`), the critic's second pass's own
  re-runs (`critic2/`), the critic's prompt, the synthesis's draft and the three defect
  drafts (`drafts/`);
- `p270-compiler-engineer/build/p270-scratch`, the compiler-engineer's scripts, server,
  logs and section drafts;
- `toolchain-open-scratch/evidence/ce-prototype.patch`, the compiler-engineer's
  prototype of route (d), its copy's `git diff 52c9b9a06 -- compiler/` and its three new
  modules (`http_framing.hero`, `https_get.hero`, `tls_conn.hero`), since the copy
  itself is left out;
- `p270-ffi-pragmatist/ffi270`, the ffi-pragmatist's client (`hget.c`), its ABI check
  (`abi_check.py` and its outputs), its store probe, its route (e) probes, its server
  and its floor sweep's logs (`tmp/`);
- `p270-blind`, the blind runner and its inputs as prepared; it never ran (the synthesis's
  § The blind seat).

Chosen by `toolchain-open-scratch/evidence/collect.py` (in the archive, with its output
`collect.out`): a walk of those folders keeping a file only if it is under 2 MiB, holds
no NUL byte, decodes as UTF-8 and holds no private key's mark. Scanned for keys after
packing (`grep -rlE 'sk-ant-|ghp_|github_pat_|PRIVATE KEY'` over the extracted archive:
one file, `collect.py`, which names the marks), and read back by extracting the archive
and comparing every file with `cmp`: no difference.

**Left out**: every binary and object (2,797 files with a NUL byte), the 28 files of
2 MiB or more (compilers, emitted seeds, and `timed/server.log`, 2,933,454 bytes, whose
per-run connections and requests `timed/timed.log` carries), the four `.key` files and
two `key.pem` files, the private keys of the localhost test authorities the seats made,
the ffi-pragmatist's planted mutant of `hero_tls.c`, whose code names a key's mark, two
outputs that are not UTF-8 (`ffi270/loc-out/6` and `9`), the copies of Rebel's tracked files (the index copies `idx*`, the archives
extracted by the timed runs, every placed `heroes.packages/`), the copies of
`compiler/`, `runtime/` and `seed/` the worktrees hold, every `build/` and cache (zig's,
swift's module cache), and the blind runner's unused homes. The seats' detached
worktrees, `.claude/worktrees/p270-{compiler-engineer,ffi-pragmatist,spec-warden,blind}`,
and `toolchain-open-scratch` are the author's to remove once this sitting is committed;
the lane keeps the scratch until its defects are filed.
