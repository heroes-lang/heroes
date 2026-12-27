---
paths:
  - "runtime/**"
  - "seed/**"
  - "examples/**"
  - ".github/**"
  - "docs/platforms/**"
---

# The three platforms

Home of CLAUDE.md § Verification's platform rules since 2026-09-07. What each
rule cost to learn is in `docs/records/contract/case-law.md`, cited as `CL-NNN`.

## A platform fact is run on a platform, or it is an inference

**The three platforms are measured from this Mac, before the commit**, and CI
stays the judge (CL-048).

**One moment since 2026-10-02, by author instruction** (meant as: *keep
only the Mac as the development environment, the other platforms only
before the final push, Linux arm64 in Docker rather than the emulated
x86*): **Linux arm64 and the Windows box run once, before the push**, the
emulated Linux x86-64 container leaves the routine, and the CI's native
Linux x86-64 leg judges after the push; a defect at the C boundary closes
only after the push's legs ran its cases. What it gives up, unmeasured on
the day: whether the arm64 container runs the `--sanitize` cases
LeakSanitizer needs (CL-055 put that leg on x86-64). **Measured 2026-10-07**
(lane b14-box): LeakSanitizer runs in the arm64 container, which reported a
77-byte leak there. The rule of 2026-09-29 below stands as history.

**Superseded 2026-10-09 by author instruction**, the optimistic chain
(`.claude/rules/verification.md` § The optimistic chain): no leg runs
before the push, the CI's four legs are the platforms, and a defect at the
C boundary closes at the round's gate; a leg red on its case files a new
`blocking` defect naming it. Measured that day over batches 8 to 15: the
legs before the push found 4 defects and the CI after it 4, and none made
a batch go back. The box stays where a Windows defect is reproduced.

**Darwin is arm64 alone** (the author's answer *4c* of 2026-12-07, meant
as: *we no longer support Intel Macs*). No leg of the CI ever ran Darwin
x86-64, though GitHub offers one (`macos-26-intel`, `actions/runner-images`'
README read that day), so the platforms stay the four legs and the refusal
is the author's choice, not a missing machine. The Darwin x86-64 items of
tasks 3012, 3013 and 3015 closed with it, and the runtime's branches for
that platform, compiled and never run there, are feature 3172's: removed,
and `heroes doctor` on an Intel Mac saying so where it answers `ok` today.

