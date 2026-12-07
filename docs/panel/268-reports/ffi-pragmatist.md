# Panel 268, ffi-pragmatist

Written as it goes, 2026-12-07. Copy: `.claude/worktrees/panel-268-ffi-pragmatist/`
at `6b1962506f2b63da42a59d1303e052550b22e2f4` (`git rev-parse HEAD`), `TMPDIR`
set to its `tmp/`. Compiler: the seed's, `clang -I runtime seed/heroes.c
runtime/runtime.c -o heroes` (12.3 s real), `heroes 0.7.0` / `sources
6a6f271f7d98b0d9`, a key other than the trunk's `707cc79a163d36d5` (the seed
lags the tree, refreshed only at a release); so every program below is built
with **stage 2**, `./heroes build compiler/main.hero -o heroes-next` inside the
copy. Programs live in the copy's `p268/`. Platform: `uname -sm` → `Darwin
arm64`; `clang --version` → Apple clang 21.0.0 (clang-2100.4.1.1).

## The example design.md would carry: `sql_quote.h`, compiled and run

Folder `p268/sq/`. Every build `heroes-next build <file> -o <bin>`, `TMPDIR` set.

- **The draft header, verbatim, bound** `extern "sql_quote.h" link "sqlite3"`,
  `function sql_quote(text: cstr lent) -> cstr owned sqlite3_free` and
  `function sqlite3_free(p: ptr)`, quoting `"it's"`: build exit 0, prints
  `'it''s'`, exit 0 (`main.hero`). Under `--sanitize`: `'it''s'`, exit 0. The
  `-O0` binary under `timeout 60 leaks --atExit --`: *0 leaks for 0 total
  leaked bytes*, exit 0 (`DevToolsSecurity -status`: enabled, so no dialog).
- **The instrument is live**: the same door bound `-> cstr` without `owned`,
  read with `.validated()` (`leaky.hero`): build 0, run 0, `leaks` exit 1,
  *1 leak for 16 total leaked bytes*. So the draft's ownership is carried by
  `owned sqlite3_free`, and the binding without it leaks in silence, a known
  cost of spec § 13 (no word says C allocated), not this proposal's.
- **The door is needed**: `sqlite3_mprintf` bound directly (`direct.hero`) is
  `error[ffi_call_shape]` at exit 1, and its second note drafts exactly this
  door (*a header of your own ... a `static inline` function of a new name with
  a fixed prototype ... a format written there as a literal*). So the
  example is one no ordinary group can replace, which `sqlite3_open` was not
  (`examples/sqlite/main.hero:67` binds it with no door).
- **`owned` needs the freer bound in the module** (`nofree.hero`, the
  `sqlite3_free` line left out): `error[unknown_freer]`, exit 1, *declare
  `function sqlite3_free(p: ptr)` in a group of this module*. So the example
  is two lines of binding, never one; the draft shows no binding at all.
- **The draft's NULL half is unreachable**, and its comment is false of every
  binding a Heroes program can write. `sql_quote(text: nullptr)`
  (`null1.hero`): **build exit 0**, run prints *panic: a null `cstr` was
  passed to a C function, at null1.hero:6:11*, **exit 134** (the runtime's
  `guard_arguments`, c-boundary.md § What the compiler already shuts). A
  function answering `cstr` to smuggle one in (`null2.hero`) is
  `error[cstr_out_of_heroes]`. So no Heroes value reaches `%Q`'s NULL arm: the
  abort is clean (robust, §1.12), but a design.md comment saying *NULL as NULL*
  documents a path the language closes. A literal `nullptr` at a `cstr`
  parameter is a sure abort that `check` passes: an `adjacent` finding,
  outside this sitting (proposed below, not adopted here).
- **A NULL answer is held**: a door returning `(char *)0` bound `-> cstr owned
  sqlite3_free` (`oom.hero`, `sqlite3_mprintf`'s out-of-memory answer) prints
  `null_cstr: a null `cstr` holds no text`, exit 0.
- **Which `sqlite3.h`**: the SDK's, 3.54.0. The build's own words
  (`build/declared/words-*.rsp`) pass `-I <copy>/runtime` and `-I .` and no
  other folder; `clang -fsyntax-only -H -I runtime -I . main.c` over the
  `--emit-c` output names
  `.../MacOSX.sdk/usr/include/sqlite3.h`; Homebrew's 3.54.1 is keg-only,
  `/opt/homebrew/opt/sqlite/include/sqlite3.h`, and `ls
  /opt/homebrew/include/sqlite3.h` says *No such file*, so it is on no search
  path unless `--include` names it. `-lsqlite3` takes the SDK's library, the
  same release, so panel 245's `ffi_unpaired_release` has nothing to say. `nm
  -m` of the unit's object: `_sql_quote` *non-external* (the door is the
  unit's own), `_sqlite3_mprintf` and `_sqlite3_free` undefined external.

## Q1. Struct shapes: every one tried first through an ordinary group

Folders `p268/q1ray/` (raylib 6.2, `pkgconfig "raylib"`, Homebrew's
`/opt/homebrew/include/raylib.h`), `p268/q1libc/` (the SDK's libc), and
`p268/q1own/` (`shapes.h`, a header of `static inline` functions, itself route
(c)). Each built `heroes-next build <f> -o <bin>`, run plain and under
`--sanitize`. **No door was written for any shape but the two the compiler
refuses.**

| shape | binding, no door | build | run (plain; `--sanitize`) |
|---|---|---|---|
| record by value out, 4 × `u8` | raylib `ColorFromHSV -> Color` | 0 | `255 0 0 255`, 0; 0 |
| record by value in | raylib `ColorToInt(color: Color) -> i32` | 0 | `-16776961`, 0; 0 |
| in and out | raylib `ColorLerp(Color, Color, f32) -> Color` | 0 | `127 0 127 255`, 0; 0 |
| all-float record out (arm64 HFA) | raylib `ColorToHSV -> Vector3` | 0 | `240.0 1.0 1.0`, 0; 0 |
| record holding arrays in (`f32[4]` × 2, 60 bytes) | raylib `LoadVrStereoConfig(device: VrDeviceInfo)` | 0 | see next row |
| record of arrays of records out (`Matrix[2]` × 2 + six `f32[2]`, 304 bytes) | `-> VrStereoConfig` | 0 | `0.9738094 -0.046392594 0.23840185 0.3217668`, 0; 0 |
| record by value out, typedef | libc `div -> div_t` | 0 | `-2 -1`, 0; 0 |
| one-field record in and out | libc `inet_makeaddr -> InAddr tag in_addr`, `inet_ntoa(address: InAddr) -> cstr` | 0 | `16777343`, `127.0.0.1`, 0; 0 |
| record holding `char[256]`, `@` out | libc `uname(@name: Uts tag utsname partial)` | 0 | `Darwin`, 0; 0 |
| nested record, `@` out | libc `stat(.., @buf: Stat tag stat partial)` holding `st_mtimespec: Timespec` | 0 | `true true`, 0; 0 |
| record in and out (8 bytes) | `point_add(Point, Point) -> Point` | 0 | `31 42`, 0; 0 |
| padded record (`i8` + 7 bytes + `i64`) in and out | `padded_sum`, `padded_make` | 0 | `4000000003`, `-1 9`, 0; 0 |
| union by value in and out | `num_as_double(n: Num)`, `num_of_int -> Num` | 0 | `2.5`, `77`, 0; 0 |
| record holding a union | `tagged_value(t: Tagged)` | 0 | `6 5`, 0; 0 |
| nested record in and out | `segment_swap(s: Segment) -> Segment` | 0 | `4 9 1 -3`, 0; 0 |
| record holding `i32[5]` (20 bytes, indirect) in and out | `five_double -> Five`, `five_sum` | 0 | `2 10 30`, 0; 0 |
| one field | `one_next(o: One) -> One` | 0 | `42`, 0; 0 |
| 32-byte all-`f64` record in and out | `quad_scale -> Quad` | 0 | `0.5 1.0 1.5 2.0`, 0; 0 |
| callback receiving a record by value (8 bytes) | `apply_point(f: (function(p: Point) -> i32), p: Point)` | 0 | `7`, 0; 0 |
| callback receiving a 20-byte record holding an array | `apply_five(f: (function(v: Five) -> i64), ..)` | 0 | `15`, 0; 0 |
| callback receiving a union by value | `apply_num(f: (function(n: Num) -> f64), ..)` | 0 | `4.5`, 0; 0 |
| bit-field | `record Bits partial` naming `n` only, `rest: zero` | 0 | `5`, 0; 0 |
| `#pragma pack(1)` record in and out | `packed_sum`, `packed_make` | 0 | `42`, `7 1000`, 0; 0 |
| flexible array member | `record Flex partial`, the fixed part | 0 | `3`, 0; 0 |
| **`_Generic` macro** | `function describe(x: i32) -> i32` | **1**, `ffi_macro_name` | **needs a door** |
| **variadic** | `sqlite3_mprintf` (above) | **1**, `ffi_call_shape` | **needs a door** |

