/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/stack.c — deep recursion stops with a word (design.md §1.12; CLAUDE.md
 * §12; panel 104, ratified 2026-09-03; M-robustness-guards step 4).
 *
 * Until this file, a Heroes program that ran off the end of its stack died in
 * silence: exit 139 on the Mac and on Linux, and on Windows exit 127 — the
 * number `hero_run_go` also uses for "program not found". Nothing in the
 * language, the runtime or the emitted C saw it; `--sanitize` did, and named
 * the `.hero` line. §1.12 makes not crashing a GOAL of the language, so a
 * five-line recursion that falsified it with no message was the one defect the
 * showcase site could not survive being asked about.
 *
 * WHAT THIS IS. A guard-page handler, installed once from `hero_args_set` — so
 * the emitted `main` and the ABI stamp do not change — that turns the fault
 * into `panic: stack exhausted in <module.function>`, with the recursion it
 * found on the walk where that is another function (defect 521), exit 134, on the same
 * path every other abort in the language takes. Zero cost per call: the
 * kernel delivers the fault, and until it does no instruction runs here.
 *
 * WHAT THE TWO SEATS MEASURED AND THIS FILE OBEYS (docs/panel/104):
 *
 * - TWO WITNESSES, both required. On `si_addr` alone a wild store 8 KiB under
 *   the stack was reported as "stack exhausted", a false abort; requiring the
 *   interrupted stack pointer to be down there with it rejected that store and
 *   lost none of the four real overflows.
 * - SAVE AND CHAIN, never reset. A library that installed its own handler in a
 *   constructor (a write barrier, a GC) lost it under "restore the default and
 *   return" and died at 138. The previous disposition is saved at install and
 *   a fault that is not ours is handed to it; only a saved SIG_DFL/SIG_IGN is
 *   reset so the fault re-executes and dies as it always did.
 * - NOTHING UNDER THE SANITIZER. ASan installs its own SIGSEGV/SIGBUS handler
 *   before `main` and its report names the `.hero` line; ours would replace a
 *   richer report with a poorer one. Decided at compile time, below.
 * - SIGBUS AS WELL AS SIGSEGV: a guard-page hit on Darwin is SIGBUS as often
 *   as SIGSEGV (measured 138 twice).
 * - THE ALTERNATE STACK IS SIZED IN BYTES, mmap'd, with a PROT_NONE page below
 *   it. `SIGSTKSZ` is 131,072 here and 8,192 on glibc 2.41, which is a second
 *   overflow inside the first if the handler symbolises; and a signal stack
 *   has no guard page of its own (panel 070's pothole).
 * - THE FRAME WALK NAMES THE FUNCTION. The faulting pc may be inside libc
 *   (`__vfprintf`, measured); the walk follows the frame-pointer chain of the
 *   interrupted stack — intact, since we are on the alternate one — bounded by
 *   the stack range and monotone, until a frame is a Heroes function
 *   (`h_<module>_<name>`, which the mangler makes deterministic, CLAUDE.md §7).
 *   On Linux `dladdr` reads only `.dynsym`, so the link line carries
 *   `-rdynamic` (`compiler/cli/flags.hero`); without it the message loses the
 *   name and nothing else. And `-rdynamic` exports no `static` function, which
 *   a generic function's instance is, so since defect 2371 Linux reads the
 *   executable's own symbol table first (`parts/symbols.c`,
 *   `hero_stack_symbol` below).
 * - THREADS ARE A RECORDED HOLE, not a fix. The alternate stack is per thread;
 *   a C library's own thread that overflows dies as it did before this file
 *   (138 today, 132 with the handler installed on the main thread only —
 *   measured). M-isolated-threads installs one per runtime-created thread; a
 *   library's thread stays the boundary's.
 *
 * The depth counter the brief offered as a fallback is not here and will not
 * be: +55–60% per call at -O0, and at -O2 it forbids the transformation that
 * turns the recursion into a loop (0.81 s against 0.000 s, measured), for
 * coverage this handler already has.
 *
 * WHAT DEFECT 007 ADDED (2026-09-03). The second witness
 * above was written for a frame that is touched AFTER `sp` moves, and a
 * frame larger than a page is not: clang's prologue calls `___chkstk_darwin`,
 * which probes the frame-to-be page by page while `sp` still stands where the
 * caller left it. `heroes check` on a legal program died at 139 in silence
 * that way while `heroes parse` on the same file panicked with a name — the
 * difference being only which function's frame straddled the guard. The
 * witness now has two shapes (see the handler); the wild store panel 104
 * rejected was re-run against both and still re-raises, exit 139.
 *
 * WHAT DEFECT 2253 ADDED (2026-10-29, panel 232's spec-warden). Defect 007's
 * probe is claimed within the window below `sp`, and a frame larger than the
 * window is probed from further up: when the frame does not fit,
 * `___chkstk_darwin` loads the word under the stack's lowest address on
 * purpose while `sp` is still megabytes above it, so a legal function holding
 * a record of a few mebibytes died at 139 in silence at `-O0`, on `main` and on
 * a spawned thread alike. The routine itself is now the witness's third shape
 * (see the handler). Linux's clang probed nothing at all: the prologue moved
 * `sp` past the guard page in one instruction and the frame's first store
 * landed in whatever lay below. A Linux target now compiles with
 * `-fstack-clash-protection` (`compiler/cli/flags.hero`), whose probes move
 * `sp` down a page at a time, the shape `sp_low` already reads.
 *
 * WHAT DEFECT 2558 ADDED (2026-11-15, panel 249's ffi-pragmatist and
 * compiler-engineer, each apart). SAVE AND CHAIN above handed on only a fault
 * no arm named, and two arms name a fault by its address alone: a call to
 * address zero and an access under the null window. Neither address is a
 * mapping of this runtime's, so neither proves the fault is the program's, and
 * a library that installed its handler first may make it on purpose: Go's
 * c-archive turns a nil dereference into a recovered panic, and a Heroes
 * program binding one died at 134 with a line about a null it never read. So
 * where the fault ran on a stack this runtime did not measure (a goroutine's)
 * on a thread some runtime made ready for signals (one with an alternate
 * stack), those two arms ask the handler before them first and claim only a
 * fault it gives back unchanged; anywhere else the fault is the program's and
 * is claimed at once, since asking there was measured to let Go's handler end
 * a program's own null read at 139 in silence, or hang
 * (`hero_stack_foreign`). The stack, lend and dead-handle arms are
 * witnessed by mappings this runtime made, and claim at once as before.
 */

#if defined(__has_feature)
#  if __has_feature(address_sanitizer)
#    define HERO_STACK_GUARD_YIELDS_TO_ASAN 1
#  endif
#endif
#if defined(__SANITIZE_ADDRESS__)
#  define HERO_STACK_GUARD_YIELDS_TO_ASAN 1
#endif

/* ONE WORD OF A FRAME RECORD A WALK CLIMBS (defect 3211), read the one way
 * every walk of frame records outside the few never instrumented whole reads
 * one (this file's, `parts/calls.c`'s, `parts/sigguard.c`'s,
 * `parts/sigentries.c`'s, `parts/rebind_entries.c`'s and `parts/cbstack.c`'s).
 * Each walk bounds what it reads by a stack's own range, so the word is
 * mapped; but a chain may name any word of that range, a record whose frame
 * is gone or one no frame wrote, and AddressSanitizer holds the words between
 * another frame's locals poisoned. Boost.Context's `make_fcontext` leaves the
 * frame pointer its first jump loads unwritten on arm64, so a coroutine's
 * first record names whatever its stack's bytes held; on a stack carved from
 * a frame's own array that was an address in the array's right redzone, and
 * the instrumented read stopped a correct program under `--sanitize`, a jump's
 * hook (`hero_cb_from`), a callback's entry (`hero_callback_asked`), its
 * decision under a door (`hero_cb_reached_from`) and a panic's calls
 * (`hero_calls_walk`), each where the C library's own switch left the word
 * (`run/fixedbugs-3211-*`, this Mac and Linux arm64). Not instrumented, the
 * read is a load and nothing more; clang inlines no function whose sanitizers
 * differ from its caller's, so a walk's reads of the runtime's own records stay
 * checked. Volatile, as the walks made inside a signal read their words.
 *
 * AND UNCHECKED BY MemorySanitizer, which no build of `heroes` asks and the
 * CI's instrument leg does (task 3171, `tests/harness/msan.hero`): a record's
 * two words are written by a prologue's push, which the sanitizer never sees,
 * so it holds them as the last local that lay there left them: of the 816
 * runs of `run/` it reported in Linux arm64 (Debian clang 22.1.8,
 * 2026-12-11), 663 read here or in a walk this read is inlined into, the
 * locals named those of `hero_ctx_learn_start`, `hero_report_printf` and the
 * cases' own carvers. Unchecked, the word is answered as written, as it is
 * to every walk. */
#if defined(__has_feature)
#  if __has_feature(memory_sanitizer)
#    define HERO_STACK_MSAN 1
#    define HERO_STACK_WORD_UNCHECKED __attribute__((no_sanitize("memory")))
#  endif
#endif
#if !defined(HERO_STACK_WORD_UNCHECKED)
#  define HERO_STACK_WORD_UNCHECKED
#endif
__attribute__((unused, no_sanitize("address"))) HERO_STACK_WORD_UNCHECKED static uintptr_t hero_stack_word(uintptr_t at) {
    return *(const volatile uintptr_t *)at;
}

/* THE BASE OF A COROUTINE, MADE BY THE RUNTIME (defect 3259). A context
 * `makecontext` made, that nothing has run, starts at the stack pointer `sp`
 * on a range `[lo, top)`, `top` the end of the range's last whole word: the
 * words from `sp` to `top`, what the C library put there for the function to
 * read (its arguments, its start routine's words), move 16 bytes down, and the
 * 16 bytes that frees at the top take `w0` and `w1`. The caller then lowers by
 * 16 every register of the context that names one of the moved words, so the
 * function and the start routine read them where they read them before. No
 * frame of the coroutine owns those 16 bytes: its frames lie below its stack
 * pointer, and the words it was handed below them. So they change only where
 * something else writes over the range's top, the thread's own frames standing
 * there once the frame that carved it has returned. Until then the coroutine's
 * outermost record was found at a switch leaving the range by climbing the
 * frame register from there, a word C chooses (`run/fixedbugs-3259-*`).
 * Whether it moved, nothing written where it did not: the words 8-aligned, at
 * most 4096 bytes of them, 16 bytes free below them. Unchecked as every read
 * of a word on a stack here is. */
__attribute__((unused, no_sanitize("address"))) HERO_STACK_WORD_UNCHECKED static bool
hero_stack_base_make(uintptr_t lo, uintptr_t top, uintptr_t sp, uintptr_t w0, uintptr_t w1) {
    if (((top | sp) & 7) != 0 || sp > top || top - sp > 4096 || sp < lo || sp - lo < 16) return false;
    for (uintptr_t at = sp; at < top; at += sizeof(uintptr_t)) {
        *(volatile uintptr_t *)(at - 16) = *(const volatile uintptr_t *)at;
    }
    *(volatile uintptr_t *)(top - 16) = w0;
    *(volatile uintptr_t *)(top - 8) = w1;
    return true;
}

/* A word written where MemorySanitizer never looks, read where the runtime
 * reads it in place rather than through a walk: a frame record a prologue
 * pushed (the unwinder's, the doors' and the parked fibres' records), this
 * runtime's stub's record (`hero_callback_entered_c`), and a jump buffer or
 * a context the C library saved (`sigjump_decode.c`). A plain read, and
 * under MemorySanitizer this file's unchecked one, so no other build's code
 * moves. Read in Linux arm64 before it (Debian clang 22.1.8, 2026-12-11):
 * of 940 runs, 470 cases of `run/` at `-O0` and `-O2`, the sanitizer
 * reported 107, and 91 of them at one of these words or a value read from
 * one. */
#if defined(HERO_STACK_MSAN)
#  define HERO_RECORD_WORD(r, i) hero_stack_word((uintptr_t)&(r)[i])
#else
#  define HERO_RECORD_WORD(r, i) ((r)[i])
#endif

/* The same read for the header's macros, which hold no code
 * (`HERO_FRAME_WORD`, `heroes_runtime.h`): defined where the header calls it,
 * under MemorySanitizer alone. */
#if defined(HERO_STACK_MSAN)
__attribute__((no_sanitize("address"))) HERO_STACK_WORD_UNCHECKED void *hero_frame_word_unchecked(const void *at) {
    return *(void *const volatile *)at;
}
#endif

/* The low addresses this platform will not map, so a fault in them is a
 * dereference of a null pointer plus an offset and never a wild address.
 *
 * **IT IS THE PLATFORM'S OWN FLOOR AND IT WAS ONE PAGE FOR AN HOUR** (defect
 * 045, panel 154's completeness critic). 4096 rested on *"a field's offset is
 * smaller than a page in every struct a header can lay out"*, which is a
 * premise about the world that `.claude/rules/module-shape.md` forbids a
 * narrowing to rest on, and three lines of header falsified it: `struct bignode
 * { char pad[1048576]; int64_t value; }` faults at offset 1 MiB and died at 139
 * in silence, at `-O0`. That seat then laid out 275 records from 21 headers of
 * this SDK and found exactly one over a page, `_opaque_pthread_t` at 8192
 * bytes — so the premise was false and the corpus that would have caught it
 * does not exist.
 *
 * **Darwin 64-bit: 4 GiB, measured on this Mac** with `otool -l`, which reports
 * `__PAGEZERO vmsize 0x100000000`. Nothing can be mapped there by construction,
 * so a fault anywhere below it is a dereference of something small, and the
 * message below prints the offset so a reader can tell a null plus a field from
 * a small wild pointer. Panel 104's wild store, eight kibibytes under the stack,
 * is far above this and still re-raises: the stack lives near the top of the
 * address space, which is why widening the floor does not undo the measurement
 * that rule cost.
 *
 * **Elsewhere: 64 KiB**, the smallest floor the other two platforms document —
 * Linux's `mmap_min_addr` defaults to 65536 and Windows reserves the low 64 KiB.
 * Neither was run from this Mac, and `.claude/rules/platforms.md` says a
 * platform fact is run on a platform or it is an inference, so this one is
 * marked as the inference it is: the number is safe because it is the SMALLER
 * claim, and what would replace it is each platform's floor read on that
 * platform.
 *
 * **THE WINDOWS HALF IS NO LONGER AN INFERENCE, 2026-09-16** (panel 156 R4,
 * the ffi-pragmatist, measured on the box): `GetSystemInfo()` reports
 * `lpMinimumApplicationAddress` = `0x10000` = 65536, which is this constant
 * exactly. The paragraph above asked for that measurement by name and it was
 * right. Widening past it is what that seat's condition refuses: one byte
 * higher and the guard starts claiming faults on memory a library legitimately
 * mapped.
 *
 * **AND IT LIVED WHERE WINDOWS COULD NOT SEE IT UNTIL THE SAME DAY.** This
 * block sat inside `#elif !defined(_WIN32)`, so the Windows arm could not have
 * used it even had it been written — which is half of why that platform had no
 * arm for a null READ at all and died at 139 in silence. It is hoisted above
 * the platform split, where a constant about the machine belongs.
 */
#if defined(__APPLE__) && defined(__LP64__)
#define HERO_NULL_WINDOW 0x100000000ULL
#else
#define HERO_NULL_WINDOW 65536ULL
#endif

/* WHAT A READ NEAR ZERO SAYS, and it is one string for both arms so they cannot
 * drift (defect 090, panel 177's ffi-pragmatist, 2026-09-24). The line used to
 * name ONE cause — *a handle or `ptr` holding `nullptr` reached C* — and it was
 * false under a program that had just printed `mine is null: false`: a C object
 * given back, cleansed to zero as OpenSSL cleanses, and read again through a
 * copy of its handle the program kept faults at the same small offset a null
 * handle would, since its fields now read as zero. Panel 173's rule for the
 * lease line binds here too: say what was seen — the offset and the frame —
 * and name the shapes that produce it, never the one that did. */
#define HERO_NULL_READ_TAIL \
    "  Two things put a null where C read it: a handle or `ptr` holding `nullptr` handed to a\n" \
    "  C function that reads through it; or a C object already given back, read again through\n" \
    "  a copy of its handle the program kept, since a freed object's fields read as zero. This\n" \
    "  runtime raised neither.\n"

/* AND WHAT A WRITE NEAR ZERO SAYS (defect 3194, 2026-12-08): the line said
 * *read through* whatever the access was, and a door writing a field of a
 * struct it was handed as null was told a read it never made, panel 173's
 * rule broken in one word. Where the platform tells a write from a read
 * (`hero_null_access` below) each is said as it was; where it does not, the
 * access is said to be a use, which is true of both. */
#define HERO_NULL_WRITE_TAIL \
    "  Two things put a null where C wrote through it: a handle or `ptr` holding `nullptr`\n" \
    "  handed to a C function that writes through it; or a C object already given back,\n" \
    "  written again through a copy of its handle the program kept, since a freed object's\n" \
    "  fields read as zero. This runtime raised neither.\n"
#define HERO_NULL_USE_TAIL \
    "  Two things put a null where C used it: a handle or `ptr` holding `nullptr` handed to a\n" \
    "  C function that reads or writes through it; or a C object already given back, used\n" \
    "  again through a copy of its handle the program kept, since a freed object's fields read\n" \
    "  as zero. This runtime raised neither.\n"
enum { HERO_NULL_READ, HERO_NULL_WRITE, HERO_NULL_USED };

/* WHAT A FAULT NO ARM NAMES SAYS (defect 3180, 2026-12-08). The examples are
 * the shapes measured that day on this Mac, each a C door of the program's own
 * that died with both streams empty before this sentence: a write into a
 * `const` object through a cast and into a string literal (SIGBUS, 138), into
 * the program's code (SIGBUS, 138), and a read and a write through an address
 * nothing maps (SIGSEGV, 139). Darwin tells a write the mapping refuses as
 * SIGBUS, where Linux is documented to tell it as SIGSEGV and Windows as an
 * access violation (both unrun for this repair), and Darwin's `si_code` read 1
 * (`BUS_ADRALN`) for the write into a constant and 2 (`SEGV_ACCERR`) for an
 * address nothing maps, so neither code is a witness of why and neither is
 * said: the line names the signal and the address, and names the shapes that
 * reach it by example, panel 173's rule for the lease line. One string for
 * both platforms' arms, above the split. */
#define HERO_REFUSED_TAIL \
    "  C makes such an access when it writes into a constant or into the program's code, or\n" \
    "  reads or writes through a wild pointer; `--sanitize` names the C line that made it.\n"

/* WHAT A SIGNAL NO ACCESS RAISED SAYS, AND ONE THE SYSTEM CANNOT PLACE (defect
 * 3187, 2026-12-08): no address, since a sent signal's is none, and the
 * senders by name. The second is Darwin's signal from another process over a
 * leftover state (`hero_stack_raised`). AND ONE THE KERNEL SENT (defect 3295,
 * 2026-12-14): Linux's `SI_KERNEL` names the kernel itself as the sender, so
 * it is told as the kernel's, with the causes known to send it, where until
 * then it was told as an access or a process, neither of which sends it. */
#define HERO_SENT_TAIL \
    "  A process sent it, with `kill`, `raise`, `pthread_kill` or `sigqueue`, and no access to\n" \
    "  memory made it.\n"
#define HERO_UNTOLD_TAIL \
    "  This system gives no address an access was refused at, so the runtime cannot say whether\n" \
    "  an access made it or a process sent it; `--sanitize` names the C line of an access.\n"
#define HERO_KERNEL_TAIL \
    "  The kernel sends it, with no address, when it cannot write a signal's frame on the stack\n" \
    "  that signal's handler runs on, as when handlers nested one inside another ran that stack\n" \
    "  to its end, which a handler installed without `SA_NODEFER`, the signals it can meet in its\n" \
    "  `sa_mask`, cannot do; and on x86-64 for an address the processor refuses to form.\n"

/* What a report of an access refused adds where a `.lease()` is live as the
 * process dies, and nothing where none is: `parts/os.c`'s, defined below
 * beside the words it shares with that file's own reports (defect 3408). */
static void hero_lease_say_live(void);

/* WHAT A CALL TO ADDRESS ZERO SAYS, one string for every arm that tells it,
 * POSIX's, Windows' and Windows' under the sanitizer (defect 2578). */
#define HERO_NULL_CALL_SAID \
    "panic: a null function pointer was called \xe2\x80\x94 a call went through a function pointer that held none, such as a `ptr` holding `nullptr` handed to C as a callback, or an `extern` function its header declares as a pointer, called while the pointer held none\n"

/* A DEAD C HANDLE USED INSIDE C, and the region that makes it a fault (panel
 * 177's item 1; the landing's skeptic, probe `a2d`, 2026-09-25). A call that
 * ends a handle's life leaves `hero_handle_dead()` in the place its argument
 * was read from, and every crossing into C refuses that value before C runs.
 * One route skips the check on purpose: an `@` cell marked `acquires`,
 * `borrows` or `retains` is one C only WRITES (`emit/handle_before.hero`'s
 * `reads_cell`), so a C function bound that way that READS the cell gets the
 * dead value. It points at HERO_DEAD_SPAN bytes this runtime maps with no
 * access, the null window's own size, so a field read or written through it
 * at any offset under 64 KiB faults, and the handlers name it. Measured before
 * this arm: exit 138 with both streams empty on this Mac.
 *
 * The page's address is read by the handler, so it is declared here, above
 * both platform arms; `parts/alloc.c` holds the definition and maps it. An
 * `_Atomic` pointer is lock-free on the three platforms, which is what makes
 * the load safe inside a signal handler (C11 7.14.1.1). */
#define HERO_DEAD_SPAN 65536ULL
static _Atomic(void *) hero_handle_dead_page;
#define HERO_DEAD_USE_TAIL \
    "  A call marked `consumes` or `transfers` ended its life and emptied the place it was read\n" \
    "  from, and C read that place: an `@` cell marked `acquires`, `borrows` or `retains` is one\n" \
    "  C only writes, so a C function that reads it is bound wrongly, and wants its parameter\n" \
    "  without `@`.\n"

/* Unused under `--sanitize`, where ASan's handler replaces this file's and
 * reports the fault itself, hence the attribute. */
__attribute__((unused)) static int hero_handle_dead_at(uintptr_t addr, uintptr_t *offset) {
    uintptr_t dead = (uintptr_t)atomic_load_explicit(&hero_handle_dead_page, memory_order_acquire);
    if (dead == 0 || addr < dead || addr - dead >= HERO_DEAD_SPAN) return 0;
    *offset = addr - dead;
    return 1;
}

/* THE THIRD WITNESS: A GUARD PAGE OF A BUFFER LENT TO C (panel 196's R4;
 * defect 396). `@md: [u8] counted_by 32 lent` hands C a buffer that ends where
 * a page with no access begins, so C reaching past the extent its declaration
 * states faults there, and both handlers below ask `parts/lend.c`, which owns
 * the calling thread's regions, whether the address is on one of those pages,
 * or, since defect 451, in a region given back and sealed (`inside`).
 * The address alone is the witness and it cannot be confused with the two
 * above: the page is a mapping of its own, which no stack, no null window and
 * no dead region shares. Declared here because `lend.c` comes later in this
 * one translation unit, after the array it copies. */
typedef struct HeroLendFault {
    const char *callee;
    const char *param;
    int64_t extent;
    int returned;
    int inside;
    int local;
    const char *owner;
    const char *name;
} HeroLendFault;
static int hero_lend_fault_at(uintptr_t addr, HeroLendFault *out);
static void hero_lend_tell(const HeroLendFault *f, void (*say)(const char *));

/* An address as `0x…` and a terminating NUL, into `buf`, with no call at all:
 * a signal handler may not call `snprintf`, and neither may a vectored
 * exception handler running on the faulting thread. The offset is in both
 * handlers' messages because the null window is the platform's own floor and
 * not one page, so a reader has to be able to tell a null plus a field offset
 * from a small wild pointer, and the number is the only thing that says which
 * (defect 045).
 *
 * **ONE WRITER FOR BOTH PLATFORMS, above the split** (defect 115). The digits
 * were written twice, once per arm, and the Windows arm's dead-handle line had
 * no copy at all: it said `a dead C handle was used inside C` where the POSIX
 * arm says `…, at offset 0x0`, and `run/`'s golden for it was red on the box
 * alone. Three callers on two platforms now share the one loop, so the digits
 * cannot drift between them. Unused under the sanitizer, where neither
 * handler is compiled. */
#define HERO_HEX_BUF (2 + 16 + 1)
__attribute__((unused)) static void hero_stack_hex(uintptr_t v, char buf[HERO_HEX_BUF]) {
    const char *digits = "0123456789abcdef";
    int at = 0;
    buf[at++] = '0';
    buf[at++] = 'x';
    int started = 0;
    for (int shift = (int)(sizeof v * 8) - 4; shift >= 0; shift -= 4) {
        unsigned nibble = (unsigned)((v >> shift) & 0xf);
        if (nibble != 0 || started || shift == 0) {
            buf[at++] = digits[nibble];
            started = 1;
        }
    }
    buf[at] = '\0';
}

/* ONE THREAD TELLS A DEATH, FOR BOTH PLATFORMS, above the split (defect 2287,
 * 2026-11-07). Every arm of the guard's handler writes its line in pieces, a
 * `write(2)` after a `write(2)`, and a fault takes one thread at a time, so
 * four threads that ran out of their stacks at once wrote their pieces into
 * one another: `panic: stack exhausted in panic: stack exhausted in
 * four.downfour.down`, measured on this Mac, and as many lines as had started
 * before the first `abort` ended the process, one to three of four in twelve
 * runs. Four threads reading through null at once ran together the same way.
 * So the first thread to tell takes this flag and tells, and every later one
 * waits where it stands for the process to end, which the first one's `abort`
 * brings: a death is told once, whole, whichever thread wins. `parts/frame.c`
 * tells a room that ran out through the same flag (panel 233's route told it
 * this way from the start, with a flag of its own), so a stack and a room run
 * out on two threads at once are one death too.
 *
 * What a signal handler may touch: C11 allows a lock-free atomic object
 * (7.14.1.1p5), which the assertion holds the platform to, and `pause` is on
 * POSIX's async-signal-safe list; Windows' handler is a vectored one, ordinary
 * code on the faulting thread, where `Sleep` may run. A thread that faults
 * again while it tells, inside its own frame walk say, is not made to wait for
 * itself, which would hang the process: it goes on and ends it, as before. */
_Static_assert(ATOMIC_INT_LOCK_FREE == 2, "the told flag is read in a signal handler, which C11 allows only of a lock-free atomic object");
static _Atomic int hero_stack_told = 0;
static HERO_THREAD_LOCAL(_Atomic int, hero_stack_telling);

/* WHETHER THE STOP IS A FAULT'S, TOLD FROM WINDOWS' VECTORED HANDLER: such a stop
 * walks no call (`parts/calls.c`), as on POSIX, where the handler runs on the
 * thread's alternate stack and the walk reads nothing outside the thread's
 * own. The handler runs on the faulting stack itself, which after
 * `EXCEPTION_STACK_OVERFLOW` holds only the room `SetThreadStackGuarantee`
 * left, so no walk is begun there; and the same program then says the same
 * lines on the three platforms. Set once, before the handler's `hero_abort`. */
__attribute__((unused)) static _Atomic int hero_stack_handler_stop = 0;

#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif

static void hero_stack_tell_first(void) {
    if (atomic_load(&hero_stack_telling)) return;
    atomic_store(&hero_stack_telling, 1);
    if (atomic_exchange(&hero_stack_told, 1) != 0) {
#if defined(_WIN32)
        for (;;) Sleep(INFINITE);
#else
        for (;;) pause();
#endif
    }
}

/* THE NAMES AND THE WRITER EVERY PLATFORM SHARES: the walk of an abort's
 * calls (`parts/calls.c`) spells a frame by them on Windows as on POSIX
 * (panel 253's R5), and the guard's handler below writes by them. */
#include <string.h>

/* `write(2)` and nothing else: inside a signal handler, `fprintf` is not ours
 * to call (the faulting thread may hold stdout's lock). Each piece is written
 * by `hero_stderr_put` (`parts/panic.c`), which waits for stderr's descriptor
 * only as long as it takes something, so a full pipe nobody reads never holds
 * this report back (defect 2606). */
static void hero_stack_say(const char *s) { hero_stderr_put(s, strlen(s)); }

static int hero_stack_is_heroes(const char *sym) {
    if (sym == NULL) return 0;
    if (sym[0] == '_') sym++; /* Mach-O's leading underscore */
    return sym[0] == 'h' && sym[1] == '_';
}

/* `n` bytes of `s`, by `write(2)` alone, as `hero_stack_say` writes. */
static void hero_stack_say_n(const char *s, size_t n) { hero_stderr_put(s, n); }

/* THE PROGRAM'S OWN SPELLINGS (panel 230's R1, kind 3; the critic's finding 12).
 * The walk finds a C symbol, `h_<component>_<name>`, whose component is the
 * module's name made a C identifier, so a stack exhausted in `thread_deep` read
 * `threaddeep.down` beside an index abort that read `thread_deep.worker`. The
 * program's `main` hands this runtime the spellings that differ, rows of
 * `<key>\t<spelling>\n`, a symbol whole (a test's, `test "<title>"`) or a
 * module's component, before any thread can exist and before any fault can be
 * taken, and they are only read afterwards. Read in a handler, by bytes alone.
 * NULL, a program a compiler before this one wrote, spells as before. */
static const char *hero_stack_spellings = NULL;

void hero_stack_spell(const char *text) { hero_stack_spellings = text; }

/* The spelling of the `n` bytes at `key`, its length in `*len`, or NULL. */
static const char *hero_stack_spelled(const char *key, size_t n, size_t *len) {
    const char *row = hero_stack_spellings;
    if (row == NULL) return NULL;
    while (*row != '\0') {
        const char *tab = row;
        while (*tab != '\0' && *tab != '\t' && *tab != '\n') tab++;
        const char *end = tab;
        while (*end != '\0' && *end != '\n') end++;
        if (*tab == '\t' && (size_t)(tab - row) == n && memcmp(row, key, n) == 0) {
            *len = (size_t)(end - tab - 1);
            return tab + 1;
        }
        row = *end == '\n' ? end + 1 : end;
    }
    return NULL;
}

/* WHETHER `s` IS LED BY THE COMPILER'S OWN MARKER, `0` alone, the one lead no
 * author's name and no module's component takes. Read at two places of a C
 * name: right after `h_`, where `emit/ctype.hero`'s `SYNTHETIC` leads every
 * name the emitter invents outside the program's modules, a callback's thunk
 * `h_0cb_<module>_<name>` (`emit/callback_thunk.hero`) among them; and right
 * after `h_<module>_`, where `emit/mangle.hero`'s `INVENTED` leads a name the
 * compiler invents inside a module's namespace (defect 2234). **Not any
 * digit**: `1` leads a package's module (`module/names.hero`'s
 * `component_of`, panel 235's R17), so a package `slots`' function `read_via`
 * is `h_1slotsslot_read_via`, which a test of any digit read as a thunk's
 * marker and told `read.via`, a function that exists nowhere, and the walk of
 * an abort as glue (defect 3244). Every speller of a C name in this runtime
 * asks here, and `compiler/cli/abort_calls.hero` asks the two constants. */
static inline int hero_stack_marked(const char *s) { return s[0] == '0'; }

/* `h_<module>_<name>[_<hash>]` → `<module>.<name>[_<hash>]`. The mangler
 * sanitises the module to [A-Za-z0-9], so the first `_` after `h_` ends it
 * (CLAUDE.md §7), and the program's spelling of either half is asked first. A
 * symbol that is not a Heroes function is written as it is. */
__attribute__((unused)) static void hero_stack_say_heroes_name(const char *sym) {
    if (sym[0] == '_') sym++;
    size_t whole = 0;
    const char *spelled = hero_stack_spelled(sym, strlen(sym), &whole);
    if (spelled != NULL) {
        hero_stack_say_n(spelled, whole);
        return;
    }
    if (sym[0] == 'h' && sym[1] == '_' && sym[2] != '\0') {
        const char *rest = sym + 2;
        /* A component led by `0` is the compiler's own marker, which no
         * source file's component is (`hero_stack_marked`): a callback's thunk
         * is `h_0cb_<module>_<name>` (`emit/callback_thunk.hero`), and at
         * `-O2` the function it calls is inlined into it, so the frame that
         * runs out is the thunk's. The marker is told without, as `-O0` tells
         * the function itself (defect 2277). A component led by `1` is a
         * package's module, kept (defect 3244). */
        if (hero_stack_marked(rest)) {
            const char *marker = strchr(rest, '_');
            if (marker != NULL && marker[1] != '\0') rest = marker + 1;
        }
        const char *us = strchr(rest, '_');
        if (us != NULL && us[1] != '\0') {
            size_t n = (size_t)(us - rest);
            size_t len = 0;
            const char *module = hero_stack_spelled(rest, n, &len);
            if (module != NULL) {
                hero_stack_say_n(module, len);
            } else {
                hero_stack_say_n(rest, n);
            }
            hero_stack_say(".");
            /* A name the compiler invented beside a type, a test or an
             * instance begins with `0` after the module (defect 2234), which
             * no author's name does: told without it, as the source spells
             * what it belongs to. */
            const char *named = us + 1;
            if (hero_stack_marked(named) && named[1] != '\0') named++;
            hero_stack_say(named);
            return;
        }
    }
    hero_stack_say(sym);
}

/* THE HELPERS, compiled on every POSIX build, under the sanitizer too (panel
 * 175). `parts/os.c`'s crash handler writes with them and asks them which Heroes
 * frame it is under, and since panel 175 that handler stays in a `--sanitize`
 * build, silenced only once the sanitizer has spoken. Under the sanitizer the
 * guard below yields and never measures the bounds, so `lo` and `hi` stay zero
 * and `hero_stack_blame`'s walk stops at its first check: it can name the pc's
 * own frame or the link register's, and never reads a frame it cannot bound. */
#if !defined(_WIN32)

#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <dlfcn.h>
#include <sys/mman.h>
#include <errno.h>
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <sys/ucontext.h>
#else
#include <ucontext.h>
#endif
#if defined(__linux__)
#include <sys/syscall.h>
#include <sys/uio.h>
#endif

/* THE CALLING THREAD'S stack: `lo` is its lowest address, and the guard region
 * sits just below. These were the MAIN thread's until M-thread-stacks, measured
 * once at startup, and that single fact is the defect this milestone repairs.
 * `in_guard` below compared a fault on a worker thread against a range
 * belonging to a different thread, so it said no and the fault was passed on:
 * measured 2026-09-06 on this Mac, the same recursion is `panic: stack
 * exhausted in main.down` at exit 134 on the main thread and exit 132 with an
 * empty stderr on a spawned one.
 *
 * C11 7.5 gives every thread its own zeroed copy, and zero is the honest answer
 * for a thread nobody has measured: `in_guard` is then false — `0 -
 * HERO_STACK_WINDOW` wraps to a huge address no fault is above — so an
 * unclaimed thread's fault takes exactly the route it took before this file
 * existed, which is what a guard that cannot see the stack should do. */
static HERO_THREAD_LOCAL(uintptr_t, hero_stack_lo);
static HERO_THREAD_LOCAL(uintptr_t, hero_stack_hi);

/* THE BOUNDS THE ABORT'S WALK READS UNDER THE SANITIZER (panel 253's R5,
 * `parts/calls.c`). There the guard yields and `lo` and `hi` above stay zero,
 * as `parts/os.c`'s crash handler is written to expect, so the walk of an
 * abort's calls has bounds of its own, measured by the sanitizer's
 * `hero_stack_guard_enter` below on the same two doors; elsewhere it reads the
 * guard's. */
#if defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
static HERO_THREAD_LOCAL(uintptr_t, hero_stack_walk_lo);
static HERO_THREAD_LOCAL(uintptr_t, hero_stack_walk_hi);
#endif

/* The calling thread's stack is `hero_stack_measure`'s, in
 * `parts/stack_measure.c` above, the one answer this guard, sigguard.c's
 * record of the thread and spawn.c's floor share (defect 3357). */

/* How far below `lo` a fault still counts as exhaustion, beside a second
 * witness. Until defect 2253 this said *clang emits no stack probes on Darwin,
 * so a frame larger than the guard page can land past it*, against this file's
 * own head and handler: Darwin's prologue calls `___chkstk_darwin` for a frame
 * larger than a page, which lldb read in a Heroes function's prologue that day.
 * Code compiled with probes touches the guard within a page of `lo`, Darwin's
 * always and Linux's since a Linux target compiles with
 * `-fstack-clash-protection` (defect 2253). What still moves `sp` past the
 * guard page whole is code compiled with no probes, a C library built without
 * them on Linux, whose first touch lands as far below `lo` as its frame is
 * deep: within the window it is still read as the stack running out, and past
 * it, or inside another mapping, nothing here can see it. */
#define HERO_STACK_WINDOW ((uintptr_t)1 << 20)

/* WHERE THE STACK A FAULT STOPPED ON BEGINS, ASKED OF THE SYSTEM (defect 3327,
 * 2026-12-25). A stack that ran out has its pointer in the memory of no access
 * below it, and nothing in the pointer says whose memory that is: C maps a
 * coroutine's stack where the system puts it, which is often a page of no
 * access under a stack this runtime knows. Until this day the guard took any
 * known stack whose lowest address lay within the window above the pointer, so
 * a coroutine of C's that ran out 580 KiB under the stack `main.inner` stood
 * on was told `stack exhausted in main.inner`, 5 runs of 5 at `-O0` and `-O2`
 * on Linux x86-64 and arm64 (`run/fixedbugs-3327-*`): the walk of its frames
 * left the stack that had run out by the record its first frame kept of who
 * switched to it. What does say whose it is: the first byte that can be read
 * at or above the pointer is the lowest byte of the stack that ran out,
 * whether or not a range of this runtime's names it.
 *
 * So a word is asked of the kernel, which answers without a fault: on Linux
 * `process_vm_readv` of this process, on Darwin `mach_vm_read_overwrite` of
 * this task, as `parts/sigjump_record.c` and `parts/rebind_record.c` read a
 * word inside a signal. Where a sandbox refuses the first, `rt_sigprocmask`
 * with a `how` that exists nowhere, which copies the mask in (EFAULT where it
 * cannot be read) and refuses the `how` after (EINVAL), the thread's own mask
 * untouched; by its number, since the C library's function reads the mask
 * itself, and never first, since the x86-64 emulator this Mac runs Linux
 * images under does too and died of it (this day). None takes a lock or
 * allocates, and `errno` is kept. A page at a time: what can be read is a
 * page's. */
static int hero_stack_readable(uintptr_t at) {
    int can = 0;
    int was = errno;
    at &= ~(uintptr_t)7;
#if defined(__APPLE__)
    uintptr_t word = 0;
    mach_vm_size_t got = 0;
    can = mach_vm_read_overwrite(mach_task_self(), (mach_vm_address_t)at, sizeof word,
                                 (mach_vm_address_t)(uintptr_t)&word, &got) == KERN_SUCCESS &&
          got == sizeof word;
#elif defined(__linux__)
    uintptr_t word = 0;
    struct iovec mine = {&word, sizeof word};
    struct iovec there = {(void *)at, sizeof word};
    can = process_vm_readv(getpid(), &mine, 1, &there, 1, 0) == (ssize_t)sizeof word;
    if (!can && errno != EFAULT) can = syscall(SYS_rt_sigprocmask, -1, at, NULL, (size_t)8) == -1 && errno == EINVAL;
#endif
    errno = was;
    return can;
}

static uintptr_t hero_stack_page(void) {
    int64_t page = hero_memory_page();
    return page > 0 ? (uintptr_t)page : 4096;
}

/* The first byte that can be read at or above `at`, no further up than
 * `reach`; 0 where there is none. */
static uintptr_t hero_stack_stands(uintptr_t at, uintptr_t reach) {
    if (hero_stack_readable(at)) return at;
    uintptr_t page = hero_stack_page();
    for (uintptr_t p = (at & ~(page - 1)) + page; p > at && p - at <= reach; p += page) {
        if (hero_stack_readable(p)) return p;
    }
    return 0;
}

/* The furthest a stack is looked for above a pointer that stands in no memory,
 * and the furthest a stack is taken to have run past its lowest byte through
 * memory that can be read (defect 2870's shape): 1 GiB, 262,144 questions of
 * a 4 KiB page. */
#define HERO_STACK_REACH ((uintptr_t)1 << 30)


/* The faulting pc, fp and sp from the interrupted context — with
 * `hero_stack_regfile` below them, the only lines in this file that know a
 * register file. An unknown architecture answers zeros, which fails the second
 * witness and re-raises the fault as before. */
/* THE LINK REGISTER IS THE FOURTH REGISTER AND ON AArch64 IT IS THE ONLY ONE
 * THAT KNOWS (panel 156 R2, 2026-09-16). On AArch64 a LEAF function saves no
 * frame record: the fixture's `node_value` compiles to `sub sp / str / ldr /
 * ldr x0,[x8]` with no `stp x29, x30`, so at the fault x29 still points at its
 * CALLER's frame and the chain walk below asks "who called `h_main_main`"
 * instead of "who is `h_main_main`". x86-64's `call` pushes a return address
 * unconditionally, so the identical walk lands one frame lower and finds it —
 * which is why Linux x86-64 answered correctly and this Mac did not, and why
 * Linux arm64 would have failed the same way. The datum that closes it is x30,
 * live at the fault and nowhere on the stack.
 *
 * Zero on Linux x86-64's arm and on the fallback, where the chain walk
 * already has what it needs and a stale register would be a second answer. */
static void hero_stack_regs(void *ctx, uintptr_t *pc, uintptr_t *fp, uintptr_t *sp, uintptr_t *lr) {
    ucontext_t *uc = (ucontext_t *)ctx;
#if defined(__APPLE__) && defined(__aarch64__)
    *pc = (uintptr_t)uc->uc_mcontext->__ss.__pc;
    *fp = (uintptr_t)uc->uc_mcontext->__ss.__fp;
    *sp = (uintptr_t)uc->uc_mcontext->__ss.__sp;
    *lr = (uintptr_t)uc->uc_mcontext->__ss.__lr;
#elif defined(__linux__) && defined(__x86_64__)
    *pc = (uintptr_t)uc->uc_mcontext.gregs[REG_RIP];
    *fp = (uintptr_t)uc->uc_mcontext.gregs[REG_RBP];
    *sp = (uintptr_t)uc->uc_mcontext.gregs[REG_RSP];
    *lr = 0;
#elif defined(__linux__) && defined(__aarch64__)
    *pc = (uintptr_t)uc->uc_mcontext.pc;
    *fp = (uintptr_t)uc->uc_mcontext.regs[29];
    *sp = (uintptr_t)uc->uc_mcontext.sp;
    *lr = (uintptr_t)uc->uc_mcontext.regs[30];
#else
    (void)uc;
    *pc = 0;
    *fp = 0;
    *sp = 0;
    *lr = 0;
#endif
}

/* THE INTERRUPTED THREAD'S INTEGER REGISTER FILE, WHOLE (defect 2558): the
 * record the kernel resumes the thread from, which is where a handler that
 * recovers a fault writes its recovery. Go's turns a nil dereference into a
 * call of `runtime.sigpanic` by moving the pc and the stack; a handler that
 * skips the faulting access moves the pc; one that repairs the pointer moves
 * the register the access read it from. So every general register, the stack
 * pointer, the pc and the flags are kept, and an edit to any of them is seen
 * by comparing two copies. 0 where this platform's record is not known here,
 * and the guard below then cannot tell a recovery and claims the fault, as it
 * did before. Unused by the guard under the sanitizer, where the guard is not
 * compiled; `parts/os.c`'s lease handler, which stays there, reads it the same
 * way for a trap a library recovers (defect 2571). */
typedef struct HeroStackRegfile {
#if defined(__APPLE__) && defined(__aarch64__)
    __typeof__(((ucontext_t *)0)->uc_mcontext->__ss) ss;
#elif defined(__linux__) && defined(__aarch64__)
    __typeof__(((ucontext_t *)0)->uc_mcontext.regs) regs;
    __typeof__(((ucontext_t *)0)->uc_mcontext.sp) sp;
    __typeof__(((ucontext_t *)0)->uc_mcontext.pc) pc;
    __typeof__(((ucontext_t *)0)->uc_mcontext.pstate) pstate;
#elif defined(__linux__) && defined(__x86_64__)
    gregset_t gregs;
#else
    char unknown;
#endif
} HeroStackRegfile;

__attribute__((unused)) static int hero_stack_regfile(void *ctx, HeroStackRegfile *out) {
    ucontext_t *uc = (ucontext_t *)ctx;
    /* Zeroed first, so two copies compare by their registers and never by
     * whatever bytes padding held (memset, memcpy and memcmp are
     * async-signal-safe since POSIX.1-2016). */
    memset(out, 0, sizeof *out);
#if defined(__APPLE__) && defined(__aarch64__)
    memcpy(&out->ss, &uc->uc_mcontext->__ss, sizeof out->ss);
    return 1;
#elif defined(__linux__) && defined(__aarch64__)
    memcpy(out->regs, uc->uc_mcontext.regs, sizeof out->regs);
    out->sp = uc->uc_mcontext.sp;
    out->pc = uc->uc_mcontext.pc;
    out->pstate = uc->uc_mcontext.pstate;
    return 1;
#elif defined(__linux__) && defined(__x86_64__)
    memcpy(out->gregs, uc->uc_mcontext.gregs, sizeof out->gregs);
    return 1;
#else
    (void)uc;
    return 0;
#endif
}

/* Whether a handler that returned edited it. The second copy lies in a frame of
 * this function's own, gone while that handler runs: on an alternate stack of
 * C's it runs with what the frames above it leave (defect 3508). */
__attribute__((unused, noinline)) static int hero_stack_regfile_edited(void *ctx, const HeroStackRegfile *before) {
    HeroStackRegfile after;
    hero_stack_regfile(ctx, &after);
    return memcmp(before, &after, sizeof after) != 0;
}

/* THE NAME OF THE FUNCTION WHOSE BYTES HOLD `addr`, or NULL: every name this
 * file and its neighbours tell is asked here (defect 2371, 2026-11-09). On
 * Linux the executable's own symbol table (`parts/symbols.c`), because
 * glibc's `dladdr` reads only the exported symbols and the compiler writes a
 * generic function's instance and the per-type functions `static`, so a frame
 * of `make_one<Held>` was told as `main`, the exported function under it, and
 * a generic recursion with no name at all. Darwin's `dladdr` reads the whole
 * symbol table, the local symbols too, and is asked alone.
 *
 * **AND ON LINUX NEVER `dladdr`** (defect 2622, 2026-11-20). It was asked
 * after the table, for what lies outside the executable, and it waits on the
 * loader's lock, which a thread inside `dlopen` holds: a null read inside
 * libc while another thread's `dlopen` waited in its library's constructor
 * was killed at a 20 s timeout, exit 137, with nothing said, where alone the
 * same fault said its report and ended at 134 (lane-stack's probe in Linux
 * arm64, glibc 2.41). Every name asked here is asked inside a signal handler
 * or on the way to an abort, so a name the executable does not hold is not
 * told on Linux: a C library's function the pc stands in, which the report
 * passes over for the Heroes frame above it (`hero_stack_blame`), and a
 * thread whose body a shared library holds, said without its name
 * (`parts/spawn.c`). Darwin's `dladdr` answered at once while another thread
 * held its loader, inside a constructor (panel 253's probe) and inside the
 * read of a file (`tests/golden/run/fixedbugs-2622-the-loader-held.h`), and
 * stays. */
static const char *hero_stack_symbol(uintptr_t addr) {
#if defined(__linux__)
    return hero_own_symbol(addr);
#else
    Dl_info info;
    if (dladdr((void *)addr, &info) == 0) return NULL;
    return info.dli_sname;
#endif
}

/* THE CEILING ON A WALK UP THE STACK, a guard and never the bound (defect
 * 3322, 2026-12-17). What ends a walk is the stack itself: each frame it
 * steps to lies strictly above the last, on a word, inside `[lo, hi)`, so it
 * ends within that span's words whatever the stack holds. Until defect 3322 the walk up the frame records also gave up
 * after 64 of them, so a recursion of C keeping its records 100 deep under a
 * Heroes call was told in the C function's name, `stack exhausted in
 * heroes_c` where `main.down` ran out, on this Mac and both Linux containers.
 * The ceiling is there for what no check of a step can see, a stack's bounds
 * measured wider than the stack, and it stands where no recursion that fits
 * in a stack reaches it: a frame takes one word at the least (x86-64's return
 * address), so 2^24 frames take 128 MiB, sixteen times the 8 MiB the main
 * thread is given (`ulimit -s`, 8192 in the CI's Linux image and both
 * containers, 8176 on this Mac, read 2026-12-17), whose size every thread the
 * runtime spawns takes too (`parts/spawn.c`). */
#define HERO_STACK_WALK_CEILING ((uintptr_t)1 << 24)

/* THE NAMES ONE WALK HAS ASKED, by the address asked (defect 3322). A walk up a
 * recursion asks the same few return addresses again and again, and each
 * answer is a scan of the executable's symbols on Linux (`parts/symbols.c`)
 * and `dladdr`'s search on Darwin, so a walk up half a million frames would
 * pay half a million of them. An answer depends on the address alone, so it is
 * kept under the address, whole, in the slot its low bits choose; an address
 * that finds another in its slot is asked again. It lives on the handler's
 * stack, 32 slots, 512 bytes, and is zeroed before the walk: the address 0 is
 * no function's, which is what its zeroed slot says. */
#define HERO_STACK_ASKED 32

typedef struct {
    uintptr_t at[HERO_STACK_ASKED];
    const char *name[HERO_STACK_ASKED];
} HeroStackAsked;

static const char *hero_stack_symbol_asked(HeroStackAsked *asked, uintptr_t addr) {
    size_t k = (size_t)((addr ^ (addr >> 5)) & (HERO_STACK_ASKED - 1));
    if (asked->at[k] != addr) {
        asked->name[k] = hero_stack_symbol(addr);
        asked->at[k] = addr;
    }
    return asked->name[k];
}

/* A WORD OF THE STACK A STEP OUT OF C READS (defect 3321), into `*out`: only
 * where it lies whole in `[lo, hi)` and is aligned, as every frame record the
 * walks below read is. A stack nobody measured, `hi` zero, reads nothing. */
__attribute__((unused)) static int hero_stack_c_word(uintptr_t at, uintptr_t lo, uintptr_t hi, uintptr_t *out) {
    if ((at & 7) != 0 || hi < 8 || at < lo || at > hi - 8) return 0;
    *out = hero_stack_word(at);
    return 1;
}

/* A return address AArch64's pointer authentication signed, its signature
 * taken off by `xpaclri` (`hint #7`), which a core without the extension runs
 * as a no-op on an address that was never signed; elsewhere the address. */
__attribute__((unused)) static uintptr_t hero_stack_unsigned(uintptr_t ra) {
#if defined(__aarch64__)
    register uintptr_t x30 __asm__("x30") = ra;
    __asm__("hint #7" : "+r"(x30));
    return x30;
#else
    return ra;
#endif
}

#if defined(HERO_CFI)
/* ONE FRAME OF C STEPPED OUT OF, BY THE EXECUTABLE'S OWN TABLE (defect 3321,
 * `parts/cfi.c`): from the frame `*row` describes, with its stack pointer
 * `*sp`, its frame register `*fp` and, on AArch64, its link register `*lr`,
 * to its caller's: `*pc` becomes the return address, `*sp` the canonical
 * frame address, `*fp` what the caller's frame register held, 0 where the row
 * cannot say. Every word read is `hero_stack_c_word`'s. The caller's stack
 * pointer lies strictly above this frame's, on a word, inside the stack, so a
 * row that does not describe this stack climbs nothing and a climb ends
 * within the stack's words (defect 3321's review); the one frame
 * whose caller's stack pointer may be its own is the `first`, the frame the
 * fault stopped, where its return address is still the link register's: a
 * function stopped before it moved `sp`, at its first instruction or a leaf
 * that never does. The link register answers a return address only where the
 * row keeps it there and only for that frame: a caller saved its own before
 * its call. 1 where it stepped. */
static int hero_stack_c_step(const HeroCfiRow *row, uintptr_t *pc, uintptr_t *sp, uintptr_t *fp, uintptr_t *lr,
                             int first, uintptr_t lo, uintptr_t hi) {
    uintptr_t base = row->cfa_reg == HERO_CFI_SP ? *sp : *fp;
    uintptr_t cfa = base + (uintptr_t)row->cfa_off;
    if (base == 0 || (cfa & 7) != 0 || cfa > hi) return 0;
    if (cfa < *sp || (cfa == *sp && !(first && row->ra.how == HERO_CFI_SAME))) return 0;
    uintptr_t ra = 0;
    if (row->ra.how == HERO_CFI_AT) {
        if (!hero_stack_c_word(cfa + (uintptr_t)row->ra.off, lo, hi, &ra)) return 0;
    } else if (row->ra.how == HERO_CFI_SAME && *lr != 0) {
        ra = *lr;
    } else {
        return 0;
    }
    if (row->ra_signed) ra = hero_stack_unsigned(ra);
    if (ra == 0) return 0;
    uintptr_t up = *fp;
    if (row->fp.how == HERO_CFI_AT) {
        if (!hero_stack_c_word(cfa + (uintptr_t)row->fp.off, lo, hi, &up)) return 0;
    } else if (row->fp.how == HERO_CFI_IS) {
        up = cfa + (uintptr_t)row->fp.off;
    } else if (row->fp.how != HERO_CFI_SAME) {
        up = 0;
    }
    *pc = ra;
    *sp = cfa;
    *fp = up;
    *lr = 0;
    return 1;
}

/* A SIGNAL'S DELIVERY, WHICH NO ROW A STEP FOLLOWS DESCRIBES (defect 3452): a
 * handler returns into the C library's or the kernel's few instructions that
 * ask for `rt_sigreturn`, and what the signal interrupted stands in the
 * context the kernel kept above the handler's frames. Those instructions are
 * known by their bytes, as GCC's unwinder and debuggers know them, read only
 * where the kernel says they can be: a return address that leads to them makes
 * that call with the stack pointer the handler was entered with, so the
 * context is where it must be, at that pointer on x86-64 and past the
 * `siginfo_t` on AArch64. Its address, or 0. */
static uintptr_t hero_stack_delivered(uintptr_t pc, uintptr_t sp, uintptr_t hi) {
#if defined(__aarch64__)
    static const unsigned char asks[] = {0x68, 0x11, 0x80, 0xd2, 0x01, 0x00, 0x00, 0xd4}; /* mov x8, #139; svc #0 */
    uintptr_t kept = sp + sizeof(siginfo_t);
#else
    static const unsigned char asks[] = {0x48, 0xc7, 0xc0, 0x0f, 0x00, 0x00, 0x00, 0x0f, 0x05}; /* mov $15, %rax; syscall */
    uintptr_t kept = sp;
#endif
    uintptr_t last = pc + sizeof asks - 1;
    if (kept < sp || (kept & 7) != 0 || last < pc || !hero_stack_readable(pc) || !hero_stack_readable(last)) return 0;
    for (size_t i = 0; i < sizeof asks; i++) {
        if (*(const volatile unsigned char *)(pc + i) != asks[i]) return 0;
    }
    return kept <= hi && hi - kept >= offsetof(ucontext_t, uc_mcontext) + sizeof(mcontext_t) ? kept : 0;
}

/* Where the function that says this stands, for a climb by the tables that
 * begins in this runtime and at no fault: an address of its own and its stack
 * pointer there, both of one instant (defect 3452). */
#if defined(__aarch64__)
#define HERO_STACK_HERE(pc, sp) __asm__ volatile("adr %0, .\nmov %1, sp" : "=r"(pc), "=r"(sp))
#else
#define HERO_STACK_HERE(pc, sp) __asm__ volatile("leaq 0(%%rip), %0\nmovq %%rsp, %1" : "=r"(pc), "=r"(sp))
#endif
#endif

/* THE ROWS ONE CLIMB HAS READ, by the return address each was read for
 * (defect 3321's review). Until then the climb gave up after 16
 * frames of C, so a recursion of C keeping no frame record deeper than that
 * under a Heroes call was told in the C function's name, 40 deep 5 runs of 5
 * at -O0 and -O2 on Linux x86-64 and arm64 alike (the cases
 * `run/fixedbugs-3321-a-recursion-of-c-keeping-no-frame-record-*`). Climbing
 * as far as the stack goes, a
 * climb up a recursion returns to the same few addresses again and again,
 * and each costs a search of the table and a scan of the symbols, both
 * depending on the address alone; so each row is kept under its address,
 * whole, with the word that it is no Heroes function's, in the slot the
 * address's low bits choose, and an address that finds another in its slot
 * is read again. On the handler's stack: 16 slots, 1,280 bytes. */
#define HERO_STACK_ROWS 16

#if defined(HERO_CFI)
typedef struct {
    uintptr_t at;
    int ok;
    HeroCfiRow row;
} HeroStackRowRead;
#endif

/* What the climb out of C below found. */
enum { HERO_STACK_C_NONE, HERO_STACK_C_BARE, HERO_STACK_C_PART, HERO_STACK_C_FOUND };

/* THE FRAMES OF C ABOVE A FAULT, CLIMBED BY THE EXECUTABLE'S OWN TABLE (defect
 * 3321), where the fault stopped a function that is not the program's, its
 * registers `pc`, `sp`, `*fp` and `lr`. The frame records the walks below
 * climb are the program's and the runtime's, which keep one; a function of C
 * linked beside them may keep none and hold anything in the frame register,
 * as MemorySanitizer's `__interceptor_memset` holds a byte of its own in
 * `rbp`, so a walk from that register climbed nothing and the report named
 * the interceptor where the program's function had run out
 * (`parts/cfi.c`). FOUND: a return address into a Heroes function, `*ret`, its
 * frame register as it called in `*fp`, from which its record is climbed as
 * before; where a signal's handler had interrupted that function, one past the
 * address it was stopped at. NONE: there is no table to read (Darwin, whose ABI keeps a frame
 * record in every function; Windows walks no frame), or no stack pointer was
 * given (a walk not made from a fault's registers); the walk is the frame
 * records' alone, as it was before.
 *
 * AND WHERE THE TABLE ENDS, SO DOES THE WALK (defect 3452, 2026-12-25). BARE:
 * the table does not describe the faulting frame. PART: the climb stepped out
 * of C's frames up to one it does not describe (a shared library's loaded
 * after the program began, or a function with no frame description). Until
 * that day both went on from the frame register as if it named a frame
 * record. A function no table describes may keep anything there: one that
 * held an address inside its own room, which it never wrote, had two words
 * an earlier call left there read as a record, and the report named
 * `main.under`, which had returned, where `main.leaf` had called, 20 runs of
 * 20 at each of the 4 places of 128 where the words fell so (Linux arm64,
 * -O0). Nothing on the stack tells such words from a record, so no function
 * is named from them; only AArch64's link register is asked, once, for a
 * BARE frame, a leaf's caller standing nowhere else.
 *
 * SAVE WHERE THE RUNTIME ITSELF CALLED THE LIBRARY AND SAYS FROM WHERE (defect
 * 3542, 2026-12-27): its allocator's bracket holds the frame that opened it
 * (`parts/alloc.c`), and the word beside its printers the frame of the one
 * that called (`parts/panic.c`), which stand as long as the call is inside. So
 * a climb that ends in `malloc` or `printf`, in a library with no table, goes
 * on from there, by a record of the runtime's own and none of C's. Read once a climb, and
 * only where that frame lies above where the climb stands and on the same
 * stack: a callback on a stack of its own, or a coroutine a handler switched
 * to, finds it elsewhere and names nobody by it. */
#if defined(HERO_CFI)
static uintptr_t hero_alloc_frame(void); /* `parts/alloc.c`, included later */

/* From that frame to its caller's registers: the return address and
 * the frame register its record keeps. The caller's stack pointer is not in a
 * record, so `*sp` is only the lowest it can be, and the caller's row is
 * followed only where it starts from the frame register. */
static int hero_stack_out_of_library(uintptr_t *pc, uintptr_t *sp, uintptr_t *fp, uintptr_t lo, uintptr_t hi) {
    uintptr_t at = hero_alloc_frame(), up = 0, ra = 0;
    uintptr_t other = atomic_load_explicit(&hero_library_from, memory_order_relaxed);
    /* Both inside, a handler's call within another's: the one made last. */
    if (at < *sp || (other >= *sp && other < at)) at = other;
    if (at < *sp || !hero_stack_c_word(at, lo, hi, &up) || !hero_stack_c_word(at + 8, lo, hi, &ra) || ra == 0) return 0;
    *pc = ra;
    *sp = at + 16;
    *fp = up;
    return 1;
}
#endif

static int hero_stack_up_through_c(uintptr_t pc, uintptr_t sp, uintptr_t *fp, uintptr_t lr, uintptr_t lo, uintptr_t hi,
                                   uintptr_t *ret) {
#if defined(HERO_CFI)
    if (sp == 0) return HERO_STACK_C_NONE;
    HeroCfiRow row;
    uintptr_t at_fp = *fp;
    /* `stopped` is a frame a fault or a signal stopped where it was, and no
     * return address; `asked`, the runtime's own call was read, once a
     * climb; `landed`, the climb stands at the return address it gave, whose
     * frame's stack pointer is not known. */
    int stopped = 1, asked = 0, landed = 0;
    if (!hero_own_cfi_row(pc, 0, &row)) {
        asked = 1;
        if (!hero_stack_out_of_library(&pc, &sp, &at_fp, lo, hi)) return HERO_STACK_C_BARE;
        landed = 1;
    }
    HeroStackRowRead read[HERO_STACK_ROWS];
    for (int k = 0; k < HERO_STACK_ROWS; k++) read[k].at = 0;
    /* As far as the stack goes: every step strictly up, on a word, inside it
     * (`hero_stack_c_step`), the ceiling a guard. */
    for (uintptr_t i = 0; i < HERO_STACK_WALK_CEILING; i++) {
        if (!landed && !hero_stack_c_step(&row, &pc, &sp, &at_fp, &lr, stopped, lo, hi)) {
            if (i == 0) return HERO_STACK_C_BARE;
            break;
        }
        stopped = 0;
        HeroStackRowRead *r = &read[(pc ^ (pc >> 5)) & (HERO_STACK_ROWS - 1)];
        if (r->at != pc) {
            if (hero_stack_is_heroes(hero_stack_symbol(pc - 1))) {
                *fp = at_fp;
                *ret = pc;
                return HERO_STACK_C_FOUND;
            }
            r->at = pc;
            r->ok = hero_own_cfi_row(pc, 1, &r->row);
        }
        if (r->ok) {
            if (landed && r->row.cfa_reg != HERO_CFI_FP) break;
            landed = 0;
            row = r->row;
            continue;
        }
        if (landed) break;
        /* A handler of C's on this same stack: on to what it interrupted. */
        uintptr_t kept = hero_stack_delivered(pc, sp, hi), below = sp;
        if (kept != 0) {
            hero_stack_regs((void *)kept, &pc, &at_fp, &sp, &lr);
            if (sp <= below || sp >= hi) break;
            if (hero_stack_is_heroes(hero_stack_symbol(pc))) {
                *fp = at_fp;
                *ret = pc + 1;
                return HERO_STACK_C_FOUND;
            }
            if (hero_own_cfi_row(pc, 0, &row)) {
                stopped = 1;
                continue;
            }
        }
        /* No table here: the runtime's own call of the library, or the end. */
        if (asked) break;
        asked = 1;
        if (!hero_stack_out_of_library(&pc, &sp, &at_fp, lo, hi)) break;
        landed = 1;
    }
    *fp = at_fp;
    return HERO_STACK_C_PART;
#else
    (void)pc;
    (void)sp;
    (void)fp;
    (void)lr;
    (void)lo;
    (void)hi;
    (void)ret;
    return HERO_STACK_C_NONE;
#endif
}

/* The Heroes function on the interrupted stack nearest the fault: the pc's own
 * symbol if it is one, else the first frame up the chain that is. Every fp is
 * checked against the stack range before it is read, and the walk must go up.
 * The range is the stack the fault ran on, `[lo, hi)`: the thread's own
 * (`hero_stack_blame`), or the one the guard found it ran out of
 * (`hero_stack_ran_out_of`, below). NOTHING IS READ BELOW IT OR BELOW `sp`
 * (defect 3327): until that day the walk took a record in the window below
 * `lo` as well, which on a stack that ran out is memory of no access, and in
 * which a stack C had mapped there climbed into the one above and named its
 * function. `sp` is the fault's stack
 * pointer, 0 for a walk made from no fault, and since defect 3321 a fault in
 * C steps out of C's frames by the executable's own table before the chain is
 * climbed (`hero_stack_up_through_c`).
 *
 * A HEROES FUNCTION OR NULL, AND NEVER ANOTHER NAME (defect 3324, panel 273,
 * ratified 2026-12-21). Where no step reaches a Heroes frame the answer is
 * NULL and every report names no function: a function of C no table
 * describes and keeping no frame record (a routine of assembly written
 * without `.cfi_*` directives, whose frame register and link register hold no
 * caller) leaves nothing that names the program's function that called it,
 * and until this defect the walk handed back that C function's own symbol,
 * so the stack's report read `stack exhausted in heroes_c` where `main.leaf`
 * had called it and `main.down`'s recursion had used the stack up, and the
 * reports of a null pointer and a dead handle read `called from heroes_c`,
 * the function the fault stopped in and never its caller. Four of the seven
 * reports that name a function dropped such a name already, each by a check
 * of its own (`os.c`'s crash handler, which said why: it presented `kill` as
 * the program's function); the rule is this function's alone since. A report
 * that names nothing is less exact and true (defect 3323's class, adjacent);
 * a name the program did not write is a false message (defect 3324's,
 * blocking). Windows' guard names no function either. */
static const char *hero_stack_blame_in(uintptr_t pc, uintptr_t fp, uintptr_t sp, uintptr_t lr, uintptr_t lo,
                                       uintptr_t hi) {
    const char *first = hero_stack_symbol(pc);
    if (hero_stack_is_heroes(first)) return first;
    uintptr_t ret = 0;
    int through = hero_stack_up_through_c(pc, sp, &fp, lr, lo, hi, &ret);
    if (through == HERO_STACK_C_FOUND) return hero_stack_symbol(ret - 1);
    /* The link register, once, BEFORE the chain: on AArch64 it holds the return
     * address of a leaf callee that saved no frame record, which is the one
     * frame the chain below structurally cannot see. `lr - 1` for the same
     * reason the loop uses `ret - 1` — the return address is the instruction
     * AFTER the call, and at the end of a function that can belong to the next
     * symbol. Zero everywhere the chain suffices, so this costs one compare;
     * and spent by a climb out of C, whose first step read it. */
    if (lr != 0 && through != HERO_STACK_C_PART) {
        const char *caller = hero_stack_symbol(lr - 1);
        if (hero_stack_is_heroes(caller)) return caller;
    }
    if (through != HERO_STACK_C_NONE) return NULL;
    /* Up the frame records as far as the stack goes (defect 3322): each step
     * goes strictly up, on a word, inside the range, so the ceiling is a guard
     * and no count of frames ends the walk short of a Heroes caller. */
    HeroStackAsked asked = {{0}, {0}};
    if (sp > lo) lo = sp;
    for (uintptr_t i = 0; i < HERO_STACK_WALK_CEILING; i++) {
        if (fp < lo || fp + 16 > hi || (fp & 7) != 0) break;
        uintptr_t next_fp = hero_stack_word(fp);
        uintptr_t ret = hero_stack_word(fp + 8);
        if (ret == 0) break;
        const char *caller = hero_stack_symbol_asked(&asked, ret - 1);
        if (hero_stack_is_heroes(caller)) return caller;
        if (next_fp <= fp) break;
        fp = next_fp;
    }
    return NULL;
}

/* The same, on the thread's own stack, for the reports of a fault that is no
 * stack running out. A STACK POINTER ON ANOTHER STACK CLIMBS NOTHING HERE
 * (defect 3327): C that keeps no frame record leaves in the frame register
 * the record of whoever kept one last, which on a stack C switched to is a
 * frame of the stack it switched from, or of one long returned. A pointer
 * below the thread's stack stands on it only where nothing between the two
 * can be read, a frame of C's larger than the guard. */
static const char *hero_stack_blame(uintptr_t pc, uintptr_t fp, uintptr_t sp, uintptr_t lr) {
    uintptr_t lo = hero_stack_lo, hi = hero_stack_hi;
    if (sp != 0 && hi != 0 && (sp < lo || sp >= hi)) {
        uintptr_t at = sp < lo ? hero_stack_stands(sp, HERO_STACK_REACH) : 0;
        if (at < lo || at >= hi) lo = hi = 0;
    }
    return hero_stack_blame_in(pc, fp, sp, lr, lo, hi);
}

#endif

#if !defined(_WIN32)
/* The lock of the threads that find the room full, free in a child C forks
 * (`parts/cbstack.c`, defect 3505). Asked for as the program starts: the room may
 * first be full under a handler, where `pthread_atfork` may not be called. */
static void hero_cb_full_forked(void);
#endif

#if defined(__APPLE__)
/* A CHILD C FORKS KEEPS ITS THREAD'S ALTERNATE STACK (defect 3477, 2026-12-25).
 * macOS takes it away across `fork`: `sigaltstack` in the child answers
 * `SS_DISABLE`, where Linux copies it with the rest of the thread, as POSIX
 * asks, whose list of what a child does not inherit has no such line. So a
 * stack that ran out in the child, the program's own recursion on the same
 * stack at the same addresses, had no stack to be told on: the kernel ended
 * it by SIGILL with nothing said, 3 runs of 3 on `main`'s thread and on a
 * spawned one, and under `--sanitize` too, the sanitizer's handler standing
 * on such a stack as well.
 *
 * So what the kernel holds for the thread that forks is read just before and
 * set again in the child: this runtime's stack, the sanitizer's, or one C set
 * of its own, whichever stood there, since the child has a copy of each. The
 * kernel's answer and never this file's record of what it once set.
 *
 * WHAT RUNS IN THE CHILD may be only what is safe with every other thread
 * gone and its locks held as they stood: a read of a thread-local that this
 * same thread wrote just before, which allocates nothing, and `sigaltstack`,
 * which POSIX does not list among the async-signal-safe and which here is
 * the bare system call behind one comparison of the size (its code read on
 * macOS 27.2). A child that only calls `exec` pays that call and no more.
 *
 * NOT GIVEN BACK where the fork was made ON the alternate stack, by a signal
 * handler of C's: the kernel no longer knows the child stands there, and the
 * next signal's frame would be laid from its top over the frames in use. Nor
 * by `posix_spawn` or `vfork`, whose child runs no such handler and may do
 * nothing but become another program. A full list of fork handlers
 * (`ENOMEM`) leaves the child as macOS makes it. */
static HERO_THREAD_LOCAL(stack_t, hero_stack_forking);

static void hero_stack_fork_read(void) {
    if (sigaltstack(NULL, &hero_stack_forking) != 0) hero_stack_forking.ss_flags = SS_DISABLE;
}

static void hero_stack_fork_set(void) {
    if (hero_stack_forking.ss_flags == 0) sigaltstack(&hero_stack_forking, NULL);
    hero_cb_full_forked();
}

static void hero_stack_fork_keep(void) { (void)pthread_atfork(hero_stack_fork_read, NULL, hero_stack_fork_set); }
#elif !defined(_WIN32)
static void hero_stack_fork_keep(void) { (void)pthread_atfork(NULL, NULL, hero_cb_full_forked); }
#endif

#if defined(_WIN32)
/* A STACK RUN OUT IS TOLD FROM A STACK OF THE RUNTIME'S OWN, ON WINDOWS (defect
 * 3319, 2026-12-21). A vectored handler runs on the stack that faulted, below
 * the record the system pushed there, and after EXCEPTION_STACK_OVERFLOW that
 * stack holds only what the system committed below its last guard page: the
 * room `SetThreadStackGuarantee` asked on a thread of the runtime's, and on a
 * stack nobody asked it of, a fibre C made with `CreateFiberEx` or a thread C
 * made, what the system leaves of its own accord. Measured on the box with
 * defect 3252's fibre at -O0, clang 23.1.1 and the CI's 20.1.8 alike: the
 * fault's stack pointer 0x3fa0 to 0x4000 above the reservation's base, its
 * lowest page never committed, the record and the dispatch 4,289 to 4,337
 * bytes, 7,871 to 7,999 left to the handler, and the handler's way to its
 * written line, through the writer thread `hero_stderr_put` makes, 2,015 of
 * them. A handler made to need more than that room ended 0xC0000005 with
 * nothing on stderr, 3 runs of 3, the system unable to push the second
 * fault's record: the death the CI's Windows leg read on that case at
 * 4ff91abde (run 50470416629). Why the room fell short there, a smaller room
 * or a larger record, is unrun, the runner's processor unnamed in its log;
 * and a fault the handler met with room to spare would end the same way, the
 * filter of last resort keeping quiet once a stop is being told, though no
 * such fault is known on the handler's way.
 *
 * So the handler needs of that stack its first frame, below the system's record
 * and dispatch, which come first and whose room is asked beside this
 * (`hero_stack_need`, defect 3491; until 2026-12-25 this said its first frame
 * alone, and the handler was never entered where the record left no room): it
 * takes a stack
 * the runtime mapped at start (`hero_stack_rescue_make`), points the thread's
 * block at it as a fibre's switch does (`parts/cbstack.c`'s stacks the same
 * way, its offsets read there on the box), and sends the thread on to the
 * telling there (`hero_stack_rescue_to`), returning
 * EXCEPTION_CONTINUE_EXECUTION with the context's stack pointer and
 * instruction pointer moved; `hero_stack_tell_first` runs there too, so it
 * still chooses which stop tells. Taken once per process: a second stop, on
 * another thread or nested on this one, finds it taken and tells where it
 * stands, as every stop did before. 64 KiB, against the 2,015 bytes
 * measured, under a reservation as large left uncommitted, so a telling that
 * outgrew it faults rather than writing past it. x86-64 alone, the one
 * Windows the CI runs; elsewhere the stop is told where it stands.
 *
 * Under ASan the way to the switch is not instrumented, the sanitizer's
 * handler and this function alike. Instrumented, with C's own handler
 * leaving it a known room on 3252's fibre (`run/fixedbugs-3319-*`, built
 * `--sanitize -O0` on the box): 1,024 and 2,048 bytes ended 0xC0000005 with
 * nothing said, 3 runs of 3 each; 3,072 said the line and then ended
 * 0xC0000005, 3 of 3; 4,096 and 6,000 told, 3 of 3. What the instrumented
 * code spent there is the sanitizer's and unrun. */
#define HERO_STACK_RESCUE_ROOM ((SIZE_T)64 << 10)
#define HERO_STACK_TEB_DEALLOC 0x1478

/* THE GUARANTEE EVERY THREAD OF THE RUNTIME'S ASKS (`hero_stack_guard_enter`),
 * and with a page more the guard the system then keeps under such a stack:
 * read on the box, 69,632 bytes, and 12,288 where none was asked. The runtime
 * arms the same under the stacks it maps itself (`parts/cbstack.c`,
 * `hero_cb_guard_arm`). */
#define HERO_STACK_GUARANTEE ((ULONG)64 << 10)

/* THE GUARANTEE A STACK NEEDS FOR ITS END TO BE TOLD ON THIS MACHINE (defect
 * 3491, 2026-12-25). The system writes its record of an exception on the stack
 * that raised it and walks to the first handler below that record, before any
 * code of the runtime's runs; where the two do not fit the process ends
 * 0xC0000005 with nothing said. The record holds every register state the
 * system enabled, so its size is the processor's: 3,392 to 3,440 bytes on the
 * box (AVX-512), of the 12,288 the system leaves a stack nobody asked a
 * guarantee for; 11,648 where others measured it with AMX, on GitHub's own
 * runners (zeronsh/odinlibs, pull request 9), and with the box's dispatch that is
 * 12,392. No machine this project holds has AMX, so there it is unrun.
 *
 * So the need is asked of the machine: the size of a context that holds every
 * state enabled (`InitializeContext2`; `InitializeContext`, where the system
 * is older than it), HERO_STACK_BESIDE for what stands beside it, and
 * HERO_STACK_HANDLERS for the handlers, C's own first in line among them. Read
 * on the box, the context 3,263 bytes, the record at most 177 more and the
 * dispatch 744. In whole pages: 8 KiB there, 16 KiB where the context is
 * 11,567. The system keeps a page beyond what it is asked, so a handler finds
 * on either what it found on the box with none asked, about 8,000 bytes; and
 * 8 KiB asked takes nothing of a stack, which ran out at the same byte with it
 * and without (the box, 2026-12-25), where 16 KiB takes 8 KiB.
 *
 * 0, and nothing asked of any stack, until `hero_stack_need_read` has run, and
 * where the thread's block does not hold the guarantee where this file reads
 * it, HERO_STACK_TEB_GUARANTEE, held there to what the system answers. */
#define HERO_STACK_TEB_GUARANTEE 0x1748
#define HERO_STACK_BESIDE ((DWORD)1024)
#define HERO_STACK_HANDLERS ((DWORD)3072)
static _Atomic uint32_t hero_stack_need = 0;

/* The guarantee the running stack has, the thread's or its fibre's: a read,
 * where the system's own answer is a call. */
__attribute__((unused)) static inline uint32_t hero_stack_guaranteed(void) {
    return *(volatile ULONG *)((volatile char *)NtCurrentTeb() + HERO_STACK_TEB_GUARANTEE);
}

/* Once, as the handler is registered; on x86-64 alone, the one Windows whose
 * callbacks leave C's stack. */
static void hero_stack_need_read(void) {
#if defined(__x86_64__) || defined(_M_X64)
    typedef BOOL(WINAPI *Sized)(PVOID, DWORD, PCONTEXT *, PDWORD, ULONG64);
    ULONG said = 0;
    if (!SetThreadStackGuarantee(&said) || said != hero_stack_guaranteed()) return;
    HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    Sized sized = kernel != NULL ? (Sized)(void *)GetProcAddress(kernel, "InitializeContext2") : NULL;
    PCONTEXT none = NULL;
    DWORD length = 0;
    /* Handed no room, each answers false and the length it wants. */
    if (sized != NULL) (void)sized(NULL, CONTEXT_ALL | CONTEXT_XSTATE, &none, &length, GetEnabledXStateFeatures());
    if (length == 0) (void)InitializeContext(NULL, CONTEXT_ALL | CONTEXT_XSTATE, &none, &length);
    if (length < sizeof(CONTEXT)) length = sizeof(CONTEXT);
    DWORD page = (DWORD)hero_page_size();
    DWORD need = (length + HERO_STACK_BESIDE + HERO_STACK_HANDLERS + page - 1) & ~(page - 1);
    atomic_store_explicit(&hero_stack_need, need, memory_order_release);
#endif
}

/* The rescue stack's base is the process's and crosses threads, so it is
 * `_Atomic` (defect 3351, 2026-12-21): written once, by
 * `hero_stack_rescue_make` as the handler is registered, and read by the
 * handler on whichever thread ran out of stack. A release store once the
 * upper half is committed and an acquire load before any of it is used, so
 * a thread that reads the base reads a stack made whole, and one that reads
 * NULL tells where it stands; the `runtime` suite's check of what threads
 * share (`tests/harness/suite_runtime.hero`) reads that decision in the
 * spelling. The load is made inside the vectored
 * handler, on what is left of a stack run out, so it must be lock-free: one
 * instruction, never a call to the atomic library's `__atomic_load`, which
 * the assertion holds every build of this member to. Measured that day with
 * Apple clang 21.0.0 targeting `x86_64-pc-windows-msvc` and
 * `aarch64-pc-windows-msvc`, at -O0 and -O2 alike: `ATOMIC_POINTER_LOCK_FREE`
 * 2 on both, the load one `movq` on x86-64 and one `ldar` on arm64, where a
 * 32-byte atomic's load was a call to `__atomic_load`. On the box, x86-64,
 * clang 23.1.1: `atomic_is_lock_free` 1 on such a pointer at -O0 and -O2,
 * and the runtime read as arm64 Windows, `-fsyntax-only`, holding the
 * assertion, where a control asserting the macro 1 failed. No arm64 Windows
 * machine ran it: no leg has one. */
_Static_assert(ATOMIC_POINTER_LOCK_FREE == 2, "the rescue stack's base is read inside a vectored handler on a stack run out, so its atomic load must be lock-free");
static _Atomic(char *) hero_stack_rescue_base = NULL;
static _Atomic int hero_stack_rescue_taken = 0;

/* Once, as the handler is registered: the reservation's lower half left
 * uncommitted, its upper half committed. Neither asked, the stop is told
 * where it stands. */
static void hero_stack_rescue_make(void) {
    char *base = VirtualAlloc(NULL, 2 * HERO_STACK_RESCUE_ROOM, MEM_RESERVE, PAGE_NOACCESS);
    if (base == NULL) return;
    if (VirtualAlloc(base + HERO_STACK_RESCUE_ROOM, HERO_STACK_RESCUE_ROOM, MEM_COMMIT, PAGE_READWRITE) == NULL) {
        VirtualFree(base, 0, MEM_RELEASE);
        return;
    }
    atomic_store_explicit(&hero_stack_rescue_base, base, memory_order_release);
}

/* True where the thread will go on to `tell` on the rescue stack once the
 * handler returns EXCEPTION_CONTINUE_EXECUTION: the block names that stack, so
 * `__chkstk` probes from its limit and never from the fibre's, and the
 * context enters `tell` as a call would, its stack pointer 8
 * past a multiple of 16 on a return address of 0, where an unwinder stops,
 * the four words of home space above it. False, nothing changed, where the
 * stack was never made, another stop took it, the exception cannot be
 * continued, or the machine is not x86-64. */
__attribute__((no_sanitize("address"))) static bool hero_stack_rescue_to(EXCEPTION_POINTERS *ep, void (*tell)(void)) {
#if defined(__x86_64__) || defined(_M_X64)
    char *base = atomic_load_explicit(&hero_stack_rescue_base, memory_order_acquire);
    if (base == NULL || (ep->ExceptionRecord->ExceptionFlags & EXCEPTION_NONCONTINUABLE) != 0) return false;
    if (atomic_exchange(&hero_stack_rescue_taken, 1) != 0) return false;
    char *lo = base + HERO_STACK_RESCUE_ROOM;
    char *hi = lo + HERO_STACK_RESCUE_ROOM;
    volatile NT_TIB *tib = (volatile NT_TIB *)NtCurrentTeb();
    tib->StackLimit = lo;
    *(void *volatile *)((volatile char *)tib + HERO_STACK_TEB_DEALLOC) = base;
    tib->StackBase = hi;
    uintptr_t *entry = (uintptr_t *)(hi - 64 - 8);
    *entry = 0;
    ep->ContextRecord->Rsp = (DWORD64)(uintptr_t)entry;
    ep->ContextRecord->Rip = (DWORD64)(uintptr_t)tell;
    return true;
#else
    (void)ep;
    (void)tell;
    return false;
#endif
}
#endif

#if !defined(_WIN32)
/* A FAULT, AND WHAT IS LEFT TO DO OF IT ONCE IT WAS JUDGED (defect 3508). The
 * handler before ours is called on the stack the kernel delivered the signal
 * on, C's own, and the report is told on the runtime's; so the judging ends
 * where that handler is to be asked, says in `ask` how, and is made again with
 * `asked` set where it declined. Nothing of the runtime's stands on its own
 * signal stack while C's handler runs, which may leave by a jump. */
enum { HERO_STACK_ASK_NOBODY, HERO_STACK_ASK_RECOVERS, HERO_STACK_ASK_TAKES };
typedef struct {
    int signum;
    siginfo_t *si;
    void *ctx;
    int ask, asked;
} HeroStackFault;

/* WHERE A REPORT IS TOLD FROM (defect 3508, `parts/stack_apart.c`, included
 * next): `tell(fault)` run on the runtime's own signal stack where this
 * handler stands on one of C's, and 1; 0, nothing run, anywhere else. */
static int hero_stack_apart(void (*tell)(void *), HeroStackFault *fault);
#endif

#if defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)

/* ASan owns the signal; its report is the better one. All three doors exist,
 * because `parts/spawn.c` calls two of them on every thread it starts and a
 * build configuration is not a place to discover that a function is missing.
 *
 * **EXCEPT A STACK OVERFLOW ON WINDOWS, WHICH ASan THERE DOES NOT RELIABLY
 * TELL** (defect 641, measured on the Windows box 2026-10-11 with the CI's
 * clang 20.1.8 and link.exe): `run/fixedbugs-547-a-self-call-through-map-aborts`
 * built `--sanitize -O0` died 0xC0000005 with nothing on stderr in 3 and in 4
 * runs of 8, by the old runtime and by one asking a 64 KiB stack guarantee,
 * and in 1 of 8 with a 1 MiB one, the other runs saying ASan's
 * `stack-overflow`; ASan reports from its unhandled-exception filter, after
 * every vectored handler and on what is left of the faulting thread's stack.
 * The CI's runner wrote nothing for six recursion cases. With this file's
 * own handler registered, for `EXCEPTION_STACK_OVERFLOW` alone, 10 runs of 10
 * said `panic: stack exhausted`. So on Windows the sanitizer keeps that one
 * fault's words in the runtime, as `-O0` and `-O2` do, and every other fault,
 * a null read, a dead handle, a lend overrun, stays ASan's to name; the
 * guarantee gives the handler its room on every thread the runtime starts.
 * POSIX's ASan runs on an alternate stack of its own and keeps all of it.
 *
 * **AND A CALL TO ADDRESS ZERO ON WINDOWS** (defect 2578): defect 2558's case
 * that a library declines, `run/fixedbugs-2558-a-null-call-a-library-declines-
 * is-told` built `--sanitize -O0`, printed `before` and then nothing, never
 * ending, 3 runs of 3 from an ssh session on the box (2026-11-20) with the
 * runtime it was filed on, `cc83b4d91`, and with every runtime up to
 * `cec8bd9e5`. From `8a78b5e3b` (defect 2587's report path, which touches no
 * fault) ASan said `access-violation on unknown address` 9 runs of 9: a
 * change of what the stack held, not of how the fault is told, which leaves
 * ASan's report at the mercy of the next one (its filter unwinds from a
 * program counter of 0, through a frame the call left without the unwind
 * data it describes; unrun as the cause). So the runtime tells this fault as
 * it tells it at `-O0` and `-O2`, by `ExceptionAddress`, before ASan's
 * filter is reached; a null read keeps ASan's words, its program counter
 * being a function's. `tests/harness/platform_skips.hero`'s `runtime_tells`
 * judges such a case by its ending on Windows. Both lines here are written
 * inline (`hero_stderr_put_here`, `parts/panic.c`): a writer thread made
 * inside this handler under ASan lost the line, measured. */
#if defined(_WIN32)
#include <windows.h>
#include <io.h>

/* The end of every stop a vectored handler tells, past the flag above, and
 * it enters no walk of the calls (defect 3252, 2026-12-11). The handler runs
 * on what is left of the faulting stack, a page where nobody asked a
 * guarantee, as of a fibre C made with `CreateFiberEx`, and `hero_abort`'s
 * `hero_calls_tell` makes its frame, the walk's whole record, before it reads
 * the flag. Built `--sanitize -O2` that frame, at least 11 KiB by its
 * `__chkstk`, ran off the page: C's recursion on a 256 KiB fibre under a
 * callback said `panic: stack exhausted` and died 0xC0000005, 24 runs of 24
 * on the box, the faulting frames read by a debugger. The flag stays, for a
 * walk some other road would begin. */
static _Noreturn void hero_stack_veh_abort(void) {
    atomic_store(&hero_stack_handler_stop, 1);
    hero_abort_said();
}

/* A stack run out, told inline as the arm's other line is: on the rescue
 * stack where the handler could send the thread there, else where it stands
 * (defect 3319, above). */
static _Noreturn void hero_stack_asan_exhausted(void) {
    hero_stack_tell_first();
    hero_stderr_put_here("panic: stack exhausted\n", 23);
    hero_stack_veh_abort();
}

/* Not instrumented, so that on a stack run out it reaches the switch
 * without the sanitizer's own work there (defect 3319, above).
 *
 * A HANDLER OF THE PROGRAM'S C IS NOT IN THIS RUNTIME'S HANDS (defect 3339,
 * 2026-12-25). One it registers first, instrumented by ASan, that reads
 * through the pointer the system hands it, ends the process 0xC0000005 with
 * nothing said when a fibre's stack has run out, this handler's line
 * included. C alone does the same, with nothing of Heroes in it and ASan's
 * own report lost (the box, clang 23.1.1 and 20.1.8, `-O0`, 3 runs of 3
 * each), so its cause is not in this file. What a
 * program can do, told 3 of 3 with both: mark its handler
 * `no_sanitize("address")`, as this one is, or register it last. Why the
 * read is fatal there is unrun. */
__attribute__((no_sanitize("address"))) static LONG WINAPI hero_stack_asan_veh(EXCEPTION_POINTERS *ep) {
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_STACK_OVERFLOW) {
        if (hero_stack_rescue_to(ep, hero_stack_asan_exhausted)) return EXCEPTION_CONTINUE_EXECUTION;
        hero_stack_asan_exhausted();
    }
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
        && (uintptr_t)ep->ExceptionRecord->ExceptionAddress == 0) {
        hero_stack_tell_first();
        hero_stderr_put_here(HERO_NULL_CALL_SAID, strlen(HERO_NULL_CALL_SAID));
        hero_stack_veh_abort();
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static void hero_stack_guard_enter(void) {
    ULONG guarantee = HERO_STACK_GUARANTEE;
    SetThreadStackGuarantee(&guarantee);
}

static void hero_stack_guard_install(void) {
    static int done = 0;
    if (done) return;
    done = 1;
    hero_stack_guard_enter();
    hero_stack_need_read();
    hero_stack_rescue_make();
    AddVectoredExceptionHandler(0, hero_stack_asan_veh);
}
#else
/* No handler, and the bounds the abort's walk reads (above), on the two doors
 * the guard's own measuring takes. */
static void hero_stack_guard_enter(void) { hero_stack_measure(&hero_stack_walk_lo, &hero_stack_walk_hi); }
static void hero_stack_guard_install(void) {
    hero_stack_guard_enter();
    hero_stack_fork_keep();
}
#endif
__attribute__((unused)) static void hero_stack_guard_leave(void) {
#if !defined(_WIN32)
    hero_stack_walk_lo = 0;
    hero_stack_walk_hi = 0;
#endif
}

#elif !defined(_WIN32)

/* The alternate stack this thread holds, kept so the thread can give it back.
 * A signal stack is per thread by the kernel's own definition — `sigaltstack`
 * sets it for the calling thread and for nobody else — and that is the OTHER
 * half of why the guard could not speak on a worker: even with the bounds
 * right, the handler had nowhere to run that was not the stack which had just
 * run out. */
static HERO_THREAD_KEPT(void *, hero_stack_alt);
static HERO_THREAD_KEPT(size_t, hero_stack_alt_size);
/* And the one the thread had before, C's, which it has again once it gives its
 * own back (defect 3512). */
static HERO_THREAD_LOCAL(stack_t, hero_stack_alt_was);

/* A signal stack's room; the why of the size is `hero_stack_guard_enter`'s. */
#define HERO_STACK_ALT_BYTES ((size_t)256 * 1024)

/* What was installed before us, for SIGSEGV and SIGBUS. */
static struct sigaction hero_stack_prev_segv;
static struct sigaction hero_stack_prev_bus;

static void hero_stack_bounds(void) { hero_stack_measure(&hero_stack_lo, &hero_stack_hi); }

/* An address as `0x…`, written with `write(2)` like everything else here, in
 * the digits `hero_stack_hex` above the platform split gives both platforms. */
static void hero_stack_say_hex(uintptr_t v) {
    char buf[HERO_HEX_BUF];
    hero_stack_hex(v, buf);
    hero_stack_say(buf);
}

static void hero_stack_handler(int signum, siginfo_t *si, void *ctx);

/* WHETHER AN ACCESS NEAR ZERO READ OR WROTE (defect 3194, 2026-12-08), from
 * what the processor wrote when it refused it, which the kernel hands the
 * handler in the context. Darwin arm64: the exception syndrome
 * (`__es.__esr`), whose class 0x24 or 0x25 is a data abort and whose bit 6,
 * WnR, is set for a write (this Mac: a read and a write at address 8 read
 * class 0x24 both, WnR 0 and 1). Linux arm64: the same syndrome, in the
 * `esr_context` record the kernel writes among the context's records
 * (`ESR_MAGIC`, 0x45535201), walked by each record's size. Linux x86-64: the
 * page fault's error code (`REG_ERR`), whose bit 1 is set for a write and
 * bit 4 for an instruction fetch; unrun here, the CI's Linux x86-64 leg
 * judging the case. Anything else,
 * or a syndrome that is no data abort (a fetch from a low address), is a use. */
static int hero_null_access(void *ctx) {
#if defined(__APPLE__) && defined(__aarch64__)
    ucontext_t *uc = (ucontext_t *)ctx;
    uint32_t esr = (uint32_t)uc->uc_mcontext->__es.__esr;
    uint32_t ec = (esr >> 26) & 0x3f;
    if (ec != 0x24 && ec != 0x25) return HERO_NULL_USED;
    return ((esr >> 6) & 1) != 0 ? HERO_NULL_WRITE : HERO_NULL_READ;
#elif defined(__linux__) && defined(__x86_64__)
    ucontext_t *uc = (ucontext_t *)ctx;
    unsigned long long err = (unsigned long long)uc->uc_mcontext.gregs[REG_ERR];
    if ((err & 0x10) != 0) return HERO_NULL_USED;
    return (err & 2) != 0 ? HERO_NULL_WRITE : HERO_NULL_READ;
#elif defined(__linux__) && defined(__aarch64__)
    ucontext_t *uc = (ucontext_t *)ctx;
    const unsigned char *at = (const unsigned char *)uc->uc_mcontext.__reserved;
    const unsigned char *end = at + sizeof uc->uc_mcontext.__reserved;
    while (end - at >= 8) {
        uint32_t magic;
        uint32_t size;
        memcpy(&magic, at, sizeof magic);
        memcpy(&size, at + 4, sizeof size);
        if (magic == 0 || size < 8 || size > (uint32_t)(end - at)) break;
        if (magic == 0x45535201u && size >= 16) {
            uint64_t esr;
            memcpy(&esr, at + 8, sizeof esr);
            uint32_t ec = (uint32_t)(esr >> 26) & 0x3f;
            if (ec != 0x24 && ec != 0x25) return HERO_NULL_USED;
            return ((esr >> 6) & 1) != 0 ? HERO_NULL_WRITE : HERO_NULL_READ;
        }
        at += size;
    }
    return HERO_NULL_USED;
#else
    (void)ctx;
    return HERO_NULL_USED;
#endif
}

/* A HANDLER BEFORE US THAT DECLINES BY GIVING THE SIGNAL AWAY (defect 3189,
 * 2026-12-08). A library that installed its handler before `main`, a crash
 * reporter's or another language's runtime from its constructor, may decline
 * a fault it did not make by setting the signal's disposition to the default,
 * or to ignore, and returning, as Go's archive does on a thread it has never
 * seen: its `sigaction` replaces OURS, which it never knew was there, and the
 * access runs again with no handler of the runtime's. With the default it died
 * at 138 on this Mac and 139 in Linux arm64, both streams empty; ignored, the
 * fault ran again for ever on this Mac (a plain C program with that handler
 * alone, `timeout 10` ended it at 124) and died at 139 in Linux arm64, silent.
 *
 * So after the handler before us returns, the disposition is asked again, and
 * where it is the default or ignore our handler is put back, with what the
 * library left saved as the handler before us. The access then runs again
 * under the runtime's handler: where it faults, the handler before us is now
 * nobody and the fault is told as any is (`hero_stack_pass_on`), ended by its
 * own signal; where the library mended what it faulted on before it stepped
 * aside, the access succeeds and the program goes on, as it would have with no
 * runtime. A handler of the library's own left there, or ours, is the chain as
 * it stands and is left. A sent signal the library declined is consumed, as
 * with no runtime, the next one told by ours. What it leaves: the handler
 * before us is rewritten from a handler, and another thread reading it at that
 * moment may read it half written. */
/* WHAT THE FAULT HANDLER HOLDS WHILE IT RUNS: every signal but a fault's
 * (defect 3293), the set `parts/sigguard.c`'s `hero_signal_hold_all` holds.
 * It held nothing until then, so an alarm whose handler C installed with
 * `SA_NODEFER` was taken inside it before its first line: on Linux arm64 the
 * SIGSEGV the kernel sends where it cannot write a signal's frame
 * (`si_code` SI_KERNEL) was taken on the alternate stack, the alarms nested
 * there inside its wrapper, and the alternate stack ran out before the
 * handler began, the process ending by that SIGSEGV with nothing said (gdb,
 * 12 runs of 12). A fault inside it is still taken there, as before. */
static void hero_stack_held(sigset_t *set) {
    sigfillset(set);
    sigdelset(set, SIGSEGV);
    sigdelset(set, SIGBUS);
    sigdelset(set, SIGILL);
    sigdelset(set, SIGFPE);
    sigdelset(set, SIGTRAP);
}

__attribute__((noinline)) static void hero_stack_retake(int signum, struct sigaction *prev) {
    struct sigaction now;
    if (sigaction(signum, NULL, &now) != 0) return;
    if ((now.sa_flags & SA_SIGINFO) != 0) return;
    if (now.sa_handler != SIG_DFL && now.sa_handler != SIG_IGN) return;
    struct sigaction ours;
    memset(&ours, 0, sizeof ours);
    ours.sa_sigaction = hero_stack_handler;
    ours.sa_flags = SA_SIGINFO | SA_ONSTACK;
    hero_stack_held(&ours.sa_mask);
    if (sigaction(signum, &ours, NULL) != 0) return;
    *prev = now;
}

/* The mask the handler before us would have run under, had the kernel called
 * it: the one the fault interrupted, its own `sa_mask`, and the fault's
 * signal unless it asked `SA_NODEFER`. Ours holds more (`hero_stack_held`),
 * which is ours to hold and not that handler's: a handler that ends by a jump
 * keeps the mask it runs under. */
static void hero_stack_prior_mask(int signum, const struct sigaction *prev, void *ctx, sigset_t *out) {
    if (ctx != NULL) {
        *out = ((ucontext_t *)ctx)->uc_sigmask;
    } else {
        pthread_sigmask(SIG_SETMASK, NULL, out);
    }
    for (int s = 1; s < NSIG; s += 1) {
        if (sigismember(&prev->sa_mask, s) == 1) sigaddset(out, s);
    }
    if ((prev->sa_flags & SA_NODEFER) == 0) sigaddset(out, signum);
}

/* Whether a saved disposition is a function, and no default or ignore. */
static bool hero_stack_runs_code(const struct sigaction *prev) {
    if ((prev->sa_flags & SA_SIGINFO) != 0 && prev->sa_sigaction != NULL) return true;
    return prev->sa_handler != SIG_DFL && prev->sa_handler != SIG_IGN && prev->sa_handler != NULL;
}

/* The handler that was there before us, called with what the kernel gave us:
 * 1 where it is a function and was called, and it returned; 0 where the saved
 * disposition is the default or ignore, and there is nobody to call. The one
 * door to it, for a fault this file does not own and for one it may (below).
 * Where it returned having given the signal away, our handler is taken back
 * (`hero_stack_retake` above). */
static int hero_stack_call_prior(int signum, siginfo_t *si, void *ctx) {
    struct sigaction *prev = signum == SIGBUS ? &hero_stack_prev_bus : &hero_stack_prev_segv;
    bool info = (prev->sa_flags & SA_SIGINFO) != 0;
    if (!hero_stack_runs_code(prev)) return 0;
    sigset_t its, ours;
    hero_stack_prior_mask(signum, prev, ctx, &its);
    pthread_sigmask(SIG_SETMASK, &its, &ours);
    if (info) {
        prev->sa_sigaction(signum, si, ctx);
    } else {
        prev->sa_handler(signum);
    }
    pthread_sigmask(SIG_SETMASK, &ours, NULL);
    hero_stack_retake(signum, prev);
    return 1;
}

/* WHETHER A FAULT AT A LOW ADDRESS WAS ANOTHER'S TO RECOVER (defect 2558,
 * 2026-11-15). The two arms of the handler below whose only witness is the
 * address, a call to address zero and an access under the null window, name a
 * cause no mapping of this runtime's proves: a dereference of something null.
 * A library that installed its own handler before `main` may make that fault
 * on purpose and recover it: Go's c-archive turns a nil dereference into a
 * panic its `recover` catches, by editing the faulting context into a call of
 * `runtime.sigpanic` (1 of 1 from plain C, measured by panel 249's
 * ffi-pragmatist), and the arms claimed it first: exit 134, three runs of
 * three on this Mac and in Linux arm64, `a null pointer was read through ...
 * called from main.GoNilPanic`, a line about a program that read nothing.
 *
 * WHOSE FAULT IT IS, TWO FACTS OF THE THREAD SAY. Asking the handler before
 * us about every such fault was built and measured, and it is wrong for the
 * program's own: a null read in C on `main` before the program ever called
 * into Go died at 139 twice and hung until the timeout once, both streams
 * empty, where it had been told at 134. Go's handler, on a thread it has
 * never seen or before its own start-up is done, forwards the fault to the
 * default it found behind it, or waits for a thread of its own.
 *
 * So the fault is the program's, and told at once as before, where it ran on
 * the stack this runtime measured for the thread (`hero_stack_bounds`), which
 * is where a call the program made into C runs; and it is the program's too on
 * a thread no runtime made ready for signals of its own, one with no
 * alternate signal stack, which is every thread a C library starts for itself.
 * Go runs its code, a callback the program made included, on a goroutine's
 * stack, which Go allocated, and every thread that runs Go code has an
 * alternate stack, Go's or this runtime's (Go gives one to a thread of C's at
 * its first call into Go, panel 249's census). Measured with the stack alone,
 * a null read on a thread C made, in a program that had not yet called into
 * Go, died at 139 once and hung twice in three runs, and was told at 134 three
 * of three once Go had been called; with the alternate stack asked too it is
 * told at once.
 *
 * What that leaves, said, each as it was before this function: a library
 * whose handler recovers a fault it makes on purpose on the calling thread's
 * own stack, or on a thread with no alternate stack, is told as a null read
 * (none is known: Go's faults are on goroutine stacks, and C that Go calls
 * faults into Go's own crash report); and a fault on a thread of C's that has
 * an alternate stack, during Go's start-up, is Go's to end as it ends it. */
static int hero_stack_foreign(uintptr_t sp) {
    /* `lo` is zero on a thread nobody measured, and `0 - WINDOW` wraps to an
     * address no stack pointer is above, so such a thread's every fault is off
     * its stack. The window below `lo` is the thread's own guard. */
    if (sp >= hero_stack_lo - HERO_STACK_WINDOW && sp < hero_stack_hi) return 0;
    /* A system call that takes no lock, beside `sigaction`, which this handler
     * already makes; an answer it cannot give is read as the program's. */
    stack_t alt;
    if (sigaltstack(NULL, &alt) != 0) return 0;
    return (alt.ss_flags & SS_DISABLE) == 0;
}

/* A fault on a foreign stack goes to the handler before us first, and how it
 * comes back is the answer. It may not come back at all, jumping out with
 * `siglongjmp` or ending the process with a report of its own, and then
 * nothing here runs. It may return having edited the register file the kernel
 * resumes from, which is how every recovery is written (`hero_stack_regfile`
 * above): it took the fault, so we return and the thread goes on where it was
 * sent. Or it may return with the register file as it was, having declined:
 * Go's, finding the default behind it, puts SIGSEGV back to the default and
 * returns so the access faults again and the process dies at 139 in silence.
 * The access cannot succeed the second time, since nothing can be mapped under
 * the window (it is the platform's own floor, at its head) and nothing moved
 * the pc, so the fault is still to be told, and the arm tells it as it always
 * did, the handler before us having had its say. 0 where there is nobody
 * before us or this platform's register file is not known here: the claim
 * stands then, as it stood before this function. */
static int hero_stack_prior_recovered(int signum, siginfo_t *si, void *ctx) {
    HeroStackRegfile before;
    if (!hero_stack_regfile(ctx, &before)) return 0;
    return hero_stack_call_prior(signum, si, ctx) && hero_stack_regfile_edited(ctx, &before);
}

/* WHAT RAISED THE SIGNAL, ASKED BEFORE ANY ARM READS ITS ADDRESS (defect 3187,
 * 2026-12-08). Every arm of the handler below is keyed on `si_addr`, and the
 * null arm's whole witness is that address under the window; but a SIGSEGV or
 * SIGBUS no access raised carries an address that is none. `kill(getpid(),
 * SIGSEGV)` from a door was told *a null pointer was read through, at offset
 * 0x0* on this Mac and *at offset 0xb* in Linux arm64, a read the program
 * never made: Linux writes the sender's pid where a fault's address goes, and
 * Darwin writes the address of the thread's last exception, 0 after a system
 * call. Three answers, each the platform's own word about this signal:
 *
 *   ACCESS  an access the memory refused raised it, at `si_addr`.
 *   SENT    a process sent it: `kill`, `raise`, `pthread_kill`, `sigqueue`.
 *   UNTOLD  the platform gives no address that is an access's, and cannot
 *           say which of the two it was.
 *   KERNEL  Linux's kernel sent it, `SI_KERNEL`, with no address (defect
 *           3295): neither an access nor a process.
 *
 * LINUX TELLS IT IN `si_code`: at or below 0 a process sent the signal, the
 * kernel's own `SI_FROMUSER` (`SI_USER` 0 for `kill`, `SI_TKILL` -6 for
 * `raise` and `pthread_kill`, `SI_QUEUE` -1 for `sigqueue`, measured in Linux
 * arm64 2026-12-08, SIGSEGV and SIGBUS alike, with `si_addr` the sender's pid
 * every time); `SI_KERNEL` is the kernel's own SIGSEGV with no address. It is
 * what the kernel sends when it cannot write a signal's frame: every
 * architecture's delivery calls `signal_setup_done`, which on a failure calls
 * `force_sigsegv`, which sends SIGSEGV by `force_sig` at `SI_KERNEL`, or ends
 * the process by SIGSEGV with no handler run where the signal it could not
 * deliver was a SIGSEGV itself (read from `kernel/signal.c` of `torvalds/linux`
 * at `0c2bc7e77f8a`, 2026-12-13, and `arch/arm64/kernel/signal.c` calling it).
 * In Linux arm64 it is what a nest of handlers past its stack's end received,
 * a SIGUSR1's and a SIGALRM's alike, `si_addr` 0, before defect 3293's floor
 * (`parts/signest.c`) stopped such a nest. On x86-64 it is also a general
 * protection fault, an address the processor refuses to form
 * (`0x8000000000000000`), whose `si_addr` is 0 (read from the kernel's
 * `do_general_protection`; unrun, since no x86-64 kernel was at hand and the
 * emulated image delivers it as `SEGV_MAPERR`). Other POSIX systems name the
 * two senders in `si_code` itself.
 *
 * DARWIN DOES NOT, SO THE THREAD'S OWN EXCEPTION STATE IS ASKED. Its kernel
 * writes every SIGSEGV and SIGBUS as a fault, whoever sent it: `si_code` 2 and
 * 1, `si_pid` 0, `si_addr` the fault address register, for `kill`, `raise`,
 * `pthread_kill` and another process's `kill` as for a real fault (this Mac,
 * 2026-12-08). What tells them apart is the exception syndrome register the
 * context carries (`__es.__esr`), which the processor writes at every
 * exception the thread takes into the kernel: a refused access writes a data
 * abort (class 0x24, 0x25), an instruction abort (0x20, 0x21) or an alignment
 * fault (0x22, 0x26), and `__es.__far` equal to `si_addr`. Any other class
 * means the thread's last way into the kernel was not an access, a system
 * call's 0x15 for every shape measured, so the signal was sent: `kill`,
 * `raise` and `pthread_kill` of the thread itself, a signal another thread
 * sent while it spun with no exception since its last system call, one
 * another thread or process sent while it slept, and one sent after a page
 * fault the kernel resolved and a system call since, SIGSEGV and SIGBUS each
 * class 0x15 three runs of three.
 *
 * WHAT THE SYNDROME CANNOT TELL, AND THE TWO THINGS DONE WITH IT. A signal
 * another process sends while the thread runs its own code can arrive with
 * the syndrome left over from the processor's last exception, an abort, the
 * address register 0, and so `si_addr` 0, which is a null read's own address
 * (2 runs of a first 3 on this Mac, a load from the stack pointer at the pc;
 * none of 33 after, every one class 0x15). So under the null window an abort is
 * believed only when the instruction at the pc agrees: a load or store whose
 * base register holds an address under the window too, which every null
 * access measured did (a read through `NULL`, at an offset, through an index,
 * a negative offset, a pair, an atomic, `memcpy`, `memset` and `strlen` of
 * `NULL`, at `-O0` and `-O2`), where the leftover state's instruction was a
 * load from the stack pointer. The instruction is read only where `dladdr`
 * finds the pc in a loaded image, whose code is readable; elsewhere, and for
 * an instruction with no base register, the syndrome is believed. And a
 * signal another process sends at the instant the thread comes back from a
 * page fault the kernel resolved arrives with that fault's whole state, the
 * address of the page just mapped and the store that touched it, which is a
 * refused access's state to every question a handler can ask of it (3 runs of
 * 3 under a loop of page faults); the line beneath says so, and it is the
 * fall-through's alone, since nothing maps under the null window. */
enum { HERO_RAISED_ACCESS, HERO_RAISED_SENT, HERO_RAISED_UNTOLD, HERO_RAISED_KERNEL };

static int hero_stack_raised(const siginfo_t *si, void *ctx, uintptr_t pc) {
#if defined(__APPLE__) && defined(__aarch64__)
    ucontext_t *uc = (ucontext_t *)ctx;
    uint32_t ec = ((uint32_t)uc->uc_mcontext->__es.__esr >> 26) & 0x3f;
    uintptr_t far = (uintptr_t)uc->uc_mcontext->__es.__far;
    int data = ec == 0x24 || ec == 0x25;
    int fetch = ec == 0x20 || ec == 0x21;
    if (!data && !fetch && ec != 0x22 && ec != 0x26) return HERO_RAISED_SENT;
    if (far != (uintptr_t)si->si_addr) return HERO_RAISED_UNTOLD;
    if (fetch && pc != far) return HERO_RAISED_UNTOLD;
    Dl_info image;
    if (data && (unsigned long long)far < HERO_NULL_WINDOW && (pc & 3) == 0 && dladdr((void *)pc, &image) != 0) {
        uint32_t ins = *(const uint32_t *)pc;
        /* The load and store group, less the literal loads, which name no base. */
        if ((ins & 0x0A000000u) == 0x08000000u && (ins & 0x3B000000u) != 0x18000000u) {
            unsigned rn = (ins >> 5) & 31;
            uintptr_t base = rn == 31   ? (uintptr_t)uc->uc_mcontext->__ss.__sp
                             : rn == 30 ? (uintptr_t)uc->uc_mcontext->__ss.__lr
                             : rn == 29 ? (uintptr_t)uc->uc_mcontext->__ss.__fp
                                        : (uintptr_t)uc->uc_mcontext->__ss.__x[rn];
            if ((unsigned long long)base >= HERO_NULL_WINDOW) return HERO_RAISED_UNTOLD;
        }
    }
    return HERO_RAISED_ACCESS;
#elif defined(__linux__)
    (void)ctx;
    (void)pc;
    if (si->si_code <= 0) return HERO_RAISED_SENT;
#if defined(SI_KERNEL)
    if (si->si_code == SI_KERNEL) return HERO_RAISED_KERNEL;
#endif
    return HERO_RAISED_ACCESS;
#else
#error "the Heroes runtime does not build for this machine: parts/stack.c tells a sent signal from a refused access on Darwin arm64 and on Linux alone (hero_stack_raised; feature 3172)"
#endif
}

/* The process that sent it, where the platform names one: Linux's `kill`,
 * `sigqueue` and `tgkill` carry the sender's pid; Darwin's SIGSEGV and SIGBUS
 * carry none (`si_pid` 0, above). 0 where none is named. */
static pid_t hero_stack_sender(const siginfo_t *si) {
#if defined(__linux__) && defined(SI_TKILL)
    if (si->si_code != SI_USER && si->si_code != SI_QUEUE && si->si_code != SI_TKILL) return 0;
#elif !defined(__APPLE__)
    if (si->si_code != SI_USER && si->si_code != SI_QUEUE) return 0;
#endif
    return si->si_pid > 0 ? si->si_pid : 0;
}

/* A FAULT THAT IS NOT OURS goes to whoever was there before us, chained with
 * the saved disposition, so a library's write barrier keeps working; what that
 * handler does is its own, a return included, as before.
 *
 * WITH NOBODY BEFORE US IT IS TOLD, THEN ENDED BY ITS OWN SIGNAL (defect 3180,
 * 2026-12-08). Until then the default was put back and the access ran again
 * and died by it, with nothing said: a C door writing a `const` object through
 * a cast died at 138 with both streams empty where `--sanitize` named the
 * door's line, beside a runtime that names a null read and a SIGTRAP. No arm
 * above can say why such an access was refused, so the line says what the
 * handler holds, the signal, the address and the Heroes frame it ran under
 * (`under`, never `in`, for the lease line's reason: the walk names the
 * nearest Heroes frame on the stack, which an optimised C caller may skip), and
 * the status stays the signal's, 128 and its number, as the lease handler
 * keeps a death it did not raise (`parts/os.c`, *DROP THE DISPOSITION IT
 * FOUND*). Panel 104's wild store, eight kibibytes under the stack, is still
 * never read as the stack running out; it is told here, as an access refused.
 *
 * A SIGNAL NO ACCESS RAISED IS TOLD WITH NO ADDRESS (defect 3187, 2026-12-08).
 * `raised` is `hero_stack_raised`'s answer: a sent signal names its sender
 * where the platform gives one and never an address, which a sent signal does
 * not have; an untold one says the system gave none it could trust. The
 * handler sends both here before any arm keyed on the address. What stays
 * false, said: on Darwin a signal another process sends at the instant the
 * thread returns from a page fault the kernel resolved is told as an access
 * refused at the page just mapped, its state being that fault's, whole.
 *
 * RAISED, NOT RUN AGAIN. The access is not run a second time: a sent signal
 * made no access, and running on past it would leave *dying* above a process
 * that went on, as the default put back and returned to did for a SIGSEGV
 * another process sent, exit 0 (measured as C alone on this Mac, 2026-12-08).
 * So the default is put back, the signal let through, and raised, the lease
 * handler's own end (`parts/os.c`, defect 2585), and the process ends inside
 * this handler by the signal it is dying of, as plain C does with no handler.
 *
 * A FAULT OVER A LIVE LEASE SAYS SO, AFTER WHAT IT KNOWS (defect 3408,
 * 2026-12-23). musl's `free` follows the mark that stands before the pointer it
 * is given and faults on it, where macOS's and glibc's raise a signal
 * `parts/os.c` takes, so a lease C freed was told there by its address alone.
 * The address is the surer fact and stays first; the count of leases live and
 * the reason `parts/os.c` gives come after the tail, from that file's one text
 * (`hero_lease_say_live`), and with none live no byte moves. Said of an access
 * refused, of one the system does not place, and of a signal the kernel sent,
 * since on x86-64 that is what an address the processor refuses to form
 * arrives as, musl's mark among them. NOT of a signal a process sent: its
 * sender is the cause and is named, and no access was made, so what was live
 * then explains nothing.
 *
 * NOTHING WHERE THE RUNTIME HAS SPOKEN OR THIS THREAD IS TELLING. A second
 * fault inside another arm's report on this thread (a SIGBUS met in a walk a
 * SIGSEGV began) ends the process by its signal as before, so no line is
 * written into the middle of another; and a fault after the runtime's own
 * report, which `hero_abort` ends, adds nothing to it. */
static void hero_stack_pass_on(HeroStackFault *f, uintptr_t pc, uintptr_t fp, uintptr_t sp, uintptr_t lr, int raised) {
    int signum = f->signum;
    siginfo_t *si = f->si;
    if (!f->asked && hero_stack_runs_code(signum == SIGBUS ? &hero_stack_prev_bus : &hero_stack_prev_segv)) {
        f->ask = HERO_STACK_ASK_TAKES;
        return;
    }
    if (!atomic_load(&hero_stack_telling) && !hero_runtime_spoke) {
        hero_stack_tell_first();
        const char *who = hero_stack_blame(pc, fp, sp, lr);
        const char *name = signum == SIGBUS ? "SIGBUS" : "SIGSEGV";
        if (raised == HERO_RAISED_ACCESS) {
            hero_stack_say("panic: an access to memory was refused at address ");
            hero_stack_say_hex((uintptr_t)si->si_addr);
            if (who != NULL) {
                hero_stack_say(", under ");
                hero_stack_say_heroes_name(who);
            }
            hero_stack_say("\n  The process is dying of ");
            hero_stack_say(name);
            hero_stack_say(", and this runtime did not raise it.\n" HERO_REFUSED_TAIL);
        } else {
            /* No address is named: a sent signal's is none, an untold one's
             * may be none, the kernel's is none (defects 3187 and 3295,
             * `hero_stack_raised` above). */
            hero_stack_say("panic: the process is dying of ");
            hero_stack_say(name);
            pid_t sender = raised == HERO_RAISED_SENT ? hero_stack_sender(si) : 0;
            if (sender == getpid()) {
                hero_stack_say(", raised by this process");
            } else if (sender > 0) {
                /* A process's id, above 0 here, in decimal as `kill` takes it. */
                char pid[24];
                int at = (int)sizeof pid;
                pid[--at] = '\0';
                for (unsigned long u = (unsigned long)sender; u > 0 && at > 0; u /= 10) pid[--at] = (char)('0' + u % 10);
                hero_stack_say(", sent by process ");
                hero_stack_say(pid + at);
            } else if (raised == HERO_RAISED_KERNEL) {
                hero_stack_say(", sent by the kernel");
            }
            if (who != NULL) {
                hero_stack_say(", under ");
                hero_stack_say_heroes_name(who);
            }
            hero_stack_say(", and this runtime did not raise it.\n");
            hero_stack_say(raised == HERO_RAISED_SENT     ? HERO_SENT_TAIL
                           : raised == HERO_RAISED_KERNEL ? HERO_KERNEL_TAIL
                                                          : HERO_UNTOLD_TAIL);
        }
        if (raised != HERO_RAISED_SENT) hero_lease_say_live();
    }
    struct sigaction dfl;
    memset(&dfl, 0, sizeof dfl);
    dfl.sa_handler = SIG_DFL;
    sigaction(signum, &dfl, NULL);
    sigset_t one;
    sigemptyset(&one);
    sigaddset(&one, signum);
    pthread_sigmask(SIG_UNBLOCK, &one, NULL);
    raise(signum);
}

/* THE RECURSION, NOT ONLY THE FRAME THAT RAN OUT (defect 521, panel 199's
 * route (M), 2026-10-09). `climbs(helper(n))` ran out in `helper`, the frame
 * being entered when `sp` crossed the guard, and the line named `helper`
 * alone, where the recursion is `climbs`. What the handler can know cheaply
 * is the walk `hero_stack_blame` already makes: the Heroes functions on the
 * interrupted stack, callee first, and a function the walk meets twice is a
 * recursion by definition, every function between the two its cycle. So the
 * walk is made again, up to `HERO_STACK_SEEN` names, and the first name met
 * twice closes the cycle; where none repeats, nothing is added, and a cycle
 * of the frame already named says nothing the first sentence does not.
 *
 * The link register is the leaf's caller only where it is not the first
 * frame record's own return address, which a function that saved its frame
 * holds twice: counted twice, a caller would read as a cycle of one. On
 * x86-64 the faulting function's caller is never on the chain, and a
 * recursion repeats all the same. Windows has no walk (below), so its line is
 * the first sentence alone.
 *
 * Above a Heroes frame the climb is by the frame records on Linux too (defect
 * 3452): every frame of the program's and of the runtime's keeps one, and no
 * frame of C's stands between two of them on one stack. A callback C calls
 * runs on a stack of the runtime's (`parts/cbstack.c`), whose lowest frame's
 * record leads out of `[lo, hi)`, where the climb ends, and one called from a
 * signal's handler is refused before it runs. */
#define HERO_STACK_SEEN 64

static int hero_stack_names(uintptr_t pc, uintptr_t fp, uintptr_t sp, uintptr_t lr, uintptr_t lo, uintptr_t hi,
                            const char **out) {
    int n = 0;
    uintptr_t first_ret = 0;
    const char *own = hero_stack_symbol(pc);
    int through = HERO_STACK_C_NONE;
    if (hero_stack_is_heroes(own)) {
        out[n++] = own;
    } else {
        /* Out of C's frames first, as `hero_stack_blame_in` steps (defect
         * 3321): the program's function C returns to is the walk's first. */
        uintptr_t ret = 0;
        through = hero_stack_up_through_c(pc, sp, &fp, lr, lo, hi, &ret);
        if (through == HERO_STACK_C_FOUND) out[n++] = hero_stack_symbol(ret - 1);
    }
    if (sp > lo) lo = sp;
    if (through == HERO_STACK_C_NONE && fp >= lo && fp + 16 <= hi && (fp & 7) == 0) {
        first_ret = hero_stack_word(fp + 8);
    }
    if (lr != 0 && lr != first_ret && (through == HERO_STACK_C_NONE || through == HERO_STACK_C_BARE)) {
        const char *caller = hero_stack_symbol(lr - 1);
        if (hero_stack_is_heroes(caller)) out[n++] = caller;
    }
    /* Nothing past where the table ends (defect 3452), as in
     * `hero_stack_blame_in`. */
    if (through == HERO_STACK_C_BARE || through == HERO_STACK_C_PART) return n;
    /* As far as the stack goes, as `hero_stack_blame_in` climbs (defect 3322):
     * frames of C between two of the program's cost a step and add no name. */
    HeroStackAsked asked = {{0}, {0}};
    for (uintptr_t i = 0; i < HERO_STACK_WALK_CEILING && n < HERO_STACK_SEEN; i++) {
        if (fp < lo || fp + 16 > hi || (fp & 7) != 0) break;
        uintptr_t next_fp = hero_stack_word(fp);
        uintptr_t ret = hero_stack_word(fp + 8);
        if (ret == 0) break;
        const char *caller = hero_stack_symbol_asked(&asked, ret - 1);
        if (hero_stack_is_heroes(caller)) out[n++] = caller;
        if (next_fp <= fp) break;
        fp = next_fp;
    }
    return n;
}

/* `, inside the recursion of a, b and c`, in the order they call one another
 * from the cycle's first name by `strcmp`, so a mutual recursion reads the
 * same whichever of its functions ran out; nothing where no name repeats or
 * the cycle is `who` alone. */
static void hero_stack_say_recursion(uintptr_t pc, uintptr_t fp, uintptr_t sp, uintptr_t lr, uintptr_t lo,
                                     uintptr_t hi, const char *who) {
    const char *names[HERO_STACK_SEEN];
    int n = hero_stack_names(pc, fp, sp, lr, lo, hi, names);
    int start = -1, len = 0;
    for (int j = 1; j < n && start < 0; j++) {
        for (int k = 0; k < j; k++) {
            if (strcmp(names[k], names[j]) == 0) {
                start = k;
                len = j - k;
                break;
            }
        }
    }
    if (start < 0 || (len == 1 && strcmp(names[start], who) == 0)) return;
    const char **cycle = names + start;
    int least = 0;
    for (int i = 1; i < len; i++) {
        if (strcmp(cycle[i], cycle[least]) < 0) least = i;
    }
    hero_stack_say(", inside the recursion of ");
    /* Callee first on the walk, so the call order runs down the indices. */
    for (int step = 0; step < len; step++) {
        int at = ((least - step) % len + len) % len;
        if (step > 0) hero_stack_say(step == len - 1 ? " and " : ", ");
        hero_stack_say_heroes_name(cycle[at]);
    }
}

/* WHETHER `pc` IS IN THE PLATFORM'S PROBE ROUTINE, the second witness's third
 * shape (defect 2253, 2026-10-29). Darwin's prologue does not probe a frame
 * larger than a page itself: it loads the frame's size into a register and
 * calls `___chkstk_darwin` before it moves `sp`. Read on this Mac with lldb, in
 * `libsystem_pthread.dylib`: the routine sets `sp` less that size against the
 * stack's lowest address, which it reads from the thread's own record
 * (`TPIDRRO_EL0`), and where the frame does not fit it loads the word just
 * under that address on purpose, so the fault is in the guard with `sp` where
 * the caller left it; where the record cannot tell, it probes every page from
 * `sp` down. Either way each load and store it makes is under `sp` on the
 * thread's own stack, so a fault in the guard whose `pc` is in it is the stack
 * running out however far above `sp` stands, and the wild store panel 104
 * rejected, a store of the program's own, never has its `pc` there.
 *
 * The routine is known by the name `hero_stack_symbol` gives its `pc`, as
 * `hero_stack_blame` knows a Heroes function by its symbol: a premise about
 * the platform, written to fail loudly. Its falsifiers are
 * `tests/golden/run/fixedbugs-2253-*`, which die at 139 again on Darwin the
 * day the routine is renamed. The name is compared past its leading
 * underscores, the C name's and Mach-O's alike. Where the routine's caller
 * saved no frame record yet, `lr` names it (`hero_stack_blame`), which is
 * AArch64's, and Darwin is arm64 alone (feature 3172). */
static int hero_stack_pc_is_probe(uintptr_t pc) {
    const char *name = hero_stack_symbol(pc);
    if (name == NULL) return 0;
    while (*name == '_') name++;
    return strcmp(name, "chkstk_darwin") == 0;
}

/* WHETHER A FAULT AT `addr` IS THE STACK WHOSE LOWEST ADDRESS IS `lo` RUNNING
 * OUT, `sp` and `pc` the interrupted thread's: the fault in the window below
 * `lo`, and the second witness in one of its three shapes. */
static int hero_stack_ran_out(uintptr_t addr, uintptr_t sp, uintptr_t pc, uintptr_t lo) {
    int in_guard = addr >= lo - HERO_STACK_WINDOW && addr < lo;
    int sp_low = sp >= lo - HERO_STACK_WINDOW && sp < lo + 4096;
    /* THE SECOND WITNESS HAS THREE SHAPES, and this file knew one of them until
     * defect 007 and two until defect 2253. A function whose frame is larger
     * than a page does not touch it after moving `sp`: clang's prologue calls
     * `___chkstk_darwin`, which PROBES the frame-to-be while `sp` still stands
     * where the caller left it. (This said until defect 2253 that
     * `-fstack-clash-protection` emits the same loop inline; the loop it emits
     * moves `sp` a page at a time and stores at it, read in Linux's assembly
     * that day, so its fault has `sp` in the guard too, which is `sp_low`.)
     * When a probe reaches the guard, `si_addr` is in the
     * guard and `sp` is a whole frame above it — `heroes check` measured
     * 6,472 bytes, a frame of 8,576 in `grammarexpr.primary` — so `sp_low`
     * said no, the fault went to SIG_DFL, and the compiler died at 139 with
     * nothing on stderr on a legal program. The shape's own witness is the
     * address: a probe lands BELOW `sp` by less than one frame, and the wild
     * store panel 104 rejected (8 KiB under the stack, from a shallow frame)
     * is megabytes below `sp`, so it still re-raises as before. */
    int probing = addr < sp && sp - addr < HERO_STACK_WINDOW;
    /* The third shape, a frame larger than the window whose probe the
     * platform's routine made from a shallow `sp` (above the handler). Asked
     * last, since it names the pc's symbol. */
    int probed = in_guard && !sp_low && !probing && addr < sp && hero_stack_pc_is_probe(pc);
    return in_guard && (sp_low || probing || probed);
}

/* `panic: stack exhausted in <function>`, the walk bounded by the stack that
 * ran out, `[lo, hi)`, and begun from the fault's registers, its stack pointer `sp` among them (defect 3321). */
static _Noreturn void hero_stack_tell_exhausted(uintptr_t pc, uintptr_t fp, uintptr_t sp, uintptr_t lr, uintptr_t lo,
                                                uintptr_t hi) {
    hero_stack_tell_first();
    const char *who = hero_stack_blame_in(pc, fp, sp, lr, lo, hi);
    hero_stack_say("panic: stack exhausted");
    if (who != NULL) {
        hero_stack_say(" in ");
        hero_stack_say_heroes_name(who);
        hero_stack_say_recursion(pc, fp, sp, lr, lo, hi, who);
    }
    hero_stack_say("\n");
    hero_abort();
}

/* A C COROUTINE'S STACK, `makecontext`'s (defect 2870, 2026-11-27; panel
 * 262's compiler-engineer, `so`). WHAT IT REACHES SINCE PANEL 263'S ROUTE
 * (b'') (defect 2913, 2026-11-28): a callback C calls on such a stack runs its
 * Heroes frames on a stack of the runtime's with a guard below it
 * (`parts/cbstack.c`, `hero_cb_bounds_of` below), so a recursion of the
 * program's never reaches here from a coroutine's stack; what does is C's own
 * frames running past it (shape D, C's by spec § 9), a callback run in place
 * (a spawned thread's body, or one entered where no switch is written, any
 * target but x86-64 and AArch64 outside Windows), and a stack no wrapper saw.
 * (Corrected 2026-12-21, defect 3328: until then this sentence named x86-64
 * and Windows as targets with no switch, which both left at step 221p,
 * `aabd61009`, as `parts/thread.c`'s note was corrected to say on
 * 2026-11-29.) The paragraphs below are the rule of 2026-11-27 and stand for
 * those. The guard measured the thread's own stack alone, so a callback
 * recursing past the stack a C library gave its coroutine faulted where no
 * range of this file lay: the fault went on to the default and the program
 * died by it with nothing said, 139 on Linux arm64 and 138 on this Mac, from
 * `malloc` and from `mmap` with a page of no access below, where the same
 * recursion on the thread's own stack says `panic: stack exhausted in
 * so.deep`. A coroutine's stack is one `makecontext` was handed,
 * which the runtime notes as it is (`parts/sigentries.c`, Darwin's
 * `parts/rebind_entries.c`): the range that holds the stack the fault ran on
 * (`hero_stack_ran_out_of` below, defect 3327) is asked the same two
 * witnesses, and the walk is bounded by it.
 *
 * AND PAST THE WINDOW, WHERE THE FRAMES CLIMB INTO THE RANGE. A stack with no
 * page of no access below it, a `malloc`'d one, is run past its lowest
 * address into whatever lies mapped below until the first address that
 * faults: on this Mac a 256 KiB block of the allocator's 4 MiB regions, the
 * fault 4.1 MiB under the block with `sp` at it (lldb, `so` from `malloc`),
 * past the window. There the second witness is the frame chain itself: the
 * fault within the window under `sp` or a page above it, and the frame
 * records from the faulting frame's climbing, each above the one before by
 * less than the window, into the range, which a recursion run out of the range
 * leaves and a wild store or a stack pointer set wild does not. A record read
 * there lies in memory the recursion wrote, and in none but the memory that
 * can be read without a gap up to the range, which is asked first (defect
 * 3327; until then a chain that led anywhere else could fault inside this
 * handler).
 *
 * What it does not reach, said: what lay below a stack with no page of no
 * access is overwritten before the fault (a neighbour's bytes, or the
 * allocator's own), which only C's choice of a guarded stack prevents, and a
 * recursion that ends before the first address that faults ends having
 * written there in silence. On this Mac at `-O2` the same `malloc`'d stack's
 * callback, at an entry before any fault, was refused as run on a thread the
 * program did not start, 20 runs of 20 (the base hung, 3 of 3): the guard
 * that refuses reads one thread-local word this thread set, so the recursion
 * overwrote it (read from the code, the word's address unread), a defect of
 * its own.
 * And a stack no `makecontext` handed out (a library's own switch), which no
 * range names. */
#if defined(__APPLE__)
static bool hero_rebind_range_above(uintptr_t addr, uintptr_t sp, uintptr_t *lo, uintptr_t *hi);
#else
static bool hero_sig_range_above(uintptr_t addr, uintptr_t sp, uintptr_t *lo, uintptr_t *hi);
#endif

/* The most frame records the chain is climbed, each at least 16 bytes: 64 MiB
 * or more of a stack run past its range. */
#define HERO_STACK_CLIMB ((long)1 << 22)

/* Whether the frame records from `fp` climb into `[lo, hi)`: each at or above
 * `from`, aligned and above the one before by less than the window, the first
 * at or above `lo` lying below `hi`. What lies in `[from, lo)` can be read. */
static int hero_stack_climbs(uintptr_t fp, uintptr_t from, uintptr_t lo, uintptr_t hi) {
    for (long i = 0; i < HERO_STACK_CLIMB; i++) {
        if (fp >= lo) return fp + 16 <= hi;
        if (fp < from || fp + 16 > lo || (fp & 7) != 0) return 0;
        uintptr_t next = hero_stack_word(fp);
        if (next <= fp || next - fp >= HERO_STACK_WINDOW) return 0;
        fp = next;
    }
    return 0;
}

/* The end of the memory that can be read without a gap from `from`, no
 * further up than `to`. */
static uintptr_t hero_stack_unbroken(uintptr_t from, uintptr_t to) {
    uintptr_t page = hero_stack_page();
    for (uintptr_t p = (from & ~(page - 1)) + page; p < to && p > from; p += page) {
        if (!hero_stack_readable(p)) return p;
    }
    return to;
}

/* A STACK OF THIS RUNTIME'S OWN that a callback C called ran on (panel 263's
 * route (b''), `parts/cbstack.c`), where it holds `at`: its range. */
static bool hero_cb_bounds_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);

/* THE STACK THE FAULT RAN OUT OF, `[*lo, *hi)` what the walk may read of it;
 * false where this runtime knows none (defect 3327, 2026-12-25). The three
 * kinds it knows are asked together: the thread's own, those its callbacks
 * run on, and those `makecontext` was handed. Until that day each was asked
 * in turn whether its lowest address lay within the window above the fault,
 * and the first that did was the answer, whoever's stack lay in between.
 *
 * The stack is the one holding `at`, the first byte that can be read at or
 * above the stack pointer (`hero_stack_stands`), and the innermost first where
 * a coroutine's range is carved from the thread's own. A range that begins
 * inside a page, `malloc`'s, is held by the whole of that page. Then the
 * witnesses are asked of it. Where `at` is in none, a coroutine's range may
 * have been run past through memory that can be read (defect 2870): it is
 * the nearest above, with no gap between, and either the witnesses hold of it
 * or its frames climb into it.
 *
 * THE WALK READS NO FURTHER THAN THE STACK. A coroutine's range is what C
 * said once, and its memory may since have been given back and hold another's
 * stacks; what it reads ends at the first page that cannot be read, which the
 * guard below every other stack is. And where the kernel answers nothing, a
 * sandbox refusing the question on Darwin, the thread's own stack alone is
 * judged, by its lowest address, and no frame is read. */
static bool hero_stack_ran_out_of(uintptr_t addr, uintptr_t sp, uintptr_t pc, uintptr_t fp, uintptr_t *lo,
                                  uintptr_t *hi) {
    uintptr_t at = hero_stack_stands(sp, HERO_STACK_REACH);
    *lo = *hi = 0;
    if (at == 0) {
        return !hero_stack_readable((uintptr_t)__builtin_frame_address(0)) &&
               hero_stack_ran_out(addr, sp, pc, hero_stack_lo);
    }
    uintptr_t l = 0, h = 0, co_lo = 0, co_hi = 0;
    if (at >= hero_stack_lo && at < hero_stack_hi) {
        l = hero_stack_lo;
        h = hero_stack_hi;
    } else if (!hero_cb_bounds_of(at, &l, &h)) {
        l = h = 0;
    }
#if defined(__APPLE__)
    bool co = hero_rebind_range_above(addr, at, &co_lo, &co_hi);
#else
    bool co = hero_sig_range_above(addr, at, &co_lo, &co_hi);
#endif
    uintptr_t page = hero_stack_page();
    uintptr_t top = 0;
    if (co && ((co_lo & ~(page - 1)) <= at ||
               (h == 0 && co_lo - at <= HERO_STACK_REACH && hero_stack_unbroken(at, co_lo) == co_lo))) {
        int near_sp = addr >= sp ? addr - sp < 4096 : sp - addr < HERO_STACK_WINDOW;
        if (hero_stack_ran_out(addr, sp, pc, co_lo) ||
            (sp < co_lo && near_sp && hero_stack_climbs(fp, at, co_lo, co_hi))) {
            top = co_hi;
        }
    }
    if (top == 0 && h != 0 && hero_stack_ran_out(addr, sp, pc, l)) top = h;
    if (top == 0) return false;
    *lo = at & ~(page - 1);
    *hi = hero_stack_unbroken(at, top);
    return true;
}

/* Whether the handler before us is to be asked of a fault an arm names by its
 * address alone (defect 2558, `hero_stack_foreign` above), said in `f`. */
static int hero_stack_asks(HeroStackFault *f, uintptr_t sp) {
    if (f->asked || !hero_stack_foreign(sp)) return 0;
    if (!hero_stack_runs_code(f->signum == SIGBUS ? &hero_stack_prev_bus : &hero_stack_prev_segv)) return 0;
    f->ask = HERO_STACK_ASK_RECOVERS;
    return 1;
}

/* The fault told, which ends the process, or what is still to be asked of it.
 * Never made part of its caller, whose frame lies on C's stack under the
 * handler of C's it calls. */
__attribute__((noinline)) static void hero_stack_judge(void *fault) {
    HeroStackFault *f = (HeroStackFault *)fault;
    siginfo_t *si = f->si;
    void *ctx = f->ctx;
    f->ask = HERO_STACK_ASK_NOBODY;
    uintptr_t addr = (uintptr_t)si->si_addr;
    uintptr_t pc, fp, sp, lr;
    hero_stack_regs(ctx, &pc, &fp, &sp, &lr);
    /* Every arm below is keyed on the address, so it claims only a signal an
     * access raised: a sent one, or one whose address the platform does not
     * give, goes to the fall-through's words, which name none (defect 3187,
     * `hero_stack_raised` above). */
    int raised = hero_stack_raised(si, ctx, pc);
    if (raised != HERO_RAISED_ACCESS) {
        hero_stack_pass_on(f, pc, fp, sp, lr, raised);
        return;
    }
    uintptr_t lo = 0, hi = 0;
    if (hero_stack_ran_out_of(addr, sp, pc, fp, &lo, &hi)) hero_stack_tell_exhausted(pc, fp, sp, lr, lo, hi);

    /* C past a buffer it was lent (the third witness, declared above). */
    HeroLendFault lend;
    if (hero_lend_fault_at(addr, &lend)) {
        hero_stack_tell_first();
        hero_lend_tell(&lend, hero_stack_say);
        hero_abort();
    }

    /* A CALL THROUGH A NULL FUNCTION POINTER, and its witness is the PC itself
     * (defect 013, 2026-09-05). The program did not touch a bad address: it
     * went to EXECUTE at address zero, and nothing else lands there.
     *
     * `si_addr` cannot be the witness and that is measured, not assumed — the
     * same mistake panel 104 already paid for once with a wild store read as a
     * stack overflow. Four shapes on this Mac, one probe:
     *
     *     a wild store to address 0                si_addr 0  pc NONZERO
     *     a wild read from address 0               si_addr 0  pc NONZERO
     *     a call through a NULL function pointer   si_addr 0  pc ZERO
     *     a call through a garbage pointer         si_addr X  pc NONZERO
     *
     * Three of the four give `si_addr == 0`; exactly one gives `pc == 0`.
     *
     * WHY THIS AND NOT A REFUSAL AT COMPILE TIME. `extern function atexit(f:
     * ptr)` handed `nullptr` is the program that gets here, and the compiler
     * cannot refuse it: `sqlite3_exec(callback: nullptr)` is the SAME
     * declaration and the SAME argument, and it is correct — SQLite documents a
     * null callback as *do not call back*. Whether NULL is legal is a property
     * of the C function, not of the type, and on Windows it is a property of
     * the C library (`atexit(NULL)` is exit 0 there, measured). So the promise
     * §1.12 can keep is not prevention, it is that the program says what
     * happened instead of dying at 139 with an empty stderr — which is exactly
     * what panel 104 did for the stack, in this handler, on this line.
     *
     * The caller is deliberately not named. With `pc == 0` the frame walk's
     * first entry is bogus, and the honest caller is usually C's own — libc's
     * exit machinery for `atexit`, a library's dispatch loop elsewhere — so a
     * name here would point at the wrong file more often than the right one.
     *
     * THE MESSAGE NAMES ITS CAUSES BY EXAMPLE, NOT ONE OF THEM (defect 171,
     * 2026-10-03). It named the callback alone until then, and a program that
     * handed C no callback got it: `own.h`'s `static int32_t (*hook)(int32_t)
     * = 0;` bound as `function hook(x: i32) -> i32` and called, the program's
     * own call going through the header's pointer. A build cannot refuse that
     * binding, and that is measured: a loader's API IS such pointers, volk's
     * `vkCreateInstance` under the API's own name and GLAD's `glad_glClear`
     * behind `#define glClear`, set at run time and called as functions, a
     * correct program that builds and runs today; and a macro over `(*p)` is
     * a function to every question C can ask at compile time. So the address
     * is still the witness, and the sentence says what can reach it.
     *
     * And the address is the only witness, so on a stack this runtime did not
     * measure a handler installed before this one is asked first, and may take
     * the call as its own (defect 2558, `hero_stack_foreign` above). */
    if (pc == 0) {
        if (hero_stack_asks(f, sp)) return;
        hero_stack_tell_first();
        hero_stack_say(HERO_NULL_CALL_SAID);
        hero_abort();
    }

    /* A READ OR WRITE THROUGH A NULL POINTER, and it is defect 013's own
     * shape one argument over (defect 045, 2026-09-15). A handle holding
     * `nullptr` handed to a C function that dereferences it — `getaddrinfo`'s
     * list head before it is filled, a `struct addrinfo *` read for
     * `ai_family` — died at 139 with both streams empty, which is the one
     * thing §1.12 forbids by name.
     *
     * THE WITNESS IS THE ADDRESS AND IT IS MEASURED, not assumed. Four shapes
     * on this Mac, one probe, `si_addr` against the field's own offset:
     *
     *     read `p->a` through NULL          si_addr 0x0   pc NONZERO
     *     read `p->b`, offset 4             si_addr 0x4   pc NONZERO
     *     read a field at offset 72         si_addr 0x48  pc NONZERO
     *     copy the whole struct, `*p`       si_addr 0x0   pc NONZERO
     *
     * Every one lands near zero, at the field's own offset.
     *
     * **THE WINDOW IS 64 KIB AND IT WAS ONE PAGE FOR AN HOUR** (panel 154's
     * completeness critic, the same day). The sentence here read *"the offset
     * of a field is smaller than a page in every struct a header can lay
     * out"*, which is a premise about the world and `.claude/rules/module-shape.md`
     * forbids resting a narrowing on one. It was falsified by three lines of
     * header — `struct bignode { char pad[1048576]; int64_t value; }` reads at
     * offset 1 MiB and died at 139 in silence, at `-O0` — and the seat then
     * laid out 275 records from 21 headers of this SDK and found exactly one
     * over a page: `_opaque_pthread_t`, **8192 bytes**, the struct behind
     * `pthread_t`.
     *
     * 64 KiB is the smallest of the three platforms' own unmappable floors,
     * so it is safe on all three rather than tuned to this one: Darwin's
     * `__PAGEZERO` is 4 GiB here (`otool -l`), Linux's `mmap_min_addr`
     * defaults to 65536, and Windows reserves the low 64 KiB. Panel 104's
     * wild store, eight kibibytes under the stack, is megabytes from here and
     * still re-raises as before, which is the measurement that rule cost and
     * which this clause must not undo.
     *
     * **What it still does not reach, said rather than discovered later**: a
     * hand-written struct whose touched field sits past 64 KiB. No record in
     * this SDK does, measured above; the falsifier is a program that reads one
     * and dies at 139 in silence, and what would close it is each platform's
     * own floor asked of the platform, which needs a measurement on the Linux
     * and Windows machines rather than on this one.
     *
     * WHY THIS AND NOT A REFUSAL AT COMPILE TIME, which is defect 013's
     * paragraph above and it is the same answer: `freeaddrinfo(NULL)` and
     * `sqlite3_close(NULL)` are legal C and real programs call them, so whether
     * NULL is legal is a property of the C FUNCTION and not of the type, and no
     * header states it. The promise §1.12 can keep is not prevention; it is
     * that the program says what happened.
     *
     * The caller is named where the frame walk can find a Heroes function,
     * because unlike the `pc == 0` case the stack here is intact: the fault is
     * inside the C function the program called, and its caller is the author's
     * own line. Nothing is printed when the walk finds no Heroes name, which is
     * a fault raised entirely inside C. (True of the code since 2026-12-21,
     * defect 3324, which made the walk answer a Heroes function or NULL,
     * `hero_stack_blame_in`. Until that day it was false: the arms printed the
     * C function the fault stopped in as the one it was called from, and panel
     * 156's R2 had ordered this sentence corrected to the code; panel 273
     * corrected the code to the sentence instead.)
     *
     * NOTHING UNDER THE SANITIZER, as the file's head already says: ASan
     * installs its own handler and reports `SEGV on unknown address` itself.
     *
     * AND NOT BEFORE THE HANDLER THAT WAS THERE FIRST, ON A STACK THAT IS NOT
     * THE PROGRAM'S (defect 2558): a null read on a goroutine's stack is a
     * fault Go makes on purpose and recovers, so off the stack this runtime
     * measured the handler before us is asked before this arm claims
     * (`hero_stack_foreign` above). */
    /* Before the null arm, because on Darwin arm64 the null window is 4 GiB and
     * the order must not depend on where the kernel mapped the dead region. */
    uintptr_t dead_offset = 0;
    if (hero_handle_dead_at(addr, &dead_offset)) {
        hero_stack_tell_first();
        const char *who = hero_stack_blame(pc, fp, sp, lr);
        hero_stack_say("panic: a dead C handle was used inside C, at offset ");
        hero_stack_say_hex(dead_offset);
        if (who != NULL) {
            hero_stack_say(", called from ");
            hero_stack_say_heroes_name(who);
        }
        hero_stack_say("\n" HERO_DEAD_USE_TAIL);
        hero_abort();
    }
    if ((unsigned long long)addr < HERO_NULL_WINDOW) {
        if (hero_stack_asks(f, sp)) return;
        hero_stack_tell_first();
        const char *who = hero_stack_blame(pc, fp, sp, lr);
        int access = hero_null_access(ctx);
        hero_stack_say(access == HERO_NULL_WRITE  ? "panic: a null pointer was written through, at offset "
                       : access == HERO_NULL_READ ? "panic: a null pointer was read through, at offset "
                                                  : "panic: a null pointer was used, at offset ");
        hero_stack_say_hex(addr);
        if (who != NULL) {
            hero_stack_say(", called from ");
            hero_stack_say_heroes_name(who);
        }
        hero_stack_say(access == HERO_NULL_WRITE  ? "\n" HERO_NULL_WRITE_TAIL
                       : access == HERO_NULL_READ ? "\n" HERO_NULL_READ_TAIL
                                                  : "\n" HERO_NULL_USE_TAIL);
        hero_abort();
    }
    hero_stack_pass_on(f, pc, fp, sp, lr, HERO_RAISED_ACCESS);
}

/* The handler: the fault judged where a report has its room, the handler
 * before ours asked here, on the stack the kernel chose, and what it declined
 * judged again. */
static void hero_stack_handler(int signum, siginfo_t *si, void *ctx) {
    HeroStackFault f = {signum, si, ctx, HERO_STACK_ASK_NOBODY, 0};
    for (;;) {
        if (!hero_stack_apart(hero_stack_judge, &f)) hero_stack_judge(&f);
        if (f.ask == HERO_STACK_ASK_NOBODY || f.asked) return;
        if (f.ask == HERO_STACK_ASK_TAKES ? hero_stack_call_prior(signum, si, ctx)
                                          : hero_stack_prior_recovered(signum, si, ctx)) {
            return;
        }
        f.asked = 1;
    }
}

/* PER THREAD, and nothing here belongs to the process: the bounds are the
 * calling thread's and a signal stack is the calling thread's. Two doors call
 * it, both before the first line of Heroes code runs on the thread —
 * `hero_args_set` for the thread that runs `main`, and `hero_spawn_enter` for
 * every thread this runtime starts.
 *
 * A thread a C LIBRARY made for itself reaches neither door, and that hole is
 * not this file's to close: `parts/thread.c` stops a Heroes function on an
 * unclaimed thread by name (panel 111 R9) before it can recurse at all, so the
 * program says which function C called back rather than running out of a stack
 * nobody measured. Panel 107 left this half open because on 2026-09-04 there was
 * no point on a foreign thread where Heroes code ran first; the milestone that
 * closed two days later built one. */
static void hero_stack_guard_enter(void) {
    if (hero_stack_alt != NULL) return;
    hero_stack_bounds();

    /* 256 KiB rather than SIGSTKSZ, with a guard page of its own below. The
     * size is the same on a worker as on `main` and deliberately so: what runs
     * here is the frame walk, whose appetite is the handler's and not the
     * thread's, and panel 104 measured SIGSTKSZ (8,192 on glibc) as a second
     * overflow inside the first. It is a mapping of its own, so a 512 KiB
     * worker stack is not spent on it.
     *
     * The page is the runtime's one reading of it (`parts/page.c`), and the
     * stack is given only where its guard was set (defect 3108): with the
     * page read as `sysconf`'s -1 cast to `SIZE_MAX`, as a Darwin sandbox
     * refusing `sysctl` reads made it, the mapping was 256 KiB less a byte,
     * the guard's `mprotect` failed EINVAL unread, and the stack began one
     * byte below its mapping with nothing below it to fault on. A thread with
     * no signal stack is the lesser wrong: its overflow ends the program
     * unreported instead of a handler writing past the memory it was given. */
    size_t page = hero_page_size();
    char *mem =
        mmap(NULL, HERO_STACK_ALT_BYTES + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) return;
    if (mprotect(mem, page, PROT_NONE) != 0) {
        munmap(mem, HERO_STACK_ALT_BYTES + page);
        return;
    }
    stack_t ss;
    ss.ss_sp = mem + page;
    ss.ss_size = HERO_STACK_ALT_BYTES;
    ss.ss_flags = 0;
    if (sigaltstack(&ss, &hero_stack_alt_was) != 0) {
        munmap(mem, HERO_STACK_ALT_BYTES + page);
        return;
    }
    hero_stack_alt = mem;
    hero_stack_alt_size = HERO_STACK_ALT_BYTES + page;
}

/* WHERE NO STACK IS SWITCHED; elsewhere whoever waited for the thread gives it
 * back, so that C's destructors have it too (`hero_own_away`,
 * `parts/own_record.c`; defect 3512). Given back by the thread that took it,
 * because 257 KiB per spawn that is
 * never returned is a leak nothing in this project can see: it is the kernel's
 * mapping, not one of this runtime's blocks, so `hero_runtime_check_leaks()`
 * counts none of it and LeakSanitizer on the Linux leg calls a live
 * `sigaltstack` reachable.
 *
 * Taken off first and `munmap` second (`hero_stack_alt_back`), and if the
 * kernel will not take it off the mapping is KEPT: unmapping a stack the kernel
 * still holds a pointer to is precisely the corruption design.md §1.12 forbids,
 * and leaking 257 KiB is the cheaper of the two wrongs. Where C has put another
 * there since, that one stays. */
static void hero_handlers_remade(uintptr_t lo, uintptr_t hi); /* `parts/sighandlers.c` */
__attribute__((unused)) static void hero_stack_guard_leave(void) {
    if (hero_stack_alt == NULL) return;
    stack_t now;
    void *mem = hero_stack_alt;
    size_t size = hero_stack_alt_size;
    uintptr_t lo = (uintptr_t)mem;
    /* Named by nobody before it is unmapped, since a report moves to it
     * (defect 3508). */
    hero_stack_alt = NULL;
    hero_stack_alt_size = 0;
    if (sigaltstack(NULL, &now) == 0) {
        bool ours = (now.ss_flags & SS_DISABLE) == 0 && (uintptr_t)now.ss_sp >= lo && (uintptr_t)now.ss_sp < lo + size;
        if (!ours || hero_stack_alt_back(&hero_stack_alt_was) == 0) {
            hero_handlers_remade(lo, lo + size); /* one parked on it is over (defect 3539) */
            munmap(mem, size);
        }
    }
    hero_stack_lo = 0;
    hero_stack_hi = 0;
}

/* ONCE PER PROCESS: the two dispositions, which `sigaction` sets for every
 * thread at once. The split is the kernel's own and not a convention — a
 * handler is the process's, an alternate stack is the thread's — and reading it
 * the other way is what made this guard silent on every thread but one. */
static void hero_stack_guard_install(void) {
    static int done = 0;
    if (done) return;
    done = 1;
    hero_stack_guard_enter();
    hero_stack_fork_keep();
#if defined(HERO_CFI)
    /* The shared objects whose tables the walk may read, found now, since a
     * handler may not ask the loader (`parts/cfi.c`, defect 3323). */
    hero_cfi_objects_take();
#endif

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = hero_stack_handler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    hero_stack_held(&sa.sa_mask);
    if (sigaction(SIGSEGV, &sa, &hero_stack_prev_segv) != 0) return;
    if (sigaction(SIGBUS, &sa, &hero_stack_prev_bus) != 0) return;
}

#else

/* WINDOWS. A vectored exception handler, registered LAST so a library that
 * uses structured exceptions sees the fault first (panel 104's pragmatist,
 * from Rust's `sys/pal/windows/stack_overflow.rs`, read 2026-09-03). `SetThreadStackGuarantee`
 * reserves stack for the handler to run on; without it there is one page. The
 * message is written with `_write`, never `fprintf`. There is no frame walk
 * here yet — `SymFromAddr` needs dbghelp initialised before the fault and a
 * PDB beside the binary, and neither is measured on the box today — so the
 * line names the failure and not the function; the site's copy says so. */
#include <windows.h>
#include <io.h>

/* Through `hero_stderr_put` (`parts/panic.c`), as `hero_stack_say` writes on
 * POSIX: every byte out, a piece at a time, past stderr's locks, and never
 * waiting on a reader that takes nothing (defect 2606). It looped on `_write`
 * until then, which waits on the descriptor's lock a blocked writer holds. */
static void hero_stack_veh_say(const char *s) { hero_stderr_put(s, strlen(s)); }

/* The POSIX arm's `hero_stack_say_hex`, through the same writer: the same
 * digits, from the one writer above the platform split. */
static void hero_stack_veh_say_hex(uintptr_t v) {
    char buf[HERO_HEX_BUF];
    hero_stack_hex(v, buf);
    hero_stack_veh_say(buf);
}

/* The end of every stop a vectored handler tells, past the flag above, and
 * it enters no walk of the calls, as the sanitizer's arm's does and for its
 * reason (defect 3252). A stack run out is told from the rescue stack
 * (defect 3319, above), whose room is the runtime's; every other stop here
 * stands on a stack that did not run out. */
static _Noreturn void hero_stack_veh_abort(void) {
    atomic_store(&hero_stack_handler_stop, 1);
    hero_abort_said();
}

/* A stack run out, told: on the rescue stack where the handler could send the
 * thread there, else where it stands. */
static _Noreturn void hero_stack_veh_exhausted(void) {
    hero_stack_tell_first();
    hero_stack_veh_say("panic: stack exhausted\n");
    hero_stack_veh_abort();
}

static LONG hero_stack_veh_faults(EXCEPTION_POINTERS *ep);

/* The handler the system calls, its frame the one thing it puts on a stack
 * run out (defect 3319): every other arm, and their locals, in
 * `hero_stack_veh_faults`, never inlined here. */
static LONG WINAPI hero_stack_veh(EXCEPTION_POINTERS *ep) {
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_STACK_OVERFLOW) {
        if (hero_stack_rescue_to(ep, hero_stack_veh_exhausted)) return EXCEPTION_CONTINUE_EXECUTION;
        hero_stack_veh_exhausted();
    }
    return hero_stack_veh_faults(ep);
}

