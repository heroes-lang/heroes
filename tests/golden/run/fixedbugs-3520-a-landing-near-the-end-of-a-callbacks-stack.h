/* How much of a callback's own stack an exception writes as it passes over the call into C the callback made, from deep
 * in it: C finds where that call stands on the callback's stack by its own frame records, which end at the record of the
 * runtime's switch, fills the 32 KiB below it with one byte, raises, and once it is caught looks how far down another
 * byte was written. The frames of the program between hold nothing, so no landing of theirs runs near it. 0 on Windows,
 * which has no such landing. */
#include "fixedbugs-3520-thrown.h"
#define NE_ROOM ((uintptr_t)32 << 10)
#define NE_BYTE 0xA5
static uintptr_t ne_door, ne_began;
#if defined(_WIN32)
TH_C uintptr_t ne_switch(void) { return 0; }
TH_C void ne_fill(uintptr_t door) { (void)door; }
TH_C int64_t ne_written(uintptr_t door) { return (int64_t)door; }
#else
/* The record of the switch that called this C, on the callback's stack: the first that is not above the one before it
 * within 1 MiB. */
TH_C uintptr_t ne_switch(void) {
    uintptr_t at = (uintptr_t)__builtin_frame_address(0);
    for (int i = 0; i < 16; i += 1) {
        uintptr_t next = *(const uintptr_t *)at;
        if (next <= at || next - at > ((uintptr_t)1 << 20)) return next;
        at = next;
    }
    return 0;
}
__attribute__((no_sanitize("address"))) TH_C void ne_fill(uintptr_t door) {
    for (volatile unsigned char *p = (volatile unsigned char *)(door - NE_ROOM); (uintptr_t)p < door - 64; p += 1) {
        *p = NE_BYTE;
    }
}
__attribute__((no_sanitize("address"))) TH_C int64_t ne_written(uintptr_t door) {
    const volatile unsigned char *p = (const volatile unsigned char *)(door - NE_ROOM);
    while ((uintptr_t)p < door - 64 && *p == NE_BYTE) p += 1;
    return (int64_t)(door - (uintptr_t)p);
}
#endif
/* Called by the callback before it goes deep: where it began. */
TH_C int64_t ne_begins(int64_t n) {
    ne_began = ne_switch();
    return n;
}
TH_C int64_t ne_raise(int64_t n) {
    ne_door = ne_switch();
    ne_fill(ne_door);
    return th_raise(n);
}
/* How far below that place it raised, what the reading rests on: more than was filled. */
TH_C int64_t ne_down(void) { return ne_door == 0 ? INT64_MAX : (int64_t)(ne_began - ne_door); }
TH_C int64_t ne_wrote(void) { return ne_written(ne_door); }
