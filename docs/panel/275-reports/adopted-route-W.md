# Panel 275, Part W: the dead set with no window, built

Written as the work went, by the agent the coordinator handed Part W of
`275-briefs/adopted-route.md`, from 17:01 on 2026-12-21 (`date` read `Mon Dec 21 17:01:56 CET 2026`).
Worktree `.claude/worktrees/275-w`, detached at `be08d4de6` (`git log --oneline -1`), `git status
--short` empty of tracked changes when the work began. No verdict is given here: what was built, what
was run, and what each run printed. A run not made is written `unrun`; no duration is written (the brief,
§ Rules: this Mac is shared and saturated, load average 47.82 at 17:02 by `uptime`).

## 1. The compiler, and the million case as it stands

**Three stages, in the worktree, one build at a time.**

| stage | command | exit | `--version` |
|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-1` | 0, no line on stderr | `heroes 0.7.0`, `sources 6a6f271f7d98b0d9` |
| 2 | `./heroes-1 build compiler/main.hero -o heroes-2` | 0 | (stage 2) |
| 3 | `./heroes-2 build compiler/main.hero -o heroes-3` | 0 | `heroes 0.7.0`, **`sources 7054be7c6f54261f`** |

Stage 3 prints the key the brief requires before any edit.

**The million case, unedited runtime.** `./heroes-3 build
tests/golden/run/limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero -o
.scratch/bin/million-before` (exit 0), then `timeout 600 /usr/bin/time -l .scratch/bin/million-before`:

- exit **0**;
- stdout, whole: `ends after the target: 1048576`, `the target reads: -1`, the case's `.expected` line
  for line;
- `maximum resident set size` **44,318,720** bytes (`peak memory footprint` 43,434,392).

Its sibling one end earlier, `dead-address-remembered-through-a-million-later-ends`, pins the refusal
at exit 134 (its `.expected`: `ends after the target: 1048575`, then `!panic: a C handle reached the
argument \`n\` of \`big_value\` at an address a call marked \`consumes\` or \`transfers\` ended, and
nothing has handed that address out since...`).

## 2. The dead set: how it is written, looked up and cleared (read at `be08d4de6`)

`grep -n HERO_DEAD_WINDOW runtime/parts/alloc.c` names lines 1126, 1200 and 1201; the set is lines 1085
to 1225 of that file, and nothing outside it touches its statics (`grep -n 'hero_dead_'` over `runtime/`
names only `alloc.c`). Three verbs, each called under the live set's lock:

| verb | function | called from | when, in the emitted C |
|---|---|---|---|
| write | `hero_dead_mark_locked` | `hero_handle_ended` (alloc.c:1727), once a life's last reference ends | after a `consumes` or `transfers` call returns (`compiler/emit/handle_traffic.hero`, `handle_ends.hero`) |
| clear | `hero_dead_clear_locked` | `hero_handle_acquired_at` (1460), `hero_handle_lent` (1365), `hero_handle_retained_at`'s branch for an address the live set did not hold (1662) | C hands an address out: an `acquires` result or `@` cell, a `borrows` hand-back, a `retains` that begins a life, a handle C passes to a callback (`handle_traffic.hero`, `callback_thunk.hero`, `thunk_text.hero`) |
| look up | `hero_dead_holds_locked` | `hero_handle_alive_at` (1303) | before every crossing of a handle into C, one call per handle an argument reaches (`compiler/emit/handle_before.hero:148` to `167`), and on a callback's result (`thunk_text.hero:171`) |

**Today: a ring of the last 2^20 ends and an index over it.**

- `hero_dead_ring`: one 8-byte address per END, slot `seq mod 2^20`, `seq` the 64-bit count of marks
  (`hero_dead_marks`); it grows by doubling from 16 entries until it holds 2^20, then each new mark
  overwrites the mark 2^20 ends older.
- `hero_dead_index`: open addressing with linear probing and a multiplicative hash, one 4-byte slot per
  dead ADDRESS holding the ring slot of its latest mark plus one (0 empty); it doubles from 16 slots
  whenever one more entry would pass half full; deletion is backward-shift, no tombstones.
- A mark past the 2^20-th first evicts the ring slot's old address from the index if the index still
  points at that slot, then writes the ring and inserts or updates the index. `hero_dead_count` never
  passes 2^20.
- **Memory**: 8 bytes of ring per end and 8 to 16 bytes of index per address (4-byte slots at a load
  between a quarter and a half); at most 16 MiB held, the ring's 8 MiB and the index's 2^21 slots of 4
  bytes (the comment above line 1126), and both stop growing there.
- **A lookup**: hash, then per probe one 4-byte load of the index and, for each occupied slot it
  passes, a second 8-byte load in the ring to compare the address. The ring is in end order and the
  index in hash order, so that second load lands on an unrelated line.

**W, as built in section 3: the index holds the addresses themselves, and nothing evicts.**

- `hero_dead_ring`, `hero_dead_ring_cap`, `hero_dead_marks`, `hero_dead_grow_ring`, `HERO_DEAD_WINDOW`
  and the eviction go. `hero_dead_index` becomes `const void **`: open addressing with the same hash,
  the same linear probing, the same growth at half full and the same backward-shift deletion, each slot
  the dead address itself, NULL empty (a NULL never reaches the set: `hero_handle_ended` returns before
  it at alloc.c:1692).
- A mark inserts the address if absent. A clear deletes it. Nothing else removes an entry, so an ended
  life stays until C hands its address out again, whatever number of lives end after it.
- **Memory**: 8-byte slots at a load between a quarter and a half once past 16 slots, so **16 to 32
  bytes per address held**, and 48 for the one instant a doubling holds the old table beside the new
  (the old at a half, cap/2 x 8 bytes, beside the new of cap x 8). **No upper bound**: the set holds
  every ended address C has not handed out again; a table that has grown never shrinks, as today's
  never does. Running out is `hero_malloc_raw`'s `panic: out of memory`, exit 134; a doubling whose byte
  count would wrap `size_t` says the same before it multiplies.
- **A lookup**: hash, then per probe ONE 8-byte load, compared in place. Against today's table at the
  same load: a set never written (capacity 0) returns at once, unchanged; an address whose home slot is
  empty is one load, unchanged; a probe passing k occupied slots is k + 1 loads where today it is
  2k + 1. So no lookup reads more than today's on the same table; a slot is 8 bytes where it was 4, so
  one cache line holds 8 slots where it held 16. Linear probing at a load of at most a half looks at
  about 1.5 slots on a hit and 2.5 on a miss on average (Knuth's analysis, read, not run here).
  **Worst case**: a lookup walks one cluster of occupied slots, at most every address held; today that
  is bounded by 2^20 entries, under W by the count held, which has no bound. `latency unrun`.
- **A mark** no longer pays today's eviction (a find and a backward-shift deletion per end past the
  2^20-th); it pays a find and, at a doubling, a rehash of every entry, amortised as today's index.

## 3. W built, and how a program's link finds the runtime

**The edit**, `runtime/parts/alloc.c` alone, from 17:14: the comment above the set (its window and the
ring's shape replaced by the section the window's absence owes), the three statics of the ring and
`HERO_DEAD_WINDOW` removed, `hero_dead_index` made `const void **`, `hero_dead_grow_ring` removed, and
`find`, `grow_index`, `remove_at`, `mark`, `clear` and `holds` comparing addresses in place, the mark no
longer evicting. `hero_dead_grow_index` asks before it doubles whether the new capacity's bytes would
wrap `size_t` and says `out of memory` there (the set now has no bound but the machine's). The whole
diff is section 5. `git diff --numstat -- runtime`: **40 lines added, 77 removed**, one file; of them, by
`git diff -U0 -- runtime` with comment-only and blank lines filtered out (`grep -v -E
'^\s*(/\*|\*|//)'`, then blank), **19 code lines added and 41 removed**. No line of `compiler/`.

**Where a program's runtime comes from: the tree the build finds, never a copy in the compiler.**
Read: `compiler/cli/runtime_places.hero`, `located` (lines 189 to 208), looks in `$HEROES_RUNTIME` alone
where it is set, else in `runtime/` under the working directory, else in `runtime/` under each directory
above the executable, nearest first, and asks the header's ABI stamp; `compiler/cli/runtime_key.hero`
keys the runtime's cached object on every file `runtime.c` includes, so an edit to `parts/alloc.c`
rebuilds it. Tested with ONE binary, `heroes-3`, built before the edit, building the million case twice
from the worktree's root:

| build | runtime found | run exit | stdout and stderr | maximum resident set size |
|---|---|---|---|---|
| `./heroes-3 build <case> -o .scratch/bin/million-h3-tree` | `./runtime`, edited | **134** | `ends after the target: 1048576`, then `panic: a C handle reached the argument \`n\` of \`big_value\` at an address a call marked \`consumes\` or \`transfers\` ended, and nothing has handed that address out since: a copy made before the ending call, which C would read or free after the program gave it back. The handle is at 0x102291150`, `  at limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero:31:33, in limit-a-copy-read-after-a-million-later-ends-is-not-caught.main` | 78,200,832 |
| `HEROES_RUNTIME=.scratch/before/runtime ./heroes-3 build <case> -o .scratch/bin/million-h3-pristine` | a copy of `runtime/` taken before the edit (`diff -r` empty at the copy) | 0 | `ends after the target: 1048576`, `the target reads: -1` | 43,253,760 |

The behaviour differs with the runtime directory and nothing else, so every program below that is built
from the worktree's root without `HEROES_RUNTIME` carries the edited runtime, whichever of my compilers
builds it. The compiler itself links a runtime too, and its `--version` key covers it (CLAUDE.md, the
rules of verification, § The compiler that judges is a build artifact), so the harness runs of section 4
use **stage 4**, `./heroes-3 build compiler/main.hero -o heroes-4` from the edited tree, whose key names
this tree.

**clang on the runtime as the seed's command builds it** (item 5's first half), `clang -I runtime
seed/heroes.c runtime/runtime.c -o heroes`, after the edit: exit 0 and **no line on stderr**, as stage 1
before the edit (section 1). That binary is `./heroes` in the worktree, built because the write hook
judges a file of a tree with the tree's `./heroes`; no result below is read from it.

## 4. The runs, with a compiler of mine carrying the edited runtime

Stage 4: `./heroes-3 build compiler/main.hero -o heroes-4` from the edited tree, exit 0, `--version`
`heroes 0.7.0`, `sources 5b53d1a6431af3f7`, which is the edited tree's key by the hook's own mirror
(`provenance.tree_sources('.')` printed `5b53d1a6431af3f7` at 17:23).

### 4.1 Item 1: the million case under W

`./heroes-4 build tests/golden/run/limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero -o
.scratch/bin/million-after` (exit 0), then `timeout 600 /usr/bin/time -l .scratch/bin/million-after`:

