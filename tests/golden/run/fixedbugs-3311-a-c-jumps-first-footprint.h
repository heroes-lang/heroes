/* Defect 3311: the bytes the first C jump of each name out of a callback
 * writes below the frame it is made from, held to the room
 * `fixedbugs-a-fibre-burnt-low.h` leaves a fibre under such a jump,
 * `FB_ABOVE`, read from that header here so the two cannot drift apart: a
 * fibre carved with that room under a jump that writes deeper is overwritten
 * there, and nothing tells it.
 *
 * Task 3015's item 4 instrument (`docs/measurements/task-3015/item4/jf.h`),
 * three names: `jr_run(cb, kind)` saves a point, then calls `jr_mid`, whose
 * frame holds 8 KiB so the landing's own calls stand far above what is
 * counted, and which calls the program back. The callback calls `jr_jump`,
 * which reads its own stack pointer, fills the `JR_BELOW` bytes under it with
 * `JR_FILL` by a loop that calls nothing, and jumps to the point by
 * `longjmp`, `_longjmp` or `siglongjmp` (`kind` 0, 1 or 2), over the
 * callback's frames, each name's first jump in the process. At the landing
 * `jr_count` finds the lowest filled byte that changed: `jr_depth()`, from
 * the jump's stack pointer down to it, -1 where nothing landed.
 *
 * The first call through a lazily bound entry is what wrote 3.3 KiB on Linux
 * x86-64: glibc's resolver saves the extended registers below the stack
 * pointer (`_dl_runtime_resolve_xsavec`). AArch64 and x86-64 System V, the
 * burnt-low header's platforms. The fill and the count are not instrumented
 * by AddressSanitizer: they read and write below the stack pointer, which no
 * frame holds. */
#include "fixedbugs-a-fibre-burnt-low.h"
#include <setjmp.h>
#include <stdint.h>

typedef int64_t (*jr_cb_t)(int64_t);

#define JR_BELOW ((uintptr_t)32 << 10)
#define JR_FILL ((unsigned char)0xA5)

static jmp_buf jr_point;
static sigjmp_buf jr_sigpoint;
static int jr_kind;
static uintptr_t jr_sp;
static int64_t jr_depth_seen = -1;

#if defined(__x86_64__)
#define JR_READ_SP(sp) __asm__ volatile("mov %%rsp, %0" : "=r"(sp))
#else
#define JR_READ_SP(sp) __asm__ volatile("mov %0, sp" : "=r"(sp))
#endif

/* The fill, then the jump: nothing between them stands below the stack
 * pointer read, the loop calling nothing and writing through a volatile
 * pointer, so the compiler makes it no call to `memset`. */
__attribute__((noinline, no_sanitize("address"))) static void jr_jump(void) {
    uintptr_t sp;
    JR_READ_SP(sp);
    jr_sp = sp;
    volatile unsigned char *p = (volatile unsigned char *)(sp - JR_BELOW);
    for (uintptr_t i = 0; i < JR_BELOW; i++) p[i] = JR_FILL;
    if (jr_kind == 2) siglongjmp(jr_sigpoint, 1);
    if (jr_kind == 1) _longjmp(jr_point, 1);
    longjmp(jr_point, 1);
}

/* The count, at the landing, from far above what it reads. */
__attribute__((noinline, no_sanitize("address"))) static void jr_count(void) {
    const volatile unsigned char *p = (const volatile unsigned char *)(jr_sp - JR_BELOW);
    uintptr_t lowest = 0;
    for (uintptr_t i = 0; i < JR_BELOW && lowest == 0; i++) {
        if (p[i] != JR_FILL) lowest = jr_sp - JR_BELOW + i;
    }
    jr_depth_seen = lowest == 0 ? 0 : (int64_t)(jr_sp - lowest);
}

__attribute__((noinline)) static int64_t jr_mid(jr_cb_t cb) {
    volatile unsigned char room[8192];
    room[0] = 1;
    room[sizeof room - 1] = 1;
    return cb(1) + room[0] + room[sizeof room - 1];
}

static inline int64_t jr_run(jr_cb_t cb, int64_t kind) {
    jr_depth_seen = -1;
    jr_kind = (int)kind;
    int saved = kind == 2 ? sigsetjmp(jr_sigpoint, 1) : kind == 1 ? _setjmp(jr_point) : setjmp(jr_point);
    if (saved == 0) {
        jr_mid(cb);
        return -1;
    }
    jr_count();
    return 0;
}

static inline int64_t jr_depth(void) { return jr_depth_seen; }

/* The room a fibre burnt low is given under such a jump. */
static inline int64_t jr_room(void) { return (int64_t)FB_ABOVE; }