__attribute__((noinline)) static LONG hero_stack_veh_faults(EXCEPTION_POINTERS *ep) {
    /* THE POSIX HALF'S WITNESS, IN WINDOWS' OWN VOCABULARY (defect 013,
     * 2026-09-05). `ExceptionAddress` is where the program was EXECUTING,
     * which is the PC — the address it TOUCHED is `ExceptionInformation[1]`,
     * and that one is zero for three different faults, which is exactly why
     * the POSIX handler above reads the PC and not `si_addr`.
     *
     * `atexit(NULL)` is the WRONG test on this platform and that is measured:
     * it is exit 0 here because the CRT checks, while the same program
     * segfaults on macOS and hits a glibc assertion on Linux. The witness that
     * reaches address zero on all three is a `qsort` whose comparator is
     * `nullptr`, which no C library checks. */
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
        && (uintptr_t)ep->ExceptionRecord->ExceptionAddress == 0) {
        hero_stack_tell_first();
        hero_stack_veh_say(HERO_NULL_CALL_SAID);
        hero_stack_veh_abort();
    }

    /* THE OTHER POSIX WITNESS, AND WINDOWS HAD NO ARM FOR IT UNTIL 2026-09-16
     * (panel 156 R4, built and measured on the box). The arm above reads
     * `ExceptionAddress`, which is the PC, so it catches a null pointer being
     * CALLED. A null pointer READ THROUGH has a perfectly valid PC inside the C
     * function doing the reading, and the address it TOUCHED is
     * `ExceptionInformation[1]` — the field the paragraph above already names
     * while explaining why the POSIX arm reads the PC and not `si_addr`. With no
     * arm testing it the exception fell to `EXCEPTION_CONTINUE_SEARCH` and the
     * process died at **139 with both streams empty**, measured, which is what
     * design.md §1.12 forbids by name and what defect 045 was filed to end. So
     * defect 045's repair never reached this platform at all.
     *
     * `NumberParameters >= 2` first, because Microsoft documents the array as
     * undefined for most exception codes and `NumberParameters` as how many
     * elements are defined. `[0]` is the access type — 0 read, 1 write, 8 DEP —
     * which POSIX's `si_addr` cannot tell us; it is deliberately not read here,
     * because a null WRITE is the same defect and takes the same sentence.
     *
     * No frame walk, for the reason the file's head already gives: `SymFromAddr`
     * needs dbghelp initialised before the fault and a PDB beside the binary,
     * and neither is measured on the box. The sentence and the offset are the
     * contract (panel 156 R1) and `called from` is best effort, so this arm is
     * complete without a name rather than missing one. */
    /* The dead region, as the POSIX arm reads it and before the null arm for
     * its reason, and in the POSIX arm's sentence: the offset into the region
     * is `ExceptionInformation[1]` less the region's base, as `si_addr` less it
     * is there. It said no offset until defect 115, with a comment that gave
     * the null arm's reason for having no FRAME as a reason for having no
     * OFFSET, and marked the arm unrun; the box then printed the line without
     * `at offset 0x0` and `run/`'s golden for it went red there alone. No
     * `called from`, for the frame walk's reason at the head of this file. */
    /* C past a buffer it was lent, the POSIX arm's third witness, at the
     * address Windows names as the one touched; `[0]` would say read or write,
     * and the sentence covers both, as it must on POSIX. */
    HeroLendFault lend;
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
        && ep->ExceptionRecord->NumberParameters >= 2
        && hero_lend_fault_at((uintptr_t)ep->ExceptionRecord->ExceptionInformation[1], &lend)) {
        hero_stack_tell_first();
        hero_lend_tell(&lend, hero_stack_veh_say);
        hero_stack_veh_abort();
    }
    uintptr_t dead_offset = 0;
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
        && ep->ExceptionRecord->NumberParameters >= 2
        && hero_handle_dead_at((uintptr_t)ep->ExceptionRecord->ExceptionInformation[1], &dead_offset)) {
        hero_stack_tell_first();
        hero_stack_veh_say("panic: a dead C handle was used inside C, at offset ");
        hero_stack_veh_say_hex(dead_offset);
        hero_stack_veh_say("\n" HERO_DEAD_USE_TAIL);
        hero_stack_veh_abort();
    }
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
        && ep->ExceptionRecord->NumberParameters >= 2
        && (unsigned long long)ep->ExceptionRecord->ExceptionInformation[1] < HERO_NULL_WINDOW) {
        hero_stack_tell_first();
        /* The offset is half the contract (panel 156 R1: the sentence and the
         * offset are what a reader may rely on, and `called from` is best
         * effort), so it is written here rather than left to the platform with
         * a frame walk, in the digits both platforms share. */
        /* Read or written, the record's first parameter says: 0 a read, 1 a
         * write, 8 a fetch the data execution prevention refused (Microsoft's
         * documentation of `EXCEPTION_RECORD`; unrun on the box, the CI's
         * Windows leg judging the case), a fetch said as a use (defect 3194). */
        ULONG_PTR how = ep->ExceptionRecord->ExceptionInformation[0];
        hero_stack_veh_say(how == 1   ? "panic: a null pointer was written through, at offset "
                           : how == 0 ? "panic: a null pointer was read through, at offset "
                                      : "panic: a null pointer was used, at offset ");
        hero_stack_veh_say_hex((uintptr_t)ep->ExceptionRecord->ExceptionInformation[1]);
        hero_stack_veh_say(how == 1   ? "\n" HERO_NULL_WRITE_TAIL
                           : how == 0 ? "\n" HERO_NULL_READ_TAIL
                                      : "\n" HERO_NULL_USE_TAIL);
        hero_stack_veh_abort();
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

/* A FAULT NO ARM NAMES, ON WINDOWS (defect 3180, 2026-12-08): the POSIX arm's
 * `hero_stack_pass_on`, in this platform's vocabulary. An access violation no
 * arm above claims, and an in-page error, the platform's SIGBUS (a page of a
 * mapped file that could not be read), fell to `EXCEPTION_CONTINUE_SEARCH` and
 * ended the process with nothing said.
 *
 * TOLD BY THE FILTER OF LAST RESORT, NEVER BY THE VECTORED HANDLER, for
 * `parts/os.c`'s reason with a trap: a vectored handler runs before any
 * `__try` in C, and a `__try` may recover an access violation (a library
 * probing memory it may not own), so *dying* said there could stand above a
 * process that goes on; the filter runs only when nothing did. It calls the
 * filter it found first, as that file's does, and says nothing where that
 * filter sent the thread on. Then `EXCEPTION_CONTINUE_SEARCH`, so the process
 * ends with the exception's own status, as it did. No frame is named, for the
 * walk's reason at this arm's head. `parts/os.c` installs its filter after
 * this one and calls it first, so a trap's line and this one never meet.
 *
 * Written from the POSIX arm and from `parts/os.c`'s filter, which the box
 * measured for a trap (2026-09-24). Read on the box in defect 3419's fault
 * cases, `panic: an access to memory was refused` and status 0xC0000005 at
 * `-O0` and `-O2` under clang 23.1.1 and 20.1.8, on 2026-12-24 and again on
 * 2026-12-25; until then this said it was unrun there. */
static LPTOP_LEVEL_EXCEPTION_FILTER hero_stack_prev_filter = NULL;

static LONG WINAPI hero_stack_last_chance(EXCEPTION_POINTERS *ep) {
    LONG verdict = EXCEPTION_CONTINUE_SEARCH;
    if (hero_stack_prev_filter != NULL) verdict = hero_stack_prev_filter(ep);
    if (verdict == EXCEPTION_CONTINUE_EXECUTION) return verdict;
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code != EXCEPTION_ACCESS_VIOLATION && code != EXCEPTION_IN_PAGE_ERROR) return verdict;
    if (hero_runtime_spoke || atomic_load(&hero_stack_telling)) return verdict;
    hero_stack_tell_first();
    hero_stack_veh_say("panic: an access to memory was refused");
    if (ep->ExceptionRecord->NumberParameters >= 2) {
        hero_stack_veh_say(" at address ");
        hero_stack_veh_say_hex((uintptr_t)ep->ExceptionRecord->ExceptionInformation[1]);
    }
    hero_stack_veh_say(code == EXCEPTION_ACCESS_VIOLATION
                           ? "\n  The process is dying of exception 0xC0000005, an access violation, and this runtime did not raise it.\n"
                           : "\n  The process is dying of exception 0xC0000006, a page that could not be read in, and this runtime did not raise it.\n");
    hero_stack_veh_say(HERO_REFUSED_TAIL);
    hero_lease_say_live();
    return verdict;
}

