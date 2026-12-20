# Panel 273, ffi-pragmatist (read `00-shared.md` first)

Your copy: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/273-ffi-pragmatist/` (00-shared.md § Rules says
how to make it and your compiler, built from the seed in your copy, its `--version` reading `sources
7054be7c6f54261f` before anything is judged with it; in a container, built inside the same way). Your ceiling is the
C boundary (design.md §1.11, §4.19) and what a handler may do there (§1.12). You veto on ABI breakage, your agent
file's veto (`.claude/agents/ffi-pragmatist.md:28-29`: *"anything that breaks the C ABI or makes bindings categorically
harder"*), and, on CLAUDE.md § 4's ground, *"Seats veto on soundness"* (CLAUDE.md:217; the critic's repair 17d), on a
route whose handler-side read can allocate, take a lock, or read memory it cannot bound, on any platform the project
builds for. Your report:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273/docs/panel/273-reports/ffi-pragmatist.md`,
written as you go. Never print a credential; no paid run; scratch under `<your copy>/build/p273-ffi/`, `TMPDIR`
there. Your containers: `273-ffi-pragmatist-arm64` (`heroes-linux-arm64:latest`) and `273-ffi-pragmatist-amd64`
(`heroes-linux:latest`, `--platform linux/amd64`, emulated); never `r3321-amd64` nor the `wd-msan-*` worktrees
(00-shared.md § Rules, *What no seat touches*). In a container every `./heroes` below is your architecture's own
stage, `./heroes-s3-linux-<arch>`, never the Mac's name (00-shared.md § Rules, *In a container*).

Your work is the C, the linkers, the loaders and the platforms. The compiler-engineer builds a route in its own copy,
which you never enter; you build the route you would adopt in yours, so the sitting has each seat's run of its own.

1. **Question 1 and 11, the report today, per platform.** The defect's shape (copy
   `.claude/worktrees/panel-273/build/p273-prep/review-r3321/shapes/c-nocfi/`, the review's byte-identical copy, into
   your copy) at `4ff91abde`, `-O0` and `-O2`, 5
   runs each: Linux arm64, Linux x86-64 (emulated), this Mac (a Mach-O form of `heroes_c`: `shape.h`'s `.type`,
   `.size` and `.hidden` are ELF's; say what you wrote and whether the function has an unwind entry,
   `otool -l` for `__unwind_info` and `__eh_frame`), and Windows (the box, started as 00-shared.md § Rules says, or
   marked unrun beside what `stack.c:2215-2219` writes). Then the same under the route you build.
