/* Task 3012, item 5: the caller of nf5.c's trampoline, built with the program
 * (frame records kept). `f5_go(cb, n, move)` writes the forged pair in its own
 * frame, above every frame the carving makes: its first word this frame's own
 * record, its second the return address of a call this frame made, which
 * follows a call (`bl`, `call`). */
#include <stdint.h>
typedef int64_t (*f5_cb_t)(int64_t);
int64_t f5_forged(f5_cb_t cb, int64_t n, volatile uintptr_t *pair, int move);

__attribute__((noinline)) static uintptr_t f5_after_call(void) { return (uintptr_t)__builtin_return_address(0); }

/* `into` 0: the pair in this frame, above the block; 1: inside the block,
 * 64 bytes under its top, where a probe through the same call found it. */
__attribute__((noinline)) static int64_t f5_go(f5_cb_t cb, int64_t n, int64_t move, int64_t into) {
    volatile uintptr_t pair[2] __attribute__((aligned(16)));
    volatile uintptr_t *at = pair;
    if (into) {
        uintptr_t block = (uintptr_t)f5_forged(cb, n, NULL, -1);
        at = (volatile uintptr_t *)((block + ((uintptr_t)256 << 10) - 64) & ~(uintptr_t)15);
    }
    at[0] = (uintptr_t)__builtin_frame_address(0);
    at[1] = f5_after_call();
    return f5_forged(cb, n, at, (int)move);
}
