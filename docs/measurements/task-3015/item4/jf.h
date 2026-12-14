/* Task 3015, item 4: C's jump footprint, the bytes a C jump's own work
 * writes below the frame it is made from. Step 260a (89fa17a87) moved the
 * runtime's hook work for such a jump onto the thread's decision stack, and
 * measured what was left below the jump's frame on AArch64 (this Mac -O2 160
 * bytes and -O0 192; Linux arm64 128 and 176); its x86-64 switch was
 * assembled and never run. A fibre carved with less room than that under a
 * jump is overwritten there, unseen.
 *
 * `jf_run(cb)` saves a point, then calls `jf_mid`, whose frame holds 8 KiB
 * so the landing's own calls stand far above what is counted, and which
 * calls the program back. The callback calls `jf_jump`, which reads its own
 * stack pointer, fills the `JF_BELOW` bytes under it with `JF_FILL` by a
 * loop that calls nothing, and jumps to the point by `longjmp`, over the
 * callback's frames. At the landing `jf_run` counts the filled bytes that
 * changed: `jf_depth()`, from the jump's stack pointer down to the lowest
 * byte written, and `jf_written()`, how many were. -1 where nothing landed.
 *
 * Built into the program, `longjmp` is the runtime's (the hook); built by
 * `jf_main.c` alone it is the C library's, the control. AArch64 and x86-64,
 * Linux and Darwin. The fill and the count are not instrumented by
 * AddressSanitizer: they read and write bytes below the stack pointer,
 * which no frame holds. */
#include <setjmp.h>
#include <stdint.h>

typedef int64_t (*jf_cb_t)(int64_t);

#define JF_BELOW ((uintptr_t)32 << 10)
#define JF_FILL ((unsigned char)0xA5)

static jmp_buf jf_point;
static uintptr_t jf_sp;
static int64_t jf_depth_seen = -1, jf_written_seen = -1;

#if defined(__x86_64__)
#define JF_READ_SP(sp) __asm__ volatile("mov %%rsp, %0" : "=r"(sp))
#elif defined(__aarch64__)
#define JF_READ_SP(sp) __asm__ volatile("mov %0, sp" : "=r"(sp))
#else
#error "AArch64 and x86-64 only"
#endif

/* The fill, then the jump: nothing between them stands below the stack
 * pointer read, the loop calling nothing and writing through a volatile
 * pointer, so the compiler makes it no call to `memset`. */
__attribute__((noinline, no_sanitize("address"))) static void jf_jump(void) {
    uintptr_t sp;
    JF_READ_SP(sp);
    jf_sp = sp;
    volatile unsigned char *p = (volatile unsigned char *)(sp - JF_BELOW);
    for (uintptr_t i = 0; i < JF_BELOW; i++) p[i] = JF_FILL;
    longjmp(jf_point, 1);
}

/* The count, at the landing, from far above what it reads. */
__attribute__((noinline, no_sanitize("address"))) static void jf_count(void) {
    const volatile unsigned char *p = (const volatile unsigned char *)(jf_sp - JF_BELOW);
    int64_t written = 0;
    uintptr_t lowest = 0;
    for (uintptr_t i = 0; i < JF_BELOW; i++) {
        if (p[i] != JF_FILL) {
            if (lowest == 0) lowest = jf_sp - JF_BELOW + i;
            written++;
        }
    }
    jf_written_seen = written;
    jf_depth_seen = lowest == 0 ? 0 : (int64_t)(jf_sp - lowest);
}

__attribute__((noinline)) static int64_t jf_mid(jf_cb_t cb) {
    volatile unsigned char room[8192];
    room[0] = 1;
    room[sizeof room - 1] = 1;
    return cb(1) + room[0] + room[sizeof room - 1];
}

static inline int64_t jf_run(jf_cb_t cb) {
    jf_depth_seen = -1;
    jf_written_seen = -1;
    if (setjmp(jf_point) == 0) {
        jf_mid(cb);
        return -1;
    }
    jf_count();
    return 0;
}

static inline int64_t jf_depth(void) { return jf_depth_seen; }
static inline int64_t jf_written(void) { return jf_written_seen; }