The raylib values equal a C reference compiled against the same header
(`p268/q1ray/ref.c`, `clang -Wall -Wextra $(pkg-config --cflags raylib) ref.c
$(pkg-config --libs raylib)`, exit 0, printing `0.973809421 -0.0463925935
0.238401845 0.321766794` by `%.9g`, the same four `float`s). The callback's
emitted C (`--emit-c`, `p268/q1own/callback.c`) passes the header's own
`Point` by value to `apply_point` through `int32_t (*)(Point)`, behind the
runtime's callback door (`hero_ccd_*`): no box, no marshalling.

**So the paragraph after design.md's example is false today**: *this solves
struct-passing-by-value, out-parameters, and callbacks in one place*. Each of
those binds through an ordinary group with no door, as design.md 4691-4692
already says of a callback (*a header struct passed by value into a callback
already works*). What still needs a door, on this run: a variadic, a
function-like or `_Generic` macro, and (unrun here, design.md 4693-4695)
anything that crosses a `va_list`.

**A finding for Q3 and for the example's naming**: `ffi_macro_name`'s note
drafts the door as `hero_describe`, **a name of the runtime's own form**
(panel 214's forms: `h_`, `hero_`, `Hero`, `HERO_`, `HEROES_`). The
compiler's own repair text teaches the prefix the runtime uses. Measured
below (Q3 probe).

## Q2. Static state across units: two copies, silent, and `--emit-c` means another program

Folders `p268/q2a/` (top level), `p268/q2b/` (inside a function), `p268/q2c/`
(named by one module, reached by the other through a record), `p268/q2r/` (the
routes to one object). Each program: `main.hero` uses `writer` and `reader`;
`writer`'s group binds the door that writes, `reader`'s the door that reads.

**`p268/q2a/state.h`** is `examples/gallery/13-lease.h`'s shape plus a counter:
`static const char *label_kept_by_c; static int64_t bumps;` and four `static
inline` functions over them, the header named by both modules' groups.

`heroes-next check counter_only.hero` and `check main.hero`: exit 0, no output.

| program | verb | exit | prints |
|---|---|---|---|
| `counter_only.hero` (writer bumps 3 ×, reader reads) | `build` `-O0` | build 0, run 0 | `count read by the other module: 0` |
| the same | `build --sanitize` | 0, 0 | `0` (ASan sees nothing: two copies is no memory error) |
| the same | `build -O2` | 0, 0 | `0` |
| the same | `run` (`-O2`) | 0 | `0` |
| the same, its `test` asserting `reader.count() == 3` | `test` | **1** | *assert failed ... left: 0, right: 3* |
| `main.hero` (writer keeps a lease's label, reader takes its `strlen`) | `build`, run | build 0, **run 134** | `0`, then *panic: a null pointer was read through, at offset 0x0, called from reader.length ... a handle or `ptr` holding `nullptr` handed to a C function ... This runtime raised neither.* |
| the same | `--sanitize` | 0, **134** | *AddressSanitizer: SEGV on unknown address 0x000000000000 ... #0 _platform_strlen #1 kept_label_length state.h:8 #2 h_reader_length reader.hero:11* |
| the same | `run` | **134** | the same panic |
| **the same, `--emit-c`** | `build --emit-c`, then `clang -std=gnu11 -w -I runtime -I . emitted.c runtime/runtime.c` | emit 0, clang 0, run **0** | **`3`** and **`4`** |
| control: one module binding all four (`q2a/one/`) | `build` | 0, 0 | `3`, `4` |
| `q2b`: `static inline int64_t *bump_slot(void) { static int64_t slot; return &slot; }` | `build`; `--sanitize` | 0, 0; 0, 0 | `0`; `0` |
| `q2c`: `state.h` named by `writer` alone, `reader` spells `writer.Tally` | `build` | 0, 0 | `3`, `3` |

What these say:

- **One copy per unit, and the compiler says nothing.** `nm -m` of
  `q2c`'s writer object: `_bumps` `(__DATA,__bss) non-external`, the unit's
  own. The program reads as one library's state and runs as two. The thesis
  case exactly: a program `check` and `build` pass, whose answer is wrong
  (`0` for `3`), and one shape of it reads a null pointer and dies.
- **`--emit-c`'s one file is another program.** It holds one `#include
  <state.h>` (`grep -n`), so one copy, and prints `3 4` where every verb that
  links prints `0` or dies. Panel 202's R3, `ffi_one_file`, refuses the one
  file *where it cannot mean the program the units build*, and passes this one
  as *the units' program by construction* (`compiler/cli/one_file.hero:12-15`):
  the construction holds for declarations and fails for static storage.
- **The reached shape is harmless, and the compiler is why.** `reader`'s unit
  does read `state.h` (its `.c` under `build/tu-*/` includes it, so the
  proposal's sentence *each unit that spells one of that group's records* is
  true), but no door can be called from it: `writer.bump_count()` written in
  `reader` is `error[extern_across_modules]`, *an extern is never reachable
  across a module boundary*, and the copy in `reader`'s object is gone (`nm -m`
  finds no `_bumps` there). So the hazard is exactly **two modules whose own
  groups' headers, at any depth, hold one static object, and whose doors both
  touch it**.
- **The census** (`p268/census/`, a Python reading of every tracked `.hero`
  holding `function main()`, 4,808 roots, following `use` lines to 364
  programs of two or more modules, and each module's `extern` lines and the
  headers they `#include`): 14 (program, header) pairs where two modules reach
  one header; **6 of them hold a static object**, four in old panel briefs
  (`docs/panel/175-briefs/i2.h` and `176-briefs/i2.h`) and two fixtures,
  `tests/golden/surface-fixtures/handlearming/pool.h` (a pool inside
  `slot_open`, opened by `slots` and given back in `main`, a no-op close, so
  benign) and `releaser108/rel.h`. **No program of `examples/` and no `run`
  golden** has the shape: a refusal would refuse 6 programs, none of which is
  a program meant to run. This census reads `extern` lines and `#include`s,
  not clang's dump, so it is an approximation, its regexes in the script.

**The routes to one object with no `.c` file**, each the counter program
with both modules' groups naming the header (`p268/q2r/<route>/`):

| header holds | build | what the compiler says |
|---|---|---|
| `__attribute__((weak)) int64_t bumps = 0;` | **1** | `ffi_defined_twice`: *a C program holds one external definition of an object, and the link would find more* (false of ld64 and ELF for a weak one, which coalesce; the refusal is right on portability, its words are not) |
| `int64_t bumps;` (tentative) | 1 | `ffi_defined_twice` |
| `int64_t bumps = 0;` | 1 | `ffi_defined_twice` |
| `__attribute__((weak)) int64_t *bump_slot(void) { static int64_t slot; .. }` | 1 | `ffi_defined_twice`, **its note: *write `bump_slot` `static inline` in the header, so each unit has its own*, which is the silent two-copy program of `q2b`.** The note drafts the hazard. |
| `__declspec(selectany) int64_t bumps = 0;` | 1 | `ffi_header_refused`, clang: *'__declspec' attributes are not enabled* (Darwin) |
| `extern int64_t bumps;` only | 1 | `ffi_missing_link`, note: *... or have one module's group, and no other's, name a header that defines it* |
| **split**: `state_def.h` (`int64_t bumps = 0;` + `bump`) named by `writer` alone, `state_decl.h` (`extern int64_t bumps;` + `bump_count`) by `reader` | **0**, run 0 | prints **`3`** |
| the split, plus a third module spelling a record of `state_def.h`'s group | 1 | `ffi_defined_twice` (*the units of `third` and `writer`*): loud, before the link |

So **a program can give the object one definition with no `.c` file**, two
ways, both built: bind the stateful header from one module and call its doors
through that module's Heroes functions (`q2c`, the shape `extern_across_modules`'
note already drafts), or the split above, which the compiler keeps honest when
a third unit would define it again. Neither is reachable by the program a
model writes first, which names the header from each module that wants it.

## Q6. C++

**The search**, run 2026-12-07: `pkg-config --list-all` (about 330 packages:
Qt6, abseil, `harfbuzz`, `poppler-cpp`, `simdjson`, `fmt`, `pugixml`, `gmpxx`,
`flac++`, `portaudiocpp`, `tesseract`, raylib, SDL2/3, sqlite3 ...) and `ls
/opt/homebrew/include`, which shows C++ libraries that **ship a C API
header**: `snappy-c.h` (snappy), `simdutf_c.h` (simdutf), `ada_c.h` (ada),
`merve_c.h`, `tesseract/capi.h`; HarfBuzz and poppler-glib are C APIs over C++
implementations. C++-only headers present: `snappy.h`, `simdjson.h`,
`pugixml.hpp`, `fmt/`, `boost/`. snappy has no `.pc`; its files are
`/opt/homebrew/include/snappy-c.h` and `/opt/homebrew/lib/libsnappy.dylib`,
whose `nm -gU` lists 6 `_snappy_` C names and 72 `__ZN6snappy` C++ ones, and
whose `otool -L` names `/usr/lib/libc++.1.dylib` (so the link needs no
`link "c++"`).

Folder `p268/q6/`, every build with `--include /opt/homebrew/include
--library /opt/homebrew/lib` (the build passes no Homebrew folder of its own):

- **A C++ library through the C API it ships, an ordinary group, no door**:
  `extern "snappy-c.h" link "snappy"`, `snappy_max_compressed_length`
  (`snappy.hero`): build 0, `room: 96`, exit 0. A round trip
  (`snappy2.hero`, `@compressed: [i8] counted_by 128 lent`, `@compressed_length:
  u64`, and `snappy_uncompress` back): build 0, `compress: true 12 of 55`,
  `uncompress: true 55`, `first and last: 104 115`, exit 0; `--sanitize` exit
  0. The compiler held the buffer to the header's `char` (`[u8]` was
  `error[ffi_parameter_type]`, *the header's `char *` points at something
  else*). So design.md's *the only realistic route to C++ libraries* is false
  of a library that ships a C API: no shim at all.
