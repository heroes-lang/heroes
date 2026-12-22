# Panel 274: the evidence kept (2026-12-21, packed between 07:25 and 07:27)

The two hours are `date` before and after: `date` read 07:25:32 before the last walk and 07:27:25 after the read-back.

`evidence.tar.xz` (1,972,968 bytes, 1,341 files, 23,382,853 bytes unpacked, sha256 `d8d94a750c3ffe7d...`) holds
every text file under 2 MiB of the folders the reports cite, paths relative to `.claude/worktrees/`:

- `274-compiler-engineer/p274` (38 files) and `274-compiler-engineer/build/p274-ce` (20 files): the LMS verifier in
  Heroes with its SP 800-208 vectors' driver (`lms/`), route (a)'s C (`c/strong.c`, `c/strong2.c`, `c/rate.c`) with
  the 4,318 digests both ways (`c/c-out.txt`, `c/py-out.txt`), the test programs `hello/`, `papp/`, `tapp/` and the
  strict-`versions` index `tidx/`, the stage logs, the timing scripts (`tools/`) and their outputs (`rates*.txt`,
  `recheck-*.txt`, `proto-*.txt`);
- `274-ffi-pragmatist/build/p274-ffi` (247 files) and the copy's `build/` top files (10): `q5/sums.c` and its
  runs, `q6/` (the system's cryptography), `q7/` (the key as a constant), `q8/` (the zlib probes `p1` to `p13`, the
  package `zw` and its index, the cross-target runs), `q9/` (the LMS signers in C and in Heroes, the PKCS#11
  signer), `hello/`, the stage logs and the four harness capture files it moved into `harness-task-logs/`;
- `274-spec-warden/build/p274-warden` (18 files), `build/measure-refresh` (10 files) and the copy's `build/` top
  files (5): the priced variants A to E, the refresh script and every `--refresh` output;
- `274-build-log/p274log` (28 files) and `274-build-log/build` (42 files): the tree, the fingerprint, the note,
  the head, the kept head, the door and their tests, the Python references (`py/`), the fingerprint trees under
  `fp/`, every driver's output and the mutation script with its output;
- `274-build-mldsa/build/mldsa` (37 files) and the copy's `build/` top files (5): `src/` (`keccak.hero`,
  `mldsa.hero`, `prehash.hero`, `main.hero`), the flattened cases `cases87.txt`, `count/`, `tools/`, `gen/`, the
  OpenSSL controls `ossl/` and `ossl63/` but their two binary `mu` files, the stage logs;
- `274-build-publish/build/{p1,p2,p3}` (216 files) and the copy's `build/` top files (9): `p1/` (the loopback
  server, its request logs, the curl wrapper, the three indexes and the apps v0.7.0 ran in), `p2/` (the six
  consumers' sources, `xt.py`, `xt-rebel/` and the counts of the 48 modules compiled), `p3/` (`head.hero`,
  `enclave.swift`, the shim and doors, `verify_head.c`, `lms_bench.c`, `dbg.c` and the runs' indexes and logs but
  their keys), `commands.md` and the stage logs;
- `274-critic-scratch` (55 files): the probes `k2a/`, `zapp/`, `apphead/`, `app/`, `papp/`, `r2-hash/`, `r-xt/`,
  the indexes `idx/`, `idx2/`, `idxA/`;
- `274-llm-ergonomist` (576 files): the blind area, every session's folder `s/<label>/` as it read it
  (`brief.md`, `task.md`, `spec.md`, 33 with the preflight) and every session's home with its transcript
  (`homes/<label>/.claude/`), which `run.log`'s scan read clean on all 33;
- `panel-274/build/p274-scratch` (22 files): the coordinator's files of the briefs' writing, moved there at about
  01:05 (`README-coordinator.md`);
- `panel-274/build/p274-synth` (4 files): this walk (`walk.py`) and three diffs standing for copies left out:
  `ce-proto-against-tree.diff`, the compiler-engineer's prototype compiler against the tree at `6ba5b3d4f` (one
  file differs, `runtime/parts/sha256.c`); `ffi-rt-a-against-tree.diff`, the ffi-pragmatist's runtime with route
  (a) against the tree's (`hero_compiler.h`, `runtime.c`, and the new `parts/sums.c` whole); and
  `build-log-mutants.diff`, the ten mutated modules of build-log's `mut-head/`, `mut-fp/` and `mut-tree/` against
  `p274log/`.

