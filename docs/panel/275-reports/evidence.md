# Panel 275: the evidence kept (2026-12-22, packed between 08:17 and 08:28, repacked between 08:43 and 08:46 without the blind sessions' homes)

The hours are `date` before and after: `date` read 08:17:59 before the last walk and 08:28:07 after the first read-back; 08:43:19 before the repack and 08:45:48 after its read-back and its scans (`build/p275-synth/repack/pack.py`, below).

`evidence.tar.xz` (4,481,100 bytes, 107,230 files, 201,670,046 bytes unpacked, sha256 `7ec96371ccf4a146...`) holds
every text file under 2 MiB of the folders the reports cite, paths relative to `.claude/worktrees/`:

- `275-compiler-engineer/.seat` (31,952 files): the census, one output and exit per file of `git ls-files '*.hero'`
  for the trunk (`trunk/`), the first prototype (`proto/`) and the third (`proto3/`), 10,615 each, with their logs;
  the cases `cases/` (`s01` to `s42`) and `ext/` (`d1c`, `h`); the splices `p1.json` to `p8.json` with `splice.py`,
  `sub.py` and the logs `p1.log` to `p3.log`; the counting scripts (`analyze.py`, `sites.py`, `lines.py`, `items.py`,
  `log.py`, `p9.py`, `p10.py`, `census1.sh`) and their outputs (`sites-*.txt`, `sites3-*.txt`, `analysis-p2.txt`,
  `analysis-p3.txt`, `elive-sites.txt`, `acq.txt`, `ten.txt`); the report's entries and sections as drafted (`log1.md`
  to `log4.md`, `sec*.md`) and the stage logs;
- `275-build-affine/.scratch` (42,710 files): the census by file of the trunk and of the prototype (`census/trunk/`,
  `census/proto/`, with `verdicts.tsv`, `other-moved.tsv`, `summary-all.txt` and the by-line, compact and move
  summaries for `rebel/examples` and `rebel/library`), the FFI cases `ffi-h/` and each one's output and exit on both
  sides (`ffi-trunk-*`, `ffi-proto-*`), the shapes `eq/`, `shapes/`, `blind/`, the scripts (`analyse.py`,
  `analyse.sh`, `byline.py`, `compact.py`, `movesites.py`, `readings.py`, `census_one.sh`, `summarise.sh`), the file
  lists (`files-*.txt`, `examples-sites.txt`) and the stage and prototype logs;
- `275-ffi-pragmatist/p275` (166 files): `h/`, the Heroes cases with their headers, `run.sh` and every build, check
  and run output under `out/`; `c/`, the C programs (`*.c`) and `cc.sh`; `verdict.md`,
  `report_before_second_sitting.md`, `report_update.py` and the stage logs;