- **A C++-only header of my own** (`cpp_only.h`: `namespace`, `class`, a
  template, one `extern "C"` function), `cpponly.hero`: build **1**,
  `error[ffi_header_refused]`: *clang refuses it at line 1: unknown type name
  'namespace'*, the line quoted. Honest and located.
- **A real C++-only header**, `extern "snappy.h" link "snappy"`
  (`snappycpp.hero`): build **1**, `error[ffi_missing_header]`: *`string` is
  not on this machine's include path, and `snappy.h` ... includes it at line
  45*, note: *install the development files that provide `string`, or pass
  `--include <dir>`*. **That message is false in its repair**: libc++'s
  `<string>` is on this machine, and no install or folder makes a C++ header
  compile as C. A defect of `ffi_missing_header`'s narrowing (a header named
  without `.h` that the C++ library provides), outside this sitting: proposed
  below.
- **`extern "shim.c"` builds** (`p268/q6/shimc/`): `shim.c` holding `int64_t
  shim_bumps = 0;` and two plain external functions, named by one module's
  group (`one.hero`): build 0, `shim.c, one module: 2`, exit 0; `nm -m`:
  `_shim_bump`, `_shim_count` *external*. The `.c` file is `#include`d into
  the naming module's unit as a header is, compiled once, under that unit's
  flags: route (b)'s effect for one module, with no new word. Named by two
  modules (`two.hero`): build 1, `ffi_defined_twice` for the function and the
  object, before the link. **So the proposal's *No `.c` file* is a
  convention the compiler does not hold**, and design.md should say what it
  does: a group's header is whatever file clang reads as C, and what it
  defines is compiled into every unit that reads it.

