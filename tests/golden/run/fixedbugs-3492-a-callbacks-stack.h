/* fixedbugs-3492-a-callbacks-stack.h: the guard under the stacks this runtime
 * maps for callbacks, read from the system (defect 3492).
 *
 * On Windows an exception's record is written below the stack pointer that
 * raised it, 3,440 bytes at the most without AMX and 11,648 with it, and one
 * that reaches past the guard under the stack lands in memory only reserved,
 * which ends the process with nothing said. `gs_lacks()` is how many bytes the
 * guard under a callback's stack lacks of a context on this machine and a page
 * beside it, for the rest of the record, the walk to a handler and the
 * handler, the most any of them does; one page of guard lacks some on every
 * machine. `gs_decided_lacks()` is the same of the stack callbacks are decided
 * on. The program holds no address on either, so
 * the header walks the process's memory for their shapes (`runtime/parts/
 * cbstack.c`): a stack begins with memory only reserved, its guard above it,
 * and then what is committed; a callback's ends in reserved memory too, the
 * guard above it, where a stack the system made is committed to its top; and
 * the other is 128 KiB committed over 256 KiB, then the thread's record, under
 * 60 KiB of it, and one page only reserved (defect 3527, which put the record
 * there). -1 where none is found, so a shape that moves is told. `gs_through`
 * calls `cb(n)`. On POSIX, where no record is written over a guard, each
 * answers 0.
 * Portable: every system the compiler builds for. */
#include <stdint.h>

typedef int64_t (*gs_cb)(int64_t);

static __attribute__((noinline)) int64_t gs_through(gs_cb cb, int64_t n) {
    volatile int64_t kept = n;
    int64_t answer = cb(n);
    return answer + kept - n;
}

#if defined(_WIN32)
#include <windows.h>

static __attribute__((noinline)) int64_t gs_owed(void) {
    PCONTEXT none = NULL;
    DWORD length = 0;
    (void)InitializeContext(NULL, CONTEXT_ALL | CONTEXT_XSTATE, &none, &length);
    return length < sizeof(CONTEXT) ? -1 : (int64_t)length + 4096;
}

/* One reservation, as the walk below reads it. */
typedef struct {
    uintptr_t base;
    uintptr_t size;
    int64_t guard; /* the guard pages above the memory only reserved at its base, 0 where it begins another way */
    int regions;
    uintptr_t reserved_last; /* the bytes only reserved it ends in, 0 where it ends committed */
} GsMap;

#define GS_DECIDED ((uintptr_t)(128 + 256) << 10)

static int gs_is_decided(const GsMap *m) {
    return m->reserved_last == 4096 && m->size > GS_DECIDED && m->size <= GS_DECIDED + ((uintptr_t)64 << 10);
}

static int64_t gs_judge(const GsMap *m, int decided, int64_t most) {
    if (m->guard == 0) return most;
    if (m->reserved_last == 0 || gs_is_decided(m) != decided) return most;
    int64_t owed = gs_owed();
    int64_t lacks = m->guard >= owed ? 0 : owed - m->guard;
    return owed < 0 ? most : lacks > most ? lacks : most;
}

static __attribute__((noinline)) int64_t gs_walk(int decided) {
    MEMORY_BASIC_INFORMATION r;
    GsMap m = {0, 0, 0, 0, 0};
    int64_t most = -1;
    uintptr_t at = 0;
    while (VirtualQuery((void *)at, &r, sizeof r) != 0) {
        uintptr_t base = r.State == MEM_FREE ? 0 : (uintptr_t)r.AllocationBase;
        if (base != m.base) {
            most = gs_judge(&m, decided, most);
            m = (GsMap){base, 0, 0, 0, 0};
        }
        if (base != 0) {
            m.size += r.RegionSize;
            m.regions += 1;
            if (m.regions == 2 && m.reserved_last && r.State == MEM_COMMIT && (r.Protect & PAGE_GUARD) != 0) {
                m.guard = (int64_t)r.RegionSize;
            }
            m.reserved_last = r.State == MEM_RESERVE ? r.RegionSize : 0;
        }
        uintptr_t next = (uintptr_t)r.BaseAddress + r.RegionSize;
        if (next <= at) break;
        at = next;
    }
    return gs_judge(&m, decided, most);
}

static int64_t gs_lacks(void) { return gs_walk(0); }
static int64_t gs_decided_lacks(void) { return gs_walk(1); }
#else
static int64_t gs_lacks(void) { return 0; }
static int64_t gs_decided_lacks(void) { return 0; }
#endif
