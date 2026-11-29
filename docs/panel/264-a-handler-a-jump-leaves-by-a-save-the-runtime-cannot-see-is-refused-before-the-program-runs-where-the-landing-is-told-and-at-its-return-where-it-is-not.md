# Panel 264: a signal handler of C's that a jump leaves by a save the runtime cannot see is refused before the program runs where the landing can be told, and at the handler's return where it cannot; and the class it leaves is said

**Resolution adopted: provisional — author ratification pending.** Full panel: the compiler-engineer, the
ffi-pragmatist, the spec-warden, the historian, the completeness critic twice (on the briefs, `critic-briefs.md`, then on
the reports, `critic-reports.md`); the llm-ergonomist's blind reading **not convened**, a paid run the author has not
authorised for this sitting (§ The blind reading). **Convened by the author** on 2026-11-28 at about 17:50, in
conversation, the answer *6a* to `/decide`'s question on defect 2919, meant as: *convene now a sitting amending panel 262,
with lane sig4's route (a) adopted provisionally as the most robust, the ratification queued*. Panel 262 is ratified
(2026-11-27) and a record is not rewritten, so this sitting has its own number. **The author's 6a named (a) on the
coordinator's framing, which the critic's first reading falsified in part** (`critic-briefs.md`, F1 to F4 and F6): the
sitting adopts the route its runs admit, and that route is not (a) (§ Not adopted). Briefs: `docs/panel/264-briefs/`
(written from 18:01, repaired from 18:51 on the critic's first reading, the critic's second brief `critic-second.md`
written at 00:34 on 2026-11-29); reports: `docs/panel/264-reports/`, each seat's programs and logs under its scratch
folder and `programs/`. Synthesis written by the coordinator on 2026-11-29 from 01:14 (`date`).

**The ground** is lane sig4's runtime, `90682b99d` (lane bpp-land's route (b'') merged at `cb269568a`, and sig4's repairs
of defects 2896, 2918 and 2924), the runtime route (b'') lands; `main` is the runtime a program gets today. **No duration
below is a measurement**: the machine was shared with up to six lanes, its load from 5 to 122 by `uptime`.

## The proposal, as put to the seats

Defect 2919 (`blocking`): a signal handler of C's saves its own point by code the runtime never sees (the program's own
assembly, or a library's: Boost.Context's `jump_fcontext`), jumps off its stack by `siglongjmp`, the program's Heroes
function runs, and the save brings the handler back; the runtime had judged the handler left. Lane sig4 put two routes
(`coord/closing/2919.md`): **(a)**, park every handler a jump made inside its frames leaves for another stack but back into
the interrupted call, whatever save was seen; **(b)**, the runtime unchanged and § 13 naming the save. The critic's first
reading added **R-d** (refuse at the handler's return through the runtime's wrapper, which the runtime always sees),
**R-d with (a)**, **R-c** (key the park on what the signal interrupted) and **R-lib** (judge on a real library), and asked
six questions, Q1 to Q6, of which **Q3 decided**: can today's runtime, (b), be made to crash or corrupt?

## What the sitting found

- **Q3: yes, today's runtime crashes and corrupts.** The compiler-engineer's `q3c` (2919's shape 0 fired by a CPU-time
  timer, the signal landing in C's `malloc`): in Linux arm64 40 of 40 plain runs died, 38 on a corrupted glibc heap and 2
  by SIGSEGV; on this Mac 1 of 40 plain and 37 of 40 sanitised were killed with the Heroes function on the crash stack
  (`compiler-engineer.md` §§ 3, 3c). The ffi-pragmatist's preemption program over Boost.Context ended in a segfault and a
  glibc heap-corruption abort in 2 of 3 Linux runs (`ffi-pragmatist.md`). Panel 258's stop fires where the signal lands in
  the runtime's own allocator (40 of 40) and covers nothing of C's. **So (b) is refused by robustness's rank** (design.md
  §1.12), and with it the spec-warden's approval of (b)'s words, which it made on that condition.
- **(a) is both too wide and too narrow** (`compiler-engineer.md` §§ 1, 2, 19, 20): it refuses ends panel 262's R1 calls
  ends (the watchdog jumping back across a door, `wd_0` and `wd_1`, 6 of 6; a jump back on a stack the runtime was never
  handed, `un_1`; the `fixedbugs-2745` golden), because it judges *back into the interrupted call* on one stack while a
  callback under route (b'') spans two; and it lets a 2919 shape run where the coroutine's stack is carved from the
  runner's frame (`as_7`). The run form, 215 cases: 7 fail on both platforms.