## Q7. Flags: the door is the unit's, for better and for worse

Folder `p268/q7/`, `doors.h`: `door_stack_overflow(n)` writes `n + 1` bytes
into `char buf[8]`; `door_heap_overflow(n)` `memset`s `n + 1` bytes of
`malloc(8)`; `door_leak(n)` mallocs and drops; `door_leak_kept(n)` mallocs and
hands the address back as `ptr`. Each called with `n` = 8 (the overflow) or in
a 100-iteration loop (the leaks). The words `heroes build` takes are `-O0`
(its default), `-O2` and `--sanitize` (`heroes-next build --help`).

| door | `-O0` | `-O2` | `--sanitize` (`-O0`) | `--sanitize -O2` |
|---|---|---|---|---|
| stack overflow | build 0, **run 134, nothing printed** (`nm -m`: `___stack_chk_fail`, C's stack protector; the runtime says nothing) | build 0, **run 0**, prints `stack door: 120` | 134: UBSan *index 8 out of bounds for type 'char[8]'* at `doors.h:8:38`, then *AddressSanitizer: stack-buffer-overflow* | **0**: UBSan's two reports printed, then it continues; ASan silent |
| heap overflow | build 0, **run 0**, `heap door: 121` (inside the allocator's 16-byte slot) | build 0, run **133**, *panic: the process is dying of SIGTRAP ... this runtime did not raise it* | 134: *AddressSanitizer: heap-buffer-overflow ... WRITE of size 9* | **0**, `121`: nothing reported |

| leak, `leaks --atExit --` | `-O0` | `-O2` |
|---|---|---|
| `door_leak` × 100 | **100 leaks for 9872 total leaked bytes**, `leaks` exit 1 | 0 leaks, exit 0 |
| `door_leak_kept` × 100, the address handed to Heroes and compared with `nullptr` | **100 leaks for 9872 total leaked bytes** | **0 leaks**: the door is inlined into the program's unit and clang removes even an allocation whose address crosses into Heroes |

`heroes run leak.hero --sanitize`: exit 0 (Darwin's ASan has no leak detector,
c-boundary.md § The instruments).

So **the proposal's *under that unit's flags and checks* is true**: a door's
bug is instrumented by `--sanitize` exactly as a bug of the program's own C
would be, caught at `-O0`, and its leaks are seen by `leaks` at `-O0`. And it
is true in the other direction too, which the text should say: `heroes run
--sanitize` builds at `-O2`, where ASan missed both overflows and UBSan
reports and goes on (the flags carry no `-fno-sanitize-recover`), and where
the leak is optimised away. A door's bugs are judged at `-O0`, as
c-boundary.md already says of leaks (panel 231). This is the cost of the door
being the unit's own, and its benefit too: under route (a) or (b) a separately
compiled `.c` gets whatever flags its own command gives it, `--sanitize`
included or not.

## A Q3 probe, because the example's names are mine to choose

Folder `p268/q3/`. The old example names its functions `hero_sqlite_open`
and `hero_sqlite_exec`, and `ffi_macro_name`'s note drafts `hero_describe`
(Q1 above). A door **bound** under a runtime name (`function hero_print_end()`
in a group over a header defining `static inline void hero_print_end(void)`):
`error[ffi_runtime_header]`, exit 1. A header **defining** that name beside an
innocent door the group binds (`main2.hero`, `door2.h`): `error[ffi_header_refused]`,
*static declaration of 'hero_print_end' follows non-static declaration*, the
runtime's line named. By `clang -fsyntax-only` on a file holding the unit's
opening and the header: refused for `aarch64-linux-gnu`; **accepted at
`-Werror`, exit 0, for `x86_64-pc-windows-msvc`** (defect 642's silence:
every `hero_print_end()` of the unit would reach the header's empty body);
and refused there too once the region's own pragma stands around the header,
`#pragma clang diagnostic error "-Wmicrosoft-redeclare-static"`
(`compiler/emit/header_region.hero:208`): *[-Werror,-Wmicrosoft-redeclare-static]*.
So the runtime's names are guarded on every platform (unrun on the Windows box
itself); still, design.md's example should not teach the runtime's prefix, and
`ffi_macro_name`'s note should not draft it.

## The passages the brief lists, and how I read them

- **526-527** (*Modern C++ libraries are reachable only through a C shim you
  write yourself*): false both ways. One that ships a C API binds with no shim
  (snappy, Q6); one without is out of reach, because the unit is C and a C++
  shim cannot be compiled by it (a C++ header is refused, Q6).
- **3153-3154** (*C++ libraries are still reachable only through a shim*): the
  same.
- **3172-3176** (*This solves struct-passing-by-value, out-parameters, and
  callbacks in one place ... the only realistic route to C++ libraries*):
  false on every count (Q1, Q6). Its last sentence, the macro route, stays.
- **3186** (*free it explicitly through a shim function*): **I read it as made
  false by the binding vocabulary, not by this proposal**: `owned`,
  `acquires`, `consumes` exist (spec § 13), and `owned sqlite3_free` frees the
  example's string. It should be amended in the same commit all the same.
- **`README.md:179`** (*binds raylib, SDL, SQLite and curl with no shim*):
  false of curl, which binds through `curl_bound.h`'s door; true of the other
  three as far as I ran (raylib, Q1; SQLite needs a door only for its
  variadics). It is outward-facing (CLAUDE.md § Hard stops).
- **Not on the brief's list, and false today next to §4.19**: design.md
  3222-3230, *FFI callbacks are `ptr` until a C-width type vocabulary exists
  ... a typed callback is a hard clang error*. Spec § 13 has typed callbacks
  (`atexit(f: (function() -> ())) -> i32`), and Q1 ran three of them taking a
  record by value. Not this proposal's falsehood; the synthesis amending the
  section should know it is there.

## Verdict: **adopt with conditions** (no veto, on condition 1)

Route (c) does not touch the C ABI and makes no binding harder than it is
today: every Q1 shape binds with no door, a door is needed only where C has no
prototype to hold (a variadic) or no function to name (a macro), and the door
compiles under the program's own flags, so `--sanitize` and `leaks` reach it
(Q7). `extern "shim.c"` already gives route (b)'s effect for one module with no
new word (Q6). **But the text would make a header the one shim route while
the compiler silently gives each unit its own copy of every static object in
it**, and Q2 built the program that shows it: `check` 0, `build` 0, `0` printed
for `3`, a null read for a kept pointer, and an `--emit-c` file that means a
third thing. `examples/gallery/13-lease.h` is the model a reader copies, and it
holds exactly such an object. Robustness (design.md §1.12) decides that the
class closes; it is a wrong program accepted, so `blocking`.

## Conditions

1. **The two-copy class is refused, filed as a `blocking` defect in the
   synthesis's commit** (a new diagnostic is a full panel's, so this lane
   proposes it): an object of static storage duration, at file scope or inside
   a function, that is **not `const`-qualified all the way down** (so
   `13-lease.h`'s `static const char *label_kept_by_c` counts: the pointer is
   writable), defined in a header (at any depth), **whose name the bodies of
   functions bound by the groups of two or more modules reach** (directly or
   through the functions they call), is refused before any unit compiles,
   naming the object, its line, the header and the modules, with the two
   routes Q2 built as its note (bind the header from one module and call it
   through that module's functions; or a definition header for one module
   and an `extern` declaration header for the rest). **Reach by bound
   bodies, not reach of the header**: a header two modules name where only
   one module's doors touch the object holds one live copy and one dead one
   (`handlearming/pool.h`: `slot_open`, bound in `slots`, touches the pool;
   `slot_close`, bound in `main`, does not), and refusing it would refuse a
   correct program, itself `blocking`. The conservative rule, the header's
   reach alone, refuses at most the census's 6 programs (4 old panel briefs, 2
   surface fixtures) and nothing of `examples/` or `tests/golden/run/`; the
   reach rule refuses a subset of them (unrun: which). The
   reached-but-not-named unit is left alone (its copy is dead, Q2). And
   `ffi_one_file` stops passing such a program *by construction*. If the
   synthesis lands the text without filing this, I veto on §1.12: the
   document would be prescribing the shape.