- exit **134**;
- stdout `ends after the target: 1048576`; stderr `panic: a C handle reached the argument \`n\` of
  \`big_value\` at an address a call marked \`consumes\` or \`transfers\` ended, and nothing has handed
  that address out since: a copy made before the ending call, which C would read or free after the
  program gave it back. The handle is at 0x104749150`, then `  at
  limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero:31:33, in
  limit-a-copy-read-after-a-million-later-ends-is-not-caught.main`;
- `maximum resident set size` **78,036,992** bytes (`peak memory footprint` 77,054,408), against
  44,318,720 today (section 1). The compiler-engineer predicted under 64 MiB (67,108,864 bytes): **the
  prediction does not hold on this run**. What of it is the set and what the abort's own reporting is
  measured in 4.3 (the same count of ends with no abort).

**The panic's sentence on this case** (the coordinator's item 5, the critic's G7.1): it says *"a copy
made before the ending call"*, and here it is true: `keep = target` (line 22 of the case) is the
program's own copy, made before `big_free(n: target)`, and `keep` is what reaches `big_value`. Not
repaired here.

Correction to 4.1, the same minute: `keep = target` is line **21** of the case, not 22; line 22 is
`big_free(n: target)` and line 31 the read (`grep -n`).

### 4.2 What real bindings hand out as a handle: an address that comes back, or an id that never does

Added on the coordinator's corrections (the critic's G4 and its third closing question). **Searched**:
`grep -rn -E '\b(acquires|retains)\b' --include='*.hero' rebel/library examples`, comment lines left
out: 58 lines in 21 files, every one `acquires` (no `retains` in these trees). Then, for each, the C
that makes the value: `grep -n 'HERO_HANDLE_TAG(HERO_HANDLE_TAG_' runtime/platform/*.c` for the
platform layer, and the library's own allocator for the rest.

**Addresses from an allocator, which come back** (W bounds them by the library's count of freed blocks
not yet handed out again):

| binding | where |
|---|---|
| SQLite's connection and statement, `sqlite3_open`/`_open_v2`, `sqlite3_prepare_v2`, `sqlite3_backup_init` | `examples/sqlite/main.hero:67`, `:80`; `examples/ledger/db/sqlite.hero:96`, `:122`; `rebel/library/0.1.0/files/sql/sqlite/hero_sqlite3.hero:88`, `:109`, `:151` |
| curl's easy handle, `curl_easy_init` | `examples/curl/main.hero:63` |
| `malloc` itself | `rebel/library/0.1.0/files/threads/internal/lives.hero:12` |

**Ids that never repeat: every handle the platform layer hands out.** `runtime/platform/hero_handle_tag.h`
lines 14 to 34: *"A member's handle is no address but a slot and a life in one pointer's bits"*, and a
slot reissued takes a new life (`hero_stream.c`, the issue path above line 735: `slot->life += 1`, then
`hero_stream_handle(index, slot->life)`), up to `HERO_HANDLE_LIFE_MOST`, 2^40 - 1 lives a slot with 17
index bits. So an ended layer handle's value is never handed out again, and **under W it stays in the
dead set for the life of the process**. The constructors, by `grep`:

| table (tag) | the value made at | bound as |
|---|---|---|
| stream (1) | `hero_stream.c:658` | `hero_stream_open`, `hero_stream_pipe`, and every function below that answers `hero_stream.Stream`: `io/hero_stream.hero:154`, `:156`; `net/hero_stream_net.hero:29`; `tls/hero_tls.hero:97` to `:105`; `ipc/hero_ipc.hero:146`, `:148`; `process/hero_proc.hero:168`; `serial/hero_serial.hero:128`, `:140`; `service/hero_activation.hero:159` |
| net (2) | `hero_net.c:1088` | `net/hero_net.hero:157` to `:203` (seven), `examples/server/net.hero:21` to `:29` (four) |
| poll (3) | `hero_poll.c:886` | `poll/hero_poll.hero:85` |
| proc (4) | `hero_proc.c:1247` | `process/hero_proc.hero:167` |
| tls (5) | `hero_tls.c:1051` | the listeners of `tls/hero_tls.hero:98`, `:100` |
| ipc listener, memory, semaphore, lock (7 to 10) | `hero_ipc.c:919` | `ipc/hero_ipc.hero:145`, `:152`, `:153`, `:162`, `:163`, `:167`; `service/hero_activation.hero:158` |
| crypto (11) | `hero_crypto.c:1090` | `crypto/hero_crypto.hero:84` to `:97` (six) |
| disk map (12) | `hero_disk.c:2430` | `os/hero_disk.hero:218` |
| odbc (13) | `hero_odbc.c:707` | `sql/odbc/hero_odbc.hero:138`, `:139`, `:144` |
| watch (14) | `hero_watch.c:2485` | `fs/watch/hero_watch.hero:52` |
| ui (15) | `hero_ui.c:1870` | `ui/hero_ui.hero:94` |
| audio (16) | `hero_audio.c:775` | `audio/hero_audio.hero:51` |

