/* Defect 3325: a C function that jumps back to the `sigsetjmp` of the
 * function that called it, from below a pad of its own 16 bytes longer at
 * each jump, from none to `most` bytes, so the jump is made from every depth
 * below its landing that a pad can give. `dl_run(most, step)` makes one jump
 * per pad, 0 to `most` by `step`, and returns how many landed; -1 where a
 * jump came back instead of landing, below -1 a refused argument.
 * `dl_through(cb, most)` hands `most` to a Heroes function of the program's,
 * which calls `dl_run` through its door, so the same jumps are made from C a
 * callback called.
 *
 * The runtime makes a jump of the setjmp family that stands far enough below
 * its landing, on the stack it lands on, from just below the landing: the
 * stack pointer moved up there first, and the move's record copied by the
 * function it calls there (`runtime/parts/sigfiber.c`, `hero_fiber_leap`,
 * defect 3248). The record stood in the frame the move left, and what the
 * move called stood below the new stack pointer: under MemorySanitizer at
 * -O0 the copy is the sanitizer's own, whose frame of about 2 KiB and the
 * frames it calls reach thousands of bytes below it, so a jump made from a
 * depth in their reach had its record written over before the copy read
 * it, and the C library's jump was called through what the sanitizer had
 * left there. The pad runs to 16 KiB, from below the move's threshold,
 * 2,112 bytes, to more than four times 3,392, the deepest leap whose record
 * the copy wrote over in the amd64 container, so that a platform whose
 * frames weigh several times more is still crossed.
 *
 * Plain C11 on Windows, whose C has no `sigsetjmp`: the same jumps by
 * `setjmp` and `longjmp`. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <stddef.h>
#include <stdint.h>
#if defined(_WIN32)
static jmp_buf dl_env;
#define DL_SAVE() setjmp(dl_env)
#define DL_JUMP() longjmp(dl_env, 1)
#else
static sigjmp_buf dl_env;
#define DL_SAVE() sigsetjmp(dl_env, 1)
#define DL_JUMP() siglongjmp(dl_env, 1)
#endif
typedef int64_t (*dl_cb_t)(int64_t);
static volatile int64_t dl_pad, dl_landed;
/* Stands `pad` bytes and a little more below its caller's frame, then jumps
 * back to it. */
__attribute__((noinline)) static void dl_jump_from(int64_t pad) {
    volatile char room[(size_t)pad + 16];
    room[0] = 1;
    room[(size_t)pad + 15] = 1;
    DL_JUMP();
}
static inline int64_t dl_run(int64_t most, int64_t step) {
    if (most < 0 || step <= 0) return -2;
    dl_pad = 0;
    dl_landed = 0;
    while (dl_pad <= most) {
        if (DL_SAVE() == 0) {
            dl_jump_from(dl_pad);
            return -1;
        }
        dl_landed = dl_landed + 1;
        dl_pad = dl_pad + step;
    }
    return dl_landed;
}
static inline int64_t dl_through(dl_cb_t cb, int64_t most) { return cb(most); }