2. **`ffi_defined_twice`'s note for a function stops drafting `static inline`
   where the function's body holds a static object** (`p268/q2r/weakfn/`):
   that repair writes the silent two-copy program.
3. **design.md says what the compiler does**: a header door is compiled into
   every unit that reads it, under that unit's flags, so every object of
   static storage it defines is one per unit; and nothing is compiled apart
   from a unit (*No `.c` file* is a convention: `extern "shim.c"` builds).
4. **The example is the corrected one below**, with its binding. Neither
   `sqlite3_open` (which needs no door) nor the `hero_` prefix.
5. **3172-3176's claims are struck**, replaced by what a door is for:
   a variadic's arguments, a function-like or `_Generic` macro, a `va_list`
   (design.md 4693-4695, unrun here), a C++ library's C API **never**, since it
   binds directly.
6. **Proposed apart, `adjacent`, not adopted here**: `ffi_missing_header`
   told for a C++ standard header (`<string>` from `snappy.h`) with *install
   the development files*, a repair that cannot work (Q6); and a literal
   `nullptr` at a `cstr` parameter, which `check` passes and the run aborts at
   exit 134 every time (`p268/sq/null1.hero`).

## The corrected design.md text

The coordinator's sentence, corrected where Q2, Q6 and Q7 refute it:

