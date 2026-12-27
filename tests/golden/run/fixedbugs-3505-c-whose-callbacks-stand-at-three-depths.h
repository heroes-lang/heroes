/* fixedbugs-3505-c-whose-callbacks-stand-at-three-depths.h: C that calls back from three depths of its stack in turn,
 * so the stack kept for one is never the size of the next, whatever the system's page (defect 3505). */
#include <stdatomic.h>
#include <stdint.h>

static _Atomic int64_t f3505_over;

/* `cb(n)` from below `bytes` of C's own. The empty instructions, handed its address, keep the array standing. */
static __attribute__((noinline)) int64_t f3505_below(int64_t (*cb)(int64_t), int64_t n, int64_t bytes) {
    char own[bytes];
    __asm__ volatile("" : : "r"(own) : "memory");
    int64_t answer = cb(n);
    __asm__ volatile("" : : "r"(own) : "memory");
    return answer;
}

/* `cb(1)` once, then `turns` times more, below 70,000 bytes, 210,000 and 350,000 in turn; what the answers add to. */
static __attribute__((noinline)) int64_t f3505_in_turn(int64_t (*cb)(int64_t), int64_t turns) {
    int64_t sum = cb(1);
    for (int64_t i = 0; i < turns; i += 1) sum += f3505_below(cb, 1, 70000 + i % 3 * 140000);
    return sum;
}

static void f3505_done(void) { atomic_store(&f3505_over, 1); }
static int64_t f3505_is_done(void) { return atomic_load(&f3505_over); }
