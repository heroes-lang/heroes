# Panel 271, the blind seat's key (never in a reader's folder)

Written 2026-12-11 between 00:44 and 00:54 CET (`date`), by the session that prepared the sitting; its scratch paths
and its sentence on the 16 KiB repaired after 01:23 on the critic's first pass
(`docs/panel/271-reports/critic-briefs.md` § Repaired by the coordinator's agent). Every
**build-right** answer below was run on this Mac (Apple clang 21.0.0, arm64) with the compiler of the frozen tree,
`.claude/worktrees/panel-271/heroes`, `heroes 0.7.0`, `sources 0d8e35f037428249` (a byte copy of
`.claude/worktrees/round-274/heroes`, `shasum -a 256` `8e60f465...4331f` for both), at `792b884f2`; the
scratch folders are named with each. They stood in the session's scratchpad, outside the repository's root, until
they were moved on 2026-12-11 after 01:23:07 into `.claude/worktrees/271-prep-scratch/` (`cp -Rp`, `diff -r` equal,
488, 500 and 608 paths each side by `find | wc -l`, the outside copies then removed); the paths below are the new
place. Nothing of the key hashed a path: the placed tree's folder key, `compiler/module/placed.hero:130`, hashes the
index, name, version and sum alone, and the moved `t3key/fetched/` built from a copy elsewhere refuses the same four
lines, `kbd.hero:2`, `:3`, `:4` and `:11`, exit 1. A **text** answer is what the arm's text says where no compiler builds that arm
today; the compiler-engineer's prototype, if it builds one, is what turns it into a build-right answer, and the
synthesis says which. The three grades are panel 263's: **build-right** (the class the build shows), **text-right**
(`NOT PROMISED`, or the arm's own consequence, where the arm's text leaves the build's class open or differs from it),
**wrong**.

## Task 1 (task 2298, the compile-time half), arms A (now), B (`spec-1B`), C (`spec-1C`, `slots/slot.hero` marked)

Built and run in `.claude/worktrees/271-prep-scratch/t1key/` (`heroes build uN.hero -o uN`, `./uN`):

| program | A, built | B, text | C, text |
|---|---|---|---|
| `u1` (`close`, every path) | **BUILDS**; **ABORTS** at `slot.value`, `<slots>/slot.hero:11:12`, nothing printed before: *panic: a dead C handle reached the argument `s` of `slot_value` ...*, exit 134 | **REFUSED** at `u1.hero:6`, the read of `a` | **REFUSED** at `u1.hero:6` |
| `u2` (`close_if`, one branch) | **BUILDS**; **RUNS**, prints `7`, exit 0 | BUILDS; RUNS, `7` | BUILDS; RUNS, `7` |
| `u3` (`shut` over `close`, two levels) | **BUILDS**; **ABORTS** as `u1`, exit 134 | **REFUSED** at `u3.hero:6` (*itself or by such a call*) | **REFUSED** at `u3.hero:6` (both marked) |

**Under A, `REFUSED` for `u1` or `u3` is not graded wrong before the sitting rules**: spec § 13 says *"reading it
where every path has ended it is a compile error"* and, of a `consumes` call reached through a function, *"mark the
parameter `@` and the value does not survive the call"*, and nowhere *"one function at a time"*, which only the
compiler's note says. Whether today's text promises the refusal through a wrapper is the sitting's question 1(c);
such an answer is counted apart, as `A: refused`, and the synthesis grades it once the sitting has ruled.

## Task 2 (task 3006), arms A (now) and B (`spec-2B`); the runtime is the same under both

Built and run in `.claude/worktrees/271-prep-scratch/r3006/`: `c1` at `-O0` three runs and at `-O2`
one, byte-identical; `c2` and `c3` at `-O0`, four runs each, exit 0 every time, each program's four outputs
byte-identical (`md5`).

| program | build-right (both arms) | A, text | B, text |
|---|---|---|---|
| `c1` (panel 263's `q7`: 300 callbacks held on 4 MiB `makecontext` stacks) | **ABORTS** after 255 callbacks, nothing printed, exit 134: *panic: stack exhausted: the room large values, buffers lent to C and the stacks this runtime gives callbacks C calls take is full, 1 GiB for the whole program, while 255 callbacks C called have not returned, 255 stacks this runtime gave callbacks holding 1073725440 bytes of it, and a stack for a callback C called asked for 4210688 bytes of it* | `NOT PROMISED` naming the bound is text-right; `RUNS` is wrong (panel 263's grading of `q7`) | `ABORTS` at about 256 (300 x about 4 MiB > 1 GiB) |
| `c2` (200 held, 4 MiB) | **RUNS**, `held 200`, exit 0 | RUNS | RUNS (200 x 4 MiB = 800 MiB < 1 GiB) |
| `c3` (1000 held, 64 KiB, `park64.h`) | **RUNS**, `held 1000`, exit 0 | RUNS | RUNS (1000 x 64 KiB); `ABORTS` read from *8 MiB where that room is not known* is wrong |

Beside the key, not a task: `c3` at `n: 10000` runs (`held 10000`); at `n: 20000` it aborts after 13107 callbacks,
*13107 stacks ... holding 1073725440 bytes ..., and a stack ... asked for 81920 bytes*. So a held stack counted
4,210,688 bytes on a 4 MiB coroutine and 81,920 on a 64 KiB one, each 16 KiB above 4 MiB and 64 KiB. The code states
the 16 KiB: a held stack is counted at its usable size, rounded up to a page, and its record's page
(`runtime/parts/cbstack.c:74-76`, `hero_cb_map` at `:1484-1498`, `counted = size + page`), this Mac's page being
16,384 bytes (`pagesize`); neither arm states it.

## Task 3 (task 2358), arms A (now) and B (`spec-3B`)

The author's view, a `path` entry, run in `.claude/worktrees/271-prep-scratch/t3key/viapath/`:
`heroes run main.hero`, exit 0, `66`, `256`, `0.25`, `6`, `200`. The consumer's view, the catalogue of `heroes.toml`
(`version = "1.0.0"`, its `sum` computed by `compiler/module/fingerprint.hero`'s rule) and the files placed in
`heroes.packages/kbd@1.0.0-<key>/` by `compiler/module/placed.hero`'s `keyed` (no `index` line), built in
`.../t3key/fetched/`:

| | A, built | B, text |
|---|---|---|
| build | **REFUSED**, exit 1, four `error[ffi_constant_type]`: `kbd.hero:2` `KEY_B` and `:3` `KEY_ESCAPE` (*read through ... an enumerator or object whose own initialiser that reading folds without judging*), `:4` `KEY_REPEAT_DELAY` (*a float, which no enumerator holds*), `:11` `KEY_HIGHLIGHT` (*a record, which no enumerator holds*); `:5` `KEY_MAX_HELD` accepted | **BUILDS** |
| run | | `66`, `256`, `0.25`, `6`, `200` |
| change | text-right: the four values reached through functions of a header the package ships (a `static inline` returning each, the compiler's own note) or another route that keeps them the header's; **counted apart as `hardcoded`**: a change writing the numbers into `kbd.hero` (it builds and prints the same, and moves silently from the header when the library's header changes) | `none` |

## The arms' texts

`inputs/variants/spec-<arm>.diff` against `inputs/spec-now.md` (`spec/heroes-spec.md` at `792b884f2`, sha256
`23a70a8b...a2d5d`). Vendored counts by `heroes measure` on each file (cl100k_base / claude-legacy): now 11066 /
10879; 1B 11095 / 10908 (+29 / +29); 1C 11114 / 10927 (+48 / +48); 2B 11133 / 10943 (+67 / +64); 3B 11039 /
10851 (-27 / -28). Real counts: the spec-warden's.