- **R-d catches every 2919 shape, but only after the Heroes function ran**, and refuses `as_6`, where no Heroes code ran
  inside the handler (`compiler-engineer.md`; the spec-warden's *none* shape, 3 of 3 exit 134 where `90682b99d` runs it).
- **The compiler-engineer's route nobody had listed, R-d'' with (a4)** (`compiler-engineer-a4dx.diff`): refuses every 2919
  shape before the function wherever the runtime can tell where the jump landed, and at the handler's return where it
  cannot; runs every R1 end that seat built; costs 15 goldens R1 classes *may abort* (the same 15 on both platforms, 200 of
  215 the run form), +18 instructions a handler with no jump on this Mac and +19 in Linux, 0 a callback.
- **The ffi-pragmatist vetoed it on a real library** (`ffi-pragmatist.md`, Boost.Context bound through `bkdoor.h`, checked
  against Boost's own header by clang++): a handler that switches into its own Boost coroutine, which recovers from an error
  by a local `sigsetjmp`/`siglongjmp`, then comes back and returns (`swback_alt_lj`, `swback_carve_lj`), aborted 13 of 13
  on both platforms in words claiming a jump out and a function run, neither of which happened; and a second timer tick
  inside the first jump refused the correct jump back (`ljback_alt`, `wd_main_alt`). **It approved the route with its two
  narrow repairs**: **(e)**, the jump-judging tests ask where the jump is *made*, not only where it lands
  (`ffi-pragmatist-e.diff`); **(f)**, *cannot tell* where a handler's signal interrupted another handler on the alternate
  stack (`ffi-pragmatist-f.diff`).
- **The candidate, R-d'' with (a4), (e) and (f), built by the critic from the three published diffs, byte for byte the
  ffi-pragmatist's own copy, and run on both arm64 platforms, plain and `--sanitize -O0`** (`critic-reports.md` §§ 1 to
  7): both correct Boost programs run every run; `ljback_alt` and `wd_main_alt` 15 of 15 plain and sanitised in Linux, 5
  of 5 here; every 2919 shape over the library refused before the function; the Linux run form 200 and 15, the same 15
  names; no R1 end of either seat refused. **The sanitizer's *fiber switch while in fiber switch* deaths** the
  ffi-pragmatist saw under every route **are defect d-lane-sig4-2, by its cause**: 20 of 80 before and 0 of 80 after lane
  sigdoor's step 228a on this Mac, 37 of 40 and 0 of 40 in Linux, one compiler; the candidate over 228a reads none. So the
  candidate lands **with** 228a, a landing order and not an exception.

## Verdicts

| seat | verdict on the adopted route | its run |
|---|---|---|
| compiler-engineer | **no veto**; recommended R-d'' with (a4), the candidate's base; objects to (a) | `compiler-engineer.md` |
| ffi-pragmatist | **approve, provisional** on R-d'' with (a4) + (e) + (f), its provisional condition (the Linux run form) met by the critic's run; **veto** standing on (a), R-d alone, R-d' with (a4), and on R-d'' with (a4) without (e) and (f); objects to today's runtime and to `as_6`'s refusal | `ffi-pragmatist.md`; `critic-reports.md` § 1 |
| spec-warden | **no veto**; W0a, W1 and D true on the candidate, DN false (`critic-reports.md` § 7); its approval of (b)'s words lapsed by its own Q3 condition | `spec-warden.md` |
| historian (advisory) | **no veto**; objects to (a) alone; its reading of the precedents, refuse at a point the runtime can see, is the candidate's shape | `historian.md` |

## The resolution adopted (provisional)

### R1. The runtime takes the candidate: R-d'' with (a4), (e) and (f), with lane sigdoor's 228a

The three diffs, `compiler-engineer-a4dx.diff`, `ffi-pragmatist-e.diff` and `ffi-pragmatist-f.diff`, applied over the
runtime that carries lane sigdoor's step 228a (`lane-route`, which merges it). A handler of C's that a jump leaves by a
save the runtime cannot see is refused **before the program's function runs** wherever the runtime can tell where the jump
landed (where it was *made*, (e)), **at the handler's return through the runtime's wrapper** where it cannot, and *cannot
tell* is answered where a handler's signal interrupted another handler on the alternate stack ((f)). Every end panel 262's
R1 names keeps running. Cost: the 15 goldens R1 classes *may abort*, named in `compiler-engineer.md`, their expectations
moved in the landing; +18 instructions a handler with no jump on this Mac, +19 in Linux, 0 a callback.

### R2. The words: W0a, W1 and D narrowed, over R1 as it lands on `main`

**Q1, which text** (the spec-warden): 264 amends panel 262's R1 **as it will stand on `main`**: lane-land262's step 215a
re-applied by its anchors over `main`, keeping panel 263's sentence of step 222a, then this sitting's words as their own
commit. **W0a** (*not one a switch of C's had left*, after *back into a call the signal interrupted*) and **W1** (*cannot
tell that the jump landed there (on a coroutine's stack `makecontext` was never given, or …)*) are owed under every route,
today's included. **D** (*where it does so by a save this runtime cannot see, the program may abort when the handler
returns, saying so*) is true on the candidate and wider than it: it would let the `swback_*` programs abort, which the
candidate runs. **Adopted: D narrowed** to a handler C left by a jump of the `longjmp` family and brought back by a save the
runtime cannot see, drafted and priced on the real instrument in the landing (the spec-warden's method, `--refresh` on the
real path, then reverted or kept); **D as drafted stands as the fallback** if no narrower sentence is true on the runs.
Priced as drafted: W0a, W1 and D, 14,214 → 14,278 real tokens (+64) and 10,818 → 10,866 vendored over R1 on `main`, under
the ceiling of 16,384 (`spec-warden.md`). The words cover `as_6`'s refusal. § 13's last paragraph, without its full stop
since `70692545b` (2026-11-13), takes it in 215a's commit.

### R3. The class the candidate leaves open is said, filed and owned

**`as_8`'s shape under Q3's timer** (`q8d`): C returns to the program while a handler it left by a jump out of C's
`malloc` is away, with no callback at all. Today's runtime lets glibc's heap be corrupted in 20 of 20 plain Linux runs; the
candidate ends the program at the handler's return, **after** the program's code ran once, and in 1 of 10 sanitised `q8c`
runs on this Mac the harm came first (`critic-reports.md` § 3). The C is undefined by POSIX (a jump out of a handler whose
signal interrupted a function that is not async-signal-safe, then such a function called: the historian's P1). **Adopted**:
a `blocking` defect filed for it, owned by a lane that **builds and prices** the route that would refuse it before the
program's code runs, a question at every return from C into the program (an emission change at every `extern` call,
`critic-reports.md` § 8), and **first measures whether the runtime can know the state there at all**, since the save is
the one it cannot see. If that route is built and its cost measured, it lands; if no such question can see the state,
§ 13 says so in the words of C's own rule, and the defect closes as told.

### R4. `c2918` is defect 2918's

The compiler-engineer's hole (2918's refused program with its coroutine's stack carved from the runner's frame runs at
`90682b99d` on both platforms) is the cause of defect 2918's own repair, recorded nowhere in that issue: its case goes with
2918's closing, and (a4) is what closes it (`critic-reports.md` § 8).

### R5. The landing, in this order, on `lane-route`

lane sigdoor's 228a is already beside the route there; the three diffs as one step with the 15 goldens' expectations and
a `run` golden per 2919 shape over a library (the ffi-pragmatist's `bkdoor.h` shapes, Boost.Context's header where the
platform has it, skipped by name where not); **STANDING's words** rewritten so each shape it now refuses names its own
cause, a library's own context switch or a jump the runtime followed and could not place (design.md §4.17, by grep;
`critic-reports.md` §§ 7, 8); **route A** (glibc's architectures other than arm64 and x86-64), where the candidate still
refuses R1's end across a door, given the compiler-engineer's named repair, *cannot tell* on route A's bound, built and run
under route A's simulation; then the spec: 215a over `main`, then R2's words.

## Not adopted

- **(a)**, lane sig4's route and the author's provisional 6a: vetoed by the ffi-pragmatist on runs (it refuses
  `ljback_alt` 3 of 3 plain on each platform and closes nothing over Boost), objected to by the other three seats; R1's
  ends refused across a door.
- **(b)**, today's runtime with words: crashes and corrupts on Q3's run.
- **R-d alone**: vetoed (it kills both `swback_*` programs, 3 of 3 each on this Mac); after the function.
- **R-d' with (a4)**: vetoed (the race: `ljback_alt` refused 1 of 3 plain in Linux), and measured unsafe by the critic,
  `q8d` 20 of 20 glibc heap aborts in Linux.
- **R-d with (a)**: (a)'s seven failures on this Mac.
- **R-c** and **a route told by a declaration** (the historian's): unrun by any seat; nothing adopted rests on them.

## Disagreements, stated plainly

The compiler-engineer recommended R-d'' with (a4) as built; the ffi-pragmatist vetoed exactly that and approved it only
with (e) and (f), and the critic's runs agree with the ffi-pragmatist: without (e) and (f) the veto stands. The spec-warden
approved (b)'s words on a condition Q3 refused. The ffi-pragmatist and the spec-warden both object to `as_6`'s refusal
(no Heroes code ran inside the signal) and neither vetoes it; R2's words cover it.

## What a veto would compel

Every route but the candidate is vetoed by a seat on a run; the candidate is vetoed by none. Had the ffi-pragmatist's
(e) and (f) not been built, no route would have lifted every veto, and the sitting would have adopted nothing, as panel
263 did.

## The conservative resolution

(b) with W0a and W1: the runtime unchanged, the words true. Refused on Q3's run, which shows today's runtime corrupting
memory; recorded so the author can see what the conservative route was.

## Found beside, for the coordinator

- **`as_8`**, the open class of R3: a `blocking` defect to draft.
- **Crash reports**: macOS wrote several hundred crash reports for the seats' and the critic's aborting programs in
  `~/Library/Logs/DiagnosticReports/` (the compiler-engineer's, the ffi-pragmatist's 220, the critic's 430 named for its
  binaries); outside the repository, the author's to delete.
- The Linux copy of the critic picked up macOS `._` files, which inflate the harness's totals there; excluded by name.

## What is open and unrun

Darwin and Linux x86-64 (no Rosetta on this Mac, no x86-64 Linux image for these runs), Windows (the shapes need
`ucontext.h` or the POSIX signal family, skipped there by name), Boost's own ELF build (a transcription of its switch,
`bkfctx_elf.S`, instead), a handler brought back after its entry was dropped, an instruction count of (e) and (f) at a
jump, and the blind reading.

## Predictions to score

- **P1**: on the CI's Linux x86-64 leg after the landing, the signal family's run forms read 0 failed but the 15 R1
  classes *may abort*, whose expectations moved with them.
- **P2**: a handler with no jump costs under +25 instructions at `-O2` on each arm64 platform after (e) and (f).
- **P3**: no `run` golden of the `callback` or `coroutine` families flips beyond the 15 on any CI leg.

## The blind reading

Not convened: the llm-ergonomist's reading is a paid run, and the author has not authorised one for this sitting. The
coordinator offers it with this synthesis, on R2's words (W0a, W1, D narrowed), in panel 262's form (the blind readers,
85 answers there), its ceiling the author's to set.

## Author's verdict

**Pending.** The decision issue opened with this sitting is titled `Panel 264:`.

**Ratified by the author's reading, 2026-11-29, at about 02:18**, in conversation (the answer *1a* to `/decide`'s
question on decision 2929, meant as: *ratify R1 to R5 as written*). **What it ratifies**: R1, R-d'' with (a4), (e) and (f)
over lane sigdoor's 228a; R2, W0a, W1 and D narrowed over R1 as it lands on `main`, D as drafted the fallback; R3, the class
`as_8` filed `blocking` and owned; R4, `c2918` with defect 2918; R5, the landing's order on `lane-route`. **And the blind
reading**: the answer *2a* the same minute, meant as: *run the llm-ergonomist's blind reading on R2's words, in panel 262's
form, with a ceiling of 15.00 USD*; it runs once the landing has drafted D narrowed, since the reading is of the words that
land. The author's provisional *6a*, route (a), is turned by this reading. Decision issue 2929 closes with this verdict.

## The blind reading, run 2026-11-29 (added after the verdict, by the coordinator at 18:18)

Run as the author's *2a* authorised it, in panel 262's form, registered before any session
(`docs/panel/264-briefs/blind/registration.md`, `registration-runner.md`), its verdict
`docs/panel/264-reports/llm-ergonomist-blind.md`, the readers' answers in `llm-ergonomist-blind-answers.tar.xz`. Two arms,
label-stripped: § 13 with panel 262's R1 alone (`lane-spec` at `7c7a67798`) and with R2's words as lane spec landed them
(`54895bcb1`: W0a, W1 and D narrowed, naming `setcontext` beside the `longjmp` family); one task of 13 programs whose
answers the runs settle (7 run, 3 stopped before the program's function, 3 aborting at the handler's return), five
readers an arm and a final session reading all ten reports. **R1 alone: 20 wrong of 65; with R2's words: 0 wrong of 65.**
Every wrong answer read R1's words as written (*runs* on the four programs that abort). R2's price, registered before:
two correct programs (p2, p7) no longer promised to run, 5 of 5. Spent 7.62 USD of the 15.00 ceiling, one session cut
four times by the Mac sleeping on battery and counted. Owed: a second, independent labeller of the 20 wrong answers.
