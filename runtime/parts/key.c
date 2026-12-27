/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/key.c: the key of a file's bytes, for the compiler's build cache
 * (defect 484; `hero_compiler.h` declares it). After `os.c`, whose `hero_file_bytes`
 * reads the file and whose `hero_bytes_shown` this walks the same way, and
 * `str.c`'s `hero_utf8_sequence`, the one judge of a sequence. */

/* THE KEY OF A FILE'S BYTES, IN C (defect 484, `hero_compiler.h`). The build cache
 * keys every object it serves and every header and runtime file a build
 * reads (`compiler/module/reading.hero`'s `key_of`), and the key was made in
 * Heroes at `-O0`: the shown read, which writes each byte that is not UTF-8
 * as three, then `cli/digest`'s loop over the text, about 1,158 instructions
 * a byte of object (lane b14-cli's count, defect 443), +13.4% on a warm build
 * of `print(1)`. This is the same key, byte for byte, made over the bytes
 * where they lie: the text the Heroes route hashed is never built.
 *
 * THE DIGEST IS `cli/digest.hero`'s, and a test holds the two to each other
 * (`reading.hero`): two polynomial hashes over the bytes, bases 131 and 137,
 * mod 2^31 - 1, each written as eight lower-case hexadecimal digits, the
 * first hash's then the second's. Each step stays far below 2^64 (a sum below
 * 2^31 times 137 plus a byte), so the remainder is exact in `uint64_t`.
 *
 * WHAT IT HASHES is what `reading.keyed` hashed. A file of UTF-8: its bytes.
 * One that is not: the shown read's answer as `hero_bytes_shown` lays it out,
 * the marks first, two characters for each byte that begins no sequence (its
 * value in upper-case hexadecimal) and `--` for each U+FFFD the file holds,
 * then the text, each such byte as U+FFFD's three bytes; walked twice over the
 * file's bytes, once for each half, with `hero_utf8_sequence` as the one judge
 * of a sequence, and the key's first character then `n`, which `digest` never
 * writes (panel 189's R6). Past INT64_MAX / 5 bytes that answer could not be
 * made, and HERO_OS_FAILED is the read's answer here as there. */
typedef struct HeroKeySums {
    uint64_t a;
    uint64_t b;
} HeroKeySums;

#define HERO_KEY_MOD UINT64_C(2147483647)

static void hero_key_byte(HeroKeySums *k, unsigned char v) {
    k->a = (k->a * 131u + v) % HERO_KEY_MOD;
    k->b = (k->b * 137u + v) % HERO_KEY_MOD;
}

static void hero_key_run(HeroKeySums *k, const char *p, int64_t n) {
    const unsigned char *u = (const unsigned char *)p;
    uint64_t a = k->a;
    uint64_t b = k->b;
    for (int64_t i = 0; i < n; i++) {
        a = (a * 131u + u[i]) % HERO_KEY_MOD;
        b = (b * 137u + u[i]) % HERO_KEY_MOD;
    }
    k->a = a;
    k->b = b;
}

/* `hex8(a) + hex8(b)`, `cli/digest.hero`'s spelling: the high digit first. */
static void hero_key_spell(const HeroKeySums *k, char out[16]) {
    static const char digits[] = "0123456789abcdef";
    for (int i = 0; i < 8; i++) {
        out[7 - i] = digits[(k->a >> (4 * i)) & 0xFu];
        out[15 - i] = digits[(k->b >> (4 * i)) & 0xFu];
    }
}

/* Whether the sequence of `n` bytes at `p` is U+FFFD, which the shown read
 * marks `--` (a U+FFFD the file itself held). */