The walk keeps a file only if it is under 2 MiB, holds no NUL byte and decodes as UTF-8; its list,
`panel-274/build/p274-synth/evidence-list.txt`, and its printout, `evidence-walk.out`, are the two files of the
walk not inside the archive, and `tar -tJf` lists 1,341 paths, the list's own once one name's Unicode form is set
aside (`fp/made/odd/été.hero`, a non-ASCII name build-log made on purpose, printed in another normal form by
`tar`). Scanned for keys before packing (`grep -l -E 'sk-ant-|ghp_|github_pat_|gho_|AKIA[0-9A-Z]{16}|-----BEGIN'`:
0 files; a second pass for `ANTHROPIC_API_KEY=`, `x-api-key`, `Bearer` and `PRIVATE KEY` named one file,
`p274-scratch/blind-section.md`, whose line is the placeholder `ANTHROPIC_API_KEY=<key>`), and read back by
extracting the archive into `panel-274/build/evidence-check/` and comparing every file with `cmp`: 1,341
compared, 0 differing.

**Left out, by the walk's rule**: 119 binaries (the stage compilers, the drivers, the signers, `.o` and `.a`
files, the enclave's dylib), 2 files that do not decode (`ossl/mu.bin`, `ossl/mu-flipped.bin`), and 10 files of
2 MiB or more: the stage compilers `heroes0`, `heroes2`, `heroes3` (build-log), `heroes-1`, `heroes-2`,
`heroes-3` (build-publish), the critic's `heroes`, `rt-a/heroes-seed-a`, the binaries `rc` and `head`, and
build-log's `tree_cases.txt` (42,521,061 bytes, the 36,886 lines of cases `py/ref_tree.py` writes again from
its seeds).

**Left out as key material, whatever their bytes**: every `keys/` folder of build-publish's signer runs (the LMS
private key and state, the ML-DSA-87 software key's 32-byte seed, which its report calls a prototype's, and the
Secure Enclave's 2,817-byte blob only that enclave opens), its `p1/tls/` (the throwaway CA's and leaf's private
keys, certificates and request), and four LMS state files named by the walk: `q9/lms.state`,
`q9/hero-signer/lms.state.hex` (ffi-pragmatist), `p3/bench-h10/lms.state`, `p3/bench-h15/lms.state`
(build-publish). None of these keys signs anything outside the seats' copies.

**Left out as copies**: every copy of the repository or of a package (the compiler-engineer's `proto/`, 401 MB,
and `adds/`, the trees four `heroes add rebel` runs placed, 431 MB; the ffi-pragmatist's `rt-a/` runtime; the
copies of Rebel's index `ridx/` and `rapp/`; build-publish's `v070/`, the tag's tree; every `heroes.packages/`;
build-log's `mut-*` folders, each a copy of `p274log/` with one module changed), the three diffs above standing
for the first, the third and the last; and every build scratch folder (`build/`, `tu-*`, `pointee-*`,
`runtime-frozen-*`, `openings/` and the other cache folders the compiler writes). **Left out as a third party's
text**: the pages and sources the seats downloaded, each named by its report (build-publish's five vendor pages
`p3/web/`, build-log's C2SP texts and Go's `key.go` `build/ref-dl/`, the NIST vectors `mldsa/vec/` and the
compiler-engineer's `vec/`, `hash-sigs`' `192` branch, zlib 1.3.1's headers, the ffi-pragmatist's `dl/`).

**Already gone, or never inside the root**: the historian's folder `274-historian/` holds no file (`ls | wc -l`
prints 0): its pages were read by WebFetch, and the two NIST PDFs it fetched were saved by the harness under its
own store outside the repository's root (`~/.claude/projects/.../tool-results/`), which this archive does not
reach. Two of build-log's three tree mutants survive only as the binaries `mut-tree/m2` and `m3`, the folder's
`tree.hero` holding the third. The harness's capture files of build-publish's background commands stand in the
harness's own task folder under `/private/tmp/claude-501/`, where that lane left them; every result they carry
is also logged under its copy's `build/`, which is kept. The 064 prototype and its logs were gone before the
sitting (`00-shared.md` § 5).

The seats' and builders' copies, `.claude/worktrees/274-compiler-engineer/`, `274-ffi-pragmatist/`,
`274-spec-warden/`, `274-build-log/`, `274-build-mldsa/`, `274-build-publish/`, `274-llm-ergonomist/`, with
`274-critic-scratch/` and `274-historian/`, are the author's to remove once this sitting is committed.

