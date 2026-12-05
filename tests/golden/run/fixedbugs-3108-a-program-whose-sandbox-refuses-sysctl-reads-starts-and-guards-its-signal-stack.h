/* Defect 3108 (lane b41-errno-sys): what this case asks of the signal stack
 * the runtime gives the thread that runs `main` (`runtime/parts/stack.c`,
 * `hero_stack_guard_enter`): that its lowest byte is the first of a page,
 * that the page below it is mapped with no access, the guard a handler that
 * runs too deep faults on, and that its bytes are mapped to be read and
 * written. Until the repair, under a Darwin sandbox that refuses `sysctl`
 * reads, `sysconf(_SC_PAGESIZE)` answered -1, cast to `SIZE_MAX`: the mapping
 * was 256 KiB less one byte, the guard's `mprotect` failed `EINVAL`, and the
 * stack began one byte below the mapping (the coordinator's probe,
 * `coord/probe-sandbox/alt.c`).
 *
 * The page's size is read here as the system's own form gives it to a C
 * program, `vm_page_size` on Darwin (which no sandbox's rule refuses, the
 * repair's choice) and `sysconf` on Linux; the mapping's protections from the
 * kernel, `mach_vm_region` on Darwin and `/proc/self/maps` on Linux. Windows
 * gives a thread no signal stack, the system's own guard page ending a
 * thread's stack there, so this file answers 1 and says what the others
 * say.
 *
 * UNDER THE SANITIZER the runtime gives no signal stack of its own (its guard
 * yields to AddressSanitizer's, `HERO_STACK_GUARD_YIELDS_TO_ASAN` in
 * `parts/stack.c`), so this file answers 1 there too; and the program asks
 * its questions unsandboxed (`sbx_sanitized`), since AddressSanitizer's own
 * start asks the page of `sysconf` and stops on the rule's refusal before a
 * program's first line: measured on this Mac the day of the repair, its check
 * `IsPowerOfTwo(boundary)` failing and the child ending with 0. */
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE 1
#elif !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif

#include <stdint.h>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define SBX_SANITIZED 1
#endif
#endif
#if defined(__SANITIZE_ADDRESS__)
#define SBX_SANITIZED 1
#endif

/* 1 where this program is built with AddressSanitizer. */
static inline int64_t sbx_sanitized(void) {
#if defined(SBX_SANITIZED)
    return 1;
#else
    return 0;
#endif
}

#if defined(_WIN32) || defined(SBX_SANITIZED)

static inline int64_t sbx_signal_stack_sound(void) {
    return 1;
}

#else

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#endif

#if defined(__APPLE__)
/* The protection of the region holding `at`, its end into `*end`; -1 where
 * no region holds it. */
static inline int sbx_protection(uintptr_t at, uintptr_t *end) {
    mach_vm_address_t start = (mach_vm_address_t)at;
    mach_vm_size_t size = 0;
    vm_region_basic_info_data_64_t info;
    mach_msg_type_number_t count = VM_REGION_BASIC_INFO_COUNT_64;
    mach_port_t object = MACH_PORT_NULL;
    kern_return_t got = mach_vm_region(mach_task_self(), &start, &size, VM_REGION_BASIC_INFO_64, (vm_region_info_t)&info, &count, &object);

    if (got != KERN_SUCCESS || start > (mach_vm_address_t)at) {
        return -1;
    }
    *end = (uintptr_t)(start + size);
    return (int)info.protection;
}
#else
/* The permissions of the mapping holding `at` as `/proc/self/maps` writes
 * them ("rw-p"), its end into `*end`; "" where none holds it. */
static inline const char *sbx_protection_text(uintptr_t at, uintptr_t *end, char perms[8]) {
    FILE *maps = fopen("/proc/self/maps", "r");
    char line[512];

    perms[0] = '\0';
    if (maps == NULL) {
        return perms;
    }
    while (fgets(line, sizeof line, maps) != NULL) {
        unsigned long lo = 0;
        unsigned long hi = 0;
        char p[8];

        if (sscanf(line, "%lx-%lx %7s", &lo, &hi, p) == 3 && lo <= at && at < hi) {
            memcpy(perms, p, 8);
            *end = (uintptr_t)hi;
            break;
        }
    }
    (void)fclose(maps);
    return perms;
}
#endif

/* 1 where this thread's signal stack begins at a page, its guard below it
 * maps no access and its bytes are readable and writable; 0 for any other
 * answer, -1 where the thread has no signal stack. */
static inline int64_t sbx_signal_stack_sound(void) {
    stack_t now;
    size_t page = 0;
    uintptr_t lo = 0;
    uintptr_t end = 0;

    memset(&now, 0, sizeof now);
    if (sigaltstack(NULL, &now) != 0 || (now.ss_flags & SS_DISABLE) != 0) {
        return -1;
    }
#if defined(__APPLE__)
    page = (size_t)vm_page_size;
#else
    page = (size_t)sysconf(_SC_PAGESIZE);
#endif
    lo = (uintptr_t)now.ss_sp;
    if (page == 0 || lo % page != 0 || lo < page) {
        return 0;
    }
#if defined(__APPLE__)
    if (sbx_protection(lo - page, &end) != VM_PROT_NONE || end < lo) {
        return 0;
    }
    if ((sbx_protection(lo, &end) & (VM_PROT_READ | VM_PROT_WRITE)) != (VM_PROT_READ | VM_PROT_WRITE) || end < lo + now.ss_size) {
        return 0;
    }
#else
    {
        char perms[8];

        if (strncmp(sbx_protection_text(lo - page, &end, perms), "---", 3) != 0 || end < lo) {
            return 0;
        }
        if (strncmp(sbx_protection_text(lo, &end, perms), "rw", 2) != 0 || end < lo + now.ss_size) {
            return 0;
        }
    }
#endif
    return 1;
}

#endif