static int hero_key_is_replacement(const char *p, int64_t n) {
    return n == 3 && (unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBF && (unsigned char)p[2] == 0xBD;
}

HeroStr hero_file_key(const char *path, int64_t *status) {
    int64_t got = 0;
    char *buffer = hero_file_bytes(path, &got, status);
    if (buffer == NULL) return hero_str_from_bytes("", 0);
    HeroKeySums k = {0, 0};
    char key[16];
    if (hero_utf8_valid(buffer, got)) {
        hero_key_run(&k, buffer, got);
        hero_key_spell(&k, key);
        *status = HERO_OS_OK;
    } else if (got > INT64_MAX / 5) {
        /* This runtime's refusal, negated as the read's own are (defect 2586). */
        hero_fs_why_code = -(int64_t)HERO_WHY_LARGE;
        hero_release(buffer);
        *status = HERO_OS_FAILED;
        return hero_str_from_bytes("", 0);
    } else {
        static const char hex[] = "0123456789ABCDEF";
        int64_t i = 0;
        while (i < got) {
            int64_t n = hero_utf8_sequence(buffer, i, got);
            if (n == 0) {
                unsigned char v = (unsigned char)buffer[i];
                hero_key_byte(&k, (unsigned char)hex[v >> 4]);
                hero_key_byte(&k, (unsigned char)hex[v & 0x0F]);
                i += 1;
                continue;
            }
            if (hero_key_is_replacement(buffer + i, n)) {
                hero_key_byte(&k, '-');
                hero_key_byte(&k, '-');
            }
            i += n;
        }
        i = 0;
        while (i < got) {
            int64_t n = hero_utf8_sequence(buffer, i, got);
            if (n == 0) {
                hero_key_byte(&k, 0xEF);
                hero_key_byte(&k, 0xBF);
                hero_key_byte(&k, 0xBD);
                i += 1;
                continue;
            }
            hero_key_run(&k, buffer + i, n);
            i += n;
        }
        hero_key_spell(&k, key);
        key[0] = 'n';
        *status = HERO_OS_NOT_TEXT;
    }
    hero_release(buffer);
    return hero_str_from_bytes(key, 16);
}

/* The key of a text in hand (panel 222's R1, `hero_compiler.h`): the UTF-8
 * branch of `hero_file_key` above over the bytes of a `str`, which holds UTF-8
 * by construction, so it is `cli/digest.hero`'s `digest` of the same text. */
HeroStr hero_text_key(HeroStr text) {
    hero_str_require(text);
    HeroKeySums k = {0, 0};
    char key[16];
    hero_key_run(&k, text.ptr, text.len);
    hero_key_spell(&k, key);
    return hero_str_from_bytes(key, 16);
}

/* WHAT A FILE STANDS AS, ASKED BEFORE ITS BYTES ARE READ (defect 3129,
 * `hero_compiler.h`, bound by `compiler/cli/stood.hero`). A build keys a
 * header's bytes once, in its memo, and a compile reads them again later; a
 * record vouching for the key and an object compiled from an edit is served to
 * every later build of the key's bytes. The compiler asks these facts before
 * it keys a file and again before it publishes a record, and publishes none
 * where they moved or where the file changed too late to tell.
 *
 * `asked` IS READ FROM THE CLOCK THE FILE SYSTEM STAMPS A CHANGE WITH, before
 * the file is asked, so a change after it is stamped at `asked` or later:
 * Linux's coarse real-time clock, the one its file systems stamp from (the
 * multigrain stamps of 6.13 and later are finer, never earlier); Darwin's
 * real-time clock, measured 2026-12-05 on this Mac's APFS, 20,000 writes each
 * stamped after a reading taken before it, none equal to the one before; and
 * Windows' system time, the one NTFS stamps from (unrun on the box). A change
 * time below `asked` therefore lies in a stamp's step that ended before the
 * file was read, and any later change moves it. **A change time with no
 * nanoseconds** is a volume stamping whole seconds (HFS+, ext3) or two (FAT),
 * where a change inside the same step keeps the stamp: `asked` is then taken
 * down to its even second, so only a file last changed in an earlier step
 * passes. A file of a fine volume whose stamp falls on a whole second is
 * waited for by the same rule, two seconds at most, once. */
#if !defined(_WIN32)
#include <sys/stat.h>
#include <time.h>
#endif

#define HERO_FACTS_SECOND INT64_C(1000000000)

#if defined(_WIN32)
/* A FILETIME's 100-nanosecond steps since 1601 as nanoseconds since 1970,
 * clamped where the product would pass an `int64_t`. */
static int64_t hero_facts_of_ticks(int64_t ticks) {
    const int64_t since1601 = INT64_C(116444736000000000);
    int64_t steps = ticks - since1601;
    if (steps > INT64_MAX / 100) return INT64_MAX;
    if (steps < INT64_MIN / 100) return INT64_MIN;
    return steps * 100;
}
#endif

static int64_t hero_facts_clock(void) {
#if defined(_WIN32)
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    ULARGE_INTEGER t;
    t.LowPart = now.dwLowDateTime;
    t.HighPart = now.dwHighDateTime;
    return hero_facts_of_ticks((int64_t)t.QuadPart);
#else
    struct timespec now = {0, 0};
#if defined(CLOCK_REALTIME_COARSE)
    clock_gettime(CLOCK_REALTIME_COARSE, &now);
#else
    clock_gettime(CLOCK_REALTIME, &now);
#endif
    return (int64_t)now.tv_sec * HERO_FACTS_SECOND + (int64_t)now.tv_nsec;
#endif
}

/* A millisecond's pause, while a file's change time stands in the clock's
 * current step. */
static void hero_facts_pause(void) {
#if defined(_WIN32)
    Sleep(1);
#else
    struct timespec step = {0, 1000000};
    nanosleep(&step, NULL);
#endif
}

/* The file's identity, size and times, or 0 with `*status` and `hero_fs_why`
 * set where it could not be asked. */
static int hero_facts_stat(const char *path, long long *device, unsigned long long *file, long long *size,
                           int64_t *written, int64_t *changed, int64_t *status) {
#if defined(_WIN32)
    wchar_t *wide = hero_win_wide_deep(path, NULL);
    if (wide == NULL) {
        hero_fs_why_code = (int64_t)GetLastError();
        *status = HERO_OS_FAILED;
        return 0;
    }
    HANDLE h = CreateFileW(wide, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    hero_release(wide);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD failure = GetLastError();
        hero_fs_why_code = (int64_t)failure;
        *status = failure == ERROR_FILE_NOT_FOUND || failure == ERROR_PATH_NOT_FOUND ? HERO_OS_NOT_FOUND : HERO_OS_FAILED;
        return 0;
    }
    BY_HANDLE_FILE_INFORMATION info;
    FILE_BASIC_INFO basic;
    BOOL known = GetFileInformationByHandle(h, &info) && GetFileInformationByHandleEx(h, FileBasicInfo, &basic, sizeof basic);
    if (!known) hero_fs_why_code = (int64_t)GetLastError();
    CloseHandle(h);
    if (!known) {
        *status = HERO_OS_FAILED;
        return 0;
    }
    *device = (long long)info.dwVolumeSerialNumber;
    *file = ((unsigned long long)info.nFileIndexHigh << 32) | (unsigned long long)info.nFileIndexLow;
    *size = (long long)(((unsigned long long)info.nFileSizeHigh << 32) | (unsigned long long)info.nFileSizeLow);
    *written = hero_facts_of_ticks((int64_t)basic.LastWriteTime.QuadPart);
    *changed = basic.ChangeTime.QuadPart != 0 ? hero_facts_of_ticks((int64_t)basic.ChangeTime.QuadPart) : *written;
#else
    struct stat info;
    errno = 0;
    if (stat(path, &info) != 0) {
        hero_fs_why_code = (int64_t)errno;
        *status = errno == ENOENT || errno == ENOTDIR ? HERO_OS_NOT_FOUND : HERO_OS_FAILED;
        return 0;
    }
    *device = (long long)info.st_dev;
    *file = (unsigned long long)info.st_ino;
    *size = (long long)info.st_size;
#if defined(__APPLE__)
    *written = (int64_t)info.st_mtimespec.tv_sec * HERO_FACTS_SECOND + (int64_t)info.st_mtimespec.tv_nsec;
    *changed = (int64_t)info.st_ctimespec.tv_sec * HERO_FACTS_SECOND + (int64_t)info.st_ctimespec.tv_nsec;
#else
    *written = (int64_t)info.st_mtim.tv_sec * HERO_FACTS_SECOND + (int64_t)info.st_mtim.tv_nsec;
    *changed = (int64_t)info.st_ctim.tv_sec * HERO_FACTS_SECOND + (int64_t)info.st_ctim.tv_nsec;
#endif
#endif
    return 1;
}

/* **A file changed within the clock's current step is waited for, never
 * refused**: the facts are asked again, a millisecond at a time, until the
 * clock has left the step its change time stands in (one coarse step on
 * Linux, about 4 ms; none on APFS, measured; two seconds where a volume
 * stamps whole seconds), so a file written just before a build reads it is
 * keyed as any other. A change time more than HERO_FACTS_AHEAD past the
 * clock is a stamp no waiting reaches (a clock of another machine) and is
 * answered at once, too young to vouch for anything; and the waiting ends
 * after HERO_FACTS_TRIES pauses whatever it found. */
#define HERO_FACTS_AHEAD (3 * HERO_FACTS_SECOND)
#define HERO_FACTS_TRIES 3500

HeroStr hero_file_facts(const char *path, int64_t *status) {
    hero_fs_why_code = 0;
    int64_t asked = 0;
    long long device = 0;
    unsigned long long file = 0;
    long long size = 0;
    int64_t written = 0;
    int64_t changed = 0;
    for (int tries = 0;; tries++) {
        asked = hero_facts_clock();
        if (!hero_facts_stat(path, &device, &file, &size, &written, &changed, status)) return hero_str_from_bytes("", 0);
        if (changed % HERO_FACTS_SECOND == 0) {
            int64_t step = 2 * HERO_FACTS_SECOND;
            int64_t within = asked % step;
            asked -= within < 0 ? within + step : within;
        }
        if (changed < asked || changed - asked > HERO_FACTS_AHEAD || tries >= HERO_FACTS_TRIES) break;
        hero_facts_pause();
    }
    char text[160];
    int n = snprintf(text, sizeof text, "%lld %lld %llu %lld %lld %lld", (long long)asked, device, file, size,
                     (long long)written, (long long)changed);
    if (n <= 0 || (size_t)n >= sizeof text) {
        *status = HERO_OS_FAILED;
        return hero_str_from_bytes("", 0);
    }
    *status = HERO_OS_OK;
    return hero_str_from_bytes(text, (int64_t)n);
}

int64_t hero_file_clock(void) {
    return hero_facts_clock();
}