> **A shim is a header of the program's own**: `static inline` functions
> taking and answering scalars, pointers and the header's own structs, by
> value or by pointer, for what no group can bind: an argument past a `...`,
> a function-like or `_Generic` macro, a `va_list`. It is compiled into every
> unit that reads it (the unit of each module whose groups name it, and each
> unit that spells one of their records, `sed -n 2833,2836p
> docs/design.md`), under that unit's flags and checks, so `--sanitize` and
> `leaks` judge it as the program's own C, at `-O0`; **and every object of
> static storage it defines, at file scope or inside a function, is one per
> unit**, so a door that keeps state between calls is named by one module's
> groups and called by the others through that module's functions. Nothing
> is compiled apart from a unit, whatever the file's suffix: no `heroes cc`,
> no `compile` clause. A C++ library is reachable through a C API it ships,
> bound like any C library; one with none stays out of reach until a program
> the chain owes needs it, and a `compile` clause on a group's head line
> (panel 036's P2), naming a C++ file, is the candidate then.

The example, built and run as written (`p268/final/`): build 0, prints
`SELECT * FROM t WHERE name = 'it''s'`, exit 0, at `-O0`, `-O2` and under
`--sanitize`; `leaks --atExit` on the `-O0` binary, *0 leaks for 0 total
leaked bytes*; the `.hero` canonical by `heroes fmt --in-place`.

```c
/* sql_quote.h, beside the module whose group names it. sqlite3_mprintf is
 * variadic, so no group binds it: this door fixes its prototype and writes
 * its format as a literal. "%Q" is the text as an SQL literal, each ' doubled;
 * the result is SQLite's to free, NULL when it cannot allocate. */
#include <sqlite3.h>
static inline char *sql_quote(const char *text) {
    return sqlite3_mprintf("%Q", text);
}
```

```
extern "sql_quote.h" link "sqlite3"
    function sql_quote(text: cstr lent) -> cstr owned sqlite3_free
    function sqlite3_free(p: ptr)
```

What changed from the draft, and why: the comment's *NULL as NULL* is gone
(no Heroes value reaches it, `null1.hero`); *the caller frees the result with
sqlite3_free* is now the binding's `owned sqlite3_free`, which frees it and
answers `str?`, an out-of-memory NULL being `.err null_cstr` (`oom.hero`); the
binding is shown, with the `sqlite3_free` line `owned` needs
(`error[unknown_freer]` without it); the comment says why no group can do
this (`ffi_call_shape`, `direct.hero`). In the sentence, besides the static
storage and the suffix: *the program's records by pointer* becomes *the
header's own structs, by value or by pointer*, since a header cannot name a
Heroes record (spec § 13: *a group's `record` is the header's struct*) and
Q1 passed every struct shape by value; and panel 036's `compile "shim.c"`
becomes a clause *naming a C++ file*, because the only case left out of reach
is a C++ library with no C API, whose shim must include C++ headers, which a
C file cannot (Q6: `snappy.h` refused through a group), while a C file is
reachable today as `extern "shim.c"`.

## Prediction

**When `git ls-files rebel/library | grep -E '\.h$'` first prints a header
(it prints none today), every `static inline` function in it will exist for a
variadic, a function-like or `_Generic` macro, a `va_list`, or a name a word
of the language blocks (panel 234's R8), and none for a record by value, a
union, a nested record, a record holding an array, or a callback taking a
record.** A yes/no, checkable at the first Rebel push that adds such a header,
and at the latest at M-rebel-packages-manager's close. Second, a number: the
refusal of condition 1, when it lands, refuses **at most 6** tracked programs
(the census's), **none** under `examples/` or `tests/golden/run/`, checkable at
the batch that repairs it.

## What I would have asked that the brief did not

- Whether a C library that keeps state with **no user-data pointer** (raylib's
  `SetTraceLogCallback`, whose `TraceLogCallback` takes a `va_list` and no
  `void *`) can be bound at all: its door needs a static object holding the
  Heroes callback, which is Q2's shape in a real binding, and a `va_list`
  formatted inside the door, under `-Wformat-nonliteral` as an error. Unrun.
- Whether `--sanitize` should carry `-fno-sanitize-recover=undefined`: Q7's
  UBSan reports at `-O2` and exit 0 hold for the program's own C as for a
  door's.
- Whether the runtime should name C's stack protector's abort (Q7's silent
  exit 134), as it names SIGTRAP.
- Whether design.md 3222-3230, stale beside §4.19, rides in the same commit.
