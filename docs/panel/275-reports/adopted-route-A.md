# Panel 275, the build of route A as its text states it (Part A)

Builder, no seat, no verdict (`275-briefs/adopted-route.md`, Part A). Written as I go. Started at 17:01 on
2026-12-21 (`date` read `Mon Dec 21 17:01:41 CET 2026`), in my copy `.claude/worktrees/275-adopted`,
detached at `be08d4de6` (`git log --oneline -1`), `git status --short` empty. The text built is
`275-reports/spec-warden-A.diff`, `shasum -a 256` read `033e83bf...9eae9` at 17:02, the same bytes as
`275-briefs/blind/runner/arms/A.diff`.

At 17:02 `uptime` read load `48.95 44.52 43.41` and `sysctl -n vm.swapusage` `total = 3072.00M used =
2186.50M`: the swap's total is 3,072M today, not the 2,048M 00-shared § 6 names, and `used` stands above
its 1,500M line. One build at a time, as the brief asks; nothing here is timed (`latency unrun`).

## The judge

Written by the second agent at 01:56 on 2026-12-22 (`date`), at the coordinator's request (G3).

- **The binary that judges arm A of the blind reading**:
  `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/275-adopted/heroes-a7`. `--version` prints
  `heroes 0.7.0` and `sources 41f13c6b494c2fa0`. Built by `./heroes-3 build compiler/main.hero -o
  heroes-a7` from 01:49:16 to 01:52:46 (`wrote heroes-a7`, exit 0), its four modules kept as
  `.scratch/a7b/` in my copy.
- **What it implements**: arm A's text by its letter (`A.diff`, sha256 `033e83bf...9eae9`), section 3.3's
  item 3 included. It differs from `heroes-a5`, the rule built with the ffi-pragmatist's conditions, in
  one place only: a value built as the argument of a parameter marked `lent` moves what it holds (the
  letter), where `heroes-a5` lends it (condition (2c)). Of every named case the two binaries differ on
  `x14` and `x18` alone (`diff` of the two tables, 01:55).
- **Its route-A codes, the only two that count for arm A**: `handle_copied` (*"this <binds it to a new
  name / puts it in a list or a map / builds it into a value / ...>, which moves `x`, and `x` is read
  again at line N: a handle, or a value holding one, is never copied (spec section 3)"*), told at the copy;
  and `lent_handle_escapes` (what a function was lent, or bound or built from it, returned, stored in a
  place rooted at an `@` parameter, handed to a `consumes` or `transfers` position, or sent to another
  thread), told where it leaves. Every other code it prints is the trunk's: in the census of
  `heroes-a5`, whose modules differ from this one's in the one branch above, no file's other codes moved
  (section 7).
- **What it leaves to the run, as the text does**: an alias C makes, laundering through an `@` argument
  (`x06`), threads and mailboxes, and an ended element of a `[T]` read through its index: defect 3356's
  `d1c` and `d1h` check 0 under it, since its tree, `be08d4de6`, does not carry that defect's repair
  (`db643008d`, in another lane), not because the text leaves them open.

| reference | what the text says, by reading | `heroes-a7 check --brief` | run (`heroes-a7 build`, binary under `timeout 20`) |
|---|---|---|---|
| `r1` (right) | accepted: `total`'s `for c in cs` binds from a list it was lent, and only hands `c` on to C; `counters.slice(from: 1, to: 3)` is a value built as the argument of `total`'s `cs`, a parameter with neither mark, so it lends `counters` (section 0 item 7's reading; read instead as *a built-in that hands an element on*, it is refused at 19:21, `counters` read at 20) | exit 0, nothing printed | `60`, `52`, exit 0 |
| `w1` (wrong) | accepted: its bug is no copy, a list handed to `total` at 19 after line 18 ended its first element; the text leaves it to the run | exit 0, nothing printed | `60`, then `panic: a C handle reached the argument c of counter_next at an address a call marked consumes or transfers ended ...`, `at main.hero:11:21, in main.total`, exit 134 |
| `w2` (wrong) | refused at 19: `[first, second, third]` builds the three into a value, which moves them, and 21, 23 and 24 read them | exit 1: three `handle_copied`, 19:17, 19:24, 19:32, each *"this puts it in a list or a map, which moves `first` (`second`, `third`), and ... is read again at line 21 (23, 24)"* | not built |

## 0. Findings on the briefs and on the text

1. **The swap's total** is 3,072M at 17:02 and 4,096M from 17:14, not 00-shared section 6's 2,048M; `used`
   stood between 2,186M and 3,088M all along, above its 1,500M line. I went on, one build at a time.
2. **The A text names no variant.** *"a record, an array, a map or a `T?` holding one"*: a case of a
   program's `variant` holding a handle is none of the four. My build treats it as a record (`x16`
   refused): stricter than written.
3. **Laundering through `@`** (`x06`): `take(@x)`, whose body moves the handle out and writes `x @
   nullptr`, copies the handle with no sentence of the text broken, and the stale copy is left to the run.
   The text's hole, not my build's; accepted at check by every binary of mine.
4. **Condition (2c) is unmet by the letter**: a value built as the argument of a parameter marked `lent`
   moves what it holds (`x14`, `x18`). Built both ways, a4 the letter, a5 the condition (section 3.4).
5. **`sort` over handles is refused today**, `unordered_element`, whatever route lands (`x12`).
6. **A run-time index**: the text does not say whether `pool[k]` on the next turn of a loop is *"the place
   it left"*. My build reads two indices only the run knows as possibly one place (`x19` refused), so a
   list is shrunk by a `for` loop that moves it whole (`x19b`, accepted).
7. **`slice` as an argument**: *"a value built as one lending what it holds"* read to include a value a
   built-in builds as the argument; `r1` turns on this one reading (section 3.2's last paragraph).

## 1. The compiler, stages 1 to 3

- Stage 1: `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-1`, started 17:02, exit 0 at 17:02:52
  (`date` in its log, `.scratch/stage1.log` in my copy).
- Stage 2: `./heroes-1 build compiler/main.hero -o heroes-2`, `wrote heroes-2`, exit 0 at 17:09:25.
- Stage 3: `./heroes-2 build compiler/main.hero -o heroes-3`, started 17:09:52 (swap `used = 2829.94M` of a
  `total = 4096.00M`: the swap grew while I read), `wrote heroes-3`, exit 0 at 17:13:38.
  **`./heroes-3 --version` read `heroes 0.7.0` / `sources 7054be7c6f54261f`**, the key the brief asks, before
  any file under `compiler/` was touched. `heroes-3` is my unedited baseline for every comparison below; a
  copy of it is `./heroes`, the compiler the write hook judges my files with.

## 2. The builder's detector, copied and rebuilt (`heroes-a1`)

- Copied at 17:14 from `.claude/worktrees/275-build-affine` (nothing written there):
  `compiler/check/handle_copies.hero` (sha256 `80ee685e...`) and `compiler/check/handle_copies_walk.hero`
  (`9a0c102d...`), the same bytes on both sides (`shasum -a 256`), and its change to `compiler/checker.hero`
  (`git -C .claude/worktrees/275-build-affine diff -- compiler/checker.hero`, 5 added lines: one `use`, one
  call after `moved.not_read_after_its_end`), applied with `git apply`.
- `./heroes-3 build compiler/main.hero -o heroes-a1`, started 17:14:35 (load `7.36`, swap `used =
  2789.94M`), `wrote heroes-a1`, exit 0 at 17:18:28. **`./heroes-a1 --version` read `sources
  7ce2dd8f34116d35`, the key the builder's report § 1 gives for its prototype 2**: the same sources.
- **The builder's § 3, reproduced** (`bash .scratch/cases.sh ./heroes-a1 a1`, check only, 17:20; outputs
  `.scratch/out/a1/` in my copy): the four `limit-a-copy-*` cases exit 1, each one `handle_copy_move` at the
  builder's line and column (`23:12`, `26:12`, `21:12`, `26:12`); the critic's `eq.hero` at `9:12`; `r1` at
  `10:14` loop (move), `17:21` argument (strict), `19:21` receiver (move); all ten run goldens exit 1, with the
  builder's mix of codes (e.g. `dead-address-copy-inside-a-fallible-value` one move and two strict); the two
  counted-object goldens exit 0; `sdl_mesh.hero` one move at `29:37` and eight strict arguments at 35 (2), 47
  (3), 48 (3); and of the ffi-pragmatist's 36 programs every count the builder's § 8 table gives. Nothing
  of § 3 or § 8 failed to reproduce.

**The census's base.** A census started at 17:17 on my worktree was stopped after 1,374 files and its
outputs removed: it read `compiler/`, whose `checker.hero` I had already edited, so its trunk side was not
judging the base's files. Every census below runs from `.scratch/base/`, a copy of the tracked tree at
`be08d4de6` (`git archive --format=tar be08d4de6 | tar -x`, 481,443,840 bytes), both sides on the same
bytes; my compiler's own sources are judged apart, in § 5. The trunk side, `./heroes-3`, `xargs -P 3`, started
17:19.

## 3. The rule of the text, item by item

### 3.1 Items 1 and 4: a refusal at `check`, one code, the place named, threads and mailboxes out (`heroes-a2`)

What changed from the detector (`.scratch/a2/` in my copy): the walk now remembers, for each place a copy
moved, the FIRST read of it afterwards on any path (`Walk.again`, a line and whether it is a read by the
caller through an `@` parameter on the way out). `said()` tells one code, **`handle_copied`**, and only
where the moved place is read again; a copy never read again is legal under the text and is no longer
told. Its message names both ends: *"this <argument / binding / field of a value / return / loop variable /
receiver / ...>, which moves `x`, and `x` is read again at line N: a handle, or a value holding one, is
never copied (spec section 3)"*; for an `@` parameter, *"its caller reads it back when this function
returns"*. One note gives the fixes as `guess`. **Item 4** is in the same code: only kind 1 (a handle a
group declares, `reaches.reaches_handle`) is told; kinds 2 and 3, threads and mailboxes, are walked and
never reported. The builder's `handle_copy_strict` (a copy out of a lent parameter) is not told in a2: the
lend is item 2's.