## Repacked 2026-12-22 without the blind seat's home and temporary folders (the author's answer *8a*)

`evidence.tar.xz` was repacked on 2026-12-22 (`date` read 14:13:08 before the run) without the 306 files the
`claude` CLI wrote into the blind seat's session folders `274-llm-ergonomist/homes/<label>/` (305) and
`274-llm-ergonomist/tmps/<label>/` (1). **They are the CLI's account files, not evidence of the sitting**, and
they should never have been packed: the walk above took them because it read `274-llm-ergonomist` by `git
ls-files --others`, which lists a session's home as it lists its answer. **The earlier archive stays in the
history at `a9d92bdd2`, public on GitHub, by the author's choice *8a*: the history is not rewritten.**

**Removed, 306 files, 14,368,909 bytes**, from the 33 sessions' folders, `preflight` and `r01` to `r32`:

- 33 `.claude.json` and 45 of their backups, `.claude/backups/.claude.json.backup.<n>`: all 78 hold the CLI's
  `machineID`, and the 33 and 12 of the backups its `userID`;
- 32 `.claude/policy-limits.json`, 32 `.claude/policy-limits.json.signature.json`, each a JWS whose claims
  `sub`, `ws` and `plan` hold one subject, one workspace and one plan, the same in all 32, and 32
  `.claude/policy-limits.json.stamp.json`, each naming one `identity`, the same in all 32 (every session but
  the preflight);
- 32 `.claude/remote-settings.json` and 32 `.claude/remote-settings.json.synced-at` (every session but the
  preflight);
- 33 `.claude/plugins/store/cc-plugin-agents-md_builtin-<id>.json` and 1 `.claude/telemetry/1p_failed_events.<id>.json`
  (`r14`);
- the 33 session transcripts, `.claude/projects/<folder>/<id>.jsonl`, whose scan's reading stands in
  `llm-ergonomist.md` § What `run.log` says (line 467 there: 33 read, no leak);
- 1 `tmps/r08/claude-501/cache-break-state-<id>.json`, the CLI's cache state.

**The archive now**: 1,460,020 bytes, 1,035 files, 9,013,944 bytes unpacked, sha256 `1f0a7b68a95bdc80...`;
`274-llm-ergonomist` keeps 270 of its 576 files, the sessions' folders `s/<label>/` (132), their outputs
`out/<label>/` (135: `answer.md`, `run.json`, `run.err`, `run.pid`, and the preflight's three listings of the
CLI's temporary folder), `inputs/` (2) and its `.gitignore`. Every kept member was copied as the earlier archive's own tar blocks, its header and its bytes, in
its order, and compressed with `xz` at preset 6 with a CRC64 check, which this archive's earlier version named
nowhere and which gives it back byte for byte from its own tar (measured: the same program, removing nothing,
writes the earlier file byte for byte). **Read back** by extracting it into an empty folder and comparing every
file with `cmp` against the earlier archive's extraction less the 306: 1,035 compared, 0 differing; and every
kept member's header fields, pax records, bytes and blocks against the earlier archive's: 0 differing.

**Scanned again**, before and after, with panel 253's pattern scan (`253-pack/scan.py` in
`docs/panel/253-reports/evidence.tar.xz`, run unchanged), printing a path, the pattern and a length, never a
value: one match over the 1,341 files and the same one over the 1,035, `p274-scratch/blind-section.md`'s
placeholder named above, a reference or template of 7 bytes. A second pass, for shapes that scan does not name
(a signed token, a token or key field, `oauthAccount`, any `-----BEGIN` block, an e-mail address, the
variable's name), found before the 32 signatures' JWS and 76 matches of the variable's name
`ANTHROPIC_API_KEY` in the transcripts, all removed, and after only the variable's name in `blind-section.md`
and two e-mail addresses in each of the three copies of `zlib.h`, on the line under its authors' names. The subject, workspace, identity and
user identifier the removed files carry stand in none of the 1,035 kept files.

**What this falsifies above**: *1,341 files, 23,382,853 bytes unpacked*, the sha256 `d8d94a750c3ffe7d...`, *576
files* for `274-llm-ergonomist` and *every session's home with its transcript* describe the archive at
`a9d92bdd2`. Two reports cite a transcript the archive no longer holds and read it there:
`briefs-repairs.md` (`homes/preflight/.claude/projects/.../ca2819c8-....jsonl`) and `critic-reports.md`'s
R15 (`homes/<label>/.claude/projects/*/*.jsonl`).