- `275-spec-warden/build/warden` (166 files) and `build/measure-refresh` (10 files): the specification's variants
  (`spec-*.md`, `spec-pristine.md` the tree's own), their diffs (`*.diff`), every `--offline` and `--refresh` count
  with its errors (`offline-*.txt`, `refresh-*`), `variants.py`, `price.sh`, `probes.sh`, the probe programs `t/`
  (`d1` to `d5`, `d1c` to `d1h`, `p1`, `ref`, each `main.hero` beside its header, `build.log` and `out.txt`), the
  suite and stage logs and the report's drafts; `measure-refresh/`, the request bodies and answers a `heroes measure
  --refresh` call leaves there, the files' times 10:38 on 2026-12-21;
- `275-adopted/.scratch` (28,756 files): Part A, each build's new modules (`a1/` to `a7/`, `a5b/`, `a6b/`, `a7b/`,
  `a5.first/`, `a6.first/`) and logs, the cases `cases/` (`blind/`, `critic/`, `d1c/`, `d1h/`, `extra/`, `ffi/`) and
  their outputs `out/a1` to `out/a7` with each `table.txt`, the census (`census/trunk/`, `census/a5-stopped/`, the
  TSVs, the `*.final.lines.txt` and `*.final.refused.txt`, `run.log`) and its scripts (`census_*.py`, `census_*.sh`,
  `cases.sh`, `linecount.py`), the rewrites (`rewrites/`, the originals beside them, `out/`, `run2.sh`),
  `checker.base.hero`, the self-checks (`self-check-*.txt`, `self-a5/check-a5.txt`) and the stage logs;
- `275-w/.scratch` (231 files): Part W, the cases of defect 3356 (`d3356/d1c`, `d1h`), the FFI cases `ffi/` with each
  `.check`, the million-later-ends runs (`million/`, `million-*.out`, `.err`), the growth runs (`growth/`,
  `results.txt`), the real programs' rounds (`real/`, `guarded.sh`, `rounds.sh`, the `run-shell*.sh` scripts and their
  logs), the suites' outputs (`suites/`), the files brought from a scratchpad (`from-scratchpad/`), `acq.txt`, and the
  build and stage logs `b1` to `b3`, `stage1` to `stage5`;
- `275-critic` (26 files): pass 1's programs, `cases/` (copies of six of the tree's cases, each `.hero`, `.h` and
  `.expected`), `task1/` (`counter.h`, `v1.hero`, `v2.hero`), `task2/` (`cell.h`, `eq.hero`, `eq2.hero`, `main.hero`)
  and `thr/t.hero`;
- `275-blind` (2,775 files): every session's folder `s/<label>/` as it read it (97 folders: `brief.md`, `task.md`,
  `spec.md`, `counter.h` in 49 and `cell.h` with `main.hero` in 48, `.gitignore`, and each folder's own empty `.git/`,
  1,746 files of git's stock with no object), `out/<label>/` (`answer.md`, `run.err`, `run.json`, `run.pid` for 97,
  the runner's record of each interruption, `run-interrupted-at-*.json`, and the preflight's three `cli-tmp-*.txt`),
  `scoring/<label>/` (task 1's programs as the scorer extracted them, 48 folders), `interrupted/` (the two sessions
  set aside, each with its `out/`); no session's home, every one left out at the repack (below);
- `rattle-ideas-scratch` (410 files): `decision-275.md`, the decision's draft; `noexc/`, the sources `noexc.c` and
  `ab.c`; `score/`, the scorer's scripts, outputs and working copies (`w1/`, `w1fix/`, `ref-w2/`, `t2-blind/`,
  `t2-judge/`, `t2-out/`), of which `275-reports/score/` holds a part;
- `panel-275/build/p275-synth` (27 files): this walk (`walk.py`) and six diffs standing for copies left out:
  `275-compiler-engineer-against-tree.diff` (7 tracked files changed, 5 new `compiler/check/` modules),
  `275-build-affine-against-tree.diff` (1 changed, 2 new), `275-adopted-against-tree.diff` (1 changed, 4 new; a5, the
  build the synthesis adopts), `275-w-against-tree.diff` (`compiler/check/consuming.hero` and
  `runtime/parts/alloc.c`), each `git -C <worktree> diff be08d4de6 -- compiler runtime spec seed` with its untracked
  files there as new; `275-adopted-self-a6-a7-against-a5.diff`, Part A's self-check copies of a6's and a7's compiler
  against a5's (one module each); and `275-w-counted-runtime-against-tree.diff`, Part W's `counted` runtime against
  the tree's (`parts/alloc.c`). The ffi-pragmatist's and the spec-warden's worktrees do not differ from `be08d4de6`
  under those four folders; the spec-warden's variants stand in its `*.diff` files. `repack/` (8 files): the
  repack's tools, `pack.py`, `scan_ids.py`, `values.py` and `recount.py`, the homes' manifest `homes-left-out.tsv`,
  and what the scans found before packing, `scan-before.out`, `hits-before.txt` (the 312 paths, no content) and
  `values.out`; what they found on the packed archive is quoted below. `from-scratchpad/` (13 files): what the walk
  and the synthesis's helpers wrote into a session's scratchpad, outside the repository's root, moved in between
  the `date` readings 08:38:56 and 08:43:19: the scripts that applied the synthesis's amendments (`answers.py`,
  `codelines.py`, `g7.py`, `preds.py`), two drafts (`resolution.md`, `priorart-A.txt`), the walk's first printout
  (`walk1.log`), three of the seven stat lists it read (`275-blind.st`, `275-ffi-pragmatist.st`,
  `275-spec-warden.st`) and three lists of the tree's files (`base-files.txt`, `tree-files.txt`,
  `tree-sorted.txt`).

The walk keeps a file only if it is under 2 MiB, is not a binary by its first bytes (Mach-O, `ar`, ELF, Python
bytecode), holds no NUL byte and decodes as UTF-8; its list, `panel-275/build/p275-synth/evidence-list.txt`, and its
printout, `evidence-walk.out`, are the two files of the walk not inside the archive. Of the files kept, 2,819 over 64
bytes equal a file of the tree at `be08d4de6` by blob: 2,754 census outputs equal to a golden's `.expected`
(build-affine's `census/trunk/` 928 and `census/proto/` 898, Part A's `census/trunk/` 928), 7 run outputs equal to
one, the 25 blind sessions' `spec.md` that are the tree's own (the preflight's and 24 sessions'), and 33 single
files a seat worked beside (the critic's 15 case files, the 9 originals of Part A's rewrites in `rewrites/tests/`,
6 case files and headers of the FFI cases, `checker.base.hero`, `spec-pristine.md`, `million/noread.h`); 28,230
more, of 64 bytes or fewer, are mostly empty files and exit codes. Scanned for keys before packing (`grep -l -E 'sk-ant-|ghp_|github_pat_|gho_|AKIA[0-9A-Z]{16}|-----BEGIN'`:
0 files; a second pass for `ANTHROPIC_API_KEY=`, `x-api-key`, `Bearer`, `PRIVATE KEY` and
`CLAUDE_CODE_MESSAGING_TOKEN=`, again with `-i`, named three files: `275-spec-warden/build/warden/price.sh`, whose
line 8 ends a `grep` pattern at the `=` and reads the key at run time from a `.env` file outside the archive, no value
after it; `275-spec-warden/build/warden/report-body.md` and `rattle-ideas-scratch/score/crash-dumps.md`, empty after
the `=`), and read back by extracting the archive into `panel-275/build/evidence-check/` and comparing every file
with `cmp`: `tar -tJf` lists 108,014 paths, the list's own; 108,014 compared, 0 differing. That was the first
pack, which held the homes and was never committed; **the archive here is the repack**, its list the walk's
without the homes' 805 files and with `repack/` and `from-scratchpad/`, read back by `pack.py` into
`panel-275/build/evidence-check3/`: `tar -tJf` lists 107,230 paths, equal as a set to its list; 107,230 compared
byte for byte, 0 differing. Scanned on the extracted files after the repack: `repack/scan_ids.py`, every line
counted and no value printed, finds no JWS (`eyJ` twice, dot-separated) and no `sk-ant-` but in its own source
and its own first output, which name the patterns, and none of the private strings it was handed at run time;
`repack/values.py`, which collects every value of an `accountUuid`, `machineID`, `userID`, `identity`, `aud`,
`sub` and `ws` the homes hold (203 distinct) and looks for each in every file, finds none but the transcripts'
`accountUuid`, which is the literal `ANTHROPIC_API_KEY` (below), in three files naming that variable,
`275-spec-warden/build/warden/price.sh`, `report-body.md` and `rattle-ideas-scratch/score/crash-dumps.md`.
`repack/recount.py` reads the counts this note gives of the kept files, 2,819 and 28,230, unchanged by the repack.
`275-reports/score/t2-joined.tsv` is the scratch's `score/t2-joined.tsv` with each of its 49 line ends,
`\r\n`, written `\n`, the `unseen` suite refusing U+000D in a document; the archive holds it as it was written.

**Left out, by the walk's rule**: 238 binaries (237 compiled programs: Part A's 85, the ffi-pragmatist's 43,
Part W's 29, the spec-warden's 14, the critic's 11, the compiler-engineer's 3 under `.seat/bin/`, `noexc/`'s 2, the
scorer's 50; and one Python bytecode file under `score/__pycache__/`), no file that does not decode, and 13 files
of 2 MiB or more: the compiler-engineer's compilers `.seat/heroes-trunk` (30,811,896 bytes), `heroes-proto`
(31,031,240) and `heroes-proto3` (31,050,280); Part A's `.scratch/harness-bin` (10,439,576); Part W's programs
`bin/case-w-asan` (2,421,216), `bin/case-window-asan` (2,421,856), `bin/noread-w-asan` (2,419,560),
`bin/noread-window-asan` (2,420,200), `real/bin/shell-counted` (8,243,736), `real/bin/shell-window` (8,243,576)
and `real/bin/stream_rounds-counted` (5,166,200); and two of build-affine's text files,
`.scratch/census/reports.tsv` (76,168,882 bytes, 286,925 lines, one report of the census on each, beside its root)
and `.scratch/rebel-sites-partial.txt` (10,668,614 bytes, 45,808 lines).

**Left out as key material**: nothing; no file named as a key (`*.pem`, `*.key`, `*.p12`, `*.state`, `id_*`,
`keys/`) stands in the folders walked, and the scan above found none among the files kept.

**Left out as copies**, each measured by path and blob against the tree at `be08d4de6` by the walk: Part A's
`.scratch/base/` (28,779 files, 455,590,426 bytes, all equal to the tree), its `self-a5/`, `self-a6/` and
`self-a7/` `compiler/` (1,073 files each, 1,068 equal, one changed and four new: a5's is the worktree's own,
the diffs above stand for the three); Part W's `.scratch/before/` (the tree's runtime, 208 files, all equal) and
`.scratch/counted/` (207 equal, `parts/alloc.c` changed); the critic's `mroot/` (121 files), `spec/` (1) and
`tree/` (`examples/` and `rebel/`, 4,175 files), all equal to the tree; every worktree's own tree and its stage
compilers at its root, which the walk does not enter; and every compiler cache, the 75 `build/` folders holding
the compiler's `.gitignore` inside the folders walked (23,240 files, 754,337,408 bytes) and each worktree's own
`build/`. **Left out by the brief's scope**: `275-blind/tmps/` (no file), and the files of `rattle-ideas-scratch/` no
report cites.

**Left out as account-side files, at the repack: every blind session's home**, `275-blind/homes/<label>/` and
`275-blind/interrupted/<x>/homes/`, 902 files: 99 `.claude.json`, 115 backups of it, 99 transcripts, 99
plugin-store files, and 98 each of `policy-limits.json`, its `.signature.json` and `.stamp.json`,
`remote-settings.json` and its `.synced-at`; each listed with its bytes and sha256 in `repack/homes-left-out.tsv`,
inside the archive. The first pack held 805 of them, every one but the `.claude.json` files the walk did not
enter, and the two of `interrupted/` it did. Measured on the homes by `repack/values.py`, no value printed: each
`policy-limits.json.signature.json` holds a JWS whose payload names an `aud`, a `sub` and a `ws`, and each stamp an
`identity`, one value of each across the 98 homes that hold them: the organisation and workspace of the API key
the sessions ran on, which the TOOLCHAIN session found equal to no field of the claude.ai login's account (its
message, not run here). The transcripts' 220 `accountUuid` fields hold the literal `ANTHROPIC_API_KEY`, the
variable's name, and `machineID` and `userID` take 99 values each, one a home, none equal to this machine's own
configuration's. Sittings 270, 272 and 273 archived no home and no transcript (`tar -tJf` of each: 0 `/homes/`
paths, 0 `.jsonl`), and this archive does as they did. What the transcripts were read for stands in the tree:
the runner's scan of all 97, its last line in `275-briefs/blind/runner/run.log`, which the synthesis quotes. The
homes stay in `.claude/worktrees/275-blind/` with the rest of that folder, the author's to remove.

**Already gone, or never inside the root**: `275-critic2/`, where the critic's second pass copied its programs and
compilers, is gone (the synthesis, row G12; `ls .claude/worktrees/` names no such folder). The historian had no
shell (row G12), and `ls .claude/worktrees/` names no `275-historian/`.

The read-backs' extractions, `panel-275/build/evidence-check/` and `evidence-check3/`, go with the lane's
worktree; `evidence-check2/` is the first repack's, its archive replaced before any commit because its
`repack/scan_ids.py` carried, as a pattern, a string that is now handed at run time. The seats' and builders' copies, `.claude/worktrees/275-compiler-engineer/`, `275-build-affine/`,
`275-ffi-pragmatist/`, `275-spec-warden/`, `275-adopted/`, `275-w/`, `275-blind/`, with `275-critic/`, are the
author's to remove once this sitting is committed; the ffi-pragmatist's `p275/h/alias_borrows_ends.hero` is owed a
place under `tests/golden/run/` at the landing (the synthesis, row G12), and stands in this archive meanwhile.