/* PER THREAD, like the POSIX arm above and for the same reason: the guarantee
 * reserves stack for the handler to run in, and it is asked for on the thread
 * that will need it. There is no alternate stack to give back, so `leave` is
 * empty and says so rather than not existing.
 *
 * WHAT THIS PLATFORM ALREADY DID, MEASURED 2026-09-06 ON THE BOX rather than
 * assumed: the same recursion on a spawned thread was ALREADY `panic: stack
 * exhausted`, exit 127, before this change — because `AddVectoredExceptionHandler`
 * registers with the PROCESS and every thread's fault walks that list, where
 * `sigaltstack` and the bounds are the thread's. So Windows was never the
 * platform this milestone repairs, and the guarantee below is the robust
 * direction (CLAUDE.md §12) rather than a repair: without it a worker has one
 * page to run the handler in, which was enough for this message today and is
 * not a promise the OS makes. */
static void hero_stack_guard_enter(void) {
    ULONG guarantee = HERO_STACK_GUARANTEE;
    SetThreadStackGuarantee(&guarantee);
}

__attribute__((unused)) static void hero_stack_guard_leave(void) {}

static void hero_stack_guard_install(void) {
    static int done = 0;
    if (done) return;
    done = 1;
    hero_stack_guard_enter();
    hero_stack_need_read();
    hero_stack_rescue_make();
    AddVectoredExceptionHandler(0, hero_stack_veh);
    hero_stack_prev_filter = SetUnhandledExceptionFilter(hero_stack_last_chance);
}

#endif
