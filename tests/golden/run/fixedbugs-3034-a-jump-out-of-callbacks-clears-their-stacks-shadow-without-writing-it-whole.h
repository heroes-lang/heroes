/* Defect 3034 (lane b40-rt-stack): C jumps out of a callback, by `longjmp`
 * from a C function the callback called through its door, 200 times; then
 * out of a callback nested inside another's C call, landing back in that C
 * call, 200 times. Each callback runs on a stack of the runtime's own, sized
 * as C's room, and its frames use a few kilobytes at its top. After the
 * rounds, under AddressSanitizer, this file asks two things of that stack.
 * Whether a redzone left on it is cleared: before each jump it poisons one
 * granule 4 KiB below the frames' record, as the frames of a callback nested
 * deeper and abandoned leave theirs, and the jump owes it cleared, every
 * byte below what it abandons included (`hero_cb_abandon_entry`). And
 * whether the shadow of a window lying 1 to 2 MiB below the record is
 * resident (`mincore`): a stack cleared by writing its whole shadow holds
 * every page of it resident, one cleared as the sanitizer clears a large
 * range (its page-aligned interior mapped anew, the edges written) holds
 * none.
 *
 * THE STACK, FOUND BY ITS RECORD. The door's switch keeps its frame record on
 * the runtime stack and names it in the frame pointer while C runs, so C's
 * first frame links to it (`runtime/parts/cbstack.c`, the door's switch): the
 * first record above this file's jump that lies outside C's own frames, which
 * lie between the jump's frame and the loop's, is on the stack the callback
 * ran on. The runtime keeps frame records wherever an abort's walk reads them
 * (`compiler/cli/flags.hero`, `frame_words`); Windows keeps none, and its
 * sanitizer writes every range it clears, so this file reads nothing there
 * and says what the other platforms say. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <setjmp.h>
#include <stddef.h>
#include <stdint.h>
#if !defined(_WIN32)
#include <sys/mman.h>
#include <unistd.h>
#endif
#if defined(__has_feature)
#if __has_feature(address_sanitizer) && !defined(_WIN32)
#define SHC_READ 1
void __asan_get_shadow_mapping(size_t *shadow_scale, size_t *shadow_offset);
void __asan_poison_memory_region(void const volatile *addr, size_t size);
int __asan_address_is_poisoned(void const volatile *addr);
#endif
#endif
#if defined(__APPLE__)
typedef char shc_vec_t;
#else
typedef unsigned char shc_vec_t;
#endif

typedef int64_t (*shc_cb_t)(int64_t);
static jmp_buf shc_env;
/* The loop's own frame: C's frames during a round lie at or below it. */
static uintptr_t shc_c_fp;
/* The record found on the stack the last jump left, 0 where none was; and
 * the granule poisoned below it. */
static uintptr_t shc_left;
static uintptr_t shc_redzone;

#if !defined(_WIN32)
/* The first frame record above this call's that lies outside C's frames.
 * Under MemorySanitizer (task 3171's leg, `tests/harness/msan.hero`) read
 * unchecked, as the runtime reads the records its walks cross: a prologue
 * writes them, and the sanitizer never sees it. */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
#define SHC_UNCHECKED __attribute__((no_sanitize("memory")))
#endif
#endif
#if !defined(SHC_UNCHECKED)
#define SHC_UNCHECKED
#endif
SHC_UNCHECKED __attribute__((noinline)) static uintptr_t shc_runtime_record(void) {
    uintptr_t fp = (uintptr_t)__builtin_frame_address(0);
    uintptr_t low = fp;
    for (int i = 0; i < 64 && fp != 0; i += 1) {
        uintptr_t next = ((const uintptr_t *)fp)[0];
        if (next == 0) return 0;
        if (next < low || next > shc_c_fp) return next;
        fp = next;
    }
    return 0;
}
#endif

/* Called by a callback through its door: the jump out of it. */
static inline int64_t shc_out(int64_t n) {
#if defined(_WIN32)
    shc_left = 1;
#else
    shc_left = shc_runtime_record();
#endif
#if defined(SHC_READ)
    if (shc_left != 0) {
        shc_redzone = (shc_left - 4096) & ~(uintptr_t)7;
        __asan_poison_memory_region((const void *)shc_redzone, 8);
    }
#endif
    longjmp(shc_env, 1);
    return n;
}

/* Called by the outer callback through its door: the nested callback, called
 * under a save point inside this C call, which the jump lands back in. */
static inline int64_t shc_nest(shc_cb_t inner, int64_t n) {
    if (setjmp(shc_env) == 0) {
        inner(n);
        return -1;
    }
    return 1;
}

/* `rounds` rounds of C calling `cb` under a save point of its own (`nested`
 * 0), the callback jumping out of itself back to it; or of C calling `cb`,
 * which calls `shc_nest` (`nested` 1), with no save point here. How many
 * rounds a jump ended. */
static inline int64_t shc_run(shc_cb_t cb, int64_t rounds, int64_t nested) {
    shc_c_fp = (uintptr_t)__builtin_frame_address(0);
    shc_left = 0;
    shc_redzone = 0;
    volatile int64_t jumped = 0;
    for (volatile int64_t r = 0; r < rounds; r += 1) {
        if (nested != 0) {
            if (cb(r) == 1) jumped = jumped + 1;
        } else if (setjmp(shc_env) == 0) {
            cb(r);
        } else {
            jumped = jumped + 1;
        }
    }
    return jumped;
}

/* 1 where the last jump's stack was found. */
static inline int64_t shc_found(void) { return shc_left != 0 ? 1 : 0; }

/* 1 where the granule poisoned before the last jump is clear; and where
 * nothing is read. */
static inline int64_t shc_cleared(void) {
#if defined(SHC_READ)
    return shc_redzone != 0 && __asan_address_is_poisoned((const void *)shc_redzone) == 0 ? 1 : 0;
#else
    return 1;
#endif
}

/* 1 where every page of the shadow of the window `[record - 2 MiB, record -
 * 1 MiB)` is resident; 0 otherwise, and where nothing is read. */
static inline int64_t shc_written(void) {
#if defined(SHC_READ)
    if (shc_left == 0) return 0;
    size_t scale = 0, offset = 0;
    __asan_get_shadow_mapping(&scale, &offset);
    uintptr_t page = (uintptr_t)sysconf(_SC_PAGESIZE);
    uintptr_t lo = shc_left - ((uintptr_t)2 << 20), hi = shc_left - ((uintptr_t)1 << 20);
    uintptr_t slo = (((lo >> scale) + offset) + page - 1) & ~(page - 1);
    uintptr_t shi = ((hi >> scale) + offset) & ~(page - 1);
    static shc_vec_t vec[4096];
    size_t n = (size_t)((shi - slo) / page);
    if (shi <= slo || n > sizeof vec || mincore((void *)slo, (size_t)(shi - slo), vec) != 0) return 0;
    for (size_t i = 0; i < n; i += 1) {
        if ((vec[i] & 1) == 0) return 0;
    }
    return 1;
#else
    return 0;
#endif
}