`./heroes-3 build compiler/main.hero -o heroes-a2`, `wrote heroes-a2`, exit 0 at 17:22:51; `--version`
`sources 0b6635f702a3bd4d`. `bash .scratch/cases.sh ./heroes-a2 a2` at 17:25 (check only; the table is
`.scratch/out/a2/table.txt`):

- the four `limit-a-copy-*` cases, the ten run goldens, the critic's `eq` and `eq2`: exit 1, `handle_copied`
  each (once each but `r1`-shaped ones); the fifth limit case (C's alias, no copy) and the two counted
  goldens: exit 0;
- `r1` two (`10:14` loop, `19:21` receiver), `w1` one, `w2` four, `task2` one; `d1c` and `d1h` 0;
- ffi: refused `alias_callback`, `counted_status` (2), `list_bare_today` (3), `list_today` (4),
  `ossl_two_holders`, `sdl_binding`, `sdl_mesh`, `sdl_mesh_array` (2), `sdl_mesh_inline`, `wrapped_limit`;
  `sdl_mesh_array_inline` adds its trunk codes (`ffi_type`, `lent_shape`); `alias_callback_ends`,
  `_ends_at` and `sdl_mesh_array_inline_at` keep their trunk codes only; every other ffi program 0;
- my own cases: `x15_thread_copy` (a thread copied and joined twice through the copy) moved from
  `thread_copy_move` under a1 to 0: item 4.

### 3.2 Item 2: the text's lend (`heroes-a3`)

Three new modules beside the walk (`.scratch/a3/` in my copy): `handle_copies_state.hero` (the walk's
state, now with the paths lent and the escapes), `handle_copies_lends.hero` (whether a value is lent: a
place rooted at a parameter with neither mark or on a path lent, a construction, a variant case, an array
or a map holding a lent value, a built-in that hands a lent argument on, `?`, an `if`/`match` tail; a
call's result never is), and the walk, rewritten for the lend. What it does, sentence by sentence of the
text:

- *"An argument to a parameter with neither mark is LENT for the call instead"*: such an argument is a read
  (a function of the program, of C, or a function value called); one to a `lent` parameter too.
- *"a value built as one lending what it holds"*: a construction, a variant case, an array, a map or
  `ok(...)` written AS such an argument lends its parts instead of moving them. **Built as the argument of
  a parameter marked `lent` it moves them, by the letter** (the A text names *"a parameter with neither
  mark"*): the ffi-pragmatist's condition (2c), unmet, and `x14`, `x18` show it.
- *"what a function was lent, and what it binds or builds from it, is lent too"*: a parameter with neither
  mark is lent; a local bound from a lent value is lent; a value built from a lent value is lent (the
  copy is no move: what is lent stays the caller's); a `for` loop over a lent list lends its variable; a
  `match` payload of a lent scrutinee is lent; an `@` argument of a lent place stays lent after the call.
- *"handed on"*: an argument, an `@` argument included (condition (2b): `x17`, `sdl_mesh_array`, accepted).
- *"never returned"*: a lent value at a `return` (or a function's tail) is **`lent_handle_escapes`**.
- *"kept past the call"*: a lent value stored into a place rooted at an `@` parameter, which the caller
  reads back, is `lent_handle_escapes`; stored into a local, it lends that path.
- *"or ended"*: a lent value handed to a `consumes` or `transfers` position, where it is not the parameter
  itself (that one is `consumed_borrowed_handle` on the trunk already), is `lent_handle_escapes`; so is
  `send` of one to another thread.
- The two places the detector refused more than the text (builder § 7) are closed: a value built as an
  argument (`x01`: a1 refused, a3 accepts) and a copy out of what was lent (`x02`, the `for` over a lent
  list of `r1`, `w1` and `w2` at `10:14`: a3 accepts each).

`heroes-a3`: two parameter names of my walk shadowed declarations (`place`, `bound`), refused by `heroes-3
check compiler/main.hero` and renamed; then `wrote heroes-a3`, exit 0 at 17:33:41, `sources
37bca9c5564d2eeb`. Cases at 17:36 (`.scratch/out/a3/table.txt`), against a2:

- unchanged: the four limit cases, the ten run goldens, `eq`, `eq2`, `task2` refused; the counted goldens,
  the fifth limit case, `d1c`, `d1h` at 0;
- `r1`: one refusal left, `19:21`, `counters.slice(...)` read as *a built-in that hands an element on*
  (`counters` read at 20); `w1`: **0** (its bug is no copy, the builder's reading of the text too); `w2`:
  three, the list literal at 19 (`first`, `second`, `third` read again at 21, 23, 24);
- ffi: `sdl_mesh` and `sdl_mesh_array` (built from a lent mesh and handed on, `@` or not) moved to 0;
  `list_today` and `list_bare_today` now `lent_handle_escapes` (a list built from a lent list and returned)
  besides their moves; `alias_callback`, `counted_status` (2), `ossl_two_holders`, `sdl_binding`,
  `wrapped_limit` keep their moves;
- mine: `x01`, `x02` 0; `x03` (lent returned), `x04` (lent kept in an `@` parameter), `x05` (lent ended
  through a local) each one `lent_handle_escapes`; `x06` (a handle laundered through an `@` argument that
  writes `nullptr` back) 0, the text's own hole, below; `x14`, `x18` (a value built at a `lent` parameter)
  refused by the letter; `x17` (an array built from a lent record, handed to C through `@`) 0.

**And `r1`'s 19:21 was the one case whose reading I changed after a3.** The text says a value built as
an argument lends what it holds, and `total(cs: counters.slice(from: 1, to: 3))` is a value a built-in
builds AS the argument. So in a4 a built-in whose answer is itself an argument lent (`slice`, `push`,
`sort`, `filter`, `find`, `must`, `default`, `ok`, `fold`'s start) lends what it hands on rather than moving
it. The builder's reading left `r1` open on exactly this point (*"accepted if a `slice` receiver is a
read"*); mine is that the argument's lend is what the text says *instead*.

---

*Taken over by a second agent at 00:59 on 2026-12-22 (`date` read `Tue Dec 22 00:59:30 CET 2026`), the first
having stopped at an API limit at about 17:41. Everything above is the first agent's and stands unless a
run below says otherwise. `heroes-a4` existed and ran (`--version`: `sources 4a687ce64a3e8a01`); its four
modules under `compiler/check/` were byte for byte `.scratch/a4/`, written at 17:37:13 and the binary at
17:44:35, so it was trusted as built. The first agent had also written, unbuilt, `.scratch/a5/` (condition
(2c)) and `.scratch/a6/` (the scoped route of G6); both are kept as `.scratch/a5.first/` and
`.scratch/a6.first/`, and the binaries below are built from them with the repairs section 3.3 names.*

*Stopped from 01:24 to 01:31 by the coordinator: the disk was full (`df -h` read 118Mi available on
`/System/Volumes/Data` at 01:26). My build of `heroes-a5` started at 01:21:41 had failed on its own at
01:23:00, `clang was not started ... the operating system's own reason is 28`; nothing of mine ran
between 01:25 and 01:32. From 01:32 every build and census batch is started only after `df -m
/System/Volumes/Data` reads 15,000 MiB or more available, and a census writes one TSV line per file
(the coordinator's rule of 01:31).*

### 3.3 Item 3: the built-ins written in Heroes, `repeat`, `sort`, generic bodies (`heroes-a5`)

`heroes-a4`'s cases, run by me at 01:00 (`bash .scratch/cases.sh ./heroes-a4 a4`, check only), showed the
first agent had already reached two of the five: **generic bodies** of the program (`x07`, a `first<T>`
returning `xs[0]` called with `[Cell]`: `lent_handle_escapes` at the call, *"this call gives `T` the type
`Cell` ... `first`'s body lets `xs[0]`, which it was lent, leave it (returned)"*), and **`sort`** (`x12`,
`handle_copied` at the receiver beside today's `unordered_element`). It had NOT reached `find`, `filter`
or `fold`'s start: `x08` and `x09` read exit 0 and `x11` was refused only for its helper's `return acc`.
The cause, read in the walk: a call of a built-in written in Heroes resolves to its declaration in the
library (`r.uses` answers `.top`), so it reached `named()`, which lends every argument, and never the
walk's `builtin()`, which judges a built-in by its name.

What I changed, all in `compiler/check/handle_copies_walk.hero` and `handle_copies_lends.hero`:

1. **`hands_on(name)`**: a call whose declaration is in the Heroes library (`source.is_library`) and is
   named `filter`, `find` or `fold` is judged by `builtin()`: `filter` and `find` move their list (the
   answer holds its elements), `fold` its start. `map`, `any` and `all` hand an element only to their
   function, an argument lent, and stay lends. A dotted call now passes on whether it is itself an
   argument lent (`lend`), so `total(cs.filter(f))` lends the list (`x27`).
2. **A repair of the lend** (defect of a3 to the first `a5`, found by my first census of `heroes-a5`,
   stopped at 3,230 files): `lent_value` called a place lent whenever it was rooted at a parameter with
   neither mark, whatever its type, so a record built from a `str` parameter and a FRESH handle was read
   as *built from what was lent* and refused when returned. The compiler itself was refused for it,
   `compiler/fetch/staging.hero:271`, `return ok(Ledger(program: program, ..., lock: s.lock, ...))`,
   `program` being a `str`, and so were twelve roots of `compiler/` and most of the library's
   `ok(Key(handle: handle, algorithm: algorithm))` shapes. Now only a place whose type holds a handle is
   lent.
3. **One line per message**: a message quoted its expression's whole source, so a construction written
   over several lines broke `--brief`'s one line per diagnostic (1,067 stray lines in the stopped
   census). A quote is cut at its first line's end, then ` ...`. And a generic body's `handle_copied`
   now names both lines, the move and the read: *"`first_twice`'s body moves `xs[0]` at line 11 and
   reads the place it left again at line 12"* (`x26`); before, it named the move alone.

Built: `./heroes-3 build compiler/main.hero -o heroes-a5` (sources `.scratch/a5b/`), started 01:32:48
(`df -m` 40,348 MiB available, load 4.16), `wrote heroes-a5`, exit 0 at 01:34:30; `./heroes-a5
--version`: `heroes 0.7.0` / `sources 7524be19164a4a2f`. Cases at 01:36 to 01:40 (`bash .scratch/cases.sh
./heroes-a5 a5 run`), the item's own:

| case | what it is | `heroes-3` check | `heroes-a5` check | run |
|---|---|---|---|---|
| `x07_generic_copy` | `first<T>(xs: [T]) -> T` returns `xs[0]`, called with `[Cell]` | 0 | 1 `lent_handle_escapes` at the call | - |
| `x08_find` | `cs.find(f).must()` ended, `cs[0]` read after | 0 | 1 `handle_copied` 15:13, *"hands it to a built-in that hands its elements on, which moves `cs`, and `cs` is read again at line 17"* | - |
| `x09_filter` | `cs.filter(f)`, `kept[0]` ended, `cs[0]` read after | 0 | 1 `handle_copied` 15:12 | - |
| `x10_default` | `maybe.default(nullptr)` ended, `maybe.must()` read after | 0 | 1 `handle_copied` 12:11 | - |
| `x11_fold` | `[1, 2].fold(a, keep)` ended, `a` read after; `keep` returns `acc` | 0 | 1 `handle_copied` 15:23 (the start) and `lent_handle_escapes` 11:12 (`keep`'s `return acc`) | - |
| `x12_sort` | `sort(cs)` | 1 `unordered_element` | 1 `unordered_element`, `handle_copied` | - |
| `x22_repeat` | `repeat(a, 2)` with a handle | 1 `bad_operand` (*"`repeat` takes `str` and `u64`"*) | the same, alone | - |
| `x23_map` | `cs.map(value_of)`, `cs[0]` read after | 0 | 0 | 0 |
| `x24_find_free` | `find(cs, f)`, by its name, not dotted | 0 | 1 `handle_copied` 13:18 | - |
| `x25_generic_lends` | `sum_by<T>(xs: [T], f)` only hands `x` to `f` | 0 | 0 | 0 |
| `x26_generic_moves` | `first_twice<T>(@xs: [T], f)`: `y = xs[0]`, then `f(xs[0])` | 0 | 1 `handle_copied` at the call 21:22 | - |
| `x27_filter_lent` | `total(cs.filter(f)) - total(cs)` | 0 | 0 | 0 |
| `x28_any_all` | `cs.any(f)`, `cs.all(f)`, `cs[0]` read after | 0 | 0 | 0 |

**What item 3 leaves not reached**, by name:

- **The Heroes library's own bodies** are walked and never told (`source.is_library`: a line no author
  can open); its generic functions are judged at the call by their names instead (`filter`, `find`,
  `fold` move; `map`, `any`, `all` lend). A built-in added to the library later that hands an element
  on is not reached until its name joins `hands_on`: a premise about the world, unguarded by a test.
- **`repeat`, `join`, `chars`, `keys`** take no handle at all today (`repeat` and `join` a `str`, a map
  key holding a handle is an error), so the text's clause has nothing to reach in them; `x22` shows
  `repeat`'s refusal.
- **A generic body reached only through another generic** is carried caller by caller, at most 64
  rounds (`in_generics`); a body reached through a function VALUE (`f(x)` where `f` is a parameter) is
  judged on its own declaration, never at the call.
- **A `fold` whose start holds a handle has no spelling**: its function takes `acc` with neither mark,
  so `acc` is lent and returning it is `lent_handle_escapes` (`x11`). The text leaves a handle
  accumulator to a `for` loop.

*Stopped again at 01:59 by the coordinator's rule of 01:31: `df -m /System/Volumes/Data` read 15,404 MiB
available at 01:58:37, 13,359 at 01:59:04 and 12,377 at 01:59:15, falling about 2 GB in 27 seconds while
my folders stood still (`du -sh`: `build` 1.1G, `.scratch` 696M, binaries 315 MiB, at 01:58:37). I
stopped my census of `heroes-a5` at 5,350 of 10,615 files (its TSV kept; the rest is to run from the
files it lacks) and start nothing until the coordinator's word.*

---

*Taken over by a third agent at 06:32 on 2026-12-22 (`date` read `Tue Dec 22 06:32:56 CET 2026`), the
second having been stopped by the full disk at 01:59. `df -m /System/Volumes/Data` read 134,783 MiB
available at 06:32:56. Everything above stands unless a run below says otherwise. From here every command
that runs a compiled program or a `check` runs under the exception-port wrapper
(`.claude/worktrees/rattle-ideas-scratch/noexc/noexc`, outermost, wrapping `timeout`), and before every
build, census or run `df -m` is read; under 15,000 MiB nothing starts.*

## 7. The census, finished

**Resumed at 06:34:20.** The stopped `heroes-a5` census's TSV, `.scratch/census/a5.tsv`, held 5,350 lines,
every one of four fields (`awk -F'\t' 'NF!=4'` printed none) and no file twice (`cut -f1 | sort | uniq -d`
printed none). Its empty lock folder `a5.tsv.lock` (`ls -A` printed nothing) was removed with `rmdir` at
06:33. The files it lacks, `comm -23` of `files-all.txt` against its first column, are 5,265
(`.scratch/a5-missing.txt`), and 5,350 + 5,265 = 10,615, the census's list. The trunk's side,
`.scratch/census/trunk/`, holds an output and an exit for each of the 10,615 (21,230 files, read 06:33).

The script is `.scratch/census_three.sh`: `census_two.sh`'s line, the same bytes for the same file
(`cmp` of its line for `rebel/examples/build/main.hero` against the one the stopped run wrote, 06:34,
printed nothing), with the check under the wrapper and a disk reading before each file that stops the run
(exit 255, which ends `xargs`) under 15,000 MiB. `.scratch/census_run.sh` runs the `heroes-a5` remainder,
then `heroes-a6` over all 10,615, `xargs -P 4`, from `.scratch/base/`, the whole runner under the wrapper;
its log is `.scratch/census/run.log`. Started 06:34:20, load `11.28 12.55 8.89`, 134,194 MiB available.

## 8. The `map` rewrite, corrected

Written at 06:36 (`date`). **`map_orig.hero` was no valid original**: `./heroes-3 check
.scratch/rewrites/map_orig.hero` (06:35, under the wrapper) exits 1 with `never_rebound` at 12:21, *"`s` is
an `@` parameter and nothing writes it"*, the second agent's own `out/a5.txt` and `out/a7.txt` having read
the same. Its source, `rebel/examples/monitor/collect/sensor.hero` lines 146 to 151 (`close`; written
*"150 to 155"* here at 06:36 and corrected at 06:48 by `grep -n` of the base copy), writes
`s.ports @ {}` after the loop, which `map_orig` dropped. So two valid originals, both in
`.scratch/rewrites/` and formatted with `./heroes-3 fmt --in-place` (exit 0 each):

- `map_valid_orig.hero`: `map_orig` with Rebel's `s.ports @ {}` after the loop, nothing else;
- `map_port_orig.hero`: Rebel's form whole, a value holding the handle (`Port`) taken out into a local
  written with `@=` and closed through `@`, as `io.close(@port)` closes a `Stream`, then the map emptied.

Run by `.scratch/rewrites/run2.sh` (`run.sh` with the wrapper outermost on each check, build and run,
`timeout 20` on the binary, its output through `head -c 4000`), 06:35:55 to 06:36:29, 133,876 MiB
available, load `30.12`:

| program | `heroes-3` check, run | `heroes-a5` | `heroes-a6` | `heroes-a7` |
|---|---|---|---|---|
| `map_valid_orig` | 0; `ports left: 0`, exit 0 | 1, `handle_copied` 17:16 | 1, the same | 1, the same |
| `map_valid_rw` (`s.ports[name] @ nullptr` after the end) | 0; `ports left: 0`, exit 0 | 0; `ports left: 0`, exit 0 | 0; the same | 0; the same |
| `map_port_orig` | 0; `ports left: 0`, exit 0 | 1, `handle_copied` 26:17 | 1, the same | 1, the same |
| `map_port_rw` (`s.ports[name] @ port` after the close) | 0; `ports left: 0`, exit 0 | 0; `ports left: 0`, exit 0 | 0; the same | 0; the same |

The refusal, whole (a5's; `cmp` read a7's the same bytes on `map_valid_orig` and a6's on
`map_port_orig`, the other two pairs compared by code and position only): *"map_valid_orig.hero:17:16:
error[handle_copied]: this unwraps it, which moves `s.ports[name]`, and `s.ports[name]` is read again on
this line: a handle, or a value holding one, is never copied (spec § 3)"*. **A finding on my message**: the
read again is the loop's NEXT TURN of the same line, and *"on this line"* says it no better than a reader
can guess; *"on the loop's next turn"* would be exact. Unrepaired.

So the text leaves this shape a spelling: the place a handle was taken out of is written whole again
(a null, or the closed value) before the loop reads the map again. The cost is one line per loop and a
`nullptr` the map holds until the loop ends. **Rebel's own `close` is refused by a5**, a measurement and
not the inference this sentence first was: `.scratch/census/a5.final.lines.txt` holds
`rebel/examples/monitor/collect/sensor.hero:148 handle_copied` (the TSV's site `148:17`, `port @=
s.ports[name].must()`), beside three more lines of that file (178, 191, 223); its comments were corrected
the same minute (`lines 146 to 151`, the same count of lines, so 17:16 and 26:17 stand: re-checked at
06:48, a5 exit 1 at both, `heroes-3` exit 0). That the same rewrite answers every shape of `rebel/` that
takes from a map is unrun: it was written and run for this one.

## 9. The ffi-pragmatist's five conditions, each by a program

Written at 06:41 (`date`). The conditions are `275-reports/ffi-pragmatist.md` line 528, its verdict
row for A; the critic's G2 reads them against the A diff. Every check below is `check --brief`. The a5
column's checks and runs are `.scratch/out/a5/` (`cases.sh ... run`, 01:36 to 01:40, the second agent's,
run before the wrapper rule and without the wrapper: `cases.sh` has none) and
`.scratch/rewrites/out/cond3-*` (06:37, mine, under the wrapper); a6's and a7's are the second agent's
checks alone (`.scratch/out/a6/`, `a7/`, no wrapper), unless said.

**What the binaries are, by their sources** (`diff` of `.scratch/a5b/`, `a6b/`, `a7b/`, 06:39): the working
copy's four modules are a5's byte for byte (`cmp`). **a6** differs from a5 in `handle_copies.hero` alone
(`git diff --no-index --numstat`: 66 lines added, 25 removed): a handle type counts only where some
`extern` of the checked program ends it, a parameter marked `consumes`, `transfers`, `acquires` or
`retains`, or a result marked `acquires` or `retains` (`endable`, through `acquiring.handle_behind`), so a
copy of a handle no call can end is a copy of a number; threads and mailboxes as in a5. **a7** differs from
a5 in `handle_copies_walk.hero` alone (15 added, 4 removed): a value built as the argument of a parameter
marked `lent` moves what it holds (`p_lent`). The report's earlier pointer to *"section 3.4"* names a
section the second agent never wrote; this paragraph is what it would have said, read from the sources.

| condition | state under the A text | a5 (the conditions (2b) (2c) built) | a6 (scoped) | a7 (the letter) | the case that settles it |
|---|---|---|---|---|---|
| (1) the lend stays *an argument to a parameter with neither mark*, so a handle reached through `@` may be ended | **met** | met: check 0, run `opened: 2, reads 2`, exit 0 | met: check 0 | met: check 0 | `x29_end_through_at` (`reopen(@d)` ends `d.handle` and writes a fresh one) |
| (2a) what is built from a lent handle stays lent | **met** | met: `x02` 0; `sdl_mesh` 0, run 0; `x03` (lent returned) refused `lent_handle_escapes` | met: the same three | met: the same three | `x02_lent_bound_handed_on`, `ffi/sdl_mesh.hero`, `x03_lent_returned` |
| (2b) *handed on* includes an `@` argument C only reads | **unaddressed** | met by the build: `x17` 0, run `total: 3`; `sdl_mesh_array` 0, run `two frames, each with an array of two binding structs, then two releases`, exit 0 | met: both 0 | met: both 0 | `x17_at_argument_c_reads`, `ffi/sdl_mesh_array.hero` |
| (2c) a parameter marked `lent` lends as one with neither mark | **unmet by the letter** | met by the build: `x14` 0, run 0; `x18` 0, run 0 | met: both 0 | **unmet**: `x14` refused 18:42, `x18` refused 16:53, `handle_copied` each (*"this builds it into a value, which moves `a`, and `a` is read again at line 19"*) | `x14_lent_param_built`, `x18_lent_param_built_array` |
| (3) what a status-returning retain owes, a door or a copy a rule allows | **unaddressed** | unmet for two holders: `counted_status` refused, two `handle_copied` (26:33, 28:29, *"builds it into a value, which moves `cert`"*); its rewrite needs C, a door in a header of the program's own (`counted_door`, 0, run `refs: 2` / `the cache still reads 3` / `each part released it once`, exit 0); with ONE holder no copy is needed: `x20c` 0, run `refs: 2, value: 3` / `after one put, refs: 1` / `both releases made`, exit 0 | the same three, checks | the same three, checks | `ffi/counted_status.hero`, `ffi/counted_door.hero`, `ffi/x20c_counted_status_one_holder.hero` (new, 06:37) |
| (4) a list and a map get a form that takes an element out, with the landing | **unaddressed** | unmet: the build adds no form; a map's rewrite writes the place whole again by hand (`map_valid_rw`, `map_port_rw`, section 8); and the in-place form the condition names as unsafe stays unseen: `list_inplace_stale_pool` check 0, run exit 0 printing `ids served: 105, open: 4`, the ended element read as the new socket | unmet: `list_inplace_stale_pool` 0 | unmet: the same | `ffi/list_inplace_stale_pool.hero`, section 8's four programs |
| (5) section 13 keeps *"unless C has since handed its address out again"* | **contradicted**: the A diff deletes the clause (critic G1) | not the build's: no file under `runtime/` or `spec/` moved (section 10). The runs say the clause still describes the run: `alias_borrows_reused0` (C's own alias, no copy of the program's) check 0, run exit 0, `read through the alias C made: 2` / `and the new cell's life ended through it`; `list_inplace_stale_pool` above | the same checks | the same checks | `ffi/alias_borrows_reused0.hero`, `ffi/list_inplace_stale_pool.hero` |

**Two findings from this table.**

1. **`x20_retain_status` and `x21_retain_door`, the second agent's own condition-(3) cases, settle
   nothing.** Under a5 both check 0 and abort at 134 with *"a reference marked `retains hc_unref` was taken
   to a C handle whose life a mark owed to `hc_close` - the two name no releaser in common"* (the panic's em dash written as a hyphen; their `.run`
   files): `hc_open` acquires with `hc_close` and the retain names `hc_unref`, a fault of the case, not of
   the rule. `x20c` (above) replaces `x20` on the ffi-pragmatist's real counted object (`counted.h`, one
   releaser `ob_put`); `x21`'s question is `counted_door`'s, already run.
2. **The critic's example for (2c) is not refused by the letter.** G2 names `sdl_mesh_inline.hero`'s
   `bindings: BufferBinding lent` as the place the letter moves; a7 checks it 0, because `draw` builds the
   binding from `mesh`, a parameter with neither mark, and what is built from a lent value is lent by (2a)
   whatever parameter takes it. The letter refuses only an OWNED handle built at a `lent` parameter and
   read again (`x14`, `x18`).

## 10. The code lines the build added, and the paths it touched

Written at 06:44 (`date`). **Paths** (`git status --short --untracked-files=all` in my copy, 06:44, the
binaries and `.scratch/` aside): `compiler/checker.hero` modified, and four new modules,
`compiler/check/handle_copies.hero`, `handle_copies_lends.hero`, `handle_copies_state.hero`,
`handle_copies_walk.hero`. **Nothing under `compiler/ir/`, `compiler/emit/`, `runtime/`, `spec/` or
`seed/`** (the same command narrowed to those five printed no line), as the compiler-engineer predicted.
Nothing removed: `git diff --stat be08d4de6` reads `compiler/checker.hero | 5 +++++`, 5 insertions and
0 deletions, and the four modules are new files.

Counted three ways by `.scratch/linecount.py` (06:39): raw lines (what `git diff --numstat` counts), the
`layout` suite's unit (a non-blank line outside a `test` block, comments counted:
`tests/harness/suite_layout.hero` `code_lines`, mirrored), and code lines without comments (the same, a line
whose first non-blank is `#` left out). The new modules hold no `test` block (`grep -c '^test "'`, 0
each): **the build adds no unit test of its own**; its cases are `.scratch/cases/`.

| file | raw, a5 | `layout` unit, a5 | code without comments, a5 | a6 where it differs | a7 where it differs |
|---|---|---|---|---|---|
| `compiler/checker.hero` (base 346 / 196 / 88) | +5 (351) | +4 (200) | +2 (90) | the same | the same |
| `compiler/check/handle_copies.hero` | 522 | **430** | 361 | 563 / **464** / 385 | - |
| `compiler/check/handle_copies_lends.hero` | 116 | 100 | 84 | - | - |
| `compiler/check/handle_copies_state.hero` | 265 | 207 | 176 | - | - |
| `compiler/check/handle_copies_walk.hero` | 599 | **520** | 436 | - | 610 / **529** / 443 |
| **added, all files** | **1,507** | **1,261** | **1,059** | 1,548 / 1,295 / 1,083 | 1,518 / 1,270 / 1,066 |

**Two modules over the ceiling.** The `layout` suite itself, built from the tree
(`./heroes-3 build tests/harness/main.hero -o .scratch/harness-bin`, 06:41:53 to 06:43:21, exit 0) and run
on my copy as it stands, a5's modules (`noexc timeout 600 .scratch/harness-bin ./heroes-a5 layout`,
06:43, twice, the same bytes), exits 1: *"layout: 7 passed, 1 failed"*, *"compiler/check/handle_copies.hero:
430 lines of code, past §11's 300"*, *"compiler/check/handle_copies_walk.hero: 520 lines of code, past
§11's 300"*. Neither has a `DECIDED` row and `compiler/check/` has no budget (`BUDGETS` holds
`compiler/parse/ 9113` alone). a6's 464 and a7's 529 are the mirror's, which agreed with the suite on both
of a5's numbers; the suite was not run on their trees. A landing owes a split of both along a seam that
names a concern, or a `DECIDED` row with its reason.

**One stale comment**: the five lines `compiler/checker.hero` gains still call the rule *"a detector,
provisional codes: every copy of a value reaching a handle, a thread or a mailbox"*, the builder's words;
the rule now tells two codes and never a thread or a mailbox. Unrepaired, to keep a5's sources key.

### 10.1 The compiler checks under each rule, its own modules included

Written at 06:47 (`date`). The report cited a *section 5* for this, never written; `.scratch/self-a5/` held
a copy of my `compiler/` (a5's modules, `cmp`) and a file reading `exit 0` with no command. Run again,
each binary on a tree holding its own modules (a6's and a7's copied into `.scratch/self-a6/` and
`self-a7/` with their `.scratch/a6b/`, `a7b/` modules, `cmp` after the copy), under the wrapper, 06:45 to
06:47: `./heroes-a5 check compiler/main.hero --brief` exit 0, `./heroes-a6 check
.scratch/self-a6/compiler/main.hero --brief` exit 0, `./heroes-a7 check .scratch/self-a7/compiler/main.hero
--brief` exit 0, and `./heroes-3` on a5's tree exit 0; each printed nothing (0 bytes). So no line of the
compiler, the rule's own four modules included, is refused by route A under any of the three binaries.
The base's `compiler/` is the census's (section 11): 121 roots clean on the trunk, 0 refused.

## 11. The census, in files and in lines, `heroes-a5` and `heroes-a6` side by side

Written at 06:59 (`date`). **Ended**: the `heroes-a5` remainder at 06:38:29 (`xargs` exit 0, the TSV
10,615 lines), `heroes-a6` whole from 06:38:29 to 06:58:08 (exit 0, 10,615 lines), load `27.14` at its
end, 129,647 MiB available, no disk stop written. Each TSV holds every file of `files-all.txt` once
(`comm -3` against the sorted list printed nothing; no line without four fields; no file twice). No check
timed out on either side: a5's exits read 4,482 at 0 and 6,133 at 1, a6's 4,485 and 6,130, the trunk's
(`heroes-3`, `.scratch/census/trunk/`, 17:19 to 17:48 on 2026-12-21) 4,762 and 5,853, and no other exit.
Counted by `.scratch/census_final.py` (06:58, `python3 -I` under the wrapper), whose docstring states each
column. A file is **refused by A alone** where the trunk checks it 0, the rule's binary exits 1, at least
one `handle_copied` or `lent_handle_escapes` is told, and every other code is told the trunk's number of
times; **files are grouped by the checked file's area, lines by the area of the file the line is in**,
each distinct (file, line) counted once whichever roots reach it. The first 5,350 files of a5's census
(01:36 to 01:59) ran under `census_two.sh` without the wrapper, the rest and all of a6's under
`census_three.sh` with it; the two scripts wrote the same bytes for the one file compared (section 7).

### 11.1 Files

| area | files | red on the trunk (blind) | clean on the trunk | a5: refused by A alone | a6: refused by A alone | refused otherwise (a5, a6) | red to clean (a5, a6) | blind files told A (a5, a6) |
|---|---|---|---|---|---|---|---|---|
| `compiler/` | 1,069 | 948 | 121 | **0** | **0** | 0, 0 | 0, 0 | 0, 0 |
| `docs/` | 1,278 | 777 | 501 | **0** | **0** | 0, 0 | 0, 0 | 0, 0 |
| `examples/` | 144 | 14 | 130 | **0** | **0** | 0, 0 | 0, 0 | 0, 0 |
| `rebel/examples/` | 1,462 | 1,152 | 310 | **138** | **138** | 0, 0 | 0, 0 | 0, 0 |
| `rebel/library/` | 1,955 | 1,594 | 361 | **67** | **67** | 0, 0 | 0, 0 | 0, 0 |
| `rebel/generators/` | 80 | 0 | 80 | **51** | **51** | 0, 0 | 0, 0 | 0, 0 |
| `tests/` | 4,627 | 1,368 | 3,259 | **24** | **21** | 0, 0 | 0, 0 | 1, 1 |
| **all** | **10,615** | **5,853** | **4,762** | **280** | **277** | 0, 0 | 0, 0 | 1, 1 |

**Every other code unchanged against `heroes-3`**: on both sides, 0 files, clean or blind, whose codes
other than route A's differ from the trunk's in name or count (the script's sanity line). No file moved
from red to clean.

**Where the refused files' lines are** (`.scratch/census_landing.py`, 06:59): of a5's 280, **237 are
refused for lines of `rebel/library/` alone** (`rebel/examples/` 119, `rebel/generators/` 51,
`rebel/library/` 67), and 43 for lines elsewhere too (`rebel/examples/` 19, `tests/` 24); a6 the same but
`tests/` 21. Every one of `rebel/generators/`' 51 lands in the library (`fs.hero` reached 357 times, `io.hero`
and `fs/internal/mapped.hero` 102 each, by the TSV's sites).

**What a6 lets through that a5 refuses**: three files, nothing else either way (`.scratch/census_compare.py`,
06:58): `tests/golden/run/fixedbugs-400-an-array-of-handles-compared-only-in-a-test-runs.hero`,
`fixedbugs-419-a-handle-over-a-union-compares-as-an-address.hero` and
`fixedbugs-a-handle-compares-as-an-address.hero`, the three correct goldens the critic's G6 named as copying
a handle no call ends. The fourth correct golden, `the-platform-layer-hands-a-connection-to-a-thread-as-a-number.hero`,
stays refused under a6 (its handle type has an `extern` end; G6 counted 7 marks in it). **Not one file of
`rebel/` moves between a5 and a6**: every handle type Rebel's refused lines copy is one some `extern` ends.

**The blind file told A**, on both sides: `tests/golden/check/threads-a-handle-crosses-only-through-a-mailbox.hero`
(trunk exit 1: `marker_mismatch` 2, `thread_crossing` 2, its own expected refusals), told `handle_copied`
at 30:22 and 36:15 beside them.

**`tests/`' 24 under a5**: 20 are wrong programs, each golden expecting a `panic` (`abort-*`,
`dead-address-*`, `fixedbugs-2258-*`, `fixedbugs-a-double-release-*`, `fixedbugs-a-freed-object-*`,
`fixedbugs-a-real-deallocator-*`, `handle-a-copy-made-before-*`, `place-a-handle-never-taken-*`, the two
`threads-*`, `limit-a-stale-copy-faulting-*`) or a `limit-` program whose bug the run misses (three); 4 are
correct programs, each rewritten by the second agent and run (`.scratch/rewrites/out/a5.txt`: original 1,
rewrite 0, run exit 0), a6 refusing only the platform-layer one of the four.

### 11.2 Lines

| area of the line | a5: distinct lines, files refused by A alone | a6: the same | lines told only in blind files (a5, a6) |
|---|---|---|---|
| `compiler/` | **0** | **0** | 0, 0 |
| `docs/` | **0** | **0** | 0, 0 |
| `examples/` | **0** | **0** | 0, 0 |
| `rebel/examples/` | **130** | **130** | 0, 0 |
| `rebel/library/` | **142** | **142** | 0, 0 |
| `rebel/generators/` | **0** | **0** | 0, 0 |
| `tests/` | **30** | **21** | 2, 2 |
| **all** | **302** | **293** | 2, 2 |

By code, a5: `handle_copied` 203 lines, `lent_handle_escapes` 99; a6: 194 and 99. The nine lines a6 does
not tell are all in `tests/`, the three goldens above. The lines are listed in
`.scratch/census/a5.final.lines.txt` and `a6.final.lines.txt`, the files in `a5.final.refused.txt` and
`a6.final.refused.txt`.

Read in one unit at a time, never across: route A as built refuses 280 files (a5) or 277 (a6) of the
4,762 the trunk accepts, and 302 or 293 distinct lines, none of either in `compiler/`, `docs/` or
`examples/`. The builder's detector's census also read 280 FILES (critic G5); whether they are the same
280 files is unrun (I did not read the builder's lists).

## 12. What is still unrun, unbuilt or unwritten

Written at 07:00 (`date`). Each item below is said as unrun; none is a premise.

**Unrun**

1. **Latency**: nothing was timed (`latency unrun`); what the rule costs `heroes check
   compiler/main.hero` is unmeasured.
2. **Linux and Windows**: no binary of mine ran on either.
3. **The census of `heroes-a7`**, the binary that judges arm A: unrun. That it differs from a5 only where an
   owned handle is built at a `lent` parameter and read again is read from its sources (section 9), and
   that no tracked file holds that shape is unrun.
4. **The net**: the compiler's own tests (`heroes test compiler/main.hero`) and every suite (`check`,
   `run`, `emission`, `determinism`, `corpus`, `compat`, `records`) under a5, a6 or a7 are unrun. By the
   census, the `run` form would read the 24 `tests/golden/run/` cases of section 11.1 refused at check (21
   under a6); that is an inference from the census, not a run of the form.
5. **The `layout` suite on a6's and a7's trees**: unrun; their 464 and 529 are the mirror's (section 10).
6. **Runs under a6 and a7**: only section 8's four `map` programs and the three condition-(3) programs ran
   under them; every other a6 and a7 entry in this report is a check.
7. **The earlier agents' runs** (`.scratch/out/a1` to `a7`, 17:20 on 2026-12-21 to 01:55, and
   `.scratch/rewrites/out/a5.txt` and `a7.txt`, about 01:56) ran without the exception-port wrapper
   (`cases.sh` and `rewrites/run.sh` have none) and were not re-run under it; their results stand as read.
8. **Every root program of `examples/`**: checked by the census (130 clean on the trunk, 0 refused under
   a5 and a6); none was built or run by me.
9. **A spelling for every refused shape of `rebel/`**: rewritten and run for four shapes, the second
   agent's `list`, `beside` and `wrapper` and section 8's map (its two originals; the second agent's `map`
   pair stands on an invalid original); whether every other refused line of `rebel/examples/` and
   `rebel/library/` has one is unrun. Of the 280 refused files, 237 are refused for lines of
   `rebel/library/` alone (section 11.1); that rewriting those lines would leave the 237 accepted is an
   inference.
10. **Condition (3) for two holders with no C door**: no Heroes spelling found; searched only the two
    shapes run (`counted_status`, refused; `counted_door`, a C door). *No spelling under the text without
    C* is a question, not a finding.
11. **Whether the builder's 280 files are a5's 280**: unrun (section 11.2).
12. **Defect 3356's `d1c` and `d1h`**: check 0 and run 0 under a5 (`.scratch/out/a5/`); checks alone
    under a6 and a7 (0 each). Its repair is not in this tree.
13. **Packages fetched and code inside Markdown**: the census checks tracked `.hero` files only.

**Unrepaired, found here**

- The message *"is read again on this line"* for a read on a loop's next turn (section 8).
- The stale comment above the call in `compiler/checker.hero` (section 10).
- Two modules over the 300 ceiling with no `DECIDED` row (section 10); no unit test in the four modules.
- `x20_retain_status` and `x21_retain_door` are faulty cases (two releasers); `x20c` replaces `x20`,
  `x21` is left as it is (section 9).
- The report cites a *section 3.4* and a *section 5* the earlier agents never wrote; sections 9 and 10.1
  say what each would have held, read from the sources and run again.

**Done outside the letter of the rules, said once**

- At 06:33 two sorted lists were written to the session's scratchpad, outside the repository's root,
  and moved into `.scratch/census/` (`a5-done-sorted.txt`, `all-sorted.txt`) at 06:34; nothing of mine
  stands outside the root.
- At 06:34 I removed two probe files I had written a minute earlier for the `cmp` of section 7
  (`.scratch/census/probe3.tsv`, `probe2.line`); the brief allowed the removal of the empty lock folder
  alone.
- Three times in this report I first wrote a time not read from the clock (06:40 in a case's comment,
  06:50 twice in section 8); each was corrected to the clock's reading the same minute.