2. **Question 9, the state the route reads from the handler.** For a thread-local (route (a)'s, whether
   `hero_entered` widened or one of its own): disassemble the handler's read of it in the runtime's object on each
   platform you can reach (`objdump -d` in both containers, `otool -tV` on this Mac), at `-O0` and `-O2`, plain,
   under `--sanitize` and, in a container, under MemorySanitizer (the `msan.hero` leg's words), and name the access
   sequence (a fixed offset from the thread pointer, a call into the loader, Darwin's thread-local descriptor). Can
   any of them allocate, take a lock or fault in a handler on the alternate stack, on a thread that never touched
   the variable before, and on a thread C started (not `spawn`)? The handler already reads `_Thread_local` objects
   (00-shared.md lists them): is the new read the same kind, or another? **And C's own rule** (00-shared.md question
   9, the critic's repair 6): C11's 7.14.1.1p5 leaves undefined a handler that refers to an object of thread storage
   that is not a lock-free atomic one, and `hero_entered` is declared a plain pointer in the runtime's header
   (`runtime/heroes_runtime.h:1144`), which a package's C includes. If the route reads it from the handler, what
   would a defined read need (an `_Atomic` declaration, a slot read as panel 263's P4 reads its per-thread slot), and
   does that change break the ABI a binding compiled against today's header relies on? Build the binding both ways
   and say.
3. **Question 3, route (b)'s stale word, measured in C.** A program whose earlier call left a return address into a
   Heroes function in a slot below the live frames (a deep call that returned, then a shallower call into a function
   with no table that runs the stack out): how often does a scan of the words above the fault name the dead
   function, at `-O0` and `-O2`, on both Linux architectures? Then what the handler may check, within reads bounded
   by the stack, that would refuse the dead one: a frame record chaining from the candidate to the stack's top, the
   instruction before the candidate being a call, the candidate's frame lying above a recorded stack pointer.
4. **Question 14, the price per call into C.** In your arm64 container, `apt-get install valgrind` (panel 271's
   method, `docs/panel/271-reports/ffi-pragmatist.md:70-72`): a program whose loop calls one trivial extern function
   N times, today's runtime and emitter against your route's, `-O0` and `-O2`, the marginal instructions per call by
   `callgrind_annotate`; and the statements your route adds to the emitted C of one call, quoted beside today's
   block (`compiler/emit/extern_call.hero:50` to `:165`). Panel 271's figure for its bracket on a package call (+9.0
   at `-O2`, +49.0 at `-O0`, `docs/panel/271-*.md:295`) is carried and not this tree's: re-measure, do not cite it as
   yours.
5. **The compiler's own self-build under your route**, if it differs from today's emission of the compiler: under
   the shared clock (00-shared.md § Rules), the noise floor first (`heroes run tests/harness/latency.hero -- compare
   ./heroes <a byte copy of ./heroes> --clock all --runs N`), then `compare ./heroes <your route's compiler> --clock
   all --runs N`, N stated: **`--clock all`, not `build` alone** (the critic's repair 8), since a route adding work to
   every call into C adds it inside the compiler's own binary, which `check` times without clang's share
   (`tests/harness/latency.hero:5`). Beside each: `uptime`, `pmset -g batt` and `pmset -g therm` (a timing on
   battery says so); a reading the ratio says waited is a count, said so.
6. **Question 10, shared objects.** The same function with no table in a shared object a `link` group names, found at
   start (`cfi.c:545`), and in one the program `dlopen`s after its start (`cfi.c:74-77` reads none such): what each
   route names, on both Linux architectures and on this Mac. And **what else enters C** (question 2): a call through
   a `ptr` or a C function pointer, the runtime's own calls of the C library on the program's behalf, the platform
   layer's doors, a `heroes_standard.h` function; which of them your route brackets, and what it names when the
   stack runs out inside one with no table.
7. **Questions 6, 7 and 8 at the C level**: a handler of C's that `siglongjmp`s out of a C call over the bracket,
   then the stack run out inside a function with no table; the 16 watchdog cases narrowed (`./heroes run
   tests/harness/main.hero -- ./heroes run watchdog`) and under `./heroes run tests/harness/msan.hero -- ./heroes
   watchdog` in both containers, under your route (defect 3325's case is among them: report its readings, file
   nothing); a thread C starts with `pthread_create` that calls back into the program and then into such a function;
   a callback nested inside the bracket; and a C coroutine (`ucontext` or Boost.Context, as four of the watchdog cases
   run beside) whose Heroes function calls C that switches to a second coroutine, whose C then runs out (00-shared.md
   question 7, the critic's repair 7). For each, whether the name your route gives is a function whose frame is
   live, and whether any pointer it read was a stack copy (`compiler/emit/stop_place.hero:100-103`, the library's
   `hero_here`) or freed.
8. **The existing cases under your route**: `./heroes run tests/harness/main.hero -- ./heroes run fixedbugs-3321`,
   `fixedbugs-3322`, `fixedbugs-3323` and `fixedbugs-3244`, on this Mac and in both containers, and the same names
   under `msan.hero` in the containers; their count lines.
9. **Your route's patch** (the coordinator's instruction of 16:26): the change you build is kept as
   `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273/docs/panel/273-reports/ffi-pragmatist-route.patch`, so the
   lane that lands the repair starts from it instead of writing it again. Mark each new file of your route with `git -C
   <your copy> add -N <path>` (so the diff carries it), then `git -C <your copy> diff 4ff91abde -- .
   ':(exclude)seed/heroes.c' > <that path>`: the seed is left out, the landing lane regenerating it only where its
   two-stage build goes red (`.claude/rules/verification.md` § The batch), and `build/`, binaries and your scratch stay
   out by being untracked. Write it again after every change to the route, and in your report its `git apply --stat
   <patch>` and the key of the stage built from it. Two routes built, two patches, `ffi-pragmatist-route-<letter>.patch`.
10. Verdict, conditions, one falsifiable prediction with its milestone. Say which of 00-shared.md's seventeen
   questions your runs answered and which you leave unrun, and why.
