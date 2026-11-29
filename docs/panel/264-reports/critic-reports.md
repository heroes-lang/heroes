# Panel 264, the completeness critic's second reading: the reports

Written 2026-11-29 from 00:34 (`date`), as the runs went, on `264-briefs/critic-second.md`. Read whole first:
`critic.md`, `00-shared.md` (as repaired), my first reading `critic-briefs.md`, and the four reports with what they
cite: `compiler-engineer.md` (and `compiler-engineer-a4dx.diff`), `ffi-pragmatist.md` (with `-e.diff`, `-f.diff` and
`programs/ffi-pragmatist/`), `spec-warden.md` (with `spec-d.diff`, `spec-dn.diff`, `spec-ad.diff`, `spec-adn.diff`),
`historian.md`; lane sig4's draft `d-lane-sig4-2.md` (`rebel-scratch/coord/issues/`) and lane sigdoor's branch.

I give no verdict on any route.

**My ground**: `.claude/worktrees/264-critic2` at `90682b99d`, detached; the seed's compiler (`clang`, `real 17.34 user
16.21`) and stage 2 (`heroes-next`, `real 186.26 user 138.97`, load 7 to 11, not a duration), **`sources
02bfc8a6246bf181`**, the key every seat's stage 2 names. Scratch `.claude/worktrees/264-critic2-scratch/`. Linux arm64:
one container, `264-critic2` (`heroes-linux-arm64:latest`, glibc 2.41), the tree copied in by `tar` (no `.git`, no
`build`), its own seed compiler and stage 2.

**The candidate** (`rt-cand`): a copy of `90682b99d`'s `runtime/` with `compiler-engineer-a4dx.diff`, then
`ffi-pragmatist-e.diff`, then `ffi-pragmatist-f.diff` applied by `patch -p1`, each clean. `diff -rq` reads it
**identical** to the ffi-pragmatist's `rt-a4dxef`; my `rt-a4dx` (the first diff alone) identical to the
compiler-engineer's `rt-a4dx`; my `rt-base` identical to `90682b99d`'s `runtime/`. So every run below under the
candidate is the route the sitting would adopt, from the files the seats published, not from their folders.

**A fault of my own method, said first.** The Linux copy was made by macOS's `tar`, which wrote an AppleDouble file
`._<name>` beside every file carrying an extended attribute; in `tests/golden/run/` each became a case of its own
that cannot build. Every Linux run-form count below is read from the `FAIL` lines with that junk taken out (`grep -E
'^FAIL run/[^.]'`), the harness's own totals counting it (213 junk failures over the ten signal filters, 119 under
`coroutine`, 63 under `callback`). No shape run is touched by it (the shapes and the Boost program are read from my scratch through a
mount). The compiler-engineer's Linux totals (200 and 15 of 215, its § 20) hold no such junk, so its copy did not
carry it.

## 1. The candidate in the run form, the four builds a case

The harness built once with `90682b99d`'s own runtime, the candidate named by `HEROES_RUNTIME`, one filter at a time
(`264-critic2-scratch/family.sh`, the seats' method). A case expected to exit 0 must write nothing on stderr, so any
refusal or R-d abort of a correct program is a `FAIL`.

| filter (cases) | this Mac | Linux arm64 |
|---|---|---|
| the ten signal filters (215) | the ffi-pragmatist's run, 200 and 15 (`fam-mac-ef.txt`), not repeated | **200 passed, 15 failed** (from 23:41 UTC) |
| `coroutine` (119) | **104 passed, 15 failed** | **104 passed, 15 failed** |
| `callback` (63) | **63 passed, 0 failed** (both Mac filters 00:39 to 00:54) | **63 passed, 0 failed** (all twelve filters 23:41 to 00:03 UTC) |

**The 15 are the same 15 names in all three lists**: `diff` of each sorted list of real `FAIL` lines against the
compiler-engineer's own list for R-d'' with (a4) on this Mac (`264-compiler-engineer-scratch/fam/mac-a4dx-*.log`)
prints nothing. Every `FAIL` line names `-O0`, the first build, the program refused there: a jump R1
classes *may* (2702's own-stack row, 2705, 2848's two, 2850's four, 2851's two, 2868's one, 2872's two, the two
*yields* rows). **`coroutine` holds 29 cases outside the ten signal filters and `callback` 21, 49 distinct** (`ls`
of `tests/golden/run`, `grep`), none of which any seat ran under any route: **none flips under the candidate**, on
either platform. Linux's ten filters show no `d-lane-sig4-2` flake this time (`fixedbugs-2873-...` is
in no `FAIL` line); this Mac's ten were the ffi-pragmatist's run, not mine.

## 2. The compiler-engineer's 21 shapes and its `q3c`, under the candidate, both platforms

The programs copied from `264-compiler-engineer-scratch/shapes/` unchanged, built by my stage 2 under `rt-cand`, each
run bounded at 60 s and 64 KiB (`sh.sh`); 3 runs at `-O0`, 3 at `-O2`, 2 at `--sanitize -O0`, on this Mac
(`mac-ce-cand.txt`, 00:48 to 00:50) and in Linux arm64 (`lx-shapes-cand.txt`, from 23:59 UTC). The ffi-pragmatist ran
these on this Mac at `-O0` only, 2 runs; Linux and the other two builds are new. **Every cell reads the same on both
platforms at all three builds**, each run of a cell alike:

| shapes | the candidate, both platforms, `-O0`, `-O2`, `--sanitize -O0` |
|---|---|
| `as0`, `as3`, `as5`, `as7`, `c2918`, `c2705`, `r2918` | refused **before** `answer` (no `answer ran` line), ONSTACK's words |
| `as1`, `as2`, `as4`, `ck`, `q4` | refused before, OFFSTACK's words |
| `as6` (no Heroes code inside the signal) | R-d's abort at the handler's return |
| `as8` (the program's own code, no callback) | R-d's abort at the handler's return, after the program's code ran |
| `un0` | refused before, STANDING's words |
| `b2918`, `un1`, `wd0`, `wd1`, `h1`, `n2745` (R1's ends) | run, `answer ran` printed, exit 0 |

`grep 'answer ran'` over both files finds it in `b2918`, `n2745` and `un1` alone, the correct programs that call it.
So in Linux arm64 too the candidate keeps every R1 end the compiler-engineer built, and closes `as_3`, which
`90682b99d` runs there (that seat's § 9).

**`q3c` under the candidate**: refused before `answer` at the first signal, ONSTACK's words, **40 of 40 plain `-O0`
and 40 of 40 at `--sanitize -O0` on this Mac** (the sanitized runs bounded at 10 s, as that seat's), **40 of 40 and 20
of 20 in Linux arm64**. Nothing crashed, hung or corrupted: Q3's run, which kills or corrupts `90682b99d` in 37 of 40
sanitized here and 40 of 40 plain in Linux (the compiler-engineer's §§ 3, 3c), is refused before the harm on both.

## 3. The class with no callback: `as_8` driven by Q3's timer (`q8c`, `q8d`, written here)

The compiler-engineer's `as_8` (its § 17) showed that 2919's class reaches the program's own code with no callback,
and that no route refuses it before; nobody measured what that costs. **`q8c` and `q8d`** (`shapes/q8.h`,
`shapes/q8d.h`, `q8c.hero`, `q8d.hero`): `as_8`'s shape (a handler on a coroutine's heap stack saves its point by the
program's own assembly and `siglongjmp`s to the runner's save; the runner **returns to the program**, whose own code
builds and drops 64 small arrays while the handler waits; the program then brings the handler back) driven by
`ITIMER_PROF` every 200 µs, its alarm landing in C's own `malloc` loop on the coroutine; 400 rounds a run, every count
checked by the program. `q8c` allocates blocks of 16 to 511 bytes, `q8d` of 16 to 4,015, `q3c`'s sizes. Each run
bounded (60 s or 30 s plain, 15 s sanitized) and 64 KiB.

| program, runtime | this Mac, `-O0` | this Mac, `--sanitize -O0` | Linux arm64, `-O0` | Linux arm64, `--sanitize -O0` |
|---|---|---|---|---|
| `q8c`, `90682b99d` | 10 of 10 run, checks true (42 to 116 parkings a run) | **7 killed (SIGKILL), 3 aborted** | 10 of 10 run, checks true (98 to 108 parkings) | **6 hung to the bound, 4 ASan aborts** |
| `q8c`, the candidate | R-d's abort, 10 of 10 | R-d's abort 9, **1 killed (SIGKILL) before it** | R-d's abort, 10 of 10 | R-d's abort, 10 of 10 |
| `q8d`, `90682b99d` | 20 of 20 run | 8 ASan aborts, 2 run | **20 of 20 died**: glibc's heap checks 18 (`_int_malloc` assertion 7, *corrupted size vs. prev_size* 5, *corrupted double-linked list* 4, two others 1 each), a null pointer read 1, SIGSEGV with nothing said 1 | 7 ASan aborts, 3 run |
| `q8d`, the candidate | R-d's abort, 20 of 20 | R-d's abort, 10 of 10 | R-d's abort, 20 of 20 | R-d's abort, 10 of 10 |

The kills on this Mac are read from the reports macOS wrote (`~/Library/Logs/DiagnosticReports/`, read only): every
SIGKILL of `q8c`, today's seven and the candidate's one, reads *"BUG IN CLIENT OF LIBPLATFORM: Trying to recursively
lock an os_unfair_lock"*, with **`h_q8c_build` ← `h_q8c_main`** on the stack: the program's own function, no callback
anywhere, killed inside its own allocation. The sanitized aborts of `q8d` on both platforms read ASan's *"CHECK failed:
sanitizer_stacktrace.cpp:78 ((stack_top)) > ((stack_bottom))"*: the sanitizer unwinding across the assembly restore,
the switch it is never told of (my first reading's § 6).

**What it says.** (1) Today's runtime lets 2919's class corrupt glibc's heap **with no callback at all**, 20 of 20
plain runs in Linux arm64 at `q3c`'s block sizes: Q3's answer holds for the program's own code, not only for a
function C calls back. (2) The candidate refuses none of it **before**: R-d'' ends every run at the first handler's
return, after the program's code ran once while C's allocator was interrupted; in 60 runs of `q8d` and 39 of `q8c`
that one window did no harm the program or the system saw, and in **1 of 10 sanitized `q8c` runs on this Mac the
harm came first** (the SIGKILL above), as the compiler-engineer measured for R-d alone on `q3c` (5 of 300 killed,
its § 3b). So under the candidate **the class is not closed**: its residue is `as_8`'s, with a crash rate measured
here for the first time, and R-d'' is what bounds it to one window.

## 4. The shapes beside (e) and (f), and beside R-d's words (written here)

CLAUDE.md § RUN IT asks a repair to be attacked at the shapes next to it; (f) is keyed on a nested interruption, and
R-d's words on a save the runtime cannot see. Runtimes: `90682b99d`, R-d'' with (a4) (`rt-a4dx`), the candidate, and
on this Mac's nested runs also (e) alone (`rt-a4dxe`, `diff -rq` identical to the ffi-pragmatist's); 2 runs at `-O0`
and 2 at `-O2` a cell (`mac-a9.txt`, `mac-a9b.txt`, `mac-s6.txt`; Linux: `lx-q8d.txt`).

- **Nested 2919** (`shapes/as9.h`, `a9n0` to `a9n4`): an inner handler on the alternate stack, its signal raised by
  an outer handler on the same alternate stack, so its interrupted stack pointer lies there above its own entry, the
  place (f) answers *cannot tell*; it saves by assembly and jumps into a coroutine (`a9n1`) or to the runner's save
  (`a9n3`), the function is called, the save brings it back. Controls: the same with no outer handler (`a9n0`,
  `a9n4`), and nested on the thread's own stack (`a9n2`). **Under the candidate every one is refused before the
  function, on both platforms, 4 of 4 a cell**: the coroutine landings in ONSTACK's words, the runner landings in
  OFFSTACK's, exactly as under R-d'' with (a4) without (f). Why (f) loses nothing here, read from `back3` and not
  probed: the **outer** handler's own entry, whose signal interrupted the coroutine, is left by the same jump and is
  parked by (a4)'s rule (*not back into*), so the callback is refused on its account whatever the inner's answer is.
  `90682b99d` runs all five in Linux arm64 with the function inside (4 of 4 each, `answer ran` printed); on this Mac
  it refuses `a9n0` and `a9n1`, the jumps into a coroutine from the alternate stack, in INSIDE's words (F8's Darwin
  difference), and runs `a9n2`, `a9n3` and `a9n4` with the function inside.
- **`as_6` with a save the runtime sees** (`shapes/s6.h`, `s6m0` a `sigsetjmp` inside the handler brought back by
  `siglongjmp`, `s6m1` a `getcontext` brought back by `setcontext`; the coroutine calls nothing of the program): **run
  under every runtime, 4 of 4 each**, the candidate's R-d silent; `as6` beside them, the save unseen, R-d's abort 4 of
  4 under R-d'' with (a4) and the candidate. So the spec-warden's residue (its Q4 item 4: R-d's words *"a save point
  this runtime cannot see"* said of a save it saw) does not arise on these two (why was not probed; `hero_rebind_reentered` keeping a
  standing entry rather than pushing one is the reading for `s6m0`). This Mac only; a handler brought back after its entry was **dropped**
  (an end, then a jump back into its frames) is unrun, and POSIX calls that jump undefined (the historian's P1).

## 5. *Starting fiber switch while in fiber switch*: lane sigdoor's defect, by its cause

The ffi-pragmatist read ASan's fiber deaths on its `swback_*` shapes under every route, today's included, and named
them `d-lane-sig4-2`'s class without a run. My candidate reproduces them on this Mac (`mac-bk-cand.txt`, sanitized, 5
runs: `swback_own` 2, `swback_carve_lj` 2). The death prints no stack (8 runs of `swback_own` sanitized kept whole, 3 deaths, each output the one line `==N==ERROR:
starting fiber switch while in fiber switch`; those files went with the builds), so
the cause was asked of the two runtimes that differ by lane sigdoor's repair alone. **Lane sigdoor's branch at
`6d195905e`** (`90682b99d`, lane bpp-land's steps 221q to 221v, and step 228a, `d900308ee`, the repair): `git diff
d900308ee 6d195905e -- runtime selfhost seed` prints nothing, and `git diff --stat 2c294300e d900308ee` names
`runtime/parts/cbstack.c` alone, so one compiler (built from `6d195905e`'s seed, stage 2 `sources 3e06e8506ac83e31`,
from `git archive` into `264-critic2-scratch/sd/`) serves both, with `6d195905e`'s runtime and `2c294300e`'s (the
same tree before 228a). The ffi-pragmatist's `bk.hero` at `--sanitize -O0`, 20 runs a shape (`mac-sigdoor.txt`, 00:52
to 00:56):

| shape | before 228a | after 228a |
|---|---|---|
| `swback_own` | run 15, **FIBER 5** | run 20 |
| `swback_carve_lj` | run 8, **FIBER 12** | run 20 |
| `swback_alt` | run 18, **FIBER 2** | run 20 |
| `swback_alt_lj` | panel 258's ALLOC stop 19, **FIBER 1** | ALLOC 20 |

**20 of 80 before, 0 of 80 after**, one compiler, the runtimes differing in `cbstack.c` alone: **these deaths are
`d-lane-sig4-2`'s**, the handler's own `__sanitizer_start_switch_fiber` (the binding's `bk_switch`) taken inside the
door's switch that 228a now holds every signal across, not the binding's and not any route's. (`swback_alt_lj`'s ALLOC
stop is today's misreading of a jump made elsewhere, the ffi-pragmatist's § 5, which sigdoor's tree keeps and (e)
removes.) **And the candidate composes with 228a**: its three diffs apply to `6d195905e`'s runtime by `patch -p1`
(the first with an offset in `cbstack.c`), and that runtime (`rt-sdcand`) runs every `swback_*` shape sanitized 10 of
10 (**FIBER 0 of 40**), `ljback_alt` sanitized 10 of 10, and every Boost shape at `-O2` as the candidate does over
`90682b99d` (3 runs each); `s_k_runner_alt`, `s_sched_alt` and `q_alt_lj` STANDING before, sanitized 10 of 10
(`mac-sdcand.txt`). Linux arm64: § 5a.

### 5a. The same in Linux arm64

Lane sigdoor's tree copied into my container (`/w2`, from the same `git archive`), its seed's compiler and stage 2
built there (`sources 3e06e8506ac83e31`, the same key), `bk.hero` against the transcribed library, `--sanitize -O0`, 10
runs a shape (`lx-sd.txt`, from 00:03 UTC):

| shape | before 228a | after 228a | the candidate over 228a (`rt-sdcand`) |
|---|---|---|---|
| `swback_own` | **FIBER 10** | run 10 | run 10 |
| `swback_carve_lj` | **FIBER 10** | run 10 | run 10 |
| `swback_alt` | **FIBER 10** | run 10 | run 10 |
| `swback_alt_lj` | **FIBER 7**, ALLOC 3 | ALLOC 10 | run 10 |

**37 of 40 before, 0 of 40 after**: in Linux arm64 too the deaths are `d-lane-sig4-2`'s, and 228a closes them.
The candidate over 228a, the same run: `ljback_alt` and `wd_main_alt` (the race's two) run 10 of 10 each sanitized,
`s_k_runner_alt` and `q_alt_lj` STANDING before any call 10 of 10 each.

## 6. The ffi-pragmatist's Boost.Context programs under the candidate, both platforms

`bk.hero`, `bkdoor.h`, `bkshapes.h` copied from `programs/ffi-pragmatist/` unchanged, built once a level by my stage 2
under `rt-cand` (`bk.sh`): on this Mac against Homebrew's `libboost_context.dylib` (`--library /opt/homebrew/lib`); in
Linux arm64 against that seat's transcription `bkfctx_elf.S`, built in my container as `/w/lib/libboost_context.so`
(`nm -D` names the three C++ linker names; I did not repeat that seat's word-by-word comparison with the dylib, so
"the library's own code" in Linux rests on its `mac-words.txt` and `lx-words.txt`). Each run bounded at 60 s and 64
KiB. This Mac `mac-bk-cand.txt` (00:40 to 00:44), Linux `lx-shapes-cand.txt`:

| shape | this Mac: `-O2` 5, `--sanitize -O0` 5, `-O0` 2 | Linux arm64: `-O2` 5, `--sanitize -O0` 5, `-O0` 2 |
|---|---|---|
| `ret`, `ret_alt`, `wd_main_alt`, `wd_main_own` | run, every run | run, every run |
| `ljback_alt` (R1's end, the race of that seat's §§ 3 to 5) | run, every run | run, every run, with 10 more at `-O2` and 10 more sanitized: **15 of 15 each**, and `wd_main_alt` (no library) the same: the race that refused `ljback_alt` 13 of 13 and `wd_main_alt` 10 of 13 sanitized runs there under R-d'' with (a4) (that seat's § 9) does not show |
| `swback_alt_lj`, `swback_carve_lj` (correct, vetoed under R-d'' with (a4)) | run, every run, but `swback_carve_lj` **FIBER 2 of 5** sanitized | run plain; **FIBER 5 of 5** sanitized |
| `swback_own`, `swback_alt` | run, but `swback_own` **FIBER 2 of 5** sanitized | run plain; **FIBER 5 of 5** sanitized each |
| `ljback_own` (a never-handed stack) | STANDING before any call, every run | the same |
| `s_k_runner_alt`, `s_k_co_alt`, `s_sched_alt`, `q_alt_lj` (2919 over the library) | **STANDING before any call**, every run; no `cb(...) gave` line | the same |
| `s_sched_alt_nolj`, `s_sched_own`, `q_alt_nolj` | STANDING before, every run | the same, but `q_alt_nolj` FIBER 1 of 5 sanitized |

Every `checks` line the correct shapes print reads `true` (`grep -c 'checks true'`: 80 on this Mac, 84 in Linux arm64; `checks false`: 0 in each). **So the
ffi-pragmatist's reading of the candidate holds on both platforms at the three builds**: no correct program refused
by a route's words, every 2919 shape over the library refused before the function. **What is left is ASan's fiber
death alone**, on this Mac now and then and in Linux arm64 on every sanitized run of the four `swback_*` shapes: § 5
shows it is `d-lane-sig4-2`'s window, closed by lane sigdoor's step 228a on this Mac (and § 5a in Linux).

## 7. The spec-warden's words against the candidate, word by word

**The ground still holds**: `main`'s spec reads `deca4f570f4bd3bd` (`shasum -a 256`), the digest the spec-warden
read; `spec-215a-over-main.diff` applied to it gives `264-spec-warden-scratch/r1-on-main.md` byte for byte (`cmp`);
and `spec-d.diff`, `spec-dn.diff`, `spec-ad.diff`, `spec-adn.diff` each apply to that text (`patch --dry-run`).
`spec-ad` is `spec-d` and `spec-adn` is `spec-dn` (`cmp`), so there are two drafts, D's and DN's. I did not count
tokens again: the texts are the bytes the seat counted (+64 and +42 real over R1 on `main`).

| words | what the candidate does, measured above | true? |
|---|---|---|
| **W0a**, *"back into a call the signal interrupted, not one a switch of C's had left"* | `ck`, `q4`, `as_1`, `as_2`, `as_4` refused (a handler on a coroutine's stack jumping to the runner, whose call a `swapcontext` left), and `ck`'s golden is one of the 15; `wd0`, `wd1` (the door is the runtime's switch, not C's), `ljback_alt`, `wd_main_alt`, `b2918`, `h1`, `n2745` run | **true, and needed**: without it the spec-warden's reading (ii) makes the 2872 golden's refusal a broken end |
| **W1**, *"unless this runtime cannot tell that the jump landed there (on a coroutine's stack `makecontext` was never given, or ...)"* | `un0` (the program's own switch) and `ljback_own` (Boost's) refused STANDING, both platforms, every run; `un1` runs | **true, and needed**: the example R1 holds alone, *a system whose C library it cannot read*, predicts both run on this Mac and in Linux arm64 |
| **D**, *"and where it does so by a save this runtime cannot see, the program may abort when the handler returns, saying so"* | `as_6`, `as_8`, `q8c`, `q8d` abort at the handler's return in R-d's words (*"C brought the handler back by a save point this runtime cannot see"*), both platforms; `s6m0`, `s6m1` (the save seen) are not aborted | **true on every run but one**: the sanitized `q8c` run on this Mac killed before the return (§ 3), where no word is true, a crash being neither a run nor an abort saying so (the spec-warden's own criterion, its Q2 table) |
| **DN**, *"may abort, at its call or when the handler returns, saying the handler was not seen to end, ..."* | the same four abort with **no callback called** while the handler was away; R-d's words never say *"not seen to end"* | **false on the candidate**, twice: the abort it ties to a callback comes where none was called, and its promised words are not R-d's |

**What `as_6` needs said: D, or a route that does not abort it.** DN's route exists (R-d', the compiler-engineer's
`-a4dp.diff`, rebuilt here from the published diff, `diff -rq` identical to that seat's): **in Linux arm64 R-d' with
(a4) runs `as6` 20 of 20 and `as8` 20 of 20, and `q8d` dies of glibc's heap checks 20 of 20** (`lx-q8d-a4dp.txt`):
the narrowing that spares `as_6` gives back the whole of § 3's harm, since at the wrapper `as_6` and `as_8` cannot be
told apart (the compiler-engineer's § 17). So on these runs DN, and with it the spec-warden's P3 (*"at least 4 of 5
readers of DN [answer] that it runs"*), describe a route §1.12 refuses.

**D is wider than the candidate.** It permits the abort wherever C jumps back into a handler's frames by a save the
runtime cannot see, and Boost's own `jump_fcontext` switching back into a handler (`swback_*`) is such a save: under
D those four correct programs *may* abort, though the candidate runs them every plain run (§ 6). The candidate's
R-d'' fires only where the runtime had **seen a jump** leave or park the handler (the entry gone, or parked with no save
seen); a D narrowed to *"where C, having jumped out of it by `longjmp`, `siglongjmp` or `_longjmp`, brings it back by
a save this runtime cannot see"* would be true on every run above and would not license aborting `swback_*`. Unworded
and uncounted here: the spec-warden's to draft and price.

**A refusal's words, beside the spec** (§4.17, not a token of it): under the candidate the four 2919 shapes over the
library are refused in STANDING's words, whose examples are *"an inline `__builtin_longjmp`, a C++ exception, a jump
inside a system library"* (`mac-bk-cand.txt`, `s_k_runner_alt`); the cause, a library's own context switch, is the
example OFFSTACK's and R-d's words give and STANDING's do not. Before (e), R-d's words named it, after the function
ran. A true message less exact than it could be, by the classes of `.claude/rules/verification.md`.

## 8. What is still nobody's

- **`c2918`** (the compiler-engineer's § 5: 2918's refused program with its coroutine carved from the runner's frame).
  Run again here at `90682b99d`: **runs, `answer ran for 7`, `al_2: 70`, 6 of 6 on this Mac** (`-O0`, `-O2`;
  `mac-base-nobody.txt`), as that seat read on both platforms. Under the candidate it is **refused before `answer`,
  ONSTACK's words, both platforms, all three builds** (§ 2). Issue 2918 is open, and its body and comments name no
  carved coroutine (`gh issue view 2918 --json body,comments | grep -i 'carv\|runner.s frame'`: nothing), so no
  record holds this shape: its cause is 2918's repair's own (`hero_sig_back_into` judging one stack's addresses,
  that seat's probe), so by `.claude/rules/verification.md` § Bounded discovery it is 2918's item, not an
  `adjacent` filing; its golden belongs with 2918's closing, and it closes only with (a4) or a route as wide.
- **`as_8`'s class, now measured** (§ 3): no callback, the program's own code run while the handler waits; today it
  corrupts glibc's heap 20 of 20 plain runs (`q8d`, Linux arm64); the candidate ends it at the handler's return, once,
  and the harm came first in 1 of 10 sanitized `q8c` runs on this Mac. **No route refuses it before, and none was
  built**: the compiler-engineer named one (a question at every return from C into the program) and neither built nor
  priced it. What would have to be true, read here: the emitted C calls an `extern` function directly, `t1 =
  as8_run();` (`heroes-next build shapes/as8.hero --emit-c`), with nothing of the runtime's after it, so such a route
  is an emission change at every `extern` call site (`selfhost/emit/`), the compiler-engineer's ground, priced per
  call; it would also spare `as_6` (no return into the program while its handler waits), which R-d'' aborts. Unrun.
- **`ljback_own`** (a handler on a stack the runtime was never handed, Boost's, `siglongjmp`ing back into its own
  call): refused in STANDING's words under the candidate on both platforms at every build (§ 6), and by every route and
  today's runtime in the ffi-pragmatist's runs, as `un0`. R1 with W1 makes it a stated exception; the
  ffi-pragmatist's route for it (a binding lends the runtime the stacks it makes) is a new interface of the runtime, a
  sitting's. No issue holds either, nor `c2918`, nor `as_8`'s route: `gh issue list --state all --search` for
  *Boost.Context*, *carved coroutine* and *lend a stack* finds closed issues on other shapes (2812, 2828, 2830, 2855
  among them) and none of these, a negative resting on those words. STANDING's words for it name *"an inline `__builtin_longjmp`, a C++ exception, a jump inside a
  system library"*, none its cause: the runtime followed the `siglongjmp` and could not place its landing. Today's
  words, not the route's.
- **The fiber deaths**: lane sigdoor's `d-lane-sig4-2`, by its cause (§ 5), on its own branch; the candidate's
  `--sanitize` cleanliness on `swback_*` waits on that branch's landing, not on the route.

## 9. Claims not measured by the command that settles them, and contradictions between seats

- **The compiler-engineer's § 11 and § 18, *"refuses every callback shape before the function wherever the runtime
  can tell"***, against the ffi-pragmatist's § 3 (R-d'' with (a4) ends the 2919 shapes over Boost only after the
  function). Both measured; the ffi-pragmatist's is right for a library's switch (the jump out is made on another
  stack than the handler's, so (a4)'s park never asks). Under the candidate the claim holds for both seats' shapes on
  both platforms (§§ 2, 6), but **not for `as_8`'s class** (§ 3), which has no callback.
- **The compiler-engineer's *"the recommended route's whole cost ... is those 15 goldens"*** is the family's cost;
  outside it R-d'' with (a4) aborts two correct Boost programs every run (the ffi-pragmatist's §§ 3 to 5). Under the
  candidate both run, and the family and `coroutine` and `callback` read the same 15 (§ 1).
- **The ffi-pragmatist's *"(e) ... (f) ... neither runs on a handler's entry or return, so the compiler-engineer's
  counts ... stand"***: read, not counted, as it says. Both hunks lie in `hero_sig_prune_to` / `hero_rebind_prune_to`
  and `back3_one` (the diffs' own hunk headers), which a handler with no jump never calls; so the no-jump counts
  stand by the diff, and the cost at a jump is uncounted by anyone.
- **The spec-warden's verdict**, *"approve (b)'s words, W0a + W1, conditional on Q3"*: Q3 has run (the compiler-
  engineer's §§ 3, 3c: (b) kills or corrupts), so by its own condition the approval moves to the most robust route the
  run admits; that seat never saw R-d'', (e) or (f). § 7 holds its drafts to the candidate.
- **The historian's negative**, *"no language runtime among those read refuses at its wrapper's return"*, rests on
  the three queries it names; it says so. No contradiction with any run.
- **Lane sig4's account, *"refuses ... `as_0`, 2705's"***, against the compiler-engineer's § 1 ((a) runs `c2705`):
  the run settles it for the compiler-engineer.
- **My brief names `6d195905e` as lane sigdoor's repair**; the draft `d-lane-sig4-2.md` names step 228a,
  `d900308ee`. `6d195905e` is the branch's head (228b's emissions, on 228a); the runtime is the same at both (`git
  diff d900308ee 6d195905e -- runtime selfhost seed` prints nothing).

## 10. Where `int_sp` reads 0, and route A, under the candidate

Made as the compiler-engineer made its own (`diff -r` of its folders read first): `rt-cand-noregs` is the candidate with
that seat's `parts/stack.c` from `rt-a4dx-noregs` (the four arms of `hero_stack_regs` removed; the route's diffs do
not touch `stack.c`, `diff` empty), and `rt-cand-routeA` the candidate with `HERO_JMP_NO_DECODE` and
`HERO_JMP_MAKE_IN_C` defined where that seat's `rt-a4d-routeA` defines them. Fifteen of its shapes, 2 runs at `-O0`
(`run-noregs.sh`; `mac-noregs.txt`, `lx-noregs.txt`).

- **No registers, both platforms: the candidate reads cell for cell as R-d'' with (a4) without registers**: `as0`,
  `as1`, `as4`, `as7` **end only after `answer` ran** (R-d's abort at the return), `as6`, `as8` R-d's abort, `c2918`
  refused before, `wd0`, `wd1`, `un1`, `h1`, `n2745`, `ck`, `q4` run, and **`b2918`, R1's end, refused in PARKED's
  words**, as at `90682b99d` without registers (the compiler-engineer's § 10). (f) returns *cannot tell* before its own
  test where `int_sp` is 0 (`if (e->int_sp == 0) return -1;`, the line above it), so nothing of (e) or (f) moves there.
- **Route A's simulation, Linux arm64: the candidate refuses `wd0` and `wd1`**, the watchdog jumping back across the
  door, R1's end, OFFSTACK's words, 2 of 2 each; `ck`, `q4` refused; every 2919 shape refused before; `un1`, `b2918`,
  `h1`, `n2745` run. As the compiler-engineer found for (a4) (its §§ 13, 14): (e) and (f) do not repair it. Route A is
  glibc's other architectures (`sigjump.c`: route C needs `__aarch64__` or `__x86_64__`), none a CI leg; the only words
  that cover it are W1's second example, *"a system whose C library it cannot read"*. That seat's fix (answer *cannot
  tell* on route A's bound) is unbuilt.

## What I ran, and what I did not

**Ran** (every script, program and log in `.claude/worktrees/264-critic2-scratch/`): my worktree at `90682b99d`, the
seed's compiler and stage 2 on this Mac and in the container (`sources 02bfc8a6246bf181` both); lane sigdoor's tree at
`6d195905e` by `git archive`, its compiler on both platforms (`sources 3e06e8506ac83e31`); the candidate, R-d'' with
(a4), (e) alone, R-d' with (a4), and the candidate over sigdoor's runtime, each from the published diffs and checked by
`diff -rq` against the seats' folders where one exists; the candidate's no-registers and route-A variants as the
compiler-engineer made its own. The run form under the candidate: `coroutine` and `callback` on this Mac, the ten
signal filters with `coroutine` and `callback` in Linux arm64. The compiler-engineer's 21 shapes at three builds and
`q3c` (40 and 40 here, 40 and 20 there) under the candidate on both; the ffi-pragmatist's 17 Boost shapes at three
builds under the candidate on both, and its `swback_*` under sigdoor's runtime before and after 228a and under the
candidate over it on both. Written here and run: `q8c`, `q8d` (§ 3), `a9n0` to `a9n4` (§ 4), `s6m0`, `s6m1` (§ 4).
Every run bounded in time and in output. The machine was shared (lane route-int's container `rti` beside mine), loads
5 to 12 by `uptime`: no timing is claimed.

**Not run**: Darwin and Linux x86-64; Windows; this Mac's ten signal filters under the candidate (the ffi-pragmatist's
run, cited); Boost's own ELF build; the `main` runtime as a column (`c2918` on `main` is defect 2918 itself, its
repair unlanded); a handler brought back after its entry was dropped; any instruction count; the llm-ergonomist's
reading; a `heroes measure` of the drafts (their bytes are the counted ones). I committed, pushed, filed and merged
nothing. Outside the repository: the container (removed when done, below) and the crash reports macOS wrote itself for
my programs' aborts in `~/Library/Logs/DiagnosticReports/`: **430** named for my binaries since 00:35 (`find
-newermt`, names `bk-cand*`, `bk-sd*`, `cand*`, `base*`, `a4dx*`), and 131 named `probe.*`, the harness's case
binaries, mine in part and not attributable; read for § 3 and left in place: deleting them is the author's to ask.

## What the synthesis must settle

**Each seat's veto, on these runs** (the candidate is R-d'' with (a4), (e) and (f), built from the three published
diffs; every command named is in `264-critic2-scratch/`):

| seat, veto | state | settled by |
|---|---|---|
| ffi-pragmatist, **veto on R-d'' with (a4)** (`swback_alt_lj`, `swback_carve_lj` aborted in false words; `ljback_alt`, `wd_main_alt` refused by (a4)'s race) | **lifted on these runs once (e) and (f) stand with it**, its own condition: both correct programs run every plain run on both platforms at `-O0` and `-O2`; `ljback_alt` and `wd_main_alt` 15 of 15 at `-O2` and 15 of 15 sanitized in Linux arm64, 5 of 5 each here; every 2919 shape over the library refused before (§ 6). Its approval was provisional on Linux arm64's run form: **200 and 15, the same 15**, and `coroutine` 104 and 15, `callback` 63 and 0 (§ 1). Its approval's three turning conditions (a family golden flipped beyond R-d'' with (a4)'s, an R1 end refused, the Linux family) did not occur. **Standing** for R-d'' with (a4) **without** (e) and (f), which nothing here re-ran | `bk.sh` → `mac-bk-cand.txt`, `lx-shapes-cand.txt`; `family.sh` → `fam/lx-cand-*.log`, `fam/mac-cand-*.log`; `sh.sh` → `mac-ce-cand.txt`, `lx-shapes-cand.txt` |
| ffi-pragmatist, the sanitizer exception in its condition (*"FIBER excepted, `d-lane-sig4-2`'s class"*) | **settled as `d-lane-sig4-2` by its cause**: 20 of 80 → 0 of 80 here, 37 of 40 → 0 of 40 in Linux arm64, one compiler, runtimes differing by step 228a alone; the candidate over 228a reads FIBER 0 (§§ 5, 5a). So it is a **landing order**, not an exception: the candidate is `--sanitize`-clean on the library only with lane sigdoor's 228a beside it | `bk.sh` → `mac-sigdoor.txt`, `lx-sd.txt`, `mac-sdcand.txt` |
| ffi-pragmatist, **vetoes on (a), R-d alone, R-d' with (a4)** | **standing**; R-d' with (a4) now also measured unsafe: `q8d` 20 of 20 glibc heap aborts in Linux arm64, `as6`, `as8` run (§ 7) | `sh.sh` → `lx-q8d-a4dp.txt` |
| compiler-engineer: **no veto** (objects to (a)) | its recommended route is the candidate's base; its prediction (the run form 200 and 15 on every arm64 leg, the 15 names its only failures) **held in Linux arm64 under the candidate**; its condition *"R-d'' with (a4) refusing ... a program R1 calls an end on a target the CI runs"* was met by the ffi-pragmatist's race and is answered by (f): no R1 end of either seat refused under the candidate on either arm64 leg (§§ 2, 6) | as above |
| spec-warden: **no veto** (objects to (a) and R-d as built; approves (b)'s words on Q3) | the approval **lapses by its own condition** (Q3: (b) kills or corrupts, the compiler-engineer's §§ 3, 3c, and § 3 here with no callback); on the candidate **W0a, W1 and D are true** (D on every run but the one sanitized `q8c` kill) and **DN is false**, its route (R-d') measured unsafe (§ 7) | `patch --dry-run` of the four drafts on `main`'s spec; the runs of §§ 2, 3, 4, 7 |
| historian: **no veto** (advisory objection to (a) alone) | its reading, *"R-d with (a) where judgeable"*, is the candidate's shape; nothing here contradicts a precedent it cited | (no run; its report) |
| (a), as the sitting adopted it provisionally | vetoed by the ffi-pragmatist, objected to by the other three; not re-run here | the compiler-engineer's §§ 1, 2, 19, 20 |

**Beside the vetoes, what the synthesis must settle, each with its run:**

1. **The candidate is not a closed class.** `as_8`'s shape under Q3's timer (`q8d`) corrupts glibc's heap in 20 of 20
   plain runs today with no callback at all; the candidate ends it at the handler's return, after the program's code
   ran once, and the harm came first in 1 of 10 sanitized `q8c` runs on this Mac (§ 3). A route refusing before (a
   question at every return from C into the program) is unbuilt and unpriced, an emission change at every `extern`
   call (§ 8). Adopt the candidate with this residue said, and say who owns the route that would close it.
2. **The words**: W0a and W1 are needed under the candidate; D is true on it and wider than it (it lets `swback_*`
   abort, which the candidate runs); DN is false and its route unsafe. Take D as drafted (+64 real with W0a and W1 over
   R1 on `main`, the spec-warden's count, the bytes unchanged) or narrow it to a handler C jumped out of by a
   `longjmp`-family jump and brought back by a save the runtime cannot see (unworded, uncounted). `as_6` needs D or the
   unbuilt route of item 1, nothing else measured (§ 7).
3. **`c2918` is defect 2918's own** (its repair's cause, no record of it in the issue): its case goes with 2918's
   closing, and only (a4) or a route as wide closes it (§ 8).
4. **The landing order**: 215a re-applied over `main` (the spec-warden's Q1), the route's text after it; lane
   sigdoor's 228a before or with the route, which applies over it by `patch` with an offset and composes with it on
   both platforms (§§ 5, 5a); lane route-int's merge is the one to gate.
5. **STANDING's words** now carry the 2919 shapes over a library, and `un0` and `ljback_own`, naming examples none of
   which is their cause (a library's own context switch; a jump the runtime followed and could not place): a true
   message less exact than it could be, §4.17 (§§ 7, 8).
6. **Route A** (glibc's architectures other than arm64 and x86-64): the candidate refuses R1's end across a door
   there, as (a4) did; covered only by W1's second example; the fix the compiler-engineer named is unbuilt (§ 10).
7. **Unrun by anyone in this sitting**: Darwin and Linux x86-64 (no Rosetta here, no x86-64 Linux image), Windows,
   Boost's own ELF build (a transcription instead), a handler brought back after its entry was dropped, and an
   instruction count of (e) and (f) at a jump.


**Left for the coordinator**: `.claude/worktrees/264-critic2` (clean, `git status` empty, its compilers and `build/`
removed) and `264-critic2-scratch/` (127 MB: the runtime copies, sigdoor's sources, the shapes written here, every log
cited); no container (`docker ps -a --filter name=264-critic2` lists none). Ended 01:13 (`date`).
