# Panel 271, ffi-pragmatist

Started 2026-12-11 02:10:32 CET (`date`). Copy: `.claude/worktrees/271-ffi-pragmatist/`, detached at `792b884f2`
(`git log -1 --oneline`), `git status --short` empty at the start. Compiler: `./heroes` in the copy, `cmp`-equal to
`.claude/worktrees/round-274/heroes`, `shasum -a 256` `8e60f465...2f84331f` both, `--version` `heroes 0.7.0`,
`sources 0d8e35f037428249`, read before any run. `TMPDIR` set to the copy's `.tmp/` for every command. `uptime` read
load averages 24.27 24.77 26.63 at 02:10, so **nothing below is a timing**: the work a route adds is counted (calls,
frames, instructions read in `clang -S`, bytes per live handle), never clocked. Read whole before any run: my brief,
`00-shared.md`, `critic-briefs.md` (with its repairs), `spec-warden.md`, `historian.md`, and the compiler-engineer's
report as it stood at 02:10 (its question 1 reading). Written as I go.

## Question 2: the leak's place, in C (written from 02:28, `date`)

**What I built.** All under `.claude/worktrees/271-ffi-pragmatist/.tmp/q2/`. The reproducer's package `slots` with its
header changed to `malloc`/`free` (the reproducer's static pool of four overflows at the fifth open, so a loop cannot
use it) and two package functions added, `open_deep` (calls `open`) and `open_via` (calls `open_deep`); `loop.hero`
(1,000 iterations of `a @= slot.open(n: i)`, `slot.value`, `slot.close(@a)`, prints `499500`); `leak3.hero` (`b =
slot.open_deep(n: 2)` at line 8, `c = keep(n: 3)` at line 9, `keep` a program function at line 4 calling
`slot.open_via`). **Today**, `heroes run leak3.hero` (my copy's compiler): `2 taken at <slots>/slot.hero:8:12, in
slot.open`, both leaks folded onto the package's line, `leak3.hero:4`, `:8` and `:9` named nowhere. Each route is the
C the change would write, by hand, against my copy's runtime: `tools/patch_rt.py` patches a copy of
`runtime/parts/alloc.c` per route (every edit asserting its anchor once), `tools/patch_c.py` rewrites the program's
`heroes build --emit-c` emission as the emitter would for (T) and (P), and `tools/build.sh` compiles the program and
`runtime/runtime.c` as **two units with the build's own words** (`compiler/cli/flags.hero`: `-std=gnu11 ...
-fno-optimize-sibling-calls -fstack-protector-strong -fno-omit-frame-pointer`, `-O0 -g` or `-O2 -gline-tables-only`)
and links them. The emission's package functions are marked `noinline, weak` so the single file keeps the boundary
a real build's separate units have (without `weak`, clang passed no place to a callee that did not read it, which a
real build cannot do; measured, then repaired). The hand path was checked first: `leak.hero`'s emission built this
way prints exactly what `heroes run` prints.

- **(W)** `hero_handle_acquired_at` walks the frame records from its own frame up, inside the thread's bounds
  (`hero_stack_lo`/`hi`, or `hero_cb_bounds_of` on a callback's stack), `hero_stack_word` for each read, at most
  `HERO_TAKEN_FRAMES` 8, before taking the lock; keeps the return addresses in the entry; the gate at exit names each
  with `hero_calls_symbol` and `hero_calls_spell`, as `parts/calls.c` names an abort's.
- **(T)** the runtime exports `_Thread_local const HeroPlace *hero_entered`; the emitter brackets **every call of
  the program into a package**: `{ static const HeroPlace hero_entry = {"leak3.hero", "leak3.main", 8, 9}; const
  HeroPlace *hero_was = hero_entered; hero_entered = &hero_entry; t4 = h_1slotsslot_open_deep(t3); hero_entered =
  hero_was; }`; the acquisition copies the pointer into the entry (the record is `static const`, so it outlives the
  call).
- **(P)** every package function takes `const HeroPlace *hero_caller` last, as the library's do
  (`compiler/emit/signature.hero:89-91`); the program hands `&hero_entry`, a package function hands its own
  `hero_caller` on, and the acquisition calls `hero_handle_acquired_from(h, by, &hero_here, hero_caller)`.

**What each names** (`bin/leak3-<route>-O2`, this Mac and `heroes-linux-arm64:latest`, the same lines on both):

| route | the life from `open_deep` | the life from `keep` -> `open_via` |
|---|---|---|
| today | `taken at <slots>/slot.hero:8:12, in slot.open` | the same line, counted `2` |
| (W) | `called from 0x100000907, in h_1slotsslot_open`, `0x100000923, in open.deep`, `0x100000823, in leak3.main` | `... open.deep`, `0x1000007e7, in open.via`, `0x10000082f, in leak3.main` |
| (T) | `called from leak3.hero:8:9, in leak3.main` | `called from leak3.hero:4:12, in leak3.keep` |
| (P) | `called from leak3.hero:8:9, in leak3.main` | `called from leak3.hero:4:12, in leak3.keep` |

(W)'s addresses are lines only through a symbolizer: `atos -i -o bin/leak3-W-O2 -l 0x100000000 0x10000082f` reads
`h_leak3_keep (leak3.hero:4)` inlined into `h_leak3_main (leak3.hero:9)`, so (W) is the only route that carries the
whole chain, `keep` and `main` both; but a binary run alone says addresses, and under `heroes run` the parent would
read them only through a new record in the `HEROES_CALLS` channel, which today is written once per process, for an
abort (`hero_calls_told`, `calls.c`). (T) and (P) name the innermost call of the program into a package, by line and
column, in the binary alone.

**A defect found on the way, in today's abort walk, not in any route** (filed by nobody; the coordinator's to file):
`hero_calls_spell` reads a package function's symbol `h_1slots<module>_<name>`'s leading `1` as a thunk's digit
marker (`calls.c`, the branch *"A thunk is told by the function it enters, its marker left out"*) and splits the name
at its first `_`. Measured with my copy's compiler in `.tmp/q2/spell/`: a package function `read_via` calling
`value` on a dead handle aborts, under `heroes run`, with `called from 0x10003365f, in read.via`, a function that
exists nowhere, by an address the parent did not resolve; the binary alone says `called from 0x10004a27b, in
h_1slotsslot_value` and `called from 0x10004a43b, in read.via`. A false name in a message is `blocking` by
`.claude/rules/verification.md` § Bounded discovery. (W) would inherit it; (T) and (P) do not use it.

**What each adds, counted, never timed.** Exact counts of instructions executed, Linux arm64 in my container
(`valgrind --tool=callgrind` 3.24.0, installed there by `apt-get`, Debian clang 22.1.8), the marginal per iteration
of the loop being (the run at 2,000 iterations - the run at 1,000) / 1,000; one iteration is one acquisition, one
`value`, one `close`, the loop and `malloc`/`free` (`.tmp/q2/callgrind-linux.txt`):

| route | -O2, per iteration | added | -O0, per iteration | added | frames walked per acquisition |
|---|---|---|---|---|---|
| today | 1,222.2 | | 2,053.1 | | |
| (W) | 1,395.2 | **+173.1 (+14.2%)** | 2,538.2 | **+485.1 (+23.6%)** | 6 (the whole stack: the bound is 8) |
| (T) | 1,231.2 | **+9.0 (+0.7%)** | 2,102.2 | **+49.0 (+2.4%)** | 0 |
| (P) | 1,231.2 | **+9.0 (+0.7%)** | 2,078.2 | **+25.1 (+1.2%)** | 0 |

By function (`callgrind_annotate`, -O2, 2,000 acquisitions): the acquisition itself is about 68 instructions today,
223 under (W), 72 under (T), 71 under (P); under (T) each program call into a package costs 1 to 2 more (the
stores, the restore merged into the next set where nothing reads between), under (P) each package call 1 more (the
place moved into `x1`) and `open`, which hands it on, 2 more. On this Mac (Apple clang 21.0.0, `clang -S`, -O2,
static instructions, `tools/asmcount.py`): `hero_handle_acquired_at` 152 today, 221 under (W) with 3 more calls (the
stack bounds are `_Thread_local`, read through Darwin's TLV getter); 158 under (T); (P)'s `hero_handle_acquired_from`
154. `h_loop_main` 43 today, **66 under (T)** (one call of Darwin's TLV getter per invocation, hoisted to the
prologue at -O2, two at -O0), **56 under (P)**; `h_1slotsslot_open` 28 today, 32 under (P). Frames walked per
acquisition under (W): **4 on this Mac, 6 on Linux arm64**, the whole stack of so shallow a program, bounded by the 8
kept. **Memory per live handle**: the entry (`hero_handle_entry`, read off clang's own type error) is **88 bytes
today, 160 under (W) at 8 frames, 96 under (T) and (P)**, and the table holds at least two entries per live handle
(it grows at half full, `alloc.c:1407`), so at least 176, 320 and 192 bytes.

**Windows, by code reading alone (unrun; the box is the coordinator's).** (W) there is `calls.c:528-585`'s walk,
`RtlCaptureContext` then, per frame, `RtlLookupFunctionEntry` (a search of the image's `.pdata`) and
`RtlVirtualUnwind` (its unwind codes decoded), on x64, and `RtlCaptureStackBackTrace` on arm64: per frame a table
search and a decode where POSIX reads two words, so its per-acquisition cost is the largest of the three platforms'
and is the one I cannot count here. (T) there is clang's implicit TLS for the MSVC target, an index and the TEB's
TLS array, no call, unrun. (P) is an argument, as on POSIX. **A run there would not change my verdict**: it can only
make (W) dearer.

**The C boundary under each.** None of the three changes a value that crosses into C. (W) changes no emitted C.
(T) adds one exported `_Thread_local` of the runtime and nothing a header sees. (P) changes every package function's
C signature, which C never sees directly: a package function handed to C goes through a callback thunk, which (P)
must reach through a twin as the library's does (`signature.hero`'s `has_twin`); **a missing twin is a compile error,
not a silent ABI break**: `.tmp/q2/twin/p.c`, a `(int64_t, const HeroPlace *)` function given to a header's
`void (*)(int64_t)`, is refused by Apple clang 21.0.0 and Homebrew clang 22.1.8 alike, `-Wincompatible-function-
pointer-types`, and builds with the twin.

**Reading.** (W) is the one route that carries the whole chain, and it costs 14% to 24% of a loop's instructions
per acquisition on Linux arm64, names by address unless a parent symbolizes, needs a new record in the parent's
channel, crosses no callback stack in my prototype (the abort walk's crossing would be owed), and inherits the
misspelling above; the historian's precedents (Python's `tracemalloc` off by default, Android's CloseGuard disabled
at startup) are exactly this cost refused as a default. (T) and (P) cost under 2.5% at -O0 and 0.7% at -O2 here.
Between them: (P) reuses a tested mechanism (`hero_caller`, twins) but pays on **every** package call, Rebel's calls
to itself included, and through a function value or a C callback into a package hands only the declaration's place
(the library's twin does so today, `signature.hero:143-148`; for a package's, a reading of the design, unrun);
(T) pays only where the program calls a package, and by construction names the program's call through a value or
through C calling back, the bracket standing open across the C call (**unrun**: my prototype brackets direct calls
alone); its one failure is a stale record after C jumps out of frames without returning, which misnames a later life
by a valid static record and never reads freed memory (a reading of the C, unrun).

## Question 3: the constants of a fetched header, in C (sections 3, 4 and 1 written between 02:50:11 and 02:51:12, `date` before and after)

**What I ran.** `.claude/worktrees/271-ffi-pragmatist/.tmp/q3/`: 66 probe files (`gen.py`), each **the build's own
opening**, the dump probe my copy's compiler wrote for the fetched reproducer (`build/constant-dump/dump-*.c`, its
`#include <keys.h>` swapped for the header asked), compiled with **the build's own words** (its `words-*.rsp`, the
frozen runtime's remap replaced by `-I runtime`: `-std=gnu11 ... -Werror -Werror=gnu-folding-constant
-Werror=shift-sign-overflow -ferror-limit=0 -fno-wrapv`), then the three words of panel 244 raised again and **one
line**: through the name as C5 does today (`enum : long long { hero_q = (NAME) };`), C2's splice of the initialiser
with its references followed, written by hand as C2 reads it from the JSON dump (`enum : long long { hero_q = ((65)
+ 1) };` for `KEY_B`), or a C11 static initialiser of the declared type for a float or a record (`static const
Colour hero_q = KEY_HIGHLIGHT;`, marked `unused`). `-fsyntax-only`, **read as C5 reads its probe** (`run.sh`): an
error on the probe's own line refuses, the header's own lines refuse nothing (checked on the real build first: a
fetched `keys.h` given `enum { KEY_FDIV = (int)(1000.0 / 60) };` still builds `KEY_MAX_HELD`, `.tmp/q3/fx/`, its
sum and placed key recomputed by `compiler/module/placed.hero`'s rule). Three header modes: as C5 writes it (`-I`,
the region), **`-isystem` (panel 244's words)**, and the region passing over the three words. **Five clangs**: Apple
clang 21.0.0 and Homebrew 22.1.8 on this Mac; Debian 22.1.8 in `heroes-linux-arm64:latest`; Debian 19.1.7 in
`heroes-linux-gtk:arm64`; and **Ubuntu clang 18.1.3, the floor's own version** (`compiler/cli/clang_floor.hero:28-29`
names 18.1.3 as the CI's Ubuntu leg), in `ubuntu:24.04` after `apt-get install clang libc6-dev` (`clang --version`
read there). **The verdicts are identical on all five clangs and in all three modes** (`diff` of the verdict
columns, 66 probes each).

| shapes | valued (exit 0 on the probe's line) | refused on the probe's line |
|---|---|---|
| `keys.h` (the task's reproducer) | `KEY_B` and `KEY_ESCAPE` spliced, `KEY_REPEAT_DELAY`, `KEY_MAX_HELD`, `KEY_HIGHLIGHT` | none |
| raylib 6.2's real header (`/opt/homebrew/include/raylib.h`, Apple 21 alone) | `KEY_A`, `FLAG_MSAA_4X_HINT`, `PI`, `DEG2RAD` (`(PI/180.0f)`), `RAYWHITE` (`CLITERAL(Color){...}`), `RAYLIB_VERSION_MAJOR` | none |
| `pk.h` (defect 2351) | `PK_HALF`, `PK_GREEN` spliced; `PK_OBJECT` spliced (`5`) **and `PK_MINDIV` as a static initialiser** | `PK_MINDIV` and `PK_OBJECT` through the name, as enumerators |
| defect 2109's `folded.h`, 11 values C leaves undefined | **`R_BRACE`, `R_AE`, `M_ROBJ`** (records holding `INT_MIN / -1`), spliced or not; `E_SHIFT` through its name | `E_SHIFT`, `S_DIV`, `EB`, `TB`, `IC`, `M_OBJ`, `K_QCH` spliced; `R_FILL` (a shift in a brace list) |
| defect 2109's `defined.h`, 13 values C defines | 12, `S_BCPV` (`__builtin_constant_p(g_var) ? (INT_MIN / -1) : 5`) among them | **`E_FDIV` spliced, `(int)(1000.0 / 60)`**, which C defines as 16 and `run/fixedbugs-2109-*` builds in a program's own module |
| the shapes nobody ran (`h/new.h`) | `1.0 / 0.0`, `0.0 / 0.0`, a padded record, a bit-field record, a nested record; **`(int)1e10` and `(int)(1e10 * 1.0)` as static initialisers**; a record or float reading an enumerator or object C leaves undefined, through its name | `1e400` (*too large for type 'double'*); `(int)1e10`, `(int)(1e10 * 1.0)` as enumerators; nested and float records holding a shift or a `+` overflow; the same read through a name once spliced |

**So panel 244's route as written is not sound**: its C11 static initialiser misses a division's overflow and a
float converted out of an integer's range, on every clang here, the floor included; three of defect 2109's eleven
refused values (`R_BRACE`, `R_AE`, `M_ROBJ`) and the 2351 case's own `PK_MINDIV` pass it. And C2's enumerator splice,
sound on every integer shape, **refuses `E_FDIV`**, a value C defines that a program's own module builds. The same
two facts on bare expressions (`bcp/judge.sh`, all five clangs identical except the last column):

| expression | enumerator | static initialiser | C23 `constexpr` | C says |
|---|---|---|---|---|
| `INT_MIN / -1`, `INT64_MIN / -1` | refused | **accepted** | refused; **`unknown type name 'constexpr'` on 18.1.3** | undefined |
| `(int)1e10`, `(int)(1e10 * 1.0)`, and inside a `(double)` | refused | **accepted** | refused (18.1.3: unknown) | undefined |
| `(int)(1000.0 / 60)` | **refused** | accepted | accepted (18.1.3: unknown) | 16 |
| `1.0 / 0.0`, `0.0 / 0.0` | (no enumerator) | accepted | **refused** (18.1.3: unknown) | Annex F; a program's own module prints `inf` and `nan` (`.tmp/q3/own/`, measured) |
| `2147483647 + 1`, `1 << 31` | refused | refused | refused / accepted | undefined |

**A judge that is exact, compile-time, nothing run, on clang 18.1.3 to 22.1.8**: for a float converted to an
integer, `#pragma clang diagnostic ignored "-Wgnu-folding-constant"` then `_Static_assert((E) > -2147483649.0 && (E)
< 2147483648.0, ...)`, C 6.3.1.4's range: right on 8 of 8 shapes on every clang (`1e10` and `1e10 * 1.0`, `-2147483649.0`,
NaN and infinity refused; `1000.0 / 60`, `-2147483648.5`, `2147483647.9` accepted). C23 `constexpr`, the other exact
judge, does not exist at the floor and refuses Annex F's infinity a program's own module accepts.

**Nothing runs, witnessed**: `h/w.h`, whose `__attribute__((constructor))` appends `ran` to a file, put through an
enumerator, a float and a record probe in all three modes on all five clangs: the file absent after every run; the
control, `w.h` built and run (`control/`), wrote `ran`. And `-pedantic` with the unit's `-std=gnu11`, or with
`-std=c11`, on `KEY_HIGHLIGHT`'s compound literal in a static initialiser: no diagnostic on the probe's line on
18.1.3, 19.1.7, 21.0.0 and 22.1.8.

**(d) The value is not needed.** The build emits the C name: `viapath/`'s unit holds `int64_t
h_1kbdkbd_KEY_MAX_HELD(void) { _Static_assert(HERO_RET_INT(KEY_MAX_HELD), ...); _Static_assert(__builtin_constant_p(KEY_MAX_HELD),
...); ... return KEY_MAX_HELD; }`, and `Colour h_1kbdkbd_KEY_HIGHLIGHT(void)` likewise. The route only judges; C
computes the value where the program reads it. And that accessor judges no undefined value itself:
`__builtin_constant_p` answers 1 for every undefined shape above (`bcp-*.c`, Apple 21 and Homebrew 22, `_Static_assert`
holding on all 13), so the judge must stand in the probe. **(c)** The route is clang's front end, `-fsyntax-only`,
nothing linked or run: inside C5's words as panel 235 wrote them. **Windows**: unrun (the box is the coordinator's);
`-fno-wrapv` already stands in C5's words for the MSVC target's `-fwrapv` (`constant_dump.hero`, defect 2360), and the
range assertion uses nothing target-specific, so a run there is owed before landing, not a premise I can state.

**What it means for a binding** (design.md §4.19's ladder, rung 5): a fetched raylib package needs `KEY_A`, `PI`,
`DEG2RAD` and `RAYWHITE`; today it gets none of the four (an enumerator, two floats, a record) and its author copies
digits, the blind arm's `hardcoded` answer, which drifts from the library's header in silence. Every one of them
values clean under the route on this Mac.

## Question 4: the callback's stack, on Linux arm64

**The reproducers, Linux arm64**, `heroes-linux-arm64:latest` (Debian clang 22.1.8, page 4,096), my copy's compiler
built there to stage 3 from `git archive 792b884f2` (`--version`: seed `6a6f271f7d98b0d9`, stage 2 `27306505327f225f`,
stage 3 **`0d8e35f037428249`**, read before any run; `.tmp/linux/stage3.log`):

| program | this Mac (the shared brief) | Linux arm64 (mine), -O0 and -O2 alike |
|---|---|---|
| `c1` (300 held, 4 MiB) | exit 134, 255 held, 1,073,725,440 bytes, asked **4,210,688** | exit 134, 255 held, **1,070,592,000** bytes, asked **4,198,400** |
| `c2` (200 held) | `held 200`, exit 0 | `held 200`, exit 0 |
| `c3` (1,000 held, 64 KiB) | `held 1000`, exit 0 | `held 1000`, exit 0 |
| `c3big2` (20,000 held) | exit 134 after 13,107, asked **81,920** | exit 134 after **15,420**, asked **69,632**, 1,073,725,440 bytes |

**The prediction from the code is confirmed**: 4,198,400 = 4 MiB + 4,096 and 69,632 = 64 KiB + 4,096, the usable
size and the record's page (`cbstack.c:1484-1498`, `counted = size + page`); 255 x 4,198,400 = 1,070,592,000 and
15,420 x 69,632 = 1,073,725,440 (`python3`). So how many held callbacks fit under the 1 GiB differs by platform with
the page (13,107 against 15,420 at 64 KiB), which § 13:438 never states and need not.

**The thread's own stack** (`.tmp/q4/eat.h`, `eat.hero`, canonical by `heroes fmt`): C `alloca`s `EAT` bytes of
the stack it runs on, the main thread's, no coroutine, then calls the program's callback, which recurses `DEPTH`
deep (`down`); `bisect.sh` finds the deepest `DEPTH` that returns, the rest aborting `panic: stack exhausted in
eat.down`. `ulimit -s` 8,176 KiB here, 8,192 KiB there:

| `EAT` bytes | 0 | 1 MiB | 4 MiB | 7 MiB | 8,000,000 | 8,200,000 | 8,300,000 | 8,320,000 to 8,370,000 |
|---|---|---|---|---|---|---|---|---|
| this Mac, deepest | 65,344 | 57,152 | 32,576 | 8,000 | 2,844 | 1,282 | 508 | **508** |
| Linux arm64, deepest | 65,513 | 57,308 | 32,737 | 8,161 | 3,003 | 1,447 | 659 | **508** (8,340,000 to 8,370,000) |

Each MiB C takes costs the callback 8,192 frames here and 8,205 there (`down` is 128 bytes a frame at -O0), so **the
callback's stack is the room left on the thread's own stack, to the frame, on both platforms**, not the thread's
whole stack (sized so, `EAT` 7 MiB would reach 65,000 frames, not 8,000); and **508 frames x 128 = 65,024 bytes is
the 64 KiB floor**, reached on both once the room left is under it. The `makecontext` arm is `c1` and `c3` above.
The 8 MiB of *"where that room is not known"* I did not run (it needs a stack C switches to by hand, outside
`makecontext`): code reading, `hero_cb_size_wanted` (`cbstack.c:1475-1482`), `HERO_CB_SIZE_UNSEEN`.

**Windows, by code reading alone** (unrun; the box is the coordinator's). The range is the thread information
block's, `DeallocationStack` to `StackBase` (`hero_cb_c_range_tib`, `cbstack.c:1802-1808`), so *"the room left"* on
a Windows thread is **the reservation's remainder down to its very bottom**, not the committed part that grows by
guard pages: the callback is sized from address space C has reserved, uncommitted pages included, and since that
bottom holds the guard page and the thread's guarantee, which C's own frames never reach (Microsoft's
*Thread Stack Size*, the historian's item 7: *"until either the stack reaches the reserved size minus one page"*),
a callback there has up to a page and the guarantee more than C had. **A fibre's stack is known too**:
`SwitchToFiber` writes its bounds into the block (the comment above `hero_cb_c_range_tib`), so a callback C calls on
a fibre is sized from the fibre's room; a block C switched by hand without updating it is no range known, the 8 MiB.
The runtime stack itself is reserved `HERO_CB_WIN_LOW + size + page + guard` (`:1503`) and committed from its top,
growing as a thread's does; the 256 KiB below (`:1065`) is that growth's and the guarantee's, never counted.

**Is the candidate sentence (2B) true?** On this Mac and Linux arm64, measured: *"as large as the room left on the
stack C called it on"*, *"never under 64 KiB"* and *"running out of it aborts"* hold for the thread's own stack and
for `makecontext`'s. On Windows, by the code: true of the size, **but its parenthesis, *"(the thread's own, or one
given to `makecontext`)"*, names no Windows shape**: Windows has no `makecontext`, its coroutines are fibres, and a
fibre's room is known. Written as it stands, a Windows reader of a fibre library is told nothing true about the case
that is theirs. The spec-warden's objection to *"8 MiB on any other"* (2S) is right for the same reason.

## Question 1, as the C side sees it

**Neither (S) nor (M) changes anything C sees.** The mark emits no C (the compiler-engineer's reading:
`emit/extern_call.hero` alone reads `.consumes`), an `@` parameter is a pointer to the caller's cell either way, and
a Heroes function with an `@` parameter is never a callback C can be handed (§ 13: a callback's parameters take
*"neither mark"*). So no ABI question; the question is what a binding author writes.

**SQLite on this Mac** (`.tmp/q1/`, the SDK's `sqlite3.h`, `link "sqlite3"`, a `path` package `db` whose group is
§ 13's fence plus `sqlite3_close_v2`, `sqlite3_prepare_v2` and `sqlite3_finalize`). Run: with a statement left
unfinalized, `db.close(@d)` answers `SQLITE_BUSY` (`print(r == db.SQLITE_BUSY)` prints `true`) and the connection
stays open; after `db.done(@s)`, `db.close_always(@d)` answers `0`, exit 0. What the checker does today, one function,
no package:

| program | `heroes check` | what it shows |
|---|---|---|
| `direct.hero`: `r = sqlite3_close(d)` (`when 0`), then `sqlite3_errcode(d)` | **exit 0**; run: exit 134, *a dead C handle reached the argument `db`* | a `when 0` end is no end on every path, in one function either |
| `v2.hero`: `_ = sqlite3_close_v2(d)` (no `when`), then read | **exit 1**, `handle_used_after_end` at `v2.hero:11:27` | an unconditional end is |
| `always.hero`: `sqlite3_close`, then `sqlite3_close_v2` where `r != SQLITE_OK`, then read | **exit 0** | the checker does not see that both branches end it |
| `tr.hero` (OpenSSL's `SSL_set_bio` shape): `ssl_set_one_bio(s, b)` (`b: Bio transfers bio_free`), then read `b` | **exit 1**, `handle_used_after_end` | a transfer into a kept parameter is an end on every path |

**So the mark must say exactly what (M)'s draft says, and nothing more**: `consumes` on a Heroes `@` parameter
where the body ends it on every path, an unconditional `consumes` or a transfer into a parameter the call keeps; and
**no mark** over a `when 0` release (`sqlite3_close`), a transfer into a result (not made when it is null, § 13), or
any end the checker reads as conditional. A wrapper `close(@d: Db) -> i64` over `sqlite3_close` stays unmarked under
(M) and unrefused under (S), and the caller's read after it aborts at run time, exactly as the same read does in one
function today: neither form makes a binding promise what C does not. **The one cost I measured**: the robust SQLite
close, `always.hero`'s shape, ends the connection on every path and the checker cannot see it, so under (M) its
wrapper goes unmarked and its callers keep a run-time stop where a compile-time one was owed. **No `when` form for a
Heroes function** (the mark conditional on its own result) should come with (M): it would need the checker to follow
a result into a branch, which today's does not do even in one function.

## Verdicts, conditions, prediction (written from 02:51:45, `date`)

**No veto.** Nothing proposed changes a value's layout, ownership or NUL at the boundary, or a signature a header is
held to: (P)'s extra parameter is on Heroes functions C reaches only through a thunk, and a missing twin is a compile
error on 18.1.3, 21.0.0 and 22.1.8 (`.tmp/q2/twin/`, `.tmp/linux/twin/`); the mark of (M) emits no C.

| question | verdict | conditions |
|---|---|---|
| 1, 2298 compile time, as the C side sees it | **adopt (M) with route (e)**; no objection from the C side to (S), but a binding's contract then stands in no signature, the one thing a binding's reader reads (`heroes doc`) | `consumes` on a Heroes `@` parameter exactly where the body ends it on every path, a transfer into a kept parameter counting; no `when` form for a Heroes function; a wrapper over a `when 0` release (`sqlite3_close`) or a transfer into a result stays unmarked, and the spec's sentence does not promise a refusal there |
| 2, 2298 the leak | **adopt (T)**; (P) the conservative alternative; **refuse (W) as the default** | the bracket on every call of the program into a package, a call through a function value included, saved and restored; every path that begins a life keeps the place (`hero_handle_acquired_at`, both branches of `hero_handle_retained_at`, the layer's doors); the report names the package's line and the program's call, both by line, in the binary alone; `spawn` hands the spawner's place to the thread it starts; the defect in `hero_calls_spell` above filed and repaired whatever the route; the coordinator's one timing of the adopted route, on a still machine |
| 3, 2358 | **refuse panel 244's route as written** (unsound on three of defect 2109's eleven); **adopt with conditions** the route completed | every leaf judged with its references followed (C2's splice), never a static initialiser alone: an integer leaf as an enumerator under the three words; every float converted to an integer by the 6.3.1.4 range assertion, GNU folding allowed on that line alone; a float leaf by its static initialiser once its integer parts are judged so; no C23 `constexpr` (absent at the floor); `PK_MINDIV`, `R_BRACE`, `R_AE` and `M_ROBJ` refused and `E_FDIV`, `1.0 / 0.0` valued, in a fetched package, as cases; the Windows leg run before it lands. § 13:464: **3B** once an object read is spliced so (it judges `M_OBJ` and values `PK_OBJECT`, measured); **3W** if the landing keeps refusing object reads |
| 4, 3006 | **adopt 2B's words with conditions** | the parenthesis names a fibre's stack, *"(the thread's own, a fibre's, or one given to `makecontext`)"*, or goes; and a run of `.tmp/q4/eat.hero` on the Windows box, which I ask for: it would not change this verdict, only whether *"the room left"* there counts the guard page and the guarantee C never reaches |

**The block my seat's agent definition asks for:**

- `verdict`: **object** (to question 3's route as panel 244 wrote it; adopt with conditions on 1, 2 and 4, and on 3
  completed as above).
- `section`: design.md §1.12 (*"A Heroes program must not segfault and must not corrupt memory ... the boundary is
  complete"*), §1.11 (the FFI as every package's door), §4.19 (the ladder's rung 5, raylib).
- `experiment`: question 2's three routes in C against my copy's runtime (`.tmp/q2/`), built and run on this Mac
  and Linux arm64, counted by `callgrind`; question 3's 66 probes, the build's own opening and words, on clang 18.1.3,
  19.1.7, 21.0.0, 22.1.8 (twice), plus raylib 6.2's real header; question 4's reproducers and `eat.hero` on both
  platforms; question 1's SQLite binding over this Mac's `sqlite3.h`. Clang accepted every probe the tables say it
  accepted, the same verdict on every version.
- `argument` (115 words by `wc -w`): No route here changes what C sees: no layout, no ownership word, no signature a
  header reads, so I hold no veto. The cost lands on the boundary's checks. Question 3: panel 244's static initialiser
  lets `INT_MIN / -1` and `(int)1e10` through on clang 18.1.3 to 22.1.8, three of defect 2109's eleven undefined
  values among them, while C2's enumerator splice refuses `(int)(1000.0 / 60)`, which C defines; a leaf-wise splice
  plus a 6.3.1.4 range assertion judges every shape, nothing run, and frees raylib's `KEY_A`, `PI` and `RAYWHITE`
  for a fetched package. Question 2: (W) costs 14 to 24 percent of a loop's instructions; (T) under 2.5 percent,
  naming the program's line in the binary alone.
- `prediction`: **at the landing of task 2358's route in M-homed-issues**, a fetched raylib 6.2 binding package that
  binds `KEY_A`, `PI`, `DEG2RAD` and `RAYWHITE` builds with no shim and no copied digit on the four CI legs, while
  defect 2109's `R_BRACE`, `R_AE` and `M_ROBJ`, placed in a fetched package's header, stay refused; if the route lands
  as panel 244 wrote it, the second half fails: all three build.
- `condition`: I withdraw the objection to question 3 if a run shows panel 244's static initialiser refusing
  `R_BRACE` (`{ INT_MIN / -1, 2 }`) under some word I did not pass, on the floor's clang; I move question 2 to (P) if a
  case shows (T) naming a wrong line where (P) names the right one, short of a C jump the runtime did not see; and I
  would veto any landing that gives a package function a C signature reachable by C without its twin.

## What I did not do

No timing (`uptime` read 24 to 34 throughout). No paid run. No GitHub write; `gh` not used. No credential read or
printed. No commit. My scratch is `.claude/worktrees/271-ffi-pragmatist/.tmp/` alone, inside the repository's root
(`TMPDIR` there); `apt-get` fetched Debian's `valgrind` into my Linux container and Ubuntu's `clang` into two
`ubuntu:24.04` containers, from their public mirrors. Containers, one at a time: `p271-ffi-linux`
(`heroes-linux-arm64:latest`, stopped and removed), `p271-ffi-gtk` and `p271-ffi-u24` (`--rm`, ended with their
commands). The other containers running beside mine (`p272-ce-linux`, `b-rebel-2680`, `k-scram-2630`) are not mine
and were not touched. In the frozen tree I wrote this file alone.
