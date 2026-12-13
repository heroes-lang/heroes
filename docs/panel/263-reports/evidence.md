# Panel 263's evidence: the programs the sitting ran

Every folder of the sitting that holds a `.hero` program is kept whole in `evidence.tar.xz` beside this file,
its path inside the archive the one the briefs and reports cite, so a citation reads the same once unpacked:
`tar -xJf docs/panel/263-reports/evidence.tar.xz` from the repository's root. They are archived rather than
tracked because a program a seat wrote to fail is no program the tree's checks should judge.

- archive: 49512 bytes, sha256 `527594bb1e55492439d5982edb26c17af83f2a6d695363dbe5bc6789fcb394c7`
- left out of the archive, since they are rebuilt from the sources it keeps: every `build/` folder and 0
  further build outputs and binaries (`.o`, `.a`, Mach-O and ELF files)

| folder | files |
|---|---|
| `docs/panel/263-briefs/reproducer` | 11 |
| `docs/panel/263-reports/programs/compiler-engineer/cost` | 10 |
| `docs/panel/263-reports/programs/compiler-engineer/proto-cc` | 3 |
| `docs/panel/263-reports/programs/compiler-engineer/proto-d` | 2 |
| `docs/panel/263-reports/programs/compiler-engineer/proto-eq` | 1 |
| `docs/panel/263-reports/programs/compiler-engineer/proto-helper` | 2 |
| `docs/panel/263-reports/programs/compiler-engineer/proto-stop` | 2 |
| `docs/panel/263-reports/programs/critic` | 40 |
| `docs/panel/263-reports/programs/ffi-pragmatist` | 23 |

## The completeness critic's fourth reading, 2026-11-28 (added by the coordinator at 17:20)

The fourth reading (`critic-land.md` beside this file) wrote its programs in a folder `p/` of its scratch; that folder
is kept whole in `evidence-fourth.tar.xz` beside this file, its path inside the archive
`docs/panel/263-reports/programs/critic/fourth/p/`, so `bin/`, `spec/`, `out/`, `o/` and `ox/`, tracked as text in
`programs/critic/fourth/`, and the programs read side by side once it is unpacked:
`tar -xJf docs/panel/263-reports/evidence-fourth.tar.xz` from the repository's root.

- archive: 13472 bytes, sha256 `89ddfc9503463f75e040ddd66deeab5c4f40c6ea49a20c1981fd9cc5f420c711`, 58 files
- no build output was in the folder (every file read as text by `file -b`)

## The completeness critic's fifth reading, 2026-11-28, rewritten 2026-11-29 (added by the coordinator at 02:46)

The fifth reading's scratch was removed by the sweep hook before it was copied (`critic-win.md`'s head says so); the critic
rewrote the report and the sources it still held from its own context (`programs/critic/fifth/README.md` says which are
word for word, which rebuilt by the rule that made them, and which are lost). The folder holding its `.hero` programs,
`p/`, is kept whole in `evidence-fifth.tar.xz` beside this file, its path inside the archive
`docs/panel/263-reports/programs/critic/fifth/p/`; `README.md`, `g/`, `out/` and `bin/` are tracked as text in
`programs/critic/fifth/`. Unpack: `tar -xJf docs/panel/263-reports/evidence-fifth.tar.xz` from the repository's root.

- archive: 2564 bytes, sha256 `59acc4ddabf1b790d04f5c84c3134c055ddcf7d7af6066c749cb2682838815b2`, 8 files
  (`xe`, `hmc`, `hjc`, `csy`, each a `.hero` and its header)

## Task 3015's alternations, written again 2026-12-11 (added by lane c-ci of round 274)

Lane r29measure's `alt`, `altd`, `alta` and `altu` (`r29-runs.md`'s item 1) were lost with that lane's scratch, so
task 3015's items 1 and 2 are run on programs written again from `r29-runs.md:26-28` and the critic's `alt.hero` and
`co.h` (`evidence-fourth.tar.xz`, `programs/critic/fourth/p/alt/`): `alt.hero` the critic's alternation of integers
as it was, the other three R26's kept shapes, `D2`, `A16` and `U8`, each crossing by value each way and C counting
every wrong answer; `alt.h` their C, the coroutine's 256 KiB stack and the 256 KiB below it a file mapped shared,
since defect 3178 refuses the critic's `raise` and `abort` defined in a header of the program's own; and
`canary_read.c`, which reads that file after the process has ended. They are kept whole in `evidence-3015.tar.xz`
beside this file, its path inside the archive `docs/panel/263-reports/programs/task-3015/`, and run by
`.github/workflows/owed-runs.yml`'s `alternations` job, which holds the archive to the digest below:
`tar -xJf docs/panel/263-reports/evidence-3015.tar.xz` from the repository's root.

- archive: 4112 bytes, sha256 `038ddb430b820a7590c85c71516cba7508a29c3ea6c2bfda0cb57d69d4df8d61`, task 3015
- 6 files, every one read as text by `file -b`: `alt.h`, `alt.hero`, `alta.hero`, `altd.hero`, `altu.hero`,
  `canary_read.c`

## Task 3016's alternations on a Windows fibre, 2026-12-11 (added by lane w-box of round 274)

Task 3016's item 1, R26's reading on Windows x64, on programs written for it: `wr26.hero` and its C `wr26.h`,
written by `gen.py` (`wr26.hero` then put through `heroes fmt`), alternate C and the program's callback `n` levels
deep on a fibre `CreateFiberEx` makes, 64 KiB committed and 256 KiB reserved, one shape per Windows x64 class of
argument: records of 1 to 8, 12, 16, 24 and 32 bytes crossing by value each way, and six parameters, integers and
doubles mixed; C counts every wrong value, and the 256 KiB below the fibre's reservation are a view of a file mapped
there, read after the process has ended by `wr26_read.c`. `fp.c` is the probe that showed each new fibre placed
directly above the last, which `wr26.h`'s placing answers. `r26.sh` built the program four ways with the lane's
stage 3 at `d766717fd` and ran it on the box, each shape's deepest bisected in [1, 20000] and then one, two and
fifty past it read; `r26-box.txt` is its output. `wcatch.c` is the debugger that named where the
`--sanitize -O2` runs ended, and `wcatch-runs.txt` two of its runs. Kept whole in `evidence-3016.tar.xz` beside
this file, its path inside the archive `docs/panel/263-reports/programs/task-3016/`:
`tar -xJf docs/panel/263-reports/evidence-3016.tar.xz` from the repository's root.

- archive: 14964 bytes, sha256 `7cfd8eb4df9e71dc2ec7b84b47df4172819f6cf3dc31576125b85b9eb840dfd0`, task 3016
- 9 files, every one read as text by `file -b`: `fp.c`, `gen.py`, `r26-box.txt`, `r26.sh`, `wcatch-runs.txt`,
  `wcatch.c`, `wr26.h`, `wr26.hero`, `wr26_read.c`
