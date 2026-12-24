# Panel 278: the evidence kept (2026-12-24, 18:57)

`evidence.tar.xz` (164,812 bytes, 1,831 files, 1,335,701 bytes unpacked, sha256 `dd395e03bd26637b8dc4bce3cbf0d9ff...`)
holds the text files under 2 MiB of the folders the reports cite, paths relative to `.claude/worktrees/`:

- `278-compiler-engineer/build` (489 files, 603,143 bytes): the programs and their outputs (`p/`, with 3434's packages in
  `p/t34/` and hash-sigs' callback in `p/hss/`), the net's named cases (`net/`, `net-b/`), the logs of the two stages
  (`log/`), the census of callbacks (`census/`), the two counts of `non_exhaustive` (`clong.txt`, `cty.txt`) and four patches;
- `278-critic` (347 files, 179,138 bytes): the programs of the critique of the briefs (`a` to `e`, `k`, `m`) and of the
  critique of the reports (`r2/`);
- `278-ffi-pragmatist/build` (706 files, 258,044 bytes): the programs `ffi/p1` to `ffi/p11`, what each printed on macOS and
  Linux (`out-mac`, `out-mac-O0`, `out-mac-san`, `out-linux`), the scripts, and the Windows script `kit/run-win.sh`, unrun;
- `dt-panels/build/278-text` (124 files, 189,925 bytes), the writer's: the outputs behind `text-runs/`, the reader's programs
  as built (`n5/`, `n5-formatted/`), the prices of the text (`tok/`);
- `00-shared` (161 files, 58,483 bytes), the programs of `278-briefs/00-shared.md` § 3, from `dt-sitting-277/build/277`: `b1` is
  3344's, `b2` and `shim` 3345's, `b3` and `b6` 3346's, `b4` 3347's, `b5` the other positions, `b7` the two programs as printed;
  `h` starts the compiler; `tok/` holds the drafts § 3 prices. The files are dated from 23:09 on 2026-12-23 to 00:00 on the
  24th, so § 3's later runs are not among them: the handles of 3345's second table stand as the critic ran them, in
  `278-critic/a`;
- `evidence` (4 files, 46,968 bytes): `collect.py`, `stage.py` and `pack.py`, which made the archive, and `left-out.txt`, a line
  for each file or folder left out and its reason, the compiler's caches aside.

**How it was chosen**: `collect.py` walks the five folders and keeps a file if it is under 2 MiB, holds no NUL byte, decodes as
UTF-8, holds no private key's header, and is none of the copies below. The two worktrees' own trees were read with
`git status --porcelain --ignored`: the ffi-pragmatist's changes no tracked file, and the compiler-engineer's changes are
`compiler-engineer-route.patch` beside this file, which applied to `b0e2c43de` gives its `compiler/` and its 30 files back
byte for byte.

**Kept as a patch and not as copies**, each checked by applying it and comparing, but `emitc.patch`, which is a `diff` to read:

- `278-compiler-engineer/build/compiler-built-1.patch`, the sources of the first version's compiler, `build/stage-a`;
  `clong.patch` and `cty.patch`, the two copies the `non_exhaustive` were counted on. All three against `b0e2c43de`.
- `278-compiler-engineer/build/emitc.patch`: the emitted C of 495 programs under the two compilers was 2,970 files. By
  `log/emitcmp.txt` 493 are the same and 2 differ: one is this patch, the other is refused by the base, and its message is kept.
- `spec-variants.patch` in five folders: 50 variants of the specification the prices were taken on, each a `diff` under its
  own file name. The writer's 21 are against `145d4c30a`, the critic's 8, the
  ffi-pragmatist's 8 and the 13 of `00-shared` against `b0e2c43de`.

**What was replaced**: the repository's path on the machine that ran this by `<repo>`, and what was left of the home folder's by
`<home>`, 184 times in 50 files. A script that holds one does not run until it is put back. Nothing else was changed.

**The scans**, over the files as packed: the login name, the author's name and the machine's name, in any case, 0 lines;
`sk-ant-|ghp_|gho_|github_pat_|PRIVATE KEY|CLAUDE_CODE_`, one line, `evidence/collect.py`'s own pattern.

**Read back**: extracted into an empty folder, 1,831 files, the same names, none differing byte for byte. Every header of the tar
says owner 0, group 0 and no name.

**Left out**:

- 328 binaries (programs, objects, archives) and 8 files of 2 MiB or more: four compilers, the compiler's emitted C and its `.gz`,
  the Windows kit's archive, and `census/ast.json`, clang's tree of the system headers (22,539,468 bytes), whose reading is
  `census/canon.txt` and `types.txt`.
- The compiler's caches: 7,911 folders and 952 files, by name, every `build/` beside a program among them.
- 54 files git tracks: 53 are hash-sigs' vendored sources in `ffi/p3/`, one is the compiler's `emit/mangle.hero`, as
  `census/emit/mangle.real`. The unchanged specification, three times. `r2/tokroot`: `r2/tok` again, with the vendored tokenisers.
- Third-party files as downloaded or made from them: curl 8.21.0, zlib 1.3.1, one file of hash-sigs, curl's headers and import
  library for Windows.
- The Windows kit unpacked (`kit/pack`), equal to `p1` to `p11`, `kit/` and the runtime, but for one output, kept.
- 108 of the writer's files that already stand in this folder or in `278-briefs/`, most of them in `text-runs/programs.tar.xz`.

**Already gone when this was packed**: the spec-warden's copy, and with it `real.sh`, `price.py` and the generator of the 91
programs its report names; the evidence compiler of 00-shared § 4. **What goes with the worktree `dt-sitting-277`**: 00-shared
§ 4 says the programs of § 3 do, and they are here now; of them only what they built goes, binaries and the compiler's caches.

The seats' folders, `.claude/worktrees/278-{compiler-engineer,critic,ffi-pragmatist}`, are the author's to remove once this
sitting is committed.
