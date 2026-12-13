/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigjump_keep.c — the bytes the runtime's `swapcontext` keeps on the
 * stack, held off it while the swap is away and put back before they are
 * read (defect 3214; design.md §1.12). Linux and every POSIX system but
 * Darwin, beside `sigjump_save.c`, whose wrapper calls it; needs
 * `sigguard.c` (the entries of assembly) and `sigentries.c` (the stacks).
 *
 * WHAT A SWAP ADDS TO THE STACK. glibc's own `swapcontext` leaves nothing
 * there: it saves the caller's registers, its stack pointer and the address
 * it returns to in the context, and the load that resumes it reads that
 * context alone (x86-64 and arm64). The runtime's is an entry of assembly and
 * a wrapper in C (`sigjump_save.c`), whose frames stand below the program's
 * stack pointer while the swap is away and are read again when it returns:
 * the wrapper's locals, saved registers and stack guard, the entry's frame
 * record, and the address back into the program. A program that writes the
 * stack below a context it swapped away from writes over them, where C alone
 * writes over nothing it reads again. Measured (round 270, panel 255's `gr`:
 * a handler on the thread's own stack swaps to a context its runner took
 * above it, the runner moves 64 KiB below and resumes it): at `-O2`, with the
 * flags every unit takes on Linux, whose `-fstack-clash-protection` probes the
 * runner's 64 KiB frame with a zero every 4 KiB (`movq $0, (%rsp)`, `str xzr,
 * [sp]`), the handler moved through 256 places 16 bytes apart: C alone called
 * the callback at all 256 in Linux arm64 and in the emulated x86-64 image;
 * the runtime ended at x86-64's place 1552 in a null read in `swapcontext`,
 * the zero on the wrapper's saved frame pointer (the CI's red of round 269,
 * defect 3214), at 1504 in the stack guard's words, and at arm64's 2336 in
 * the guard's. A runner zeroing its whole 64 KiB, which C alone survives at
 * `-O0` and `-O2` on both, ended every run in the guard's words. (C alone
 * built with `-fsanitize=address` died of that runner too, at pc 0 on x86-64
 * and of SIGILL on arm64: the sanitizer's own `swapcontext`, which this
 * runtime's displaces, keeps a frame there as well.) With this file, the 256
 * places and the zeroing runner end in the program's own words on both.
 *
 * SO A SWAP KEEPS THEM. Just before the C library's `swapcontext`, a helper
 * of assembly (`hero_ctx_swap_kept`) copies its own frame and every frame up
 * to the program's return address, `[lo, hi)`, into a keep, and carries the
 * keep and its generation across the switch in two callee-saved registers,
 * which the C library saves in the context and loads back with it; when the
 * swap returns, before any of those bytes is read, the keep is copied back
 * over them. Only the runtime's bytes are kept: the program's frames, from
 * `hi` up, are the program's, as in C alone.
 *
 * WHICH SWAPS. One made through an entry of assembly (x86-64 and arm64,
 * `sigguard.c`'s HERO_SIG_ENTRY_ASM), on a thread this runtime claimed, from
 * the thread's own stack or its alternate signal stack, the stacks a program
 * runs on again above a context it swapped away from there. A swap from a
 * range `makecontext` was handed keeps nothing: the coroutine alone runs on
 * its stack, and a scheduler's coroutines would otherwise hold every keep.
 * Where no entry of assembly stands (glibc's other architectures,
 * `HERO_SIG_ENTRY_IN_C`) the wrapper's frames are read as before. Darwin's
 * own `swapcontext` keeps its frame on the stack (a runner zeroing its 64 KiB
 * killed C alone on this Mac, exit 139 at `-O0` and `-O2`), so Darwin's route
 * keeps what the C library keeps.
 *
 * THE KEEPS ARE A POOL of HERO_CTX_KEEPS shared by the process, since a
 * context may be resumed on another thread, each of HERO_CTX_KEEP_WORDS
 * words, above the frames measured (the wrapper's own frame: 248 and 288
 * bytes at `-O2` on x86-64 and arm64, 520 and 544 at `-O0`, 1,512 and 2,288
 * at `-O0` under the sanitizer, Debian clang 22.1.8's `-fstack-usage`). A keep
 * is taken free, else the one taken longest ago is taken over, and each
 * taking moves its generation; a swap whose keep was taken over, or whose
 * frames did not fit, finds no generation of its own and reads its frames as
 * before this defect: a cost to the oldest swap, never a wrong byte put back.
 * The bytes are read into the returning call's own frame and the generation
 * asked again before one is written back, so a keep taken over while it is
 * read is never half put back. Never the C library's `memcpy`: under
 * AddressSanitizer the frames' shadow may still hold an abandoned frame's
 * redzones, which its checked copy reads as an overflow (`sigguard.c`'s note,
 * cleared in the shadow for the same reason); volatile words, which no
 * compiler turns into a call. */

#if !defined(_WIN32) && !defined(__APPLE__)

#define HERO_CTX_KEEPS 32
/* UNDER MemorySanitizer, which no build of `heroes` asks and the CI's
 * instrument leg does (task 3171, `tests/harness/msan.hero`), the wrapper's
 * frame is larger than any above: 4,000 bytes at `-O0` in Linux arm64
 * (Debian clang 22.1.8's `-fstack-usage`, 2026-12-11), past the 3,072 the
 * keep holds, so a swap kept nothing and the wrapper read, after it, what a
 * program running below the context had written there
 * (`run/fixedbugs-2702-a-handler-swapped-away-from-and-resumed-after-it-was-
 * left-form-0-on-the-own-stack-is-refused` and its form 2, the sanitizer's
 * report at the wrapper's first read of its own `own`). Twice that build's
 * frame. */
#if defined(__has_feature)
#  if __has_feature(memory_sanitizer)
#    define HERO_CTX_KEEP_WORDS 1024
#  endif
#endif
#if !defined(HERO_CTX_KEEP_WORDS)
#  define HERO_CTX_KEEP_WORDS 384
#endif

/* `state` is the generation times two, plus one while a swap holds the
 * keep; `stamp` when it was last taken. */
typedef struct {
    _Atomic uint64_t state;
    _Atomic uint64_t stamp;
    _Atomic uintptr_t lo;
    _Atomic uintptr_t n;
    uintptr_t words[HERO_CTX_KEEP_WORDS];
} HeroCtxKeep;

static HeroCtxKeep hero_ctx_keeps[HERO_CTX_KEEPS];
static _Atomic uint64_t hero_ctx_keep_clock = 0;

/* The keep a swap took and its generation, none where it took none. Two
 * words, returned in two registers on both architectures. */
typedef struct {
    HeroCtxKeep *keep;
    uint64_t gen;
} HeroCtxKept;

/* The keep taken for the frames `[lo, hi)`, free first, else the one taken
 * longest ago, claimed by its state; the frames copied into it. None where
 * no frames are named, where they do not fit, or where every claim was lost
 * to another thread's. */
__attribute__((used, visibility("hidden"), noinline, no_sanitize("address"))) HeroCtxKept
hero_ctx_keep_take(uintptr_t lo, uintptr_t hi) {
    HeroCtxKept kept = {NULL, 0};
    if (hi <= lo || ((hi - lo) & 7) != 0 || (hi - lo) / 8 > HERO_CTX_KEEP_WORDS) return kept;
    uint64_t now = atomic_fetch_add_explicit(&hero_ctx_keep_clock, 1, memory_order_relaxed) + 1;
    for (int attempt = 0; attempt < 4 && kept.keep == NULL; attempt += 1) {
        HeroCtxKeep *pick = NULL;
        uint64_t seen = 0, oldest = UINT64_MAX;
        for (int i = 0; i < HERO_CTX_KEEPS; i += 1) {
            uint64_t s = atomic_load_explicit(&hero_ctx_keeps[i].state, memory_order_relaxed);
            uint64_t at = atomic_load_explicit(&hero_ctx_keeps[i].stamp, memory_order_relaxed);
            if ((s & 1) == 0) {
                pick = &hero_ctx_keeps[i];
                seen = s;
                break;
            }
            if (at < oldest) {
                oldest = at;
                pick = &hero_ctx_keeps[i];
                seen = s;
            }
        }
        if (pick == NULL) break;
        uint64_t next = ((seen >> 1) + 1) * 2 + 1;
        if (atomic_compare_exchange_strong_explicit(&pick->state, &seen, next, memory_order_acq_rel,
                                                    memory_order_relaxed)) {
            kept.keep = pick;
            kept.gen = next >> 1;
        }
    }
    if (kept.keep == NULL) return kept;
    uintptr_t n = (hi - lo) / 8;
    atomic_store_explicit(&kept.keep->stamp, now, memory_order_relaxed);
    atomic_store_explicit(&kept.keep->lo, lo, memory_order_relaxed);
    atomic_store_explicit(&kept.keep->n, n, memory_order_relaxed);
    const volatile uintptr_t *from = (const volatile uintptr_t *)lo;
    volatile uintptr_t *into = kept.keep->words;
    for (uintptr_t i = 0; i < n; i += 1) into[i] = from[i];
    return kept;
}

/* The swap that took `keep` at generation `gen` has returned, its stack
 * pointer `lo` again: its frames put back, read first into this call's own
 * frame and written only where the keep is still that generation's and was
 * taken at `lo`, then the keep given back, its generation kept, so a second
 * return into the same context puts back the same bytes while no other swap
 * has taken it. Nothing where the swap took none. */
__attribute__((used, visibility("hidden"), noinline, no_sanitize("address"))) void
hero_ctx_keep_back(HeroCtxKeep *keep, uint64_t gen, uintptr_t lo) {
    if (keep == NULL || gen == 0) return;
    if ((atomic_load_explicit(&keep->state, memory_order_acquire) >> 1) != gen) return;
    uintptr_t at = atomic_load_explicit(&keep->lo, memory_order_relaxed);
    uintptr_t n = atomic_load_explicit(&keep->n, memory_order_relaxed);
    if (at != lo || n == 0 || n > HERO_CTX_KEEP_WORDS) return;
    uintptr_t copy[HERO_CTX_KEEP_WORDS];
    const volatile uintptr_t *from = keep->words;
    volatile uintptr_t *mine = copy;
    for (uintptr_t i = 0; i < n; i += 1) mine[i] = from[i];
    atomic_thread_fence(memory_order_acquire);
    uint64_t held = atomic_load_explicit(&keep->state, memory_order_relaxed);
    if ((held >> 1) != gen) return;
    volatile uintptr_t *into = (volatile uintptr_t *)lo;
    for (uintptr_t i = 0; i < n; i += 1) into[i] = mine[i];
    if ((held & 1) != 0) {
        atomic_compare_exchange_strong_explicit(&keep->state, &held, held - 1, memory_order_release,
                                                memory_order_relaxed);
    }
}

#if defined(HERO_SIG_ENTRY_ASM) && (defined(__x86_64__) || defined(__aarch64__))

/* From the entry's two words to the top of its frame, the program's return
 * address included (`sigjump_save.c`'s entries): x86-64 pushes the frame
 * pointer and the two contexts under the return address, arm64 keeps the
 * frame record under the two. */
#if defined(__x86_64__)
#define HERO_CTX_ENTRY_TOP 32
#else
#define HERO_CTX_ENTRY_TOP 16
#endif

/* How far under the wrapper's stack pointer the helper below stands when it
 * calls the C library, which saves that stack pointer in the context: x86-64
 * the return address and five registers, arm64 its 48-byte frame. Route A's
 * record of the save names a frame under it (`sigjump_record.c`, a bound
 * below the true target). */
#define HERO_CTX_KEPT_FRAME 48

/* The top of the frames a swap through the entry whose words are `slots`
 * keeps, 0 where it keeps none (above, which swaps). */
static uintptr_t hero_ctx_keep_top(const HeroSignalStack *own, volatile uintptr_t *slots) {
    if (own == NULL || slots == NULL) return 0;
    uintptr_t at = (uintptr_t)slots, lo = 0, hi = 0;
    if (hero_sig_live_range(at, &lo, &hi)) return 0;
    bool thread = at >= own->lo && at < own->hi;
    if (!thread && !(hero_sig_alt_now(&lo, &hi) && at >= lo && at < hi)) return 0;
    return at + HERO_CTX_ENTRY_TOP;
}

/* The C library's `swapcontext`, `real`, called with the frames from this
 * helper's stack pointer to `hi` kept (none where `hi` is 0). Its frame is a
 * record the delivery walk reads through to the wrapper's (`sigguard.c`,
 * HERO_SIG_SWITCH_WALK), and the keep and its generation ride in rbx and
 * r12, x19 and x20, which the C library saves in the context; x86-64 lands
 * after the call with a branch target, as a call to glibc's declaration with
 * `__INDIRECT_RETURN` would. */
int hero_ctx_swap_kept(hero_ctx_swap_fn real, ucontext_t *oucp, const ucontext_t *ucp, uintptr_t hi);
#if defined(__x86_64__)
__asm__(".text\n.p2align 4\n"
        ".globl hero_ctx_swap_kept\n.hidden hero_ctx_swap_kept\n.type hero_ctx_swap_kept, @function\n"
        "hero_ctx_swap_kept:\n"
        "  push %rbp\n"
        "  mov %rsp, %rbp\n"
        "  push %rbx\n"
        "  push %r12\n"
        "  push %r13\n"
        "  push %r14\n"
        "  mov %rdi, %r12\n"
        "  mov %rsi, %r13\n"
        "  mov %rdx, %r14\n"
        "  mov %rsp, %rdi\n"
        "  mov %rcx, %rsi\n"
        "  call hero_ctx_keep_take\n"
        "  mov %rax, %rbx\n"
        "  mov %r12, %rax\n"
        "  mov %rdx, %r12\n"
        "  mov %r13, %rdi\n"
        "  mov %r14, %rsi\n"
        "  call *%rax\n"
        "  endbr64\n"
        "  mov %eax, %r13d\n"
        "  mov %rbx, %rdi\n"
        "  mov %r12, %rsi\n"
        "  mov %rsp, %rdx\n"
        "  call hero_ctx_keep_back\n"
        "  mov %r13d, %eax\n"
        "  pop %r14\n"
        "  pop %r13\n"
        "  pop %r12\n"
        "  pop %rbx\n"
        "  pop %rbp\n"
        "  ret\n"
        ".size hero_ctx_swap_kept, .-hero_ctx_swap_kept\n");
#else
__asm__(".text\n.p2align 2\n"
        ".globl hero_ctx_swap_kept\n.hidden hero_ctx_swap_kept\n.type hero_ctx_swap_kept, %function\n"
        "hero_ctx_swap_kept:\n"
        "  stp x29, x30, [sp, #-48]!\n"
        "  mov x29, sp\n"
        "  stp x19, x20, [sp, #16]\n"
        "  stp x21, x22, [sp, #32]\n"
        "  mov x20, x0\n"
        "  mov x21, x1\n"
        "  mov x22, x2\n"
        "  mov x0, sp\n"
        "  mov x1, x3\n"
        "  bl hero_ctx_keep_take\n"
        "  mov x19, x0\n"
        "  mov x9, x20\n"
        "  mov x20, x1\n"
        "  mov x0, x21\n"
        "  mov x1, x22\n"
        "  blr x9\n"
        "  mov x21, x0\n"
        "  mov x0, x19\n"
        "  mov x1, x20\n"
        "  mov x2, sp\n"
        "  bl hero_ctx_keep_back\n"
        "  mov x0, x21\n"
        "  ldp x21, x22, [sp, #32]\n"
        "  ldp x19, x20, [sp, #16]\n"
        "  ldp x29, x30, [sp], #48\n"
        "  ret\n"
        ".size hero_ctx_swap_kept, .-hero_ctx_swap_kept\n");
#endif

#else

#define HERO_CTX_KEPT_FRAME 0

static uintptr_t hero_ctx_keep_top(const HeroSignalStack *own, volatile uintptr_t *slots) {
    (void)own;
    (void)slots;
    return 0;
}

/* No entry of assembly: the C library's own called from the wrapper's frame,
 * as before this defect. */
static int hero_ctx_swap_kept(hero_ctx_swap_fn real, ucontext_t *oucp, const ucontext_t *ucp, uintptr_t hi) {
    (void)hi;
    return real(oucp, ucp);
}

#endif

#endif
