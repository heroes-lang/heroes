# Panel 264, the historian's report

Written 2026-11-28 by the historian, on `264-briefs/historian.md` and `00-shared.md` (repaired from 18:51), with the
completeness critic's first reading (`264-reports/critic-briefs.md`) read whole first. Seat tools: Read, Write,
WebSearch, WebFetch; no shell, so no worktree, compiler or container of mine (F11), and every claim below about a
Heroes program is the critic's or lane sig4's, cited to their file, never run here.

**The rule I hold every line to**: a precedent is `verified` only where I fetched its page in this session (all on
2026-11-28) and the sentence says what that page states; a page known only from a search result list is `unverified`.
The fetch tool returns short quotes and a summary of a page; where a quote below is in quotation marks it is the
tool's quote of the page, and where a page's date or version is given it is what the page printed. **Where a line
says what a precedent means for (a), (b) or R-d, that is my reading, marked "my reading"; the page never speaks of
Heroes.** *Heroes of code* was not used as a route for this question: it covers the history of languages, not
signal-handler implementation, and no claim below rests on it.

**The question** (the brief): how have other runtimes treated a signal handler that leaves its stack by a jump to a
point saved by code the runtime cannot see, and then runs code of the runtime's before the handler comes back? For each
precedent: what the page states, its date, and whether the runtime refuses, tolerates or leaves the shape undefined;
and which route, (a), (b) or R-d (`00-shared.md` § The routes), the page itself supports.

**What I found in one line**: no page read describes a runtime that defines its own code running while a handler is
parked by a save it never saw. The standards leave it undefined; three runtimes call a neighbouring shape unsupported
without detecting it; two tools tolerate an untold switch and warn of false reports; the checks that exist sit at
points the runtime sees (a jump it intercepts, a return it handles); and the one check that judges a landing by its
position on a stack, glibc's fortified `longjmp`, misfires on user contexts and has been switched off by the
libraries that met it.

## Precedents

### P1. POSIX and C: leaving a handler by a jump is defined; what follows is undefined (verified)

