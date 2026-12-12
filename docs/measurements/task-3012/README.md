# Task 3012's witnesses, and the runner that runs them

Task 3012 (https://github.com/heroes-lang/heroes/issues/3012) owes the
stale-range witnesses of steps 261a to 261d on the machines and compilers
where they were not run. This folder holds the programs, the C libraries
they link and the runner. `.github/workflows/owed-runs.yml` runs them in its
`stale-ranges` job, task `3012`, which is dispatched by hand and never on a
push. The job runs on `ubuntu-26.04` (x86-64) and on `ubuntu-26.04-arm`
(AArch64).

The job reads only this folder and the tree's compiler and runtime. It
copies the folder into the runner's temporary directory, so every output
lands in that copy and never in the tree.

## The runner

`run-items.sh <compiler>` is run from this folder (or from a copy of it). It
runs items 1, 3, 5 and 7 and item 6's clang control. Each program is built by
`<compiler>` at the four builds, `-O0`, `-O2`, `--sanitize -O0` and
`--sanitize -O2`, and each run is bounded at 120 s.

`item1/run1.sh <compiler>` does the work for items 1, 5 and 6. Run from an
item's folder, it builds the C library `lib$LIB.a` apart with `$CC` (default
`clang`) and `$LIBFLAGS` (default `-O2 -fomit-frame-pointer`). It then builds
and runs every program that `names.txt` lists. `$OUT` (default `out/`) names
the folder that receives the outputs.

The workflow sets `HEROES_RUNTIME` to the tree's `runtime/`, as the lane did
on this Mac.

## The items

- **Item 1, no frame record on either side** (`item1/`). There are five
  programs, one for each of the five `run/fixedbugs-*-where-a-helper-abandoned-*`
  cases as they stood on 2026-12-11. In each, the case's carving helper and
  coroutine body are moved into `nf3012.c`, which `run1.sh` builds apart with
  `-O2 -fomit-frame-pointer`. The case's own helper stays in its header,
  unused. Each program is held to its case's `.expected`.
- **Item 3, an ABA** (`item3/`). The same helper is called twice from one
  call site at one depth. The second call writes the helper's record again
  with the same words and never writes over the block's top. The program is
  held to its `.expected`.
- **Item 5, a false record** (`item5/`). Four programs point the frame
  register at a word pair shaped as a frame record, as `makecontext` is
  called from a helper that keeps no record. The pair sits above the block
  (programs 0 and 1) or inside it (2 and 3), and it is left as written
  (0 and 2) or changed while the coroutine lives (1 and 3). Each program
  runs a callback 200 calls deep inside the coroutine, then one 20,000 deep,
  past the coroutine's 256 KiB. Its library `nf5.c` is built at `-O2`, and
  again at `-O0` (the lines prefixed `lib-O0`).
- **Item 6, gcc's frame layout**. Item 1's library is built with its frame
  records kept, by clang in `run-items.sh` (the lines prefixed `records-kept`).
  In the workflow it is also built by gcc at `-O2` and `-O0` (the lines
  prefixed `gcc-O2` and `gcc-O0`). On AArch64, gcc puts a frame record at the
  bottom of a frame, so the record lies below a block carved as a local.
- **Item 7, an abandoned coroutine's block reused by C's own switch**
  (`item7/`). In each round a coroutine on a fresh 256 KiB `malloc`'d block is
  abandoned and its block freed. C then makes a new coroutine on a block of
  the same size, often at the same address, and runs it to its end. A control
  run comes first: the new coroutine alone, with no coroutine abandoned
  before it.
- **Item 4, the records believed, is not here.** It counted, per range carved
  from a thread's own stack, whether the runtime kept a frame record above
  the range. Its patch looked for the call
  `hero_stack_anchor_find((uintptr_t)__builtin_frame_address(0), ...)` in
  `runtime/parts/sigentries.c`. That call occurs once at 47900707a, 0c82021be
  and 2e95222be, and zero times at f6566efee and later. Defect 3259's commit
  f6566efeeff2b03fb7bbcc0b0daa150eeb7ef9e6 removed the record together with
  the climb that found it. The unwinder walk meant to vouch for a record
  agreed 0 times in 116 walks on this Mac and 108 in Linux arm64. So no range
  keeps a record, and there is nothing to count. On the round's runtime at
  11:38 on 2026-12-12, the patch's own assert refused to apply: *the anchor
  search moved*.
- **Item 2, Darwin x86-64**, was closed on 2026-12-07 by the author's answer
  *4c*: Darwin is arm64 alone.

## How to read the artifact

The artifact holds one folder for each leg. `items.txt` holds one verdict
line per program and build:

- `right <build> exit <code> <name>`: the stdout equals the case's lines;
  where the case expects a stop, the first `panic:` line of stderr names that
  stop, and otherwise the exit is 0.
- `WRONG-STDOUT`, `WRONG-PANIC`, `EXIT-<code>` and `BUILD-FAILED` each say
  which of those held not.
- `READ <build> exit <code> <name> | <stdout> | <stderr's first 300 bytes>`
  is a program with no `.expected`, items 5 and 7. It is read against what
  the program's header says it does:
  - **Item 5**: the callback 200 deep prints 200. The one 20,000 deep then
    stops at the coroutine's bound, `panic: stack exhausted`, or
    AddressSanitizer's `stack-overflow` under `--sanitize`, and never returns
    20000.
  - **Item 7**: each mode's `right` equals its rounds. The blocks a mode
    leaves live per round are no more than the control's, which counts what
    the new coroutine's own run leaves live (`hero_runtime_live`).

Each run's stdout, stderr and build output stand under the item's `out*/`
folder, as `<name>.<build>.stdout`, `.stderr` and `.build.txt`.

The job ends green whatever the programs say: it takes a reading, not a
verdict. A line that is not `right`, or a `READ` line that shows a run past
its bound, is a `blocking` defect naming task 3012, by the task's own rule.