**A case on a header or a library one platform does not have** (the
author's answer *A*, 2026-10-03): skipped there by name, its build reading
`ffi_missing_header` or `ffi_pkgconfig`, it is judged on the platforms that
have the header, each read one case at a time; and where the defect's
shape can be written on a header of the program's own, a twin of the case
is written and runs on every platform. Measured the day it was given: four
of defect 143's twelve cases bind `sys/wait.h` or `sys/select.h`, and the
Windows box's C library carries neither (its `sys/` holds `locking.h`,
`stat.h`, `timeb.h`, `types.h` and `utime.h`), so under the strict reading
143 could never close; the author's *4a* had closed 151 this way for SDL3
that morning
(https://github.com/heroes-lang/heroes/issues/1520).

**The Linux arm64 leg runs its suites four at a time inside the container**,
the compiler's own tests alone first and `cache` alone after, each suite its
own harness process, a red in the parallel pass run again alone before it is
read (§ What may run beside a gate in `.claude/rules/verification.md`, the
same shape this Mac's gate has). Measured 2026-10-03, on the author's
noticing that Docker showed one CPU of eight busy: the sequential leg held
one (`docker stats`, 100% of 800%, memory 299 MiB of 7.65 GiB), so more
memory or CPUs would have bought nothing; the parallel leg on `5bcf0368`
read 400% and its 21 count lines were the sequential leg's on the same
commit, line for line by `diff`, the suites in 11 minutes against the
sequential 24 to 27 of 2026-10-02, on a busy Mac. Independent invocations
inside any container run the same way, `xargs -P 4`, each into its own file.

**A leg on a slow machine starts as soon as its input exists, and this Mac
never waits idle on it** (author instruction 2026-10-06, meant as: *you must
learn to parallelise a lot, above all when things run on Windows, on those slow
machines*). The Windows box and the containers run beside everything else: a
pre-leg on a round's code before its last lanes land is allowed and finds a
platform's failure early, and the final leg runs on the closing commit all the
same. Measured the day it was given: batch 12's Windows pre-leg ran while its
lanes were still landing, and its first run read 437 failures from `._*`
entries (below), found and repaired before the closing gate.

**Two moments since 2026-09-29, by author instruction** (*Windows and arm Linux
before the push*; CL-079): **Linux x86-64 runs when a batch closes**, from this
Mac, in the container below, since it is CI's own architecture and the leg
where LeakSanitizer lives (CL-055); **Linux arm64 and Windows run once, before
the push**, with CI as the judge after it. Until that day this paragraph said
*before the commit*, and the practice had already moved: 31 commits that no
platform but this Mac had seen stood on the trunk on 2026-09-28
(https://github.com/heroes-lang/heroes/issues/1382).
What the record shows the other platforms finding, every case, is a fact at the
C boundary: a mechanism with no Windows arm, a missing include under the Linux
sanitiser, 40 leaked bytes, a sharing violation on the Windows runner. So the
one exception keeps that shape: **a defect found on a platform, or a repair
under `runtime/`, `seed/` or an `examples/` program with an `extern`, runs its
own cases on that platform when it is repaired**, not at the push. macOS is this machine. Windows is a real box,
`docs/platforms/windows/WINDOWS-MACHINE.md`. Linux is a container of the CI
leg's own architecture, `docs/platforms/linux/LINUX-MACHINE.md`, built from
the `Dockerfile` beside it.

These two files are **the hunt, not the judge**. A comment, a `#ifdef` or a
sentence that names three platforms and was checked on one is the defect this
rule exists for, and the Windows leg of CI is what read it the first time.

## The Windows box

Paid by the hour and usually off. **A session that needs it starts it itself**:
`python3 -I docs/platforms/windows/power-on.py` (author instruction 2026-11-20,
meant as: *the agents turn it on by themselves, with the script, when their
work needs it*). Until that day only the author could start it, from the
appOnFly web console, so a session asked and did the machine-free work
meanwhile (CL-049); the program does what the console's buttons do, over the
portal's own API, and `docs/platforms/windows/WINDOWS-MACHINE.md` § Turning it
on says how and what it was measured doing. What binds a session that starts
it:

- **never another way**: the program arms the auto shutdown on every real run
  (the account's default, 4 h, or `--hours H`, at most 24), only ever lengthens
  a timer already set, and fails loudly where it cannot arm one, so a box it
  started cannot bill with no timer;
- **never a stop**: the program has none, and a session neither turns the box
  off nor restarts it unless the author asks, since another session's lane may
  be using it;
- **tell the open sessions** that the box is up and when its timer ends
  (`.claude/rules/records.md` § Two habits), and lengthen it with `--hours`
  rather than let a lane's run be cut off.

Committed work reaches it with `git push win main:main`. Uncommitted work goes
by `COPYFILE_DISABLE=1 tar --no-xattrs`, because macOS's tar otherwise writes
`._name` AppleDouble entries that the harness globs as programs: 172 of them on
2026-09-03, and seven false failures. **And `--no-mac-metadata` beside it since
2026-10-06**: batch 12's first Windows pre-leg, its archive made without
these flags, read 437 failures in `order` from `._*` entries; with
`COPYFILE_DISABLE=1 tar --no-mac-metadata --no-xattrs` the rerun read 27 of 29
suites green, the two left the batch's own.

The build line there is `seed/README.md`'s, which adds a stack flag and states
why. **The CI leg builds both** that line and the plain one, and asserts the
plain one still compiles a real module, so the two cannot drift in silence
(CL-065).

## Linux is where a leak in a binding is visible

**A program that declares an `extern` runs its Linux leg under `--sanitize`**
(CL-055). LeakSanitizer exists on that leg and on no other, so a leak in a C
binding is invisible on this Mac in all three configurations. The rule is narrow
on purpose: a program with no `extern` cannot leak from the C side, since its own
allocations are counted on every platform by the runtime's own check.

**Corrected 2026-10-28, by panel 231** (the ffi-pragmatist's Q4, reproduced by the sitting's
critic, finding 4): the paragraph above is true of the net's legs and false of this Mac. Darwin's
ASan has no leak detector (`ASAN_OPTIONS=detect_leaks=1` is refused, *not supported on this
platform*), but **`leaks --atExit -- <binary>` on the plain `-O0` binary sees a leak in a C
binding here**: 200 leaks and 6,400 bytes of a `static inline` header's `malloc` at `-O0`, one
21-byte leak, a `-> cstr` bound without `owned`; and 0 leaks over 61 committed `run` cases and
seven generated programs, so it has not yet named a leak that is not one. At `-O2` clang deletes
that allocation, so a leak through C the optimiser can see is judged at `-O0` on every leg that
can judge it: on Linux by LeakSanitizer under `--sanitize -O0`, which the corpus runs since the
same day for a program that declares an `extern` (task 972), and on this Mac by `leaks`, by hand
until the generator's oracle 5 runs it. Unrun: `leaks` on the CI's `macos-26` runner.

**And since 2026-10-28, M-generated-programs step 11, the generator's oracle 5 runs it**: every
generated program with an `extern` that ends at exit 0 has its `-O0` binary read by `leaks
--atExit` on Darwin (`tests/harness/gen_cjudge.hero`, `leak_free`), 0.51 s a program on this Mac,
and LeakSanitizer reads the same program under `--sanitize -O0` on Linux. Each leg proves its
instrument live on every run of the `generated` suite: a header that drops 200 allocations must be
judged `LEAKED`, and a control that passes fails the suite as *the leak oracle is blind on this
leg*, which this Mac showed with `leaks` taken away. Windows has neither instrument and the control
says so as a skip. Unrun until the push: the control on the CI's Linux and `macos-26` legs.

**And the leak oracle on this Mac needs the developer tools' permission**, measured 2026-10-28 at
M-generated-programs' gate: `leaks` attaches to the program it starts, and with `DevToolsSecurity
-status` reading *disabled* an authorization dialog stood open and every attach waited on it, `leaks`,
`lldb`'s `debugserver` and ASan's `atos -p` alike, so `generated`, `lldb` and `run` could not end.
`sudo DevToolsSecurity -enable` grants it once; a reading cut by its 60 seconds says so
(`tests/harness/gen_cjudge.hero`, `leak_free`). GitHub's macOS images run that command in their
`configure-machine.sh` (read that day); the CI's Darwin leg is unrun until the push.

## musl, Alpine Linux's C library: the runtime's leg

**The runtime builds and runs against musl since 2026-12-21** (task 3158,
lane dt-musl), and `ci.yml`'s `alpine` job holds it on both Linux
architectures: the seed, the judge and the `runtime` suite in
`alpine:3.25.0`, pinned by its digest. Until that day `runtime.c` did not
compile there: eight errors, every one a name of glibc's `<dlfcn.h>` that musl
does not declare (`dladdr1` and its `RTLD_DL_*`, `dlvsym`).

**A repair under `runtime/` that reaches what glibc alone declares gives musl
an arm**, chosen by `__GLIBC__` (the macro glibc's `<features.h>` defines, and
under which its headers declare their extensions) or by a probe of the value,
never by a premise about the world (`.claude/rules/module-shape.md`). Those of
the first day, each measured in Alpine 3.25 arm64 (musl 1.2.6, Alpine clang
23.1.6): `dlsym` read from the dynamic linker's list where there is no
`dlvsym` (`parts/siglookup.c`); a caller's image named by `dladdr` where there
is no `dladdr1`, a symbol's size read from its image's table, and its entry
found by `DT_HASH` where an image has no `DT_GNU_HASH`; the context
functions and `__longjmp_chk`, which musl does not define, looked for and
stopped, saying so, only where a program calls one (`parts/sigjump.c`);
`ioctl`'s request converted to the type the C library declares, `int` in musl
(`parts/replace.c`, `platform/hero_serial.c`); and a sanitizer's answer armed
by the executable's first constructor, since musl never runs a
`.preinit_array`. A container of it is the Linux machine's
(`docs/platforms/linux/LINUX-MACHINE.md` § How to run something), the image
`alpine:3.25.0` in place of `heroes-linux`, after the `apk add` of the leg's
line.

**The net does not run there: the leg runs the `runtime` suite alone**, and
the rest waits on what was measured beside it, each a question for the work
that adds the net to the leg. Measured in Alpine arm64 on the tree of the
lane's commit, the judge `sources 34b6fd98584aece9`, unless a line says
otherwise:

- musl defines no `getcontext`, `setcontext`, `swapcontext` or `makecontext`,
  so a case calling one stops at its first call, *panic: the C library's own
  getcontext was not found, and the program called it* (`fixedbugs-2916-*`,
  five of five, at `-O0`); 358 files of `tests/golden/run/` name one of the
  four (`git grep -l`), 168 of its 1,380 top-level `.hero` cases among them;
  **the stop stays, and libucontext cannot stand in for them yet** (measured
  2026-12-21 on the round's judge, `sources 7a38b63e073e5f11`): Alpine's
  `libucontext` 1.5.2 defines the four on musl's own `ucontext_t`, and
  preloaded the runtime finds them and its calibration takes them
  (`hero_signal_jump_route` 3, without it 1); `fixedbugs-2916-*` then read 4
  passed, 1 failed, shape 2's load not stopped since libucontext's assembly
  carries no symbol size (defect 3352), and of 43 more cases sampled across 19
  families, 33 passed, 5 jumps beside a `makecontext` stack judged wrongly
  (defect 3353) and 5 did not build on their headers' own `dlvsym` (defect
  3354), 208 unrun; the `alpine` job is unchanged until a repair makes the
  runtime use the library, which would add `libucontext` to its `apk add`;
  **amended the same day by the repairs of defects 3352 to 3354** (lane
  dt-musl, the judge `sources 56585ca134b1af0d`): with `libucontext.so.1`
  preloaded in Alpine arm64, the families `fixedbugs-2916`, `-2706`,
  `-2702`, `-2855`, `-2851` and the six coroutines on carved stacks read 81
  passed, 0 failed, and with `libucontext_posix.so.1` those but 2702 read 19
  passed, 0 failed; on x86-64 musl seven of them are still refused (defect
  3358) and a program's own stack is still measured short (defect 3357);
  the other cases of the 168 are unrun there, and the runtime still links
  no libucontext, so the `alpine` job's `apk add` is as it was;
- Alpine's clang defines `_FORTIFY_SOURCE=2` at `-O2` and reads
  `/usr/include/fortify` (`fortify-headers` 3.0.2, which its `clang23` package
  requires), whose `static` overloadable definitions of `memcpy`, `read` and
  the rest the compiler's `ffi_defined_twice` reads as the program's: on the
  lane's first build (`sources 733c33130cca4dd4`) the 25 cases of
  `fixedbugs-2522-*` were refused at `-O2`, 665 lines of errors, and with that
  folder set aside in the container they read 25 passed, 0 failed, at `-O0`,
  `-O2` and `--sanitize`; **repaired by defect 3340** (lane dt-musl,
  29d308f93), a declaration clang marks overloadable read as its own function:
  with the folder in place, stage 3 built at `-O2` by stage 2 (`sources
  020e1e2a7c8df023`), `fixedbugs-2522-*` read 25 passed, 0 failed, and
  `fixedbugs-every-name-*` 1 and 0;
- the leg's own step of `ci.yml`, run verbatim in a fresh container
  (`docker run --rm`) over the lane's merge of round r-dt (9b31f6d5d, `sources
  7a38b63e073e5f11`), on 2026-12-21: the judge built by stage 2 at its default
  level, `-O2` since feature 1080, and the `runtime` suite 22 passed, 1
  failed, its check of what threads share (`tests/harness/suite_runtime.hero`)
  refusing `hero_stack_rescue_base`, a text this Mac's run refuses too (defect
  3351); the script's exit 1 after 1,010 s;
- on x86-64, `alpine:3.25.0` under Rosetta on this Mac: the leg's script
  exited 0 in 3,725 s (arm64 natively, 814 s), the `runtime` suite 22 passed,
  0 failed; `fixedbugs-every-name-*` held at `-O0` and `-O2` and its
  `--sanitize` program was cut by the harness's limit, exit 124 and no stderr,
  whether by Rosetta or by musl's x86-64 a question; `fixedbugs-2522-*` was
  not run there.

**Corrected 2026-12-23, task 3158: the net runs there**, and the leg is no
longer the `runtime` suite alone. The suites were read in `alpine:3.25.0`,
arm64 natively on this project's Mac, on c8d15a51d (stage 3, `sources
27ee06377fa5f0fc`), and what each read is the table of task 3158's closing
comment; x86-64 is unrun but for `runtime` under Rosetta, and waits for the
first dispatch of `only: alpine`. **What runs when**, written
with its minutes in ci.yml's `net-plan`: on each push arm64's `run`, `probe`,
`unsupported`, `generated`, `surface`, `runtime`, `control`, `fetch`,
`special`, `cache`, `lldb` and `emission`, 341 minutes of arm64's by glibc's
reading and 482 with their eight builds, the longest of the eight jobs 68 (run
51363053491, the first), and x86-64's `runtime`; on a `v*` tag and by that dispatch the whole net on both. They are
the suites that build a program against the C library's headers or run one, and
`emission`, since thirteen of its files are Alpine's own and nothing else reads
them. `lines` is not among them: its one red there was a header `run` judges on
every push (defect 3401). A milestone's tag starts no run (the author,
2026-09-10). So a red of another suite on musl reaches the next tag or dispatch
and not the push. A suite the net gains is placed in one of the two
groups or the net's own tests are red (`tests/harness/alpine_groups.hero`).

**What a machine of musl's does otherwise, each measured there, and what the
net does about it.** A skip asks the machine a question in C, never its name,
and its words are in `tests/harness/musl_skips.hero`:

- **a program that calls `getcontext`, `setcontext`, `swapcontext` or
  `makecontext` without `libucontext` is stopped at the call**, exit 134, and
  told *panic: the C library's own getcontext was not found, and the program
  called it*; the 211 cases of `run` that call one in their own C, and the
  `spares` walk of `special`, run with `libucontext_posix.so.1` preloaded, are
  named one by one in `tests/harness/context_functions.hero` and printed on
  every run, and no other case is ever given it. It is preloaded because a
  link drops it (`--as-needed`), and `libucontext.so.1` alone does not keep
  the signal mask (defect 3368);
- thirteen programs' emitted C is each platform's own and is blessed for
  `linux-aarch64-alpine3.25.0`. Read against Ubuntu arm64's, five are the same
  bytes and eight differ, by musl's own field names in `regex_t` and
  `pthread_mutex_t`, by seventeen names of glibc's maths library and its macro
  `__INT64_C`, none of which musl's headers hold, by the two lines that keep
  `_FORTIFY_SOURCE` (defect 3401), and by SDL 3.4.20's event members where
  Ubuntu has 3.2.10. **That last one moves with Alpine's
  package**: `emission/run/ffi-a-construction-polls-an-sdl3-event` red alone,
  in Alpine alone, its difference among the event's members, is a newer
  `sdl3-dev` and is blessed from the file the leg hands back. x86-64's thirteen
  are unread, red at the first dispatch, whose artifact
  `emission-alpine-ubuntu-26.04-part-7` hands them back;
- a freed block goes back to the system at once at most sizes, so a second
  release of a `str` is told as a refused access, exit 139, before its mark
  can be asked; and a second `free` of one block is stopped inside `free` by a
  null read, told as one, exit 134;
- `features.h` defines `_XOPEN_SOURCE` itself, so a name a header hides under
  it is told as hidden until a header of C's own is read;
- a jump into a context has no route, so the runtime's own answer is *route 1*
  where glibc's and macOS's is 3;
- OpenSSL is built there without its asynchronous jobs (`OPENSSL_NO_ASYNC`);
- its library holds no table of how to leave most of its functions, so a stack
  run out inside `fnmatch`, called by a function of C, is told with no
  function, at `-O0` and `-O2`, where glibc's and macOS's name the program's
  (defect 3452's choice; feature 3533 asks for the name). The case is judged
  there by those fewer words and never skipped: `tests/harness/musl_words.hero`
  (defect 3536);
- `sysconf(_SC_ARG_MAX)` answers 131,072 where the kernel takes about 2 MB, so
  a refused line was told a limit it had not met (defect 3405);
- a bad `free` is a fault inside musl's `free` and not a signal the C library
  raises, so a lease C frees was told as a refused access, the lease unnamed,
  until the handler of the fault asked for the live ones too (defect 3408);
- **`--sanitize` names no line of a `.hero` without the package `llvm`**: the
  `clang` package brings no `llvm-symbolizer`, and AddressSanitizer then
  prints addresses alone;
- lldb needs `py3-lldb` beside `lldb`, and a container started with
  `--security-opt seccomp=unconfined`, or *personality set failed*.

Two defects of the cases' own headers were skipped with their numbers until
2026-12-24, 3369, under `--sanitize`, and 3370, on x86-64; both were the
cases' premises and not the runtime's:

- **AddressSanitizer begins every report with `dl_iterate_phdr`, which on musl
  waits for the lock a `dlopen` holds while it reads its file**, so a report
  made beside a stuck `dlopen` never comes, in plain C too, and a program's
  `exit` waits for the same lock. The two sanitized runs of 2622's case are left out there by
  a question asked in C (`tests/harness/musl_skips.hero`), never by the number;
- **`libucontext`'s x86-64 load reads the saved R12 before the stack pointer**,
  the other way round from glibc's, so 3370's case stops it at its push;
- **under Rosetta a `--sanitize` program that asks for its stack's bounds spins
  at its start on x86-64 musl**, one in C alone included: musl's
  `pthread_getattr_np` walks down from the stack until a page is missing, and
  Rosetta places the stack right above other mappings. On a real x86-64 kernel,
  7.3.11 under QEMU, such programs start. It is the likely reason of the `exit
  124` read above on 2026-12-21, whose case was not run again.

**What is of a newer clang's and not of musl's**, 23.1.6 there: `-O2` defines
`_FORTIFY_SOURCE`, and a header that defined it again was refused (defect
3401); an `#embed` clang does not find is passed over by `-M` (3406); and lldb
23 hands a formatter's children the header and not the pointer to it (3404).

## Measuring in a copy

A copy of the tree without `.git` cannot run the net's `records` suite, because
it reads commits and tags. Measure single suites in a copy; gate a commit on the
real tree (CL-050).