- **The Open Group, `longjmp`**, Issue 8, IEEE Std 1003.1-2024 (the page prints it;
  https://pubs.opengroup.org/onlinepubs/9799919799/functions/longjmp.html). DESCRIPTION: *"Although longjmp() is an
  async-signal-safe function, if it is invoked from a signal handler"* ... *"the behavior of any subsequent call to a
  non-async-signal-safe function or equivalent is undefined."* Also undefined: a jump where *"the function containing
  the invocation of setjmp() has terminated execution in the interim"*. APPLICATION USAGE: *"It is recommended that
  applications do not call longjmp() or siglongjmp() from signal handlers."*, then the two conditions that avoid the
  undefined behaviour (only async-signal-safe calls after the jump, or the signal blocked around every unsafe call).
- **The Open Group, System Interfaces ch. 2, § 2.4.3 Signal Actions**, same edition
  (https://pubs.opengroup.org/onlinepubs/9799919799/functions/V2_chap02.html): the behaviour is undefined *"when a
  signal interrupts an unsafe function"* and the signal-catching function calls an unsafe one; *"Additional exceptions
  are specified in the descriptions of individual functions such as longjmp()."*
- **WG14, C90 Issue 0152** (submitted 1995-06-11, response 1997-09-23, closed;
  https://open-std.org/jtc1/sc22/wg14/issues/c90/issue0152.html): *"Can `longjmp` be used to return from a signal
  handler invoked other than through `abort` or `raise`?"*; response: *"The `longjmp` function shall execute correctly
  when called from a non-nested signal handler invoked through calls to the `raise` or `abort` functions"*, and *"if
  `longjmp` is called from a signal handler invoked by other means, or from a nested signal handler, the behavior is
  undefined."*
- **Linux man-pages 6.19, signal-safety(7)**, page dated 2026-06-05
  (https://man7.org/linux/man-pages/man7/signal-safety.7.html): *"If a signal handler interrupts the execution of an
  unsafe function, and the handler terminates via a call to longjmp(3) or siglongjmp(3) and the program subsequently
  calls an unsafe function, then the behavior of the program is undefined."* `getcontext`, `makecontext`, `setcontext`
  and `swapcontext` are not on the page at all.
- **Linux man-pages 6.19, setjmp(3)**, dated 2026-02-08 (https://man7.org/linux/man-pages/man3/setjmp.3.html):
  *"POSIX.1-2008 Technical Corrigendum 2 adds longjmp() and siglongjmp() to the list of async-signal-safe functions"*,
  and *"the standard recommends avoiding the use of these functions from signal handlers"*.

**Refuses, tolerates or undefined**: undefined, the burden on the program. **Route, by the pages' words**: none; no
page names a runtime's duty. **My reading**: two things the pages do carry. They are the premise of Q3: a function run
after a handler that interrupted an unsafe function and jumped away is, in POSIX's words, undefined behaviour of the
program. And **POSIX keys the undefinedness on what the signal interrupted** (*"when a signal interrupts an unsafe
function"*), which is R-c's key, not (a)'s (where the jump lands).

### P2. glibc and the man pages: leaving a handler by a context switch is unspecified and advised against (verified)

- **The GNU C Library manual, "System V contexts"**
  (https://sourceware.org/glibc/manual/latest/html_node/System-V-contexts.html; the page prints no glibc version):
  for `setcontext`, *"If the context was created by a call to a signal handler or from any other source"* then *"the
  behaviour of `setcontext` is unspecified."* Its example: *"It is not recommended to do the context switching from the
  signal handler directly"*, since *"leaving the signal handler via `setcontext`"* *"if the signal was delivered during
  code that was not asynchronous signal safe could lead to problems."* And: *"Setting a variable in the signal handler
  and checking it in the body of the functions which are executed"* *"is a safer approach."* Safety annotations as
  printed: `setcontext` *"MT-Safe race:ucp | AS-Unsafe corrupt | AC-Unsafe corrupt"*, `swapcontext` the same with
  `race:oucp`; `getcontext` and `makecontext` *"AS-Safe"*.
- **Linux man-pages 6.19, getcontext(3)**, dated 2026-02-08 (https://man7.org/linux/man-pages/man3/getcontext.3.html):
  a context obtained by a call of a signal handler: the old text's continuation rule *"was removed in SUSv2, and the
  present verdict is"* *"the result is unspecified"*. NOTES: *"When a signal occurs, the current user context is saved
  and a new context is created by the kernel for the signal handler."* *"Do not leave the handler using longjmp(3): it
  is undefined what would happen with contexts."* *"Use siglongjmp(3) or setcontext() instead."*

**Refuses, tolerates or undefined**: unspecified, and the manual advises against it (a flag, then the switch at a safe
point). **Route, by the pages' words**: none. **My reading**: the manual's recommended pattern is the one CPython and
ThreadSanitizer implement (P12, P5); it is not open to Heroes for a handler C installed, so it supports no route here.

### P3. Boost.Context: silent on signal handlers (verified, for what the pages say)

- **Boost.Context, Rationale** (https://www.boost.org/doc/libs/latest/libs/context/doc/html/context/rationale.html,
  the `latest` path; the page prints no library version): *"Context switches do not preserve the signal mask on UNIX
  systems."* That is the only sentence on the page about signals.
- **Boost.Context, Rationale, Other APIs**
  (https://www.boost.org/doc/libs/latest/libs/context/doc/html/context/rationale/other_apis_.html, *"Copyright © 2014
  Oliver Kowalke"*): `setjmp`/`longjmp` set aside because *"jumping into a function which was exited via a call to
  longjmp() is undefined"*; `ucontext_t` because it *"preserves signal mask between context switches which involves
  system calls consuming a lot of CPU cycles"*. No sentence on either page names a signal handler.

**Refuses, tolerates or undefined**: not addressed by the pages read. **Route, by the pages' words**: none. **My
reading**: the pages establish that the library's switch is its own code, chosen over `ucontext_t`, which is F11's
point: a library's documented use reaches 2919's class, not only a program's own assembly.

### P4. AddressSanitizer: told of fibre switches; an untold one is tolerated with one warning (verified)

- **`compiler-rt/include/sanitizer/common_interface_defs.h`**, LLVM `main`
  (https://raw.githubusercontent.com/llvm/llvm-project/main/compiler-rt/include/sanitizer/common_interface_defs.h):
  *"Before switching to a different stack, you must call"* `__sanitizer_start_switch_fiber` with the destination
  stack's bottom and size; *"When leaving a fiber definitely, NULL must be passed as the first argument"*; *"The fake
  stack mechanism is disabled during fiber switch, so if a"* signal callback runs during the switch it does not get
  use-after-return detection. **The header says nothing about a switch it is not told of.**
- **`compiler-rt/lib/asan/asan_rtl.cpp`**, LLVM `main`
  (https://raw.githubusercontent.com/llvm/llvm-project/main/compiler-rt/lib/asan/asan_rtl.cpp): `__asan_handle_no_return`
  unpoisons the stack; its helper `UnpoisonStack` prints *"WARNING: ASan is ignoring requested __asan_handle_no_return: "*
  ... *"False positive error reports may follow"* when the range exceeds `kMaxExpectedCleanupSize` (`64 << 20`), points
  to `https://github.com/google/sanitizers/issues/189`, reports once per process (`static bool reported_warning`), and
  **continues**: no abort. This is the warning the critic's control read on held shape 1 (`critic-briefs.md` § 6).
- **google/sanitizers issue 189, "support swapcontext"** (https://github.com/google/sanitizers/issues/189; filed on
  Google Code 2013-05-22, migrated 2015-08-31, closed): *"AddressSanitizer does not fully support swapcontext."*; a
  2013 maintainer comment, *"Full fix may require a significant surgery."*; kcc: *"swapcontext is a really tricky
  beast"*, no fix promised.

**Refuses, tolerates or undefined**: tolerates, with a warning and possible false reports. **Route, by the pages'
words**: none. **My reading**: a runtime that asks to be told of every switch and, when it is not, runs on with weaker
guarantees, which is (b)'s posture; and its own issue calls that a gap (*"does not fully support"*), not a design.

### P5. ThreadSanitizer: dies at a jump to a save it never recorded; defers asynchronous signals (verified)

- **`compiler-rt/lib/tsan/rtl/tsan_interceptors_posix.cpp`**, LLVM `main`
  (https://raw.githubusercontent.com/llvm/llvm-project/main/compiler-rt/lib/tsan/rtl/tsan_interceptors_posix.cpp):
  `SetJmp` records each save (its `sp`, the shadow stack position, `in_signal_handler` among others); `LongJmp`
  matches the jump's `sp` against the recorded ones, and on no match prints *"ThreadSanitizer: can't find longjmp
  buf\n"* and runs `CHECK(0)`. On a match it restores `in_signal_handler`, so a jump out of a handler to a save TSan saw
  is accounted for.
- **thread-sanitizer group, "Fibers 'SEGV on unknown address'"**, 2020-09-09 to 2020-09-30
  (https://groups.google.com/g/thread-sanitizer/c/v6erS15Ft2A): the user's output, *"FATAL: ThreadSanitizer CHECK
  failed:"* at `tsan_interceptors_posix.cpp:532`, *"((0)) != (0)"*; Dmitry Vyukov, 2020-09-16: *"Tsan stores jmp_buf's
  on setjmp per thread"*, the message *"means it couldn't find it"*, and `setjmp`/`longjmp` are *"supported for some
  limited use cases"*.
- Same file, `sighandler`: synchronous signals, and signals arriving in a blocking call, run at once (*"// Don't mess
  with synchronous signals."*, *"// If we are in blocking function, we can safely process it now"*; of a blocking call:
  *"// In this context we do not expect to be"* *"// executing any user/runtime code."*); any other goes to
  `pending_signals`, run later. *"// It's unsafe to do acquire in async handlers, because ThreadState"* *"// can be in
  inconsistent state."*

**Refuses, tolerates or undefined**: refuses, fatally, a jump to a save it did not record. **Route, by the pages'
words**: none. **My reading**: the nearest refusing precedent to (a)'s *"whatever save was seen"*, a runtime keeping
its own record of saves and dying rather than running on when control reaches one outside it. It refuses **at the jump
it sees**, a `longjmp` it intercepts; in 2919 the jump back is the unseen restore itself, so TSan's rule, transposed,
lands where R-d lands, the first point the runtime sees after the unseen transfer. Its handler deferral is keyed on
what the signal interrupted (a blocking call, where no runtime code is in flight), which is R-c's key (P1). Its
record is per thread context, and the thread shows the price: untold fibre switches make it fail.

### P6. glibc's fortified longjmp: a landing judged by position on one stack, and its false positives (verified)

- **`sysdeps/unix/sysv/linux/____longjmp_chk.c`**, glibc `master` through its GitHub mirror, *"Copyright (C)
  2011-2026"* (https://raw.githubusercontent.com/bminor/glibc/master/sysdeps/unix/sysv/linux/____longjmp_chk.c):
  `called_from(this, saved)` is `((this) < (saved))` where the stack grows down; *"/* If "env" is from a frame that
  called us, we're all set.  */"*; then *"/* If we can't get the current stack state, give up and do the longjmp. */"*
  (the `sigaltstack` query failing); then the jump is allowed where the current frame is on the alternate stack and
  within its bounds; else `__fortify_fail ("longjmp causes uninitialized stack frame")`.
- **libc-alpha, "[PATCH] tst-setcontext10.c: Undef _FORTIFY_SOURCE"**, 2023-12-19
  (https://sourceware.org/pipermail/libc-alpha/2023-December/153436.html and
  https://www.sourceware.org/ml/libc-alpha/2023-December/153441.html). H.J. Lu, quoted there: ____longjmp_chk
  *"compares the relative stack values to decide if it is called from a stack frame which called setjmp."*; *"If not,
  ____longjmp_chk assumes that an alternate signal stack is used."*; *"Since comparing the relative stack values isn't
  reliable with user context, when there is no signal, ____longjmp_chk will fail."*; *"____longjmp_chk doesn't work if
  user context is used."* Siddhesh Poyarekar: *"____longjmp_chk seemed to be a source for false positives, enough for
  packages (ceph and python-cysignal IIRC) to disable fortification altogether as a result."*, and *"does it make sense
  to disable it altogether until we can make this check more reliable?"* The patch disabled fortification in the one
  test; the question stays open in the thread.
- Two of the libraries that met it, each read: P13.

**Refuses, tolerates or undefined**: refuses a landing it judges neither an ancestor frame on the current stack nor
inside the alternate stack, and **lets the jump through where it cannot read the stack state**. **Route, by the pages'
words**: none. **My reading**: the precedent closest to (a)'s mechanism and to F6's objection to it. Its failures are
jumps between user contexts *"when there is no signal"*, not handler jumps, so the shape differs; the mechanism is the
same, a landing judged by relative position on one stack, and glibc's own maintainers write that it *"isn't reliable
with user context"*. It favours (a) **only where the landing can be judged**, with glibc's own fallback where it cannot,
which is the shape of the critic's "R-d with (a)" rather than of (a) alone.

### P7. The kernel's shadow stack: a token verified at the return (verified)

- **Linux kernel documentation, "Control-flow Enforcement Technology (CET) Shadow Stack"**, the page documents
  7.4.0-rc4 (https://docs.kernel.org/arch/x86/shstk.html): *"The main program and its signal handlers use the same
  shadow stack."*; *"When shadow stack is enabled, the shadow stack specific state is pushed onto the shadow stack."*;
  *"Today this is only the old SSP (shadow stack pointer), pushed in a special format with bit 63 set."*; *"On
  sigreturn this old SSP token is verified and restored by the kernel."*; and, in its background, on a mismatch of a
  return address *"the processor raises a control-protection fault."* The page does not say what a failed sigreturn
  verification does, nor mention `longjmp` or `swapcontext`.

**Refuses, tolerates or undefined**: the token is verified at sigreturn; what follows a failure is not on the page
(**unverified**). **Route, by the page's words**: none. **My reading**: a structural precedent for R-d, a check at the
handler's return, the one point the kernel always sees, rather than at the departure. It is a kernel and hardware, not
a language runtime, and it checks a token it pushed itself, closer to R-d's *"its entry gone"* than to (a)'s judgement
of a landing.

### P8. Go: throws on a handler stack it cannot place; calls a neighbour of 2919 unsupported, undetected (verified)

- **`runtime/signal_unix.go`** as served at https://go.dev/src/runtime/signal_unix.go (no version in what the tool
  returned): `adjustSignalStack` adapts where the signal's `sp` is in a stack the runtime knows (*"in case some non-Go
  code called sigaltstack"*; of the g0 case, *"This can happen when linked with C code using the thread sanitizer."*);
  otherwise *"sp is not within gsignal stack, g0 stack, or sigaltstack. Bad."*, leading to `noSignalStack` (throws
  *"non-Go code disabled sigaltstack"*) or `sigNotOnStack` (prints *"received but handler not on signal stack"*, throws
  *"non-Go code set up signal handler without SA_ONSTACK flag"*). `badsignal`: *"Instead of hanging, just crash."*
  `sighandler`: *"The garbage collector may have stopped the world, so write barriers"* *"are not allowed."*
- **`os/signal` package documentation**, Go 1.27.4 as the page prints (https://pkg.go.dev/os/signal): *"If the non-Go
  code installs any signal handlers, it must use the SA_ONSTACK flag with sigaction."*; *"Failing to do so is likely to
  cause the program to crash if the signal is received."*; *"The non-Go code should not change the signal mask on any
  threads created by the Go runtime."*
- **golang/go issue 35814**, *"runtime: "fatal: morestack on g0" and blocking forever when go export functions is
  called in any signal handlers registered by the non-Go code"*, opened and closed 2019-11-25
  (https://github.com/golang/go/issues/35814). Ian Lance Taylor, 2019-11-25: *"I'm sorry, this will never work. A signal
  handler can only call async-signal-safe functions."*; *"Go code will never be async-signal-safe."*; and a pipe
  instead, the handler writing a byte.
- **golang-nuts, "cgo & long jump"**, Ian Lance Taylor, 2019-12-10
  (https://groups.google.com/g/golang-nuts/c/ypdrRZbQdo8/m/4xSEz-QUCQAJ): Go code should not call C code that calls
  `longjmp`; a jump back to C's own `setjmp` is fine; *"what's not OK is using longjmp to jump across or out of the Go
  code."* The page does not say the runtime detects it.

**Refuses, tolerates or undefined**: Go throws where a signal arrives on a stack it cannot place; a Go function called
from a C handler and a jump across Go frames are unsupported, and the pages name no detection: issue 35814's title
records what happened instead, a fatal error or a hang. **Route, by the pages' words**: none. **My reading**: 35814
is the nearest neighbour of 2919 found (a runtime's function run while C's handler is live; in 2919 the handler is
parked off its stack rather than on it), and Go's answer is "never", with no check: what that left the reporter was
the crash and the hang its title names. That is (b)'s posture, with its cost on record; the stack throw is (a)'s
instinct.

### P9. .NET: setjmp/longjmp interop unsupported (verified)

- **Microsoft Learn, "Exceptions Interoperability"**, `ms.date` 2020-01-16
  (https://learn.microsoft.com/en-us/dotnet/standard/native-interop/exceptions-interoperability): *"Interop with
  `setjmp` and `longjmp` C functions is not supported. You can't use `longjmp` to skip over managed frames."*

**Refuses, tolerates or undefined**: unsupported; the page names no detection. **Route**: none by its words; **my
reading**, (b)'s posture for a neighbouring shape.

### P10. GNU libsigsegv: a handler is left through the library's own function (verified)

- **`src/sigsegv.h.in`**, libsigsegv 2.15 as Debian ships it, *"Copyright (C) 1998-1999, 2002, 2004-2011, 2016-2018,
  2021-2023, 2025  Bruno Haible"* (https://sources.debian.org/data/main/libs/libsigsegv/2.15-1/src/sigsegv.h.in):
  `sigsegv_leave_handler` *"Prepares leaving a SIGSEGV handler (through longjmp or similar means)."*; *"Control is
  transferred by calling CONTINUATION with CONT_ARG1, CONT_ARG2, CONT_ARG3 as arguments."*; a stack-overflow handler
  *"should perform a longjmp call in order to reduce the amount of stack needed. It must not return."* The header does
  not say what happens to a handler left without it.

**Refuses, tolerates or undefined**: the contract makes the departure a call the library sees; a departure it does not
see is not addressed. **Route**: none by its words; **my reading**, a runtime that asks to be told (§ Routes nobody
listed, T).

### P11. The Boehm collector: told of coroutine stacks; silent on handlers (verified, for what the header says)

- **`include/gc/gc.h`**, bdwgc `master` (https://raw.githubusercontent.com/ivmai/bdwgc/master/include/gc/gc.h):
  `GC_set_stackbottom`, *"Set the cool end of the user (coroutine) stack of the specified thread."*, the caller holding
  the allocator lock; `GC_get_my_stackbottom`, *"the cold end (bottom) of the stack of the current thread (or
  coroutine)"*; `GC_set_suspend_signal`, the signal the collector uses *"to suspend threads"*; `GC_register_altstack`,
  *"Notify the collector about the stack and the alt-stack of the current thread."* None of these comments mentions a
  signal handler, async-signal-safety, or a switch the collector is not told of.

**Refuses, tolerates or undefined**: not addressed by the header. **Route**: none by its words; **my reading**, another
runtime that asks to be told of every stack (T).

### P12. CPython: the interpreter's handler never runs inside the C handler (verified)

- **`signal` module documentation**, *"Python 3.15.2 documentation"* (https://docs.python.org/3/library/signal.html),
  *Execution of Python signal handlers*: *"A Python signal handler does not get executed inside the low-level (C)
  signal handler. Instead, the low-level signal handler sets a flag which tells the virtual machine to execute the
  corresponding Python signal handler at a later point (for example, at the next bytecode instruction)."* Among the
  consequences it lists: *"A long-running calculation implemented purely in C ... may run uninterrupted for an
  arbitrary amount of time, regardless of any signals received."*

**Refuses, tolerates or undefined**: the runtime's own handlers are deferred; the page does not address a C handler
that jumps. **Route**: none by its words; **my reading**, the design glibc's manual recommends (P2), out of reach for a
handler C installs, which is why 2919's question exists at all.

### P13. Two libraries built on a jump out of a handler, and the fortify check they disabled (verified)

- **cysignals, "Interrupt handling"** (https://cysignals.readthedocs.io/en/latest/interrupt.html, the `latest` page,
  no version printed): `sig_on()` *"is implemented using `setjmp()`, which requires that the stack frame is kept
  alive"*; on an interrupt *"execution will jump back to `sig_on()`"*; *"The code inside `sig_on()` should be pure C or
  Cython code"*; *"code execution immediately stops without cleaning up"* and *"any memory allocated inside `sig_on()`
  is lost."*
- **Gentoo bug 918934**, `dev-python/cysignals-1.11.4`, filed 2023-12-01, RESOLVED FIXED (https://bugs.gentoo.org/918934):
  the build error *"cysignals must be compiled without _FORTIFY_SOURCE"*; Michael Orlitzky, 2024-06-29: *"ultimately we
  need to disable source-fortification"*; fixed by a `_GENTOO_NO_FORTIFY_SOURCE` escape, the bug closed 2026-05-09.
- **Debian's patch to Perl's Coro**, `fix-ftbfs-with-longjmp.patch`, *"Last-Update: 2014-09-15"*
  (https://sources.debian.org/data/main/libc/libcoro-perl/6.511-1/debian/patches/fix-ftbfs-with-longjmp.patch):
  *"Description: Disable FORTIFY_SOURCE flag when using long jump implementation"*, adding `-D_FORTIFY_SOURCE=0` in the
  branch that prints *"Using setjmp/longjmp/sigaltstack implementation"*. The patch gives no reason beyond its
  Description.

**Refuses, tolerates or undefined**: cysignals defines its own departure (a save it made, `sig_on`) and abandons the
interrupted code; it does not address an unseen save. **Route**: none by their words. **My reading**: these are P6's
cost, verified in two named libraries (ceph, the third name in Siddhesh's message, is **unverified**): a check judging
landings by stack position was switched off where stack-switching libraries met it, rather than taught their stacks.

### P14. Valgrind: an untold switch guessed from the stack pointer's movement (verified)

- **Valgrind manual, core, `--max-stackframe`** (https://valgrind.org/docs/manual/manual-core.html; the page prints no
  version of its own): *"If the stack pointer moves by more than this amount then Valgrind will assume"* the program has
  switched stacks; *"Usually this heuristic works well."*; but *"if your program allocates large structures on the
  stack, this heuristic will be fooled, and Memcheck will subsequently report large numbers of invalid stack
  accesses."*; *"You should only consider use of this option if Valgrind's debug output directs you to do so."*

**Refuses, tolerates or undefined**: tolerates; a switch it is not told of is inferred by a threshold, with false
reports when the inference is wrong. **Route**: none by its words. **My reading**: the same class as lane sig4's
withdrawn witness (`2919.md`: a save inferred from raw stack values, which refused correct programs): a guess from
stack values about a transfer the runtime did not see is fooled, in Valgrind's own manual too.

### P15. Julia: its own redirects keep the runtime's records true; a call made to run when the handler returns (verified)

- **`src/signals-unix.c`**, JuliaLang `master` (https://raw.githubusercontent.com/JuliaLang/julia/master/src/signals-unix.c):
  above `jl_call_in_ctx`, *"// Modify signal context `_ctx` so that `fptr` will execute when the signal returns"* and
  *"// The function `fptr` itself must not return."* In `jl_throw_in_ctx`, which leaves the handler by
  `jl_longjmp_in_ctx`: *"// This redirect abandons every frame between the interrupted context and"* *"// the handler.
  A reset context published in one of those frames would"* *"// dangle - and unlike the chains below, it may be
  consumed"* *"// asynchronously (a pending cancellation signal, or an off-thread"* *"// sender) before any handler code
  runs - so clear it before rewriting"* *"// the context."* What `jl_simulate_longjmp` does is not on the page
  (**unverified**).

**Refuses, tolerates or undefined**: not this shape; Julia's departures are its own. **Route**: none by its words. **My
reading**: a runtime that, when it leaves a handler, clears every record published in the frames it abandons because a
stale one *"would dangle"*: the runtime's records after a departure are its own duty. 2919's trouble is that Heroes's
departure is C's and its return is unseen, so this is the standard (a) and R-d both try to meet, not a route.

### P16. Go's asynchronous preemption: the handler adjusts the PC and injects a call (verified for its words)

- **`runtime/signal_unix.go`**, `doSigPreempt` (same page as P8): *"Adjust the PC and inject a call to asyncPreempt."*
  The page does not say the call runs after the handler returns; that it does is my inference from the words, **unverified**.
- **Design document 24543, "Non-cooperative goroutine preemption"**, Austin Clements, last updated 2019-01-18
  (https://raw.githubusercontent.com/golang/proposal/master/design/24543-non-cooperative-preemption.md): *"The signal
  handler could unwind the stack and insert a return trampoline."*; *"The runtime could then let the goroutine continue
  running and the trampoline would pause it as soon as possible."*

**Route**: none by their words. **My reading**: with P15, the runtimes that own their handler make the runtime's code
run outside the handler's frames by editing the context, so nothing of theirs runs while a handler is parked. Not open
to Heroes for C's handler (§ Routes nobody listed).

### P17. Android's sigchain: a per-thread record a non-returning handler would leave stale (verified)

- **`sigchainlib/sigchain.cc`**, AOSP ART `master`, *"Copyright (C) 2014 The Android Open Source Project"*
  (https://android.googlesource.com/platform/art/+/master/sigchainlib/sigchain.cc): *"The native bridge signal handler
  might not return. Avoid setting the thread local flag in this case, since we'll never get a chance to restore it."*;
  the flag's purpose, *"Use a bitmap to indicate which signal is being handled so that other non-blocked signals are
  allowed to be handled, if raised."* The page never mentions `longjmp`.

**Refuses, tolerates or undefined**: a handler declared able not to return (`SIGCHAIN_ALLOW_NORETURN`) is not
recorded at all; one not declared is not addressed. **Route**: none by its words. **My reading**: the wrapper-side
record of a handler in progress, which is what R-d reads, exists in Android's runtime, and its authors met the stale
record a non-returning handler leaves; they answered it by declaration (T), not by detection at the return.

### P18. A sampling profiler's handler: Go's `sigprof` degrades where it cannot walk (verified)

- **`runtime/proc.go`**, `sigprof`, as served at https://go.dev/src/runtime/proc.go (read from offset 150000):
  *"Profiling runs concurrently with GC, so it must not allocate."*; when *"Normal traceback is impossible or has
  failed"*, the sample is charged to an abstract frame, `_ExternalCode` (*"ExternalCode" is better than "etext"*) or
  `_VDSO`, then *"Account it against abstract "System" or "GC"."*
- gperftools' own pages (`cpuprofile.html`, `INSTALL`) were read and say nothing of the handler's unwinding, so they are
  not a precedent here.

**Refuses, tolerates or undefined**: tolerates: a state it cannot place is recorded as unknown, never walked and never
refused. **Route**: none by its words. **My reading**: a handler of the runtime's own that only reads; it is no
precedent for running the runtime's code while a handler is parked.

## Summary table

| # | precedent | read | refuses / tolerates / undefined | route by the page's words | my reading |
|---|---|---|---|---|---|
| P1 | POSIX `longjmp`, § 2.4.3, C DR 152, signal-safety(7), setjmp(3) | verified | undefined | none | Q3's premise; the key is what the signal interrupted (R-c) |
| P2 | glibc manual, getcontext(3) | verified | unspecified, advised against | none | the flag pattern, not open to Heroes |
| P3 | Boost.Context rationale | verified | not addressed | none | F11: a library's own switch |
| P4 | ASan header, `asan_rtl.cpp`, issue 189 | verified | tolerates, warns | none | (b)'s posture, called a gap |
| P5 | TSan interceptors, fibre thread | verified | refuses at a jump to an unrecorded save | none | (a)'s policy, R-d's point; R-c's key for deferral |
| P6 | glibc `____longjmp_chk`, libc-alpha 2023-12 | verified | refuses by stack position; gives up where blind | none | against (a) alone; for R-d with (a) |
| P7 | kernel CET shadow stack | verified (failure action unverified) | verifies at sigreturn | none | structural precedent for R-d |
| P8 | Go `signal_unix.go`, `os/signal`, issue 35814, golang-nuts | verified | throws on unplaceable stack; neighbour shape unsupported, undetected | none | (b)'s cost on record: a fatal error or a hang |
| P9 | .NET interop page | verified | unsupported | none | (b)'s posture |
| P10 | libsigsegv | verified | told of the departure | none | T |
| P11 | Boehm `gc.h` | verified | told of stacks | none | T |
| P12 | CPython `signal` | verified | defers its own handlers | none | the flag pattern |
| P13 | cysignals, Gentoo 918934, Coro patch | verified (ceph unverified) | switch fortify off | none | P6's cost in named libraries |
| P14 | Valgrind `--max-stackframe` | verified | tolerates by heuristic | none | the withdrawn witness's class |
| P15 | Julia `signals-unix.c` | verified (`jl_simulate_longjmp` unverified) | own departures, records cleared | none | the standard (a) and R-d try to meet |
| P16 | Go `doSigPreempt`, design 24543 | verified (after-return unverified) | handler edits the context | none | not open for C's handler |
| P17 | Android sigchain | verified | declared non-returning handlers unrecorded | none | T |
| P18 | Go `sigprof` | verified | degrades | none | not this shape |

**No page read supports (a) or (b) by its own words**: none speaks of a runtime whose function runs while a C handler
is parked by an unseen save. Every route column above is my reading, and the brief asked me to say so.

## Routes nobody listed (CLAUDE.md § RUN IT: what would have to be true)

- **T, the runtime is told.** ASan (P4), Boehm (P11), libsigsegv (P10) and Android's sigchain (P17) each have the
  program or library tell the runtime of a switch or a departure. For 2919: a binding would declare that a handler may
  leave by a save of its own, and the runtime would treat it as parked until told otherwise. What would have to be true:
  that the code making the save can be made to tell, which a library's shipped assembly (Boost.Context's `jump_fcontext`,
  F11) cannot be without the program wrapping it; and, under CLAUDE.md § 2 and the author's amendment of 2026-11-22, a
  new form whose robustness gain is measured. Unrun; no seat was asked.
- **The handler returns first.** Julia (P15) and Go (P16) make their own code run after the handler returns by editing
  the context. Not open to Heroes for a handler C installed: the departure is C's code. Would have to be true: that the
  runtime controls the departure, which 2919's premise denies.
- **R-c has the standard's key.** POSIX (P1) makes the undefinedness turn on *"when a signal interrupts an unsafe
  function"*, and TSan (P5) runs a handler at once only where it interrupted a blocking call, where *"we do not expect to
  be executing any user/runtime code"*. Two verified precedents key on what the signal interrupted, R-c's key; none keys
  on where a jump lands. Whether that confines the harm in Heroes is Q3's run, not a page.

## verdict

**object (advisory), to (a) adopted alone as lane sig4 wrote it; no veto (the seat has none).** The precedents read
favour a refusal over (b), placed where the runtime sees, which is R-d, with (a)'s landing judgement kept only where
it can be made and a fallback where it cannot (glibc's own shape, P6). That is the critic's "R-d with (a)". Q3's run
and the compiler-engineer's columns decide; this is advice about which departures from precedent would be deliberate.

## argument

No runtime read defines its code running while a handler is parked. POSIX and C call it undefined, keyed on what the
signal interrupted; Go's maintainer says calling Go from a C handler 'will never work'; ASan and Valgrind tolerate
untold switches, warning of false reports. So (b) has precedent only as a documented hole. Checks have precedent where
the runtime sees: TSan dies at a jump to a save it never recorded; the kernel verifies its token at sigreturn. The one
check judging a landing by stack position, glibc's fortified longjmp, misfires with user contexts, was switched off by
Coro and cysignals, and gives up where it cannot read the stack. They favour R-d, with (a) where judgeable.

(119 words, counted by hand.)

## condition

My reading would change on any of these, found and read:

- a runtime that judges a handler's landing by stack position across coroutine or foreign stacks **without** false
  positives on record: that removes P6's warning against (a) alone;
- a runtime that **defines** its own code running after a C handler jumped away and before it returns: that makes (b)
  more than a documented hole;
- a return-point check like P7's withdrawn or switched off for false positives, or a record of harm done by a refusal
  that came **after** the function ran (a write the abort could not undo): that weakens R-d, whose cost is exactly that
  lateness (`00-shared.md`, R-d);
- the compiler-engineer's Q3 run showing (b) cannot be made to crash or corrupt: robustness then does not separate the
  routes, and P1's undefinedness stays the program's, as POSIX leaves it.

## search

All on 2026-11-28, WebSearch (`standard`) then WebFetch of each page cited. The network dropped once (the
coordinator's message of 19:19, ENOTFOUND, and the usage limit reset at 19:20); one fetch, Android's sigchain as
`?format=TEXT`, stopped mid-response, and was fetched again whole as HTML.

**Queries**: `signal-safety(7) longjmp siglongjmp signal handler interrupts unsafe function behavior undefined`;
`__sanitizer_start_switch_fiber common_interface_defs.h fiber annotation`; `Go os/signal cgo sigaltstack SA_ONSTACK
non-Go code signal handlers`; `"ASan is ignoring requested __asan_handle_no_return" "False positive error reports may
follow" asan_rtl`; `cgo documentation longjmp "Go frames" C code may not longjmp callback Go`; `Boost.Context
documentation signal handler fcontext jump_fcontext "signal" limitation stack`; `Boehm GC GC_set_stackbottom coroutines
stack switch documentation signals suspend handler`; `bdwgc docs "signal handler" GC_malloc not async-signal-safe thread
suspend SIGPWR SIGXCPU README`; `libsigsegv sigsegv_leave_handler longjmp stack overflow handler continuation
documentation`; `"ThreadSanitizer: can't find longjmp buf" tsan_interceptors`; `glibc ____longjmp_chk "longjmp causes
uninitialized stack frame" sigaltstack check`; `kernel.org x86 shadow stack shstk documentation signal restore token
sigreturn`; `"longjmp causes uninitialized stack frame" coroutine makecontext false positive _FORTIFY_SOURCE bug`;
`cysignals documentation sig_on siglongjmp signal handler sig_block malloc interrupt`; `valgrind manual "client
switching stacks" max-stackframe VALGRIND_STACK_REGISTER`; `gperftools cpuprofile documentation SIGPROF signal handler
libunwind deadlock crash stack unwinding`; `cysignals _FORTIFY_SOURCE longjmp "uninitialized stack frame" disable
fortify`; `Android libsigchain sigchain.cc special handler longjmp "signal handler" chain return check`; `runtime aborts
when signal handler returns after longjmp detected "handler returned" wrapper sigreturn check stack switch`; `HotSpot JVM
signal chaining libjsig documentation application signal handler longjmp JNI`; `Go cgo call Go function from C signal
handler not supported runtime "signal handler" cgocallback fatal`.

**Swept and cited**: the pages under P1 to P18, each URL given there.

**Read and not cited, because the page did not carry what a search summary said**: Red Hat bug 1346397 (a search
summary said it was about Coro's stack switching; the page is a glibc test calling `printf` from a handler on aarch64);
golang/go issue 42207 (a lock loop, not the maintainer's sentence, which is 35814's); gperftools `cpuprofile.html` and
`INSTALL` (nothing on the handler's unwinding); `sigsegv.h.in` and `gc.h` on what an untold departure does (silent).
**Not readable**: sourceware's glibc git (an Anubis *"Access Denied"* page; the GitHub mirror read instead),
sources.debian.org's path to glibc 2.42's `____longjmp_chk.c` (HTTP 404; the same mirror read instead) and gnu.org's
glibc manual URL (a redirect, followed to sourceware's). **Found in search lists only, not read, so not cited**:
Oracle's signal-chaining pages for HotSpot, Mozilla's SIGPROF bugs, pprof-rs, Go issues 10268 and 44791.

**Negative sentences and what they rest on**: *"no page read supports (a) or (b) by its own words"* rests on the pages
above. *"No language runtime among those read refuses at its wrapper's return"* (R-d's exact shape) rests on three
queries, those naming Android's sigchain, a handler wrapper's return and HotSpot's signal chaining, and on the pages
read of Android's sigchain, Go's `signal_unix.go` and Julia's `signals-unix.c`; the kernel's shadow stack (P7) is the
nearest found. **Not swept for this question**: OCaml, Erlang/BEAM, Lua, Rust, Swift, Zig, Nim, the JVM's own signal
code (`signals_posix.cpp`), Windows SEH, and ARM's guarded control stack; a precedent there would be outside what this
report could see.

## What I ran and what I did not

Ran: the reads of the two briefs, the critic's report and lane sig4's `2919.md`; 21 searches and 48 fetch calls, of
which four returned no page (the 404, the Anubis refusal, the gnu.org redirect, and the sigchain fetch the network
cut), the pages named above. Not run: any program, build, container or Heroes case (the seat has no shell); every
statement about Heroes's runtime here is the critic's or lane sig4's, cited.

**One file written by my mistake**: `docs/panel/264-reports/historian.md.tmp-unused`, a one-line file of the word
`unused`, created while correcting this report. The seat's tools (Read, Write, WebSearch, WebFetch) cannot remove a
file, so it stands; the coordinator is asked to remove it before anything in `264-reports/` is committed. Nothing else
was written outside this report.
