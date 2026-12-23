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

## Added 2026-12-23, at 23:22: the transcripts of the blind reading

On the author's word of that day: `270-blind/transcripts/`, the 25 session transcripts of
the blind reading of feature 3233 (`preflight` and `r01` to `r24`, 4,529,631 bytes), which
stood in the blind area's `homes/` and nowhere else. `blind.md` beside this file scores
those sessions, and each one's `run.json` and `answer.md` stand in `blind-runs/<label>/`.
`evidence.tar.xz` is now 1,180,996 bytes and 3,000 files, sha256 `83ec7ffe1e09f003...`; the
2,975 it held are in it unchanged, appended to and not packed again.

- **What was replaced**: the blind area's path on the machine that ran the sessions, 809
  times, by `<area>`, the placeholder `runner/tools/plain.py` gives it. That path was the only
  place where a home folder or a login name stood. Nothing else differs: with the path put back
  each file equals its original byte for byte.
- **What was renamed**: `homes/<label>/.claude/projects/<folder>/<session>.jsonl` is
  `transcripts/<label>.jsonl`, because the CLI names that folder by the same path. The session's
  id stands inside each file and in its `run.json`.
- **The scan, before packing**, over the 25: no API key, token, private key, signed token or
  authorization header, no value of the project's own key file, no email address, no name of the
  author's, and none of the identifiers the account files beside them hold, the 48 `signature`
  blocks of the API decoded too. `session-owner`'s `accountUuid` holds the name of the variable
  the key came in and no account.
- **Left out**: all else under `homes/` and `tmps/`, the account files the panel skill keeps
  out of every sitting's evidence (its 3c, 2026-12-22). That rule leaves the transcripts out
  too; the author's word here is for these 25 alone.
- **Read back** by extracting the archive: 3,000 files; the 2,975 against the archive as it stood
  (`diff -rq`), none differing; the 25 against what went in, none differing.
