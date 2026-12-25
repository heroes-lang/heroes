/* fixedbugs-3474-280-coroutines-waiting-inside-callbacks-at-once-each-come-back-right.h: the coroutines of the header
 * it includes, a library's that copies their stacks, 280 of them waiting inside a callback of the program's at once.
 * Each is entered 16 bytes further down C's stack than the last, so what its callback keeps ends at every 16 bytes a
 * page can end by: the runtime gives back the pages below, and on x86-64 what the door's switch keeps stands just
 * under the record it is found by. */
#define HC_N 281
#include "fixedbugs-3453-a-jump-inside-c-gives-back-no-callback-that-another-coroutine-waits-in.h"

HC_C int64_t hc_placed(int64_t k) {
    volatile char *pad = (volatile char *)__builtin_alloca((size_t)(16 * (k + 1)));
    pad[0] = 1;
    return hc_fn(k) + pad[0] - 1;
}
HC_C void hc_placed_entry(int64_t k) {
    hc_out[k] = hc_placed(k);
    hc_done[k] = 1;
    for (;;) ow_swap(&hc_sp[k], hc_main);
}
/* How many of `n` answered other than `100101 * k + 10010000`, what the program's callback makes of two waits. */
HC_C int64_t hc_many(ow_cb_t f, int64_t n) {
    hc_touch();
    hc_fn = f;
    hc_shape = 0;
    hc_top = (char *)(((uintptr_t)__builtin_frame_address(0) - HC_BELOW) & ~(uintptr_t)15);
    for (int64_t k = 0; k < n; k++) {
        uint64_t *frame = (uint64_t *)(void *)(hc_top - OW_FRAME);
        for (int i = 0; i < OW_FRAME / 8; i++) frame[i] = 0;
        ow_prime(frame, k, hc_placed_entry);
        hc_done[k] = 0;
        hc_sp[k] = frame;
        hc_turn(k);
    }
    for (int left = 1; left;) {
        left = 0;
        for (int64_t k = 0; k < n; k++) {
            if (hc_done[k]) continue;
            hc_resume(k);
            left = 1;
        }
    }
    int64_t wrong = 0;
    for (int64_t k = 0; k < n; k++) {
        if (hc_out[k] != 100101 * k + 10010000) wrong++;
    }
    return wrong;
}