(All paths of the third column under `rebel/library/0.1.0/files/` but `examples/server/net.hero`.) And
`hero_net_of` (`hero_net.c:3443` to `3470`) ends the NUMBER's own value as a life
(`hero_handle_ended(owed, ...)`, the value being the socket's handle with bit 62 set), so a socket handed
on through its number leaves two values in the set, the number's and, at its close, the socket's, both of
lives that are never issued again. **A server written with Rebel that accepts a connection per request
therefore adds at least one entry per request, for ever, under W**: every request's `Socket` or `Stream`
is a layer handle (the measurement of how many is 4.4's).

## Taken over 2026-12-22, from 00:59 (`date` read `Tue Dec 22 00:59:44 CET 2026`)

The first agent was stopped by an API limit at about 17:38 on 2026-12-21; a second agent continues in
the same worktree and appends below, the sections above standing as written. **Which binary carries
which edit**, read again (`--version`, modification times, `provenance.tree_sources('.')` of
`.claude/hooks/provenance.py`, which printed `75d2b3182a2c5704` at 01:00):

| binary | built | `sources` | carries |
|---|---|---|---|
| `heroes-1` | 17:03 | `6a6f271f7d98b0d9` | the seed, unedited runtime |
| `heroes-2` | 17:08 | `66d3f5af643abfd2` | stage 2 |
| `heroes-3` | 17:12 | `7054be7c6f54261f` | stage 3, the tree at `be08d4de6`, no edit (its own linked runtime unedited) |
| `heroes-4` | 17:23 | `5b53d1a6431af3f7` | W in its runtime, the compiler's note as at `be08d4de6` |
| `heroes-5` | 17:37 | **`75d2b3182a2c5704`**, the tree's key now | W in its runtime **and** the note of `compiler/check/consuming.hero` edited at 17:28 (section 6.3) |

`runtime/parts/alloc.c` was last written at 17:15 and `compiler/check/consuming.hero` at 17:28, both
before `heroes-5`, so `heroes-5` is the tree's compiler and judges everything below unless a row names
another. A program's runtime is the one its build finds (section 3): built from the worktree's root it is
W; built with `HEROES_RUNTIME=.scratch/before/runtime` it is the window, the copy taken before the edit.
`.scratch/counted/runtime` is W plus a temporary counter (section 7.1), never in the tree.

### 4.2, continued: what an entry costs per request, by binding

- **The table of tags** (`runtime/platform/hero_handle_tag.h`, read whole): sixteen numbers, 1 to 16;
  tag 6, `HERO_HANDLE_TAG_TERM`, is named and no member of `runtime/platform/*.c` builds a handle with it
  (`grep -n 'HERO_HANDLE_TAG(HERO_HANDLE_TAG_' runtime/platform/*.c` names fifteen tags, not 6). Its
  comment says why a layer handle never comes back: *"a slot given a new life a hundred thousand times
  a second, every second, reaches it after 127 days, and a slot at it is never issued again"*.
- **What a life costs the set** is the count of ENDS a `consumes` or `transfers` call makes, not the
  count of handles: `hero_handle_ended` marks an address once its life's last reference ends. In Rebel's
  library `transfers` stands on three lines (`grep -rn transfers rebel/library --include='*.hero'`, code
  lines): `net/hero_stream_net.hero:29` (a socket handed into a stream), `tls/hero_tls.hero:104` and
  `:105` (a stream handed into a TLS stream). So one accepted connection read as a stream ends two
  values, the socket's at the transfer and the stream's at its close, and one served over TLS three.
  **That is read from the bindings, not run**: a server driven over loopback was left unrun (the
  coordinator's bound: no network); section 7 measures the file stream, one end a round.
- **Addresses that come back** stay in the set only while the allocator holds them free: SQLite's,
  curl's, `malloc`'s (the first table of 4.2). Their measured bound is section 7.3.

## 5. The ffi-pragmatist's probe, and the shapes beside it (the coordinator's item 3)

**The question**: does a handle arrive from C at an address a `consumes` call ended, in a correct
program, without its mark being cleared? Under the window such a refusal would expire after 2^20 ends;
under W it never does. `fill_reused.hero`, `fill.h` and `alias.h` were copied out of
`.claude/worktrees/275-ffi-pragmatist/p275/h/` by the first agent (`diff` empty against the originals,
read at 01:04). The emitter's rule, read: `compiler/emit/handle_traffic.hero`, `lent` and `handed_out`
(lines 225 to 251 at `be08d4de6`), clears every handle a plain result or a plain `@` cell reaches, a
field of either among them (defect 2255), and an acquisition clears through `hero_handle_acquired_at`
for every handle the type reaches (`emit_each`). Each probe: `heroes-5 check`, then built twice, by
`heroes-5` (W) and by `HEROES_RUNTIME=.scratch/before/runtime ./heroes-3` (the window), and run.

| probe (`.scratch/ffi/`) | how the handle arrives, at an address the program ended | check | window: exit, output | W: exit, output |
|---|---|---|---|---|
| `fill_reused.hero` (the seat's) | C writes it into a struct lent with `@ ... acquires` | 0 | 0, `the cell C wrote into the struct reads 2`, `and was given back` | 0, the same two lines |
| `ret_struct_reused.hero` | C returns it inside a struct by value, `-> Slot acquires` | 0 (after the first agent's `s: Slot @=` became `s =`, refused `never_rebound`) | 0, `the cell C returned inside a struct reads 2`, `and was given back` | 0, the same |
| `kept_result_reused.hero` (new) | a cell the library keeps, made on first ask at the freed address, by a getter `-> Cell borrows` | 0 | 0, `the cell the library keeps reads 7` | 0, the same |
| `kept_field_reused.hero` (new) | the same kept cell written into a struct lent with `@s: Slot borrows` | 0 | 0, `the kept cell C wrote into the struct reads 7` | 0, the same |
| `array_fill_reused.hero` | C writes handles into an array lent with `@` | **1**, `error[ffi_parameter_type]`: *"`Cell` is a handle ... a buffer of them would hand the program pointers no mark began"* | unbuilt: the language has no such binding | unbuilt |
| `renew_in_place.hero` (new) | C ends the cell lent with `@` and writes a new one into it at the same address | **1**, `error[one_mark_per_position]` and `error[cell_cannot_end]` | unbuilt: no such binding | unbuilt |
| the same two shapes without a mark (first drafts of the two new probes) | `-> Cell`, `@s: Slot` | **1**, `error[unmarked_handle_producer]` | unbuilt | unbuilt |

So of the six shapes, four build and every one clears its mark at exit 0 under both runtimes, and two
have no spelling the checker accepts. **No arrival was found that leaves its mark**; that is a statement
about these six, the list being mine (the emitter's three entries, `acquired_at`, `lent`, `retained_at`,
and the shapes of a result, a cell, a field, a borrowed getter, an array and an in-place renewal). Not
probed: a handle C writes into memory reached through a `ptr` (the language gives a `ptr` no handle type
to become), and a handle handed out by C on another thread than the one that reads it (the set is
process-wide and under one lock, read; unrun).

**Defect 3356's two programs** (the brief's general section), copied by the first agent from
`.claude/worktrees/275-spec-warden/build/warden/t/`; the `prog` beside each was the warden's binary,
built with the trunk's runtime, so both were built again here by `heroes-5` (`prog-w`): `d1c` check 0,
run **0**, prints `100` (an ended element, `counters[0]`, read after C handed its address to `again`,
the reuse the set cannot see under either runtime); `d1h` check 0, run **0**, prints `false`
(`counters[0] == nullptr` on the ended element, no copy made). W moves neither; defect 3356 is not
repaired here.

## 6. The growth (the brief's item 3), and the bytes an entry really costs

**The programs**, the first agent's, in `.scratch/growth/`: `growth_bump.hero` opens and closes `LIVES`
lives through `growth_bump.h`, a bump allocator over a static region of 10^7 + 2 nodes that nothing
writes (so its pages stay out of the resident size and what grows is the runtime's alone), and
`growth_malloc.hero` the same through `growth_malloc.h`, `malloc` and `free`, one node open at a time.
Built at 01:05 three times each, one build at a time: `HEROES_RUNTIME=.scratch/before/runtime ./heroes-3`
(the window), `./heroes-5` (W), and `HEROES_RUNTIME=.scratch/counted/runtime ./heroes-5` (W with the
temporary counter: two integers and a destructor that prints, with `HERO_W_COUNT` set, the entries held
at exit, the most held, the slots and the marks; no allocation of its own). Each run
`LIVES=<n> timeout 600 /usr/bin/time -l <binary>`, the script `.scratch/growth/run.sh`, its output
`.scratch/growth/results.txt`, read at 01:09. Every run exited **0** and printed `lives ended: <n>`.

**Peak memory, `maximum resident set size`, in bytes:**

| lives | bump, window | bump, **W** | malloc, window | malloc, **W** |
|---|---|---|---|---|
| 0 | 2,506,752 | 2,523,136 | 2,490,368 | 2,473,984 |
| 10^5 | 5,210,112 | 6,766,592 | 4,407,296 | 2,490,368 |
| 10^6 | 34,504,704 | 36,159,488 | 19,005,440 | 2,490,368 |
| 10^7 | 35,815,424 | **535,085,056** | 19,169,280 | 2,490,368 |

**The set itself under W, by the counter** (`dead set: <held at exit>, <most>, <slots>, <marks>`):

| lives | bump: entries held (= most) | slots | table bytes (slots x 8) | **bytes per entry** | malloc: entries held, most, slots |
|---|---|---|---|---|---|
| 10^5 | 100,000 | 262,144 | 2,097,152 | **20.97** | 3, 3, 16 |
| 10^6 | 1,000,000 | 2,097,152 | 16,777,216 | **16.78** | 3, 3, 16 |
| 10^7 | 10,000,000 | 33,554,432 | 268,435,456 | **26.84** | 3, 3, 16 |

What the two tables say, each a reading of a number above:

- **Where addresses come back the set is bounded, and smaller than the window's.** Through `malloc` W
  holds at most 3 entries in 16 slots (128 bytes) at every size, and the peak stays at 2,490,368 bytes
  from 10^5 to 10^7 lives. The window's peak there grows to 19,169,280 bytes, since its ring keeps 8
  bytes per END, whether or not the address came back, until it holds 2^20 of them.
- **Where addresses never come back the set grows for the life of the process**: one entry per ended
  life, 10^7 entries at 10^7 lives. The table's own bytes are 16.78 to 26.84 per entry at these three
  sizes (8-byte slots at a load of 0.477, 0.381 and 0.298), inside the 16 to 32 section 2 states. The
  peak resident size grows faster than the table: above the zero-lives run it is 42.4, 33.6 and **53.3
  bytes per entry** at 10^5, 10^6 and 10^7 (4,243,456, 33,636,352 and 532,561,920 bytes). At 10^7 the
  peak, 535,085,056 bytes, is within 0.4 % of 512 MiB (536,870,912), the sum of every table the
  doublings made (8 bytes x (16 + 32 + ... + 2^25) slots); that the freed tables stay resident is an
  inference from that number, not a measurement of the allocator.
- **The window's bump peak stops at about 35 MB** from 10^6 on (34,504,704 and 35,815,424 bytes), its
  ring and index both capped (section 2).
- The compiler-engineer's figure, 16 bytes an ended life whose address is never reused, is the table's
  cost at a load of one half; measured here it is 16.78 at 10^6 and 26.84 at 10^7 for the table, and 53.3
  of peak at 10^7. Its condition, *object if a server's dead set passes 10^5 entries and keeps growing*,
  is about a server, which section 7 approaches; the judgement is not this report's.

Correction to section 6's last bullet, the same minute (01:11): the compiler-engineer's condition is
not the brief's restatement I quoted. Its words (`compiler-engineer.md`, lines 1012 and 1013): *"object
if the dead set of a long-running program of `rebel/examples/` (a server, 10^6 requests) is measured
above 10^5 entries and still growing"*. Section 7 says how near to that program this report came.

## 7. Two programs of Rebel's, driven N rounds: the set where layer handles end

Measured from 01:15 to 01:18 on 2026-12-22 (the files' modification times), written at 01:34 (`date`).
At about 01:18 the data volume filled, the work stopped, and the coordinator's message of 01:31 said
40,213 MiB free again; `df -m /System/Volumes/Data` read 39,098 MiB available as this section was
written. Every number below is read from a file the run left in `.scratch/real/bin/`.

**Bound of these runs' output, said as it was**: each run's stdout and stderr went into a file through a
plain `>` and `2>`, no `head -c`, which `.claude/rules/verification.md` § A run that may not end asks.
The files are 20 to 44 bytes of stdout and 831 to 851 bytes of stderr. Every run after this section
goes through `head -c` (section 8 onward), and section 8 reruns the shell's under that bound.

### 7.1 The counter

`.scratch/counted/runtime` is `runtime/` as W leaves it plus nine lines in `parts/alloc.c` (`diff -r`
read at 01:33): two statics, `hero_dead_peak` and `hero_dead_marks_total`, one increment of each in
`hero_dead_mark_locked`, and a `__attribute__((destructor))` that prints, only where `HERO_W_COUNT` is
set, `dead set: <held at exit>, <most held>, <slots>, <marks>` on stderr. It allocates nothing. It is
never in the tree.

**Which runtime each binary carries** is read from its symbol table, `nm <binary> | grep hero_dead`, at
01:33, since the agent that built them left their logs (`*.build`, the compiler's two lines) but not the
commands: `stream_rounds-counted` and `shell-counted` link `hero_dead_count_report`,
`hero_dead_marks_total` and `hero_dead_peak` and no `hero_dead_ring`, so W with the counter;
`shell-window` links `hero_dead_ring`, `hero_dead_ring_cap`, `hero_dead_marks` and
`hero_dead_grow_ring`, and no counter, so the window. Which of my compilers built each is not recorded.

### 7.2 The stream driver: Rebel's `fs.read_bytes`, one stream life a round

`.scratch/real/stream_rounds/main.hero` (beside it `heroes.toml`, Rebel's library by `path`, package
`fs`, and `rounds.h`, which reads `LIVES`): `fs.read_bytes` of one 12-byte file, `LIVES` times, the
bytes summed. Each call opens a stream of the platform layer and closes it, and the stream's handle is a
slot and a life of `hero_stream.c`'s table, a value never handed out twice (section 4.2). Built at 01:09
with W and the counter, run as `LIVES=<n> HERO_W_COUNT=1 timeout 600 /usr/bin/time -l
.scratch/real/bin/stream_rounds-counted`; every run exited **0** and printed `rounds: <n>, bytes:
<12n>`.

| rounds | dead set: held at exit (= most held = marks) | slots | maximum resident set size | peak memory footprint |
|---|---|---|---|---|
| 0 | 0 | 0 | 3,194,880 | 1,622,424 |
| 10^3 | 1,000 | 2,048 | 3,735,552 | 2,015,664 |
| 10^4 | 10,000 | 32,768 | 4,177,920 | 2,458,032 |
| 10^5 | 100,000 | 262,144 | 6,553,600 | 5,095,856 |

**Every stream life ended left one entry, and no entry was cleared**: held at exit equals marks at every
size. At 10^5 the resident size stands 3,358,720 bytes above the run of 0 rounds, 33.6 bytes per entry,
and the footprint 3,473,432 bytes above, 34.7 per entry.

### 7.3 SQLite, where the address comes back: unrun

Section 4.2's *Their measured bound is section 7.3* names a run that was not made.
`.scratch/real/sqlite_rounds/main.hero` (the binding of `examples/sqlite/main.hero` and its
`first_int`, called `LIVES` times over one connection, one statement life a round) was written at 17:36
on 2026-12-21 and never built. The bound measured for addresses an allocator hands back is section 6's
`malloc` column: at most 3 entries in 16 slots at every size.

### 7.4 The shell: `rebel/examples/shell`, unchanged, one stream life a round

`.scratch/real/rounds.sh <n>`, a script the shell runs: `n` rounds of the builtin `read line <
.scratch/real/stream_rounds/one.txt`, a redirection the shell opens and closes, no child process; then
`echo "rounds: $i, the line read: $line"`. `rebel/examples/shell` is built unchanged, with W and the
counter, into `.scratch/real/bin/shell-counted` (01:15), and each run is `HERO_W_COUNT=1 timeout 600
/usr/bin/time -l .scratch/real/bin/shell-counted .scratch/real/rounds.sh <n>`, the script
`.scratch/real/run-shell.sh`, its lines `.scratch/real/shell-counted.txt`.

| rounds | exit | stdout | dead set: held at exit (= most = marks) | slots | maximum resident set size | peak memory footprint |
|---|---|---|---|---|---|---|
| 0 | 0 | `rounds: 0, the line read: ` | 0 | 0 | 5,586,944 | 1,966,488 |
| 10^3 | 0 | `rounds: 1000, the line read: twelve bytes` | 1,000 | 2,048 | 5,931,008 | 2,032,000 |
| 10^4 | 0 | `rounds: 10000, ...` | 10,000 | 32,768 | 6,438,912 | 2,556,312 |
| 10^5 | 0 | `rounds: 100000, ...` | 100,000 | 262,144 | 10,059,776 | 6,275,504 |
| 10^6 | **lost to the disk** | | | | | |

At 10^5 the shell's resident size stands 4,472,832 bytes above its run of 0 rounds, **44.7 bytes per
entry**, and its footprint 4,309,016 above, 43.1 per entry. The tables the doublings made from 16 to
262,144 slots sum to 4,194,176 bytes (8 x (2^19 - 16)), which is near both differences; that the freed
tables stay resident is again an inference from the numbers (section 6), not a reading of the allocator.

**The 10^6 run is lost**: started at 01:18:38 by the same script, it left `shell-counted-1000000.out`
and `.err` at 0 bytes each and the script recorded exit **1**, with the data volume full at that minute.
What exited 1 (the shell, `time`, `timeout` or the redirection) is not known from what it left; no
process of it stood at 01:33 (`pgrep -fl 'shell-counted|shell-window|stream_rounds|275-w'` printed
nothing). It is rerun in section 8 only if `df -m` reads over 25,000 MiB free (the coordinator's bound
of 01:31).

The shell with the window, `.scratch/real/bin/shell-window`, was built at 01:21 and not run before the
stop: section 8.

## From 01:35 on 2026-12-22: every build and run disk-guarded and bounded

Each build and run below goes through `.scratch/real/guarded.sh <label> <file> <command>`: it reads
`df -m /System/Volumes/Data` first, writes the reading to `.scratch/real/df.log` and starts nothing
under 15,000 MiB available (the coordinator's rule of 01:31), and sends the command's stdout and stderr
through `head -c` into one file, 65,536 bytes for a program and 16,777,216 for a harness run, followed
by the line `exit=<status>`. **A harness run is bounded so as not to cut its counts**: the guard hook
refuses a harness run and `head` on one command line, since a cut output hides the verdict
(`.claude/hooks/guard_bash.py`, *A gate's output is never cut*); here the bound sits inside the script,
every harness file below is read whole, and each is said with its size, every one far under its bound,
so no line was cut. The lowest reading of `df.log` is named in each section.

## 8. The shell under the window and under W, one compiler, at 0 to 10^5 rounds

**Built**, one at a time, by `heroes-5` (the tree's compiler: `--version` `sources 75d2b3182a2c5704`,
and `provenance.tree_sources('.')` printed the same at 01:42), from `rebel/examples/shell/main.hero`
unchanged, the runtime chosen by `HEROES_RUNTIME` and nothing else:

| binary | command | exit | runtime, by `nm` |
|---|---|---|---|
| `.scratch/real/bin/shell-window` (01:39) | `HEROES_RUNTIME=.scratch/before/runtime ./heroes-5 build rebel/examples/shell/main.hero -o .scratch/real/bin/shell-window` | 0 | links `hero_dead_ring`: the window |
| `.scratch/real/bin/shell-counted` (01:42) | `HEROES_RUNTIME=.scratch/counted/runtime ./heroes-5 build rebel/examples/shell/main.hero -o .scratch/real/bin/shell-counted` | 0 | links `hero_dead_count_report`, no ring: W with the counter |

Both replace the binaries of the same names section 7 read (whose builder was not recorded).

**Run** from 01:43:18 to 01:44:27, one at a time, by `.scratch/real/run-shell-bounded.sh window counted
-- 0 1000 10000 100000`: each `HERO_W_COUNT=1 timeout 600 /usr/bin/time -l .scratch/real/bin/shell-<v>
.scratch/real/rounds.sh <n>` through `guarded.sh`, into `.scratch/real/bin/b-shell-<v>-<n>.txt` (811 to
902 bytes each). `df.log` read 38,050 MiB at the lowest. Every run exited **0** and printed `rounds:
<n>, the line read: twelve bytes` (`rounds: 0, the line read: ` at 0).

| rounds | window: max resident set | window: peak footprint | **W**: max resident set | **W**: peak footprint | W's set: held (= most = marks), slots |
|---|---|---|---|---|---|
| 0 | 5,619,712 | 1,982,872 | 5,570,560 | 1,950,104 | 0, 0 |
| 10^3 | 5,963,776 | 2,064,792 | 5,914,624 | 2,032,024 | 1,000, 2,048 |
| 10^4 | 6,422,528 | 2,539,952 | 6,471,680 | 2,605,488 | 10,000, 32,768 |
| 10^5 | 8,552,448 | 5,505,456 | **9,961,472** | 5,833,136 | 100,000, 262,144 |

What the table says, each a reading of its numbers:

- **At 10^5 rounds W's peak stands above the window's**: 1,409,024 bytes of resident size and 327,680
  of footprint. Above each one's own run of 0 rounds, the window's resident size grew 2,932,736 bytes
  (29.3 per end) and W's 4,390,912 (43.9 per entry); the footprints 3,522,584 and 3,883,032.
- **Below 2^20 ends the two sets hold the same addresses**: the window forgets an end only once 2^20
  more have come (section 2), and W's counter reads every end still held at exit, 100,000 of 100,000. So
  up to 10^5 rounds the difference is the two shapes' bytes, not what they remember. Where they part is
  past 1,048,576 ends, the window's ring and index capped and W's table still growing: that is the 10^6
  run, section 13.
- **Section 7's W runs reproduce** under the bound and the rebuilt binary: at 10^5, 9,961,472 bytes of
  resident size against 10,059,776 (1.0 % apart) and the same 100,000 entries in 262,144 slots.

## 9. The four `full` goldens that quote the compiler's note

**The note**, `compiler/check/consuming.hero`'s second note on `consumed_borrowed_handle`, edited at
17:28 on 2026-12-21 by the first agent (section 6.3 in the table of 01:00 names this section: there is
no 6.3). `git diff -- compiler/check/consuming.hero`: 7 lines of the comment above `refusal` and the
note's one string.

- **Old** (at `be08d4de6`): *"this refuses the call, not the copy: a copy made BEFORE the call still
  holds the freed address, and the program aborts when that copy is handed to C, before C reads or frees
  it, unless C has handed the same address out again or 1,048,576 more lives have ended since, and then
  the copy reaches C. design.md Part 8 wart 20 states that bound and what stays past it"*
- **New** (W): *"... unless C has handed the same address out again since, and then the copy reaches C.
  design.md Part 8 wart 20 states that limit"*

**Which goldens quote it**: `git grep -l -F '1,048,576 more lives have ended since' --
'tests/golden/**'` names four files, all of `tests/golden/full/`, five lines between them (the
`through-the-dot` case holds two refusals).

**Run** at 01:43:33, `./heroes-5 run tests/harness/main.hero -- ./heroes-5 full fixedbugs-2242` through
`guarded.sh` (df 38,086 MiB), its file `.scratch/suites/full-2242.txt`, 15,214 bytes, read whole:

```
  full (only fixedbugs-2242): 0 passed, 4 failed
harness: 0 passed, 4 failed
exit=1
```

| case (`tests/golden/full/fixedbugs-2242-...`) | lines of `.expected` that differ from what `heroes-5` prints | which |
|---|---|---|
| `a-lent-parameter-ended-is-told-to-drop-its-lent` | 1 (line 7) | the note, old against new |
| `a-wrapper-ending-its-borrowed-handle-is-told-where-the-at-goes` | 1 (line 7) | the note |
| `through-the-dot-the-at-goes-on-the-function-that-borrowed` | 2 (lines 7 and 15) | the note, once per refusal |
| `where-the-group-marks-the-ending-parameter-the-note-leaves-the-call-alone` | 1 (line 14) | the note |

Read by splitting each failure's `--- expected ---` and `--- actual ---` blocks and `diff`ing them: in
every case the only lines that differ are the note's, the old wording expected and the new printed. So
W owes these four `.expected` files their note line, five lines, and nothing else of them moved. They
were not blessed here.

## 10. The `runtime` suite and the `run` form narrowed to `limit-` and to `handle` (the brief's item 4)

Each `./heroes-5 run tests/harness/main.hero -- ./heroes-5 <suite or form> [<word>]` from the worktree's
root through `guarded.sh` with a 16 MiB bound, one at a time, its file under `.scratch/suites/` read
whole. `heroes-5` is the tree's compiler and carries W in its own runtime (section 4's table).

### 10.1 `runtime`, at 01:47:29 (df 37,459 MiB), `.scratch/suites/runtime.txt`, 1,015 bytes

```
  runtime: 20 passed, 2 failed
harness: 20 passed, 2 failed
exit=1
```

- `SKIP runtime/slots`: *clang compiles for darwin-arm64-macosx27.3, where no member opens these
  libraries with `dlopen`, so their slots are the Linux legs' to judge (task 2593)*; not W's.
- `FAIL runtime/alloc`: *the walk found 16 allocation calls inside runtime/parts/alloc.c and had 17*.
  W removed `hero_dead_grow_ring`, whose growth was one of the 17 (its floor, `LEAST_AT_THE_POINT`, at
  `tests/harness/suite_runtime.hero:235` to `:236`, 17 since 2026-11-19). The floor names an expected
  count, so this red is W's text owed in the harness, not a defect of the runtime.
- `FAIL runtime/threads`: *these entries of `SHARED_BY_DECISION` matched nothing in the tree:
  `runtime/parts/alloc.c hero_dead_ring`, `hero_dead_ring_cap`, `hero_dead_marks`*, the three statics W
  removed, named at `tests/harness/suite_runtime.hero:364` to `:366`.

The same two reds and the same counts as the first agent's run of 17:44 on 2026-12-21
(`.scratch/suite-runtime-1.log`, compiler not recorded), which read `darwin-arm64-macosx27.2` in its
skip line where this one reads `27.3`.

### 10.2 `run limit-`, at 01:49:37 (df 37,090 MiB), `.scratch/suites/run-limit.txt`, 863 bytes

```
  run (only limit-): 6 passed, 1 failed
harness: 6 passed, 1 failed
exit=1
```

The one failure is `run/limit-a-copy-read-after-a-million-later-ends-is-not-caught at -O0`, expected
`ends after the target: 1048576` and `the target reads: -1` at exit 0; it printed the first line, then
ended **exit 134** with the panic section 4.1 quotes (`... The handle is at 0x1009a1150`, `at
limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero:31:33`). That is the move W is for; the
case is what W must turn into a refusal pinned at 134 (or retire beside its `dead-` sibling), with its
header, which cites spec § 13 (section 14's list). The other four `limit-*` cases, the reuse of an
address by C (two), the handle C keeps across the release, and the stale copy faulting in C, pass
unchanged.

### 10.3 `run handle`: started, stopped, no count

Started at 01:52:28 (df 36,9xx MiB by the guard's reading before it; `df.log` holds the exact figure),
the same command narrowed to `handle`. A watch of `df` read **15,659 MiB at 01:58:34**, under 16,000,
and 10,556 at 01:59:44, 7,210 at 02:00:42. My worktree's `build/` was 1,695 MiB at 01:59:44 against
1.5 GB at 01:39 and `.scratch/` 72 MiB, so what filled the disk was not this run's own files. The
coordinator's message at about 02:00 named the cause: **every program that aborts on purpose (a
panic, exit 134) leaves a dump of about 24 MB in VS Code's crash-dump folder**, so the `runtime` suite,
`run limit-` (one abort) and above all `run handle`, whose `dead-*` and `fixedbugs-*` cases abort by
design, fed it. **Stopped at 02:00:51** by `kill -TERM` on my own processes alone, the guard script
(98398, 98411), `heroes-5 run` (98413), the harness's binary (1207) and its two children (1208, a
shell; 88322, `./heroes-5 run tests/golden/run/fixedbugs-2364-...hero --sanitize -O0`);
`pgrep -fl 'heroes-5 run|guarded.sh|355f093f74a44245/main|fixedbugs-2364|run handle'` printed nothing
after. `.scratch/suites/run-handle.txt` is **0 bytes**: the harness prints its counts at the end, so
this run gives no count and no verdict. **Nothing was deleted.** `df` read 7,177 MiB at 02:00:54.

## 11. Stopped at 02:00 on 2026-12-22, on the coordinator's word: what is done and what is owed

**Done since 01:31, each written above**: section 7 (the stream driver and the shell at 0 to 10^5 under
W with the counter, the 10^6 shell run lost to the disk); section 8 (the shell under the window and
under W, one compiler, 0 to 10^5, bounded); section 9 (the four `full` goldens, 0 passed and 4 failed,
the note alone moved, five lines); section 10.1 (`runtime`, 20 passed and 2 failed, both on names W
removed); section 10.2 (`run limit-`, 6 passed and 1 failed, the million case now exit 134).

**Owed, in the coordinator's order, none started**:

1. `run handle`, its count line whole: stopped, section 10.3, **unrun**. Its cases abort by design, so
   it feeds the dump folder at about 24 MB an abort.
2. The million case's memory split (section 4.1's *measured in 4.3*): **unbuilt and unrun**. Its plan:
   `.scratch/million/noread.hero` (written at 01:10, `heroes fmt` leaves it unchanged), the same
   1,048,576 ends with no read of the copy, so no abort, built three times, by the window, by W and by
   W with the counter, against the case under W (78,036,992 bytes, section 4.1), which aborts.
3. The sanitizers on the million case, `./heroes-5 build --sanitize` (`-fsanitize=address,undefined
   -fno-sanitize=function`, `compiler/cli/flags.hero:283`): **unbuilt and unrun**. Under W the case
   aborts, so its run leaves a dump.
4. The closing section: the diff of `runtime/` whole, the C lines removed and added (section 3 has the
   counts: 40 added and 77 removed, of them 19 and 41 code lines), what is unrun, and the list of texts
   W must also change. **Unwritten**; the list was read at about 01:52 and stands in
   `.scratch/`-free form here so it is not lost: `seed/heroes.c:2788` (the note's old string, `hero_str_70064dc6`);
   `site/src/html/docs/the-c-boundary.html:174` and `site/src/html/it/docs/the-c-boundary.html:174`
   (the old note quoted); `tests/thesis/contexts/spec-with-one-worked-diagnostic.md:462` and
   `spec-without-productions.md:373` (*or a million other lives have ended*); `docs/design.md:4905` to
   `:4908` (the window's bound and its 16 MiB) and `:4915` (*the same copy read after the window*);
   `spec/heroes-spec.md:497`, § 13 (*or a million other lives have ended*); the four `full`
   `.expected` files (section 9); `tests/golden/run/limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero`
   and `.expected` (section 10.2) and the header of its sibling
   `dead-address-remembered-through-a-million-later-ends.hero:1` to `:11` (*THE WINDOW*, a record,
   corrected underneath); `tests/harness/suite_runtime.hero:235` to `:236` (`LEAST_AT_THE_POINT` 17),
   `:364` to `:366` (the three removed statics), `:367` (*holding the ring slot of its latest end*) and
   `:369` (*never above 2^20*); and, to be read, `runtime/heroes_runtime.h:944` (*`parts/alloc.c` states
   the dead set's bound*, which under W is the machine's memory). The frozen copy
   `tests/golden/recovery/corpus/tests/harness/suite_runtime.hero.frozen:219` to `:221` names the same
   statics and is a frozen corpus, not to be changed.
5. The shell at 10^6 rounds, under the window and under W: **unrun**, owed only over 25,000 MiB free.
   The shell exits 0 at every size run, so these two runs leave no dump.

Also unrun from before 01:31 and not on the coordinator's list: the SQLite driver (section 7.3), a
server driven over the network (section 4.2's 4.4, never written), Linux and Windows.

Correction to 10.3 and 11, the same minute (02:01): the guard read **34524 MiB** before `run handle` started (`.scratch/real/df.log`), not *36,9xx*; and in 11's item 4, *stands in `.scratch/`-free form here so it is not lost* means only that the list is written into this report rather than left in a scratch file. `df` read 11,327 MiB at 02:01:21.

## Taken over again 2026-12-22, from 06:33 (`date` read `Tue Dec 22 06:33:06 CET 2026`)

A third agent continues in the same worktree from section 11's list, the sections above standing as
written. `df -m /System/Volumes/Data` read **134,714 MiB available** at 06:33:06. **Every run below of
a compiled program, a test or a harness goes under the wrapper**
`.claude/worktrees/rattle-ideas-scratch/noexc/noexc`, outermost (around `guarded.sh`) and again
around the command inside it: it clears the task's inherited Mach exception ports and `exec`s, so an
abort reaches no crash handler a parent installed. Read at 06:33:27: `noexc --show` in this shell
printed `2 handler(s) set` (masks `0xc00` and `0x2000`), and `noexc noexc --show` printed `0
handler(s) set`; VS Code's `Crashpad/pending` held 0 files and `Crashpad/completed` 50 files, 2 MiB,
read again after each aborting run below. The binaries are section 4's table's; `heroes-5 --version`
and `provenance.tree_sources('.')` both printed `sources 75d2b3182a2c5704` at 06:34.

The numbering keeps the citations above: section 8 sends the shell's 10^6 run to section 13 and
section 10.2 the list of texts to section 14. Items 1 to 3 are section 12, item 4 is section 14 and
item 5 section 13, written in the coordinator's order, so 14 stands above 13 in this file.

## 12. Items 1 to 3 of section 11

### 12.1 Item 1: `run handle`, whole (written at 07:21)

`noexc .scratch/real/guarded.sh run-handle-2 .scratch/suites/run-handle-2.txt noexc ./heroes-5 run
tests/harness/main.hero -- ./heroes-5 run handle`, with `BOUND=16777216`, from the worktree's root:
started 06:33:49 (the guard read **134,381 MiB**, `df.log`; load averages 11.20 12.68 8.81 by
`uptime`), ended 07:19:57 (`date` in the same command). Its file, 79 bytes, read whole:

```
  run (only handle): 306 passed, 0 failed
harness: 306 passed, 0 failed
exit=0
```

What it selected, counted from the tree: 302 single-file cases whose names hold `handle` and 4
`.case/` directories (two of `fixedbugs-2552`, two of `fixedbugs-2692`), 306. **W moves none of the
`handle` cases**, the `dead-*` ones that pin a refusal at exit 134 among them. The first agent's run
of 01:52 (section 10.3, `.scratch/suites/run-handle.txt`, 0 bytes) stays as it was.

**The dump folder**: VS Code's `Crashpad/pending` held 0 files before (06:33:27), at every reading of a
watch every 30 s (06:36 to 07:17, 0 bytes each) and after (07:20:40, 0 files); `Crashpad/completed` 50
files before and 50 after (its size read 2 MiB by `du -sm` before and 1,596 KiB by `du -sk` after, two
units of one folder, not a change measured). `df` read 125,221 MiB available at 07:20:40, 9,160 MiB
less than at the start, and `build/` grew from 1,720 MiB (06:34) to 1,918 (06:46, the watch's last
reading of it); what else took the rest is not measured (other sessions share this disk).

Correction to 12.1's heading, the same minute: `date` read **07:20:55** as it was written, not 07:21.

### 12.2 Item 2: the million case's memory split, the set against the abort (written from 07:22)

**The programs.** `.scratch/million/noread.hero` (section 11's item 2): the case's 1,048,576 ends after
the target, the target's own end before them, and no read of the copy, so no abort; its header
`noread.h` is the case's header byte for byte (`diff` empty at 06:3x). `.scratch/from-scratchpad/noread.before`,
which the coordinator moved into the tree at 07:01, is the same source text (`diff` empty), not a
binary. The script is `.scratch/million/split.sh`.

**Built** at 07:21:03 to 07:21:08 by `heroes-5`, one at a time through `guarded.sh` (df 125,180 to
125,169 MiB), each exit 0 and printing only its `wrote` line; the runtime by `HEROES_RUNTIME` and
nothing else, checked by `nm`:

| binary (`.scratch/bin/`) | source | runtime | `nm` names |
|---|---|---|---|
| `noread-window` | noread | `.scratch/before/runtime`, the window | `hero_dead_ring` |
| `noread-w` | noread | `runtime/`, W | neither |
| `noread-counted` | noread | `.scratch/counted/runtime`, W with the counter | `hero_dead_count_report` |
| `case-window` | the case | the window | `hero_dead_ring` |
| `case-w` | the case | W | neither |

**Run** at 07:21:16 to 07:21:19, each twice, alternating, `noexc guarded.sh <label> <file> env
[HERO_W_COUNT=1] noexc timeout 600 /usr/bin/time -l <binary>`, the files
`.scratch/million/out/r-<binary>-<1|2>.txt` (815 to 1,286 bytes, read whole). The durations `time`
prints are not written (latency unrun).

| binary | exit | stdout and stderr | max resident set (run 1, run 2) | peak footprint (run 1, run 2) |
|---|---|---|---|---|
| `noread-window` | 0, 0 | `ends after the target: 1048576` | 43,270,144, 43,270,144 | 42,385,816, 42,385,816 |
| `case-window` | 0, 0 | that line, then `the target reads: -1` | 43,270,144, 43,270,144 | 42,402,224, 42,385,816 |
| `noread-w` | 0, 0 | `ends after the target: 1048576` | 78,086,144, **78,102,528** | 77,218,224, 77,234,608 |
| `noread-counted` | 0, 0 | that line, then `dead set: 1048577 held at exit, 1048577 at most, 4194304 slots, 1048577 marks` | 78,102,528, 78,102,528 | 77,251,016, 77,251,016 |
| `case-w` | **134**, 134 | that line, then section 4.1's panic (`The handle is at 0x104929150`, then `0x1001f9150`), `at ...hero:31:33` | **78,102,528**, 78,102,528 | 77,218,224, 77,218,224 |

What the table says, each a reading of its numbers:

- **The abort costs nothing measurable; the whole rise is the set.** Under W the case that aborts and
  the program that does not read the same peak, 78,102,528 bytes, in three of four runs, the fourth
  one page (16,384 bytes) lower. Under the window the two read 43,270,144 each. So of the case's rise,
  **34,832,384 bytes** above the window on the same program, none is the panic's reporting, and the
  compiler-engineer's figure, under 64 MiB (67,108,864 bytes), is passed by 10,993,664 bytes with no
  abort at all. Section 4.1's sentence *"What of it is the set and what the abort's own reporting is
  measured in 4.3"* is answered here: all of it is the set (there is no 4.3; this is that measurement).
- **The case lands on a doubling.** The counter reads 1,048,577 entries (the target and the 1,048,576
  after it) in **4,194,304 slots**: by the mark's rule, read in `hero_dead_mark_locked` (section 5's
  diff), the table doubles when `(count + 1) * 2 > cap`, so the 1,048,577-th entry finds 2,097,152
  slots at a half and doubles them. The table is 33,554,432 bytes, **32.0 bytes per entry** at a load of
  0.25, the top of section 2's range. That one end fewer (the `dead-` sibling's 1,048,576 entries) leaves
  2^21 slots, 16 MiB, is read from that rule and not run.
- **Every table the doublings made** sums to 8 x (16 + 32 + ... + 2^22) = 67,108,736 bytes under W,
  and under the window to 33,554,240 (the ring's 8 x (16 + ... + 2^20) = 16,777,088 and the index's
  4 x (16 + ... + 2^21) = 16,777,152); their difference, 33,554,496, is within 1,277,888 bytes of the
  measured 34,832,384. The peak at the last doubling's instant, were the freed tables given back, would
  differ by 29,360,128 (W's 16 MiB old beside 32 new, against the window's 8 MiB ring beside 4 old and 8
  new of index). The first is the nearer; that the freed tables stay resident is again an inference
  from these numbers (sections 6 and 7.4), not a reading of the allocator.

### 12.3 Item 3: the sanitizers on the million case (written from 07:22)

**Built** at 07:21:45 by `heroes-5 build <source> --sanitize -o <binary>` (`-fsanitize=address,undefined
-fno-sanitize=function`, `compiler/cli/flags.hero:282` to `:284`), through `guarded.sh` (df 125,117 to
125,100 MiB), each exit 0 and printing only its `wrote` line; `nm` names `__asan_init` and
`__ubsan_handle_add_overflow` in all four and `hero_dead_ring` in the two built with the window.
**Run** once each at 07:21:56 to 07:22:00, as in 12.2; files `.scratch/million/out/r-<binary>-1.txt`.

| binary | exit | stdout and stderr | max resident set | peak footprint |
|---|---|---|---|---|
| `case-w-asan` | **134** | `ends after the target: 1048576`, then the same panic (`The handle is at 0x1028a9160`), `at ...hero:31:33` | 105,463,808 | 105,877,320 |
| `case-window-asan` | 0 | that line, then `the target reads: -1` | 67,846,144 | 68,259,632 |
| `noread-w-asan` | 0 | `ends after the target: 1048576` | 105,349,120 | 105,779,016 |
| `noread-window-asan` | 0 | the same | 67,862,528 | 68,292,400 |

`grep -i -E 'AddressSanitizer|runtime error|UndefinedBehavior|SUMMARY'` over every file of
`.scratch/million/out/` matched nothing (exit 1, 07:22:03): **no sanitizer report** on any of the
four. Under `--sanitize` W refuses the copy as it does plain, the runtime's panic at exit 134, and the
window lets it through to C's `-1` at exit 0, as the case's header says (*"plain and under `--sanitize`
alike, since the pool is static and ASan sees nothing freed"*). W's rise over the window is 37,617,664
bytes on the case and 37,486,592 on the program with no read.

**The dump folder** after 12.2 and 12.3, three aborts under the wrapper: `Crashpad/pending` 0 files
(read after each batch of runs, the last at 07:22).

Corrections to 12.2 and 12.3, the same minute (`date` 07:22:5x): in 12.2, *"section 5's diff"* is wrong,
section 5 being the ffi-pragmatist's probe; the diff stands in section 14 (and section 3's *"The whole
diff is section 5"* is wrong the same way). In 12.3 the flags are `compiler/cli/flags.hero:283`, in
`function sanitizers` at `:281`, as section 11 said, not *`:282` to `:284`*.

Corrections to the two corrections above, the same minute: the one beneath 12.2 and 12.3 was written
when `date` read **07:22:47**, not *07:22:5x*; and 12.2's *"`diff` empty at 06:3x"* is a time not read:
that `diff` ran in this session between the readings 06:33:49 and 06:35:03.

## 14. Item 4: the closing section (written from 07:24)

### 14.1 The diff of `runtime/`, whole

Read at 07:24 in `275-w`, against `be08d4de6`. `git diff --stat -- runtime`:

```
 runtime/parts/alloc.c | 117 +++++++++++++++++---------------------------------
 1 file changed, 40 insertions(+), 77 deletions(-)
```

**Lines**: 40 added and 77 removed (`git diff --numstat -- runtime`), one file. **Code lines**, by
`git diff -U0 -- runtime` with comment-only lines (`grep -v -E '^\s*(/\*|\*|//)'`) and blank lines left
out: **19 added and 41 removed**, as section 3 counted at 17:15 on 2026-12-21, counted again here. The
compiler-engineer's estimate was *about 25 C lines*; W as built is 19 code lines added. Beside it,
outside `runtime/`, `compiler/check/consuming.hero` (the note, section 9): `git diff --numstat` 8 added,
6 removed. No other tracked path differs (`git status --short`: those two files modified, the rest
untracked binaries and `.scratch/`).

The diff (`git diff -- runtime`, 177 lines):

```diff
diff --git a/runtime/parts/alloc.c b/runtime/parts/alloc.c
index 4f3281436..15b0844a4 100644
--- a/runtime/parts/alloc.c
+++ b/runtime/parts/alloc.c
@@ -1093,41 +1093,24 @@ void *hero_handle_dead(void) {
  * and under `--sanitize` ASan's quarantine keeps the address from coming back,
  * so the copy is caught there too (the critic's `sqlite_copy_reuse`, run).
  *
- * A WINDOW OF THE LAST 2^20 ENDS, and the bound is exact, which the shape it
- * replaced was not. An address is remembered from the end that marked it
- * until C hands it out again or 2^20 = 1,048,576 more lives have ended,
- * whichever comes first: a copy is refused through 1,048,575 later ends and
- * not at the 1,048,576-th, whatever else the program does. The memory is at
- * most 16 MiB held (the ring, 2^20 addresses of 8 bytes, and the index,
- * 2^21 slots of 4) and 20 MiB for the one instant the index doubles to its
- * last size beside its old copy. Both grow by doubling from 16 entries, so a
- * program that gives back a hundred handles pays for a hundred.
+ * NO WINDOW (panel 275's route W, provisional): an address is remembered from
+ * the end that marked it until C hands it out again, however many lives end
+ * after it. Until then the set kept the last 2^20 ends, a ring beside this
+ * index, and a copy read after 1,048,576 later ends reached C unrefused
+ * (`limit-a-copy-read-after-a-million-later-ends-is-not-caught`). The price
+ * is memory with no bound but the machine's: 16 to 32 bytes per address held
+ * (8-byte slots at a load between a quarter and a half), 48 for the instant
+ * a doubling holds the old table beside the new. An allocator that hands
+ * addresses out again bounds it by its own count of freed blocks; one that
+ * never does grows it for the life of the process, and a full memory is
+ * `out of memory`, an abort, where a forgotten address was a silent read.
  *
- * WHAT IT REPLACED, measured by the landing's skeptic and then here
- * (2026-09-25): two generations of 2^20 addresses, dropped whole in turn.
- * Stated as *at most 2 x 16 MiB*, it allocated 40 MiB at the second
- * generation's last doubling, 16 held beside 8 and 16 in flight, and the
- * process peaked at 49.47 MiB resident with the allocator keeping the
- * smaller tables it had freed; stated as *remembered for at least 2^20 later
- * ends*, an address marked last in its generation was forgotten at the
- * 1,048,576-th. A generation's window depends on where in it the address
- * fell; a ring's does not.
- *
- * THE SHAPE. `hero_dead_ring[k & (W - 1)]` is the address the k-th mark
- * ended, so the ring's slot for a mark is its sequence number modulo the
- * window, and the mark W ends older than the newest is the one the next
- * mark overwrites. `hero_dead_index` is open addressing over the ring, one
- * slot per dead address holding the ring slot of its LATEST mark plus one
- * (0 is empty), compared through the ring, so four bytes a slot rather than
- * sixteen. A mark that leaves the window takes its index entry with it only
- * if the entry still points at it: the address may have been handed out
- * again since (the entry is gone) or given back again (the entry points at
- * the newer mark, which stays). All of it is under the live set's lock. */
-#define HERO_DEAD_WINDOW ((size_t)1 << 20)
-static const void **hero_dead_ring = NULL;
-static size_t hero_dead_ring_cap = 0;
-static uint64_t hero_dead_marks = 0;
-static uint32_t *hero_dead_index = NULL;
+ * THE SHAPE. `hero_dead_index` is open addressing over the dead addresses
+ * themselves, NULL empty (`hero_handle_ended` never marks a NULL), grown by
+ * doubling from 16 slots before it passes half full and never shrunk, so a
+ * lookup compares each slot it passes in place. All of it is under the live
+ * set's lock. */
+static const void **hero_dead_index = NULL;
 static size_t hero_dead_index_cap = 0;
 static size_t hero_dead_count = 0;
 
@@ -1135,25 +1118,28 @@ static size_t hero_dead_home(size_t cap, const void *h) {
     return (size_t)(((uintptr_t)h * (uintptr_t)0x9E3779B97F4A7C15u) >> 32) & (cap - 1);
 }
 
-/* The index slot of `h`: the one holding its entry, or the empty one where
- * it would go. The load stays at half or less, so the walk ends. */
+/* The index slot of `h`: the one holding it, or the empty one where it would
+ * go. The load stays at half or less, so the walk ends. */
 static size_t hero_dead_find(const void *h) {
     size_t i = hero_dead_home(hero_dead_index_cap, h);
-    while (hero_dead_index[i] != 0 && hero_dead_ring[hero_dead_index[i] - 1] != h)
-        i = (i + 1) & (hero_dead_index_cap - 1);
+    while (hero_dead_index[i] != NULL && hero_dead_index[i] != h) i = (i + 1) & (hero_dead_index_cap - 1);
     return i;
 }
 
+/* The set has no bound but the machine's, so a doubling asks the arithmetic
+ * first: a capacity whose bytes would wrap `size_t` is out of memory, never a
+ * small table written past its end. */
 static void hero_dead_grow_index(void) {
+    if (hero_dead_index_cap > SIZE_MAX / 2 / sizeof(const void *)) hero_panic("out of memory");
     size_t cap = hero_dead_index_cap == 0 ? (size_t)HERO_HANDLES_MIN : hero_dead_index_cap * 2;
-    uint32_t *fresh = (uint32_t *)hero_malloc_raw(cap * sizeof(uint32_t));
-    for (size_t i = 0; i < cap; i++) fresh[i] = 0;
+    const void **fresh = (const void **)hero_malloc_raw(cap * sizeof(const void *));
+    for (size_t i = 0; i < cap; i++) fresh[i] = NULL;
     for (size_t i = 0; i < hero_dead_index_cap; i++) {
-        uint32_t entry = hero_dead_index[i];
-        if (entry == 0) continue;
-        size_t j = hero_dead_home(cap, hero_dead_ring[entry - 1]);
-        while (fresh[j] != 0) j = (j + 1) & (cap - 1);
-        fresh[j] = entry;
+        const void *h = hero_dead_index[i];
+        if (h == NULL) continue;
+        size_t j = hero_dead_home(cap, h);
+        while (fresh[j] != NULL) j = (j + 1) & (cap - 1);
+        fresh[j] = h;
     }
     volatile sig_atomic_t *inside = hero_alloc_enter();
     free(hero_dead_index);
@@ -1162,31 +1148,18 @@ static void hero_dead_grow_index(void) {
     hero_dead_index_cap = cap;
 }
 
-/* Until the window is full the ring only fills, from slot 0, so a doubling
- * copies it as it stands. */
-static void hero_dead_grow_ring(void) {
-    size_t cap = hero_dead_ring_cap == 0 ? (size_t)HERO_HANDLES_MIN : hero_dead_ring_cap * 2;
-    const void **fresh = (const void **)hero_malloc_raw(cap * sizeof(const void *));
-    for (size_t i = 0; i < hero_dead_ring_cap; i++) fresh[i] = hero_dead_ring[i];
-    volatile sig_atomic_t *inside = hero_alloc_enter();
-    free(hero_dead_ring);
-    hero_alloc_leave(inside);
-    hero_dead_ring = fresh;
-    hero_dead_ring_cap = cap;
-}
-
 /* Backward-shift deletion, for the live set's reason: tombstones would fill
  * a long-running program's table. */
 static void hero_dead_remove_at(size_t hole) {
     size_t scan = (hole + 1) & (hero_dead_index_cap - 1);
-    hero_dead_index[hole] = 0;
-    while (hero_dead_index[scan] != 0) {
-        size_t home = hero_dead_home(hero_dead_index_cap, hero_dead_ring[hero_dead_index[scan] - 1]);
+    hero_dead_index[hole] = NULL;
+    while (hero_dead_index[scan] != NULL) {
+        size_t home = hero_dead_home(hero_dead_index_cap, hero_dead_index[scan]);
         size_t from_hole = (scan - hole) & (hero_dead_index_cap - 1);
         size_t from_home = (scan - home) & (hero_dead_index_cap - 1);
         if (from_home >= from_hole) {
             hero_dead_index[hole] = hero_dead_index[scan];
-            hero_dead_index[scan] = 0;
+            hero_dead_index[scan] = NULL;
             hole = scan;
         }
         scan = (scan + 1) & (hero_dead_index_cap - 1);
@@ -1196,32 +1169,22 @@ static void hero_dead_remove_at(size_t hole) {
 
 /* Called with the lock held, at every end that closes a life. */
 static void hero_dead_mark_locked(const void *h) {
-    uint64_t seq = hero_dead_marks++;
-    size_t slot = (size_t)(seq & (uint64_t)(HERO_DEAD_WINDOW - 1));
-    if (seq >= (uint64_t)HERO_DEAD_WINDOW) {
-        /* The mark 2^20 ends older leaves the window, and its address with it
-         * unless the address was handed out or given back again since. */
-        size_t i = hero_dead_find(hero_dead_ring[slot]);
-        if (hero_dead_index[i] == (uint32_t)slot + 1) hero_dead_remove_at(i);
-    } else if (slot == hero_dead_ring_cap) {
-        hero_dead_grow_ring();
-    }
-    hero_dead_ring[slot] = h;
     if (hero_dead_index_cap == 0 || (hero_dead_count + 1) * 2 > hero_dead_index_cap) hero_dead_grow_index();
     size_t i = hero_dead_find(h);
-    if (hero_dead_index[i] == 0) hero_dead_count++;
-    hero_dead_index[i] = (uint32_t)slot + 1;
+    if (hero_dead_index[i] != NULL) return;
+    hero_dead_index[i] = h;
+    hero_dead_count++;
 }
 
 static void hero_dead_clear_locked(const void *h) {
     if (hero_dead_index_cap == 0) return;
     size_t i = hero_dead_find(h);
-    if (hero_dead_index[i] != 0) hero_dead_remove_at(i);
+    if (hero_dead_index[i] != NULL) hero_dead_remove_at(i);
 }
 
 static int hero_dead_holds_locked(const void *h) {
     if (hero_dead_index_cap == 0) return 0;
-    return hero_dead_index[hero_dead_find(h)] != 0;
+    return hero_dead_index[hero_dead_find(h)] != NULL;
 }
 
 /* THE TWO REPORTS, and the shape of the crossing goes in the sentence:
```

What the diff does, read from it: the ring, its capacity, the count of marks, `HERO_DEAD_WINDOW` and
`hero_dead_grow_ring` go; the index holds each dead address itself, `NULL` empty; a mark inserts it if
absent and evicts nothing; a clear and a lookup are as before with the address compared in place; and
the doubling asks first whether the new capacity's bytes would wrap `size_t`. One property read from
it and not run on its own: `hero_dead_mark_locked` tests the load before it looks the address up, so a
mark of an address already held can double the table once where nothing is inserted (the count does
not move); today's mark did the same (the `-` lines show the same test before `hero_dead_find`).

### 14.2 What W must also change, beside `runtime/` (verified in this tree between 06:33:49 and 07:24)

Each line read with `git grep` or `sed` in `275-w` at `be08d4de6`; section 11's list checked again by
a wider `git grep -E` over every tracked file but `docs/panel/`, `docs/records/`, `docs/measurements/`,
`docs/learn/`, `tests/golden/recovery/` and `tests/thesis/held-out/` (an archive its instrument alone
opens, left unopened). Changed here: only the first entry.

1. **`compiler/check/consuming.hero`**, the second note of `consumed_borrowed_handle` and the comment
   above `refusal` (lines 183 to 189 here): **changed in this tree** (section 9), the note's
   *"or 1,048,576 more lives have ended since"* and *"states that bound and what stays past it"*
   removed. **Beside this entry, as read and not rebuilt**: at `main` (`87fcec621`, `git show
   main:compiler/check/consuming.hero`) the note is still spelled inline, at line 213, its comment at
   lines 184 to 186; commit **`56df307b7`** (2026-12-22 01:00:51 +0100, *"defect 3360, a callback C
   calls is told to give the handle back where the program holds it"*) spells it once, in a new
   `function second_note() -> str`, called from two places, with a test asserting `told.notes[1] ==
   second_note()`. My tree `be08d4de6` predates it (`git merge-base --is-ancestor 56df307b7 be08d4de6`:
   not an ancestor). **And, read between 06:33:49 and 06:35:03, `56df307b7` was not an ancestor of
   `main` nor of `origin/main`**; `git branch -a --contains` named `dt-floor`, `dt-handle` and `r-dt`.
   So *"on the trunk since 56df307b7"* did not hold at that reading; wherever it lands, W's wording goes
   into `second_note()`'s one string, and that commit's test compares the function with itself, so it
   moves with it.
2. **`seed/heroes.c:2788`**, `hero_str_70064dc6`, the note's old string: regenerated with the seed, never
   edited by hand; until then the compiler clang makes of the seed prints the old note.
3. **`tests/golden/full/`**, four `.expected` files, five lines (section 9: 0 passed, 4 failed, the note
   alone moved).
4. **`tests/golden/run/limit-a-copy-read-after-a-million-later-ends-is-not-caught`**: its `.expected`
   (exit 0 and `the target reads: -1` become the panic at 134, sections 10.2 and 12.2) and its header,
   which cites spec § 13 and says *"If the window grows, this case goes red"*; and its `.h`, whose comment
   says the pool is *"big enough for the dead set's whole window"*. Its emission,
   `tests/emission/run-limit-...-is-not-caught.c`, moves only if the `.hero`'s lines move (the `#line`
   directives). `tests/golden/` being a record, the headers are corrected underneath, not rewritten.
5. **`tests/golden/run/dead-address-remembered-through-a-million-later-ends.hero:1` to `:11`** (*"THE
   WINDOW, at its last end ... the most the window promises"*) and its `.h`'s same pool comment: still
   true at exit 134 under W (section 12.1: every `handle` case passes, and this one is selected by
   `dead-`... it is among the `run limit-`/`handle` runs only by name? read: its name holds neither
   `limit-` nor `handle`, so **no run here selected it**: unrun under W), their reason corrected underneath.
6. **`tests/harness/suite_runtime.hero`**: `:235` to `:236`, `LEAST_AT_THE_POINT` 17, now 16 (section
   10.1), with a line in the floor's history above it, `:222` to `:224` naming *"panel 177's dead set:
   one `hero_malloc_raw` in its growth"*; `:364` to `:366`, the three statics W removed, `SHARED_BY_DECISION`;
   `:367`, `hero_dead_index`'s row (*"one slot per dead address holding the ring slot of its latest end
   ... at most 2^21 slots of 4 bytes"*); `:369`, `hero_dead_count`'s (*"never above 2^20"*).
7. **`spec/heroes-spec.md:497`**, § 13 FFI, *"unless C has since handed its address out again or a
   million other lives have ended"*: a sentence of the spec, so a sitting's (CLAUDE.md § 4).
8. **`tests/thesis/contexts/spec-with-one-worked-diagnostic.md:462`** and
   **`spec-without-productions.md:373`**: the same clause, in the spec's two copies the thesis
   instrument hands a model.
9. **`docs/design.md:4905` to `:4908`** (*"or 2^20 = 1,048,576 more lives have ended, in at most 16 MiB
   (20 for the instant its index doubles ... refused through 1,048,575 later ends)"*) and **`:4915`**
   (*"the same copy read after the window, once a million other lives have ended"*), Part 8 wart 20.
10. **`site/src/html/docs/the-c-boundary.html:174`** and **`site/src/html/it/docs/the-c-boundary.html:174`**:
    the old note quoted on the site, in both editions; a push carrying them publishes the site.
11. **`runtime/heroes_runtime.h:944`**, *"`parts/alloc.c` states the dead set's bound"*: read, and
    still true in the sense W's comment gives it (*"memory with no bound but the machine's"*); whether
    to reword it is not this report's.
12. **Not to be changed**: `tests/golden/recovery/corpus/tests/harness/suite_runtime.hero.frozen:219`
    to `:224`, `.../run/limit-...-is-not-caught.hero.frozen` and `.../run/dead-address-...-ends.hero.frozen`,
    a frozen corpus; and the records under `docs/panel/`, `docs/records/` and `docs/measurements/`.

### 14.3 What stays unrun, every claim of this report that no command here settled

- **Linux and Windows**: every build and run in this report is on this Mac, darwin arm64. Unrun.
- **Every duration**: no latency of a mark, a lookup or a doubling was measured (`latency unrun`);
  the `real` lines `time` printed are not written.
- **The `dead-address-remembered-through-a-million-later-ends` case under W**: its name holds neither
  `limit-` nor `handle`, so none of the narrowed runs selected it. Unrun under W; that its table stays
  at 2^21 slots is read from the mark's rule (12.2), not run.
- **Suites the `runtime/**` row owes and the coordinator's list did not**: `emission`, `run` whole, the
  compiler's own tests (`compiler/check/consuming.hero` moved), the net's own tests (the harness's
  floor and names owe edits), the full net. Unrun. Run: `runtime` (20 and 2), `run limit-` (6 and 1),
  `run handle` (306 and 0), `full fixedbugs-2242` (0 and 4).
- **The seed**: not regenerated; its fixpoint over W unrun.
- **The texts of 14.2**: none changed but the first; the four `full` goldens not blessed; the `limit-`
  case not turned into a refusal.
- **A real server**: the compiler-engineer's condition names a long-running program of
  `rebel/examples/`, a server, at 10^6 requests; none was driven (no network, the coordinator's bound).
  What a request costs the set (one end a stream, two a socket read as a stream, three over TLS) is
  read from the bindings (4.2), not run. The nearest run is the shell (sections 7.4, 8 and 13).
- **SQLite's statements** (7.3): the driver written, never built or run.
- **A handle C hands out on one thread and the program reads on another** (section 5): unrun.
- **That the freed tables stay resident** (sections 6, 7.4, 12.2): an inference from the peaks, not a
  reading of the allocator.
- **The sanitized runs** (12.3) ran once each; the plain ones (12.2) twice.

### 14.4 The `dead-` cases under W, run, and two corrections to 14.2 and 14.3 (written at 07:27)

**Run** at 07:24:51 to 07:26:58: `noexc .scratch/real/guarded.sh run-dead .scratch/suites/run-dead.txt
noexc ./heroes-5 run tests/harness/main.hero -- ./heroes-5 run dead-` with `BOUND=16777216` (df
124,790 MiB). Its file, 76 bytes, read whole:

```
  run (only dead-): 26 passed, 0 failed
harness: 26 passed, 0 failed
exit=0
```

The 26: the 22 cases whose names open `dead-`, `dead-address-remembered-through-a-million-later-ends`
among them, and four whose names hold `dead-` further in (`fixedbugs-2258-...`, `fixedbugs-263-...`,
`fixedbugs-3321-a-dead-handle-...`, `place-a-dead-handle-handed-to-c-names-the-call`). So **the `dead-`
sibling passes under W**, its refusal at exit 134 after 1,048,575 later ends unchanged.
`Crashpad/pending` held 0 files after it.

**Correction to 14.2's entry 5**, which as written breaks off mid-sentence. It should read: *the header
of `dead-address-remembered-through-a-million-later-ends.hero`, lines 1 to 11 (THE WINDOW, at its last
end ... the most the window promises), and its `.h`'s comment on the pool (big enough for the dead
set's whole window): the case still passes under W (this section), and what is no longer true is its
reason, which is corrected underneath its header, `tests/golden/` being a record.*

**Correction to 14.2's entry 1**: in this tree the comment above `refusal` runs from line 183 to line
190 and the note is at line 215; at `main` the comment runs from 183 to 189, the bound at lines 185
and 186, and the note is at line 213 (`grep -n`, 07:24), not *"lines 184 to 186"*.

**Correction to 14.3**: its third bullet (*the `dead-...-ends` case under W: unrun*) is answered by this
section: run, passed. The rest of 14.3 stands.

## 13. Item 5: the shell at 10^6 rounds under the window and under W, and at 2 x 10^6 (written from 07:39)

**The disk**: the runner read `df` before each run and started none at or under 25,000 MiB; it read
136,027, 136,027, 135,970 and 135,331 MiB (`.scratch/real/df.log`, 07:27:40 to 07:34:46).

**The binaries** are section 8's, unchanged since (`ls -la`: 01:39 and 01:42), built by `heroes-5` from
`rebel/examples/shell/main.hero` unchanged: `shell-window` links `hero_dead_ring` (the window),
`shell-counted` links `hero_dead_count_report` (W with the counter), `nm` read again at 07:27.

**The runner**, `.scratch/real/run-shell-noexc.sh`, is section 8's `run-shell-bounded.sh` with the
wrapper directly around `timeout`, the timeout 1,800 s, and the 25,000 MiB bound; run itself under the
wrapper: `noexc .scratch/real/run-shell-noexc.sh window counted -- 1000000`, then the same with
`2000000`, each run `guarded.sh <label> <file> env HERO_W_COUNT=1 noexc timeout 1800 /usr/bin/time -l
.scratch/real/bin/shell-<v> .scratch/real/rounds.sh <n>`, its output through `head -c 65536` into
`.scratch/real/bin/b-shell-<v>-<n>.txt` (829 to 907 bytes, read whole). The four ran one at a time from
07:27:40 to 07:38:08. The runner's own last line, `runner exit=1`, is its final `[ -n "$left" ]` test
finding no process left running (`pgrep -fl 'bin/shell-'` printed nothing at 07:39), not a run's status.

**Why 2 x 10^6 as well**: the shell ends one stream life a round (section 7.4: 1,000 entries at 10^3
rounds), so 10^6 rounds are 10^6 ends, fewer than the window's 2^20 = 1,048,576; at 10^6 the window
has forgotten nothing yet and both sets hold the same addresses (section 8's second bullet). The run
section 8 calls *where they part* is past 1,048,576 ends, so 2 x 10^6 was run beside the 10^6 asked for.

| rounds | exit, stdout (both) | window: max resident set | window: peak footprint | **W**: max resident set | **W**: peak footprint | W's set: held (= most = marks), slots |
|---|---|---|---|---|---|---|
| 0 (section 8) | 0 | 5,619,712 | 1,982,872 | 5,570,560 | 1,950,104 | 0, 0 |
| 10^5 (section 8) | 0 | 8,552,448 | 5,505,456 | 9,961,472 | 5,833,136 | 100,000, 262,144 |
| **10^6** | 0, `rounds: 1000000, the line read: twelve bytes` | 37,912,576 | 34,030,000 | **39,518,208** | 35,652,016 | **1,000,000**, 2,097,152 |
| **2 x 10^6** | 0, `rounds: 2000000, the line read: twelve bytes` | 37,994,496 | 34,374,064 | **73,121,792** | 69,272,008 | **2,000,000**, 4,194,304 |

What the table says, each a reading of its numbers:

- **At 10^6 rounds** W's peak stands 1,605,632 bytes of resident size (1,622,016 of footprint) above the
  window's, both sets holding every address ended: W's counter reads 1,000,000 of 1,000,000 marks held.
- **Past the window the two part.** From 10^6 to 2 x 10^6 rounds the window's peak moves 81,920 bytes
  (37,912,576 to 37,994,496), its ring and index capped; W's grows 33,603,584 bytes (39,518,208 to
  73,121,792), and its set to 2,000,000 entries, every end held, none cleared. At 2 x 10^6 W stands
  **35,127,296 bytes** of resident size above the window (34,897,944 of footprint).
- **Per entry**: above its own run of 0 rounds W's resident size grew 33,947,648 bytes at 10^6 (33.95 a
  entry) and 67,551,232 at 2 x 10^6 (33.78 a entry); its footprint 33.70 and 33.66 a entry. The table
  itself is 16.78 bytes a entry at both sizes (2,097,152 and 4,194,304 slots of 8 bytes, a load of
  0.477). The sums of every table the doublings made, 33,554,304 bytes to 2^21 slots and 67,108,736 to
  2^22, are within 393,344 and 442,496 bytes of the two growths; that the freed tables stay resident is,
  as in sections 6, 7.4 and 12.2, an inference from these numbers.
- **The compiler-engineer's condition** names *a long-running program of `rebel/examples/` (a server,
  10^6 requests)* whose dead set is *measured above 10^5 entries and still growing*. The shell is a
  program of `rebel/examples/`, unchanged, and not a server: at 10^6 rounds its set held 10^6 entries
  and at 2 x 10^6 held 2 x 10^6, one a round, none cleared. The judgement is not this report's.

`Crashpad/pending` held 0 files after the four runs (07:39). `df` read 135,331 MiB at the last run.

Correction to 14.3, the same minute: its bullet on a real server stands, and the shell's run at 10^6
it points to is this section, run; nothing else of 14.3 is moved by it.

## 15. Where Part W stands at 07:39 on 2026-12-22

Section 11's five items are done: `run handle` 306 passed and 0 failed (12.1); the million case's split,
the whole rise the set's and none the abort's (12.2); the sanitizers, no report, W refusing at 134 and
the window reading -1 at 0 (12.3); the closing section (14, with 14.4's `dead-` run, 26 and 0); the
shell at 10^6 and 2 x 10^6 (13). What stays unrun is 14.3's list. Nothing was deleted, committed or
staged; `git status --short` in `275-w` names the two edited files and untracked binaries and `.scratch/`.
