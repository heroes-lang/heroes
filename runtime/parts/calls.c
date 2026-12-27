/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/calls.c — the calls that led to an abort, beneath its place (panel
 * 253's R5, ratified 2026-11-19; design.md §1.12, §4.17).
 *
 * An abort names one place, the innermost, by the place the compiler passes
 * (`parts/place.c`). An index out of range in `pick`, called by `middle`,
 * called by `outer`, called by `main`, said `at deep.hero:3:12, in
 * deep.pick` and nothing of the three calls above it; an assert inside a
 * package said the package's line and never the program's call into it. So
 * every stop that ends through `hero_abort` (`parts/panic.c`) tells, beneath
 * its report, the calls of the program that led there, innermost first:
 *
 *     panic: array index out of range
 *       at deep.hero:3:12, in deep.pick
 *       called from 0x100000e48, in deep.middle
 *       called from 0x100000eb4, in deep.outer
 *       called from 0x100000f1c, in deep.main
 *
 * WHAT IT READS. The frame records, from this function's own frame up, inside
 * the thread's stack bounds (`parts/stack.c`'s, measured as the thread is
 * claimed), each return address inside a Heroes function told. Starting at its
 * own frame, the walk meets the runtime's frames first and then the frame
 * that called the runtime, the one the abort was raised in, which is told
 * too: at `-O2` the function whose place the report names is often inlined
 * into it (`pick` and `middle` into `outer`), and that frame's address is the
 * one whose line table holds every inlined call (panel 253's critic, finding
 * 1, by `otool` and `atos`; the sitting's prototype skipped it and lost two
 * calls of three). What is not repeated is the place itself: where that frame
 * is the place's own function, or a function of the Heroes library that
 * stops at its caller's place (`emit/stop_place.hero`), the walk's first
 * lines would say the place again, and they are left out (`hero_calls_choose`).
 *
 * WHAT A LINE SAYS. The address is the executable file's own, the one
 * `atos -o <binary>`, `llvm-symbolizer --obj=<binary>` and `addr2line -e
 * <binary>` take, so a reader holding the binary turns it into a `.hero` line;
 * every build carries line tables (`compiler/cli/flags.hero`, `debug_words`).
 * The runtime reads none of them (the sitting's ruling): `heroes run` and
 * `heroes test`, the program's parent, do, and print the line in its place
 * (`compiler/cli/abort_calls.hero`), `called from deep.hero:6, in
 * deep.middle`, every inlined call with its own line. They ask through the
 * file `HEROES_CALLS` names, read once as the program starts and taken out of
 * its environment so no program it starts inherits it (`hero_calls_channel`):
 * the frames go there instead of to stderr, and the parent tells them, so a
 * program's stderr is never a pipe the compiler reads.
 *
 * WHAT IT MAY DO, AT AN ABORT. Every read of a frame is checked against the
 * thread's bounds and must climb; the walk runs on the thread's own stack
 * alone, so a stop told from a signal's alternate stack (the stack guard's)
 * walks nothing. It allocates nothing: the names are the symbol tables' own
 * strings and every line is written from the stack, by `hero_stack_say`
 * (`write(2)`) or to the file by `write`. **On Linux no name is asked of
 * `dladdr`**, which waits while another thread holds the loader inside
 * `dlopen` (glibc 2.41, the sitting's ffi-pragmatist and critic, finding 15:
 * still waiting after 5 s), so an abort beside a library's constructor would
 * hang after its report: the executable's own table answers
 * (`parts/symbols.c`), and every Heroes function lives in the executable.
 * Darwin's `dladdr` returned at once in the same probe and is asked there, as
 * the guard asks it.
 *
 * ON WINDOWS the walk is the system's, `RtlCaptureStackBackTrace`, which
 * unwinds by the tables every x64 image carries and needs no frame record, so
 * no frame word is asked there (`hero_frame_records_asked`); and a frame is
 * named from the PDB the link wrote beside the binary, read by this runtime
 * itself (`parts/pdb.c`), never by DbgHelp, whose loading at an abort waits
 * on the loader's lock as `dladdr` does on Linux. The file is found as the
 * system started it (the process's own parameters, no lock taken), its PDB
 * beside it by the name the image records, held to the image's GUID; and
 * the address told is the file's own, its preferred base read from the
 * file's headers, the one `llvm-symbolizer` and the parent's own reader
 * take. Nothing is allocated: the PDB is mapped, the names copied into
 * static rooms. A stop told from the vectored handler walks nothing, as on
 * POSIX (`parts/stack.c`'s `hero_stack_handler_stop`).
 *
 * ON LINUX THE FRAMES ARE CLIMBED BY THE CALL FRAME INFORMATION (defect 3452,
 * 2026-12-25; `parts/cfi.c`), and by a frame record only where the frame is
 * the program's or this runtime's own, which keep one
 * (`-fno-omit-frame-pointer`, `compiler/cli/flags.hero`'s `frame_words`). C's
 * need not, and may hold anything in the frame register: until that day the
 * walk took it for a record's address wherever C called a callback that
 * stopped, and where C held an address of its own room, which it had not
 * written, the calls told were an earlier call's, `called from ..., in
 * main.under, 85 times`, all returned (Linux arm64, 3 runs of 3 at `-O0` and
 * at `-O2`). Darwin's ABI keeps a record in every function.
 *
 * WHAT IT CANNOT SEE, said. On Linux a function of C no table describes, a
 * routine of assembly or one of a C library built without tables, musl's
 * among them: the walk ends there, and the Heroes callers above it go untold. A binary
 * stripped of its symbol table names no frame, nor one on Windows whose PDB
 * is not beside it, or is another link's.
 */

/* At most this many distinct calls are told, innermost first, and at most this
 * many frames read; a call repeated frame after frame, a recursion, is one
 * line with its count. */
#define HERO_CALLS_KEPT 64
#define HERO_CALLS_WALKED 4096

/* A name as the walk tells it, at most this many bytes. */
#define HERO_CALLS_NAME 512

/* The function the report's place names, as its writer was handed it
 * (`parts/place.c`, `hero_report_place`), or NULL where the stop names none.
 * The first place written wins: a report writes one, and one report is
 * written per process. */
static _Atomic(const char *) hero_calls_place = NULL;

static void hero_calls_note_place(const char *function) {
    const char *none = NULL;
    if (function != NULL) atomic_compare_exchange_strong(&hero_calls_place, &none, function);
}

/* The file the program's parent asked the calls to be written to, empty where
 * none was asked, read once as the program starts and taken out of its
 * environment, so no program it starts inherits it. */
#define HERO_CALLS_VARIABLE "HEROES_CALLS"

#if !defined(_WIN32)

#include <errno.h>
#include <fcntl.h>
#if defined(__APPLE__)
#include <mach-o/loader.h>
#else
#include <sys/auxv.h>
#endif

/* A program the system started with more rights than its caller's
 * (set-user-ID) takes no file from its environment. */
static char hero_calls_file[4096];

static void hero_calls_channel(void) {
    const char *given = getenv(HERO_CALLS_VARIABLE);
    if (given == NULL) return;
#if defined(__APPLE__)
    int secure = issetugid();
#else
    int secure = getauxval(AT_SECURE) != 0;
#endif
    size_t n = strlen(given);
    if (!secure && n > 0 && n < sizeof hero_calls_file) memcpy(hero_calls_file, given, n + 1);
    unsetenv(HERO_CALLS_VARIABLE);
}

static int hero_calls_asked(void) { return hero_calls_file[0] != '\0'; }

#if defined(__APPLE__)
/* The executable's Mach-O header, where the system mapped it. Weak, so an
 * image that is not an executable links and walks nothing. */
extern const struct mach_header_64 _mh_execute_header __attribute__((weak_import));

/* How far the system moved the executable from the addresses its file gives:
 * the header's place less the `__TEXT` segment's address in the file, read off
 * the load commands mapped beside it. 0 and false where it is not there. */
static int hero_calls_slide(uintptr_t *slide) {
    const struct mach_header_64 *mh = &_mh_execute_header;
    if (mh == NULL || mh->magic != MH_MAGIC_64) return 0;
    const char *at = (const char *)(mh + 1);
    for (uint32_t i = 0; i < mh->ncmds; i++) {
        const struct load_command *lc = (const struct load_command *)at;
        if (lc->cmdsize < sizeof *lc) return 0;
        if (lc->cmd == LC_SEGMENT_64) {
            const struct segment_command_64 *seg = (const struct segment_command_64 *)at;
            if (strncmp(seg->segname, "__TEXT", sizeof seg->segname) == 0) {
                *slide = (uintptr_t)mh - (uintptr_t)seg->vmaddr;
                return 1;
            }
        }
        at += lc->cmdsize;
    }
    return 0;
}
#endif

/* The symbol of the executable's function whose bytes hold `addr`, or NULL,
 * and in `*file` the address the file gives it. Linux: the executable's own
 * table, never `dladdr` (above). Darwin: `dladdr`, an answer only where the
 * image is the executable. The name is the table's own, kept for the
 * process's life. */
static const char *hero_calls_symbol(uintptr_t addr, uintptr_t *file) {
#if defined(__linux__)
    const char *own = hero_own_symbol(addr);
    if (own == NULL || !hero_own_file_address(addr, file)) return NULL;
    return own;
#elif defined(__APPLE__)
    Dl_info info;
    uintptr_t slide = 0;
    if (dladdr((void *)addr, &info) == 0 || info.dli_sname == NULL) return NULL;
    if (info.dli_fbase != (const void *)&_mh_execute_header || !hero_calls_slide(&slide)) return NULL;
    *file = addr - slide;
    return info.dli_sname;
#else
    (void)addr;
    (void)file;
    return NULL;
#endif
}

#else

#include <stdlib.h>
#include <windows.h>
#include <winternl.h>

/* The image this runtime is linked into, as the system mapped it (the
 * linker's own symbol for its base, link.exe's and lld-link's alike). */
extern IMAGE_DOS_HEADER __ImageBase;

static wchar_t hero_calls_file[4096];

static void hero_calls_channel(void) {
    static wchar_t named[4096];
    DWORD n = GetEnvironmentVariableW(L"" HERO_CALLS_VARIABLE, named, 4096);
    hero_calls_file[0] = 0;
    if (n == 0 && GetLastError() == ERROR_ENVVAR_NOT_FOUND) return;
    /* Made here in the form that opens at any depth (parts/reach.c), so a
     * report asks the system for no path's whole name as the program ends. */
    if (n > 0 && n < 4096 && !hero_path_reach(named, hero_calls_file, 4096)) hero_calls_file[0] = 0;
    /* Out of the C library's copy and the process's own block, which
     * `parts/run.c` hands a child (`GetEnvironmentStringsW`). */
    (void)_wputenv_s(L"" HERO_CALLS_VARIABLE, L"");
    (void)SetEnvironmentVariableW(L"" HERO_CALLS_VARIABLE, NULL);
}

static int hero_calls_asked(void) { return hero_calls_file[0] != 0; }

/* The image and its PDB, read once, at the first name asked: 0 unread, 1
 * read, -1 not there. */
static int hero_calls_pdb_state = 0;
static HeroPe hero_calls_image;
static uint64_t hero_calls_file_base;
static HeroPdb hero_calls_pdb;

/* The executable's path as the system started it, from the process's own
 * parameters: `GetModuleFileNameW` is not asked, since it may wait on the
 * loader's lock. NULL where it is not there. */
static const UNICODE_STRING *hero_calls_image_path(void) {
    PEB *peb = NtCurrentTeb()->ProcessEnvironmentBlock;
    if (peb == NULL || peb->ProcessParameters == NULL) return NULL;
    const UNICODE_STRING *path = &peb->ProcessParameters->ImagePathName;
    if (path->Buffer == NULL || path->Length == 0 || path->Length / sizeof(wchar_t) >= 32000) return NULL;
    return path;
}

/* A file opened for reading, by its whole path, the system's own or one beside
 * it, at any depth; or INVALID_HANDLE_VALUE. */
static HANDLE hero_calls_open_read(const wchar_t *path) {
    static wchar_t reached[32768];
    if (wcslen(path) > HERO_REACH_PLAIN) {
        if (!hero_reach_opened(path, reached, sizeof reached / sizeof reached[0])) return INVALID_HANDLE_VALUE;
        path = reached;
    }
    return CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL, NULL);
}

static int hero_calls_pdb_read(void) {
    HeroPe *pe = &hero_calls_image;
    unsigned char guid[16];
    char recorded[1024];
    if (!hero_pe_open(pe, (const unsigned char *)&__ImageBase, 4096, 1) || !hero_pe_pdb(pe, guid, recorded, sizeof recorded))
        return 0;
    const UNICODE_STRING *image = hero_calls_image_path();
    if (image == NULL) return 0;
    static wchar_t path[32768];
    size_t len = image->Length / sizeof(wchar_t);
    memcpy(path, image->Buffer, len * sizeof(wchar_t));
    path[len] = 0;

    /* The preferred base, from the file's headers: the loader may write the
     * base it chose into the mapped ones. */
    static unsigned char headers[4096];
    HANDLE h = hero_calls_open_read(path);
    if (h == INVALID_HANDLE_VALUE) return 0;
    DWORD got = 0;
    BOOL ok = ReadFile(h, headers, sizeof headers, &got, NULL);
    CloseHandle(h);
    HeroPe file;
    if (!ok || !hero_pe_open(&file, headers, got, 0)) return 0;
    hero_calls_file_base = file.image_base;

    /* The PDB beside it, by the last part of the name the image records. */
    size_t folder = len;
    while (folder > 0 && path[folder - 1] != L'\\' && path[folder - 1] != L'/') folder--;
    const char *last = recorded + hero_pdb_last_part(recorded);
    int wide = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, last, -1, path + folder,
                                   (int)(sizeof path / sizeof path[0] - folder));
    if (wide <= 0) return 0;
    h = hero_calls_open_read(path);
    if (h == INVALID_HANDLE_VALUE) return 0;
    LARGE_INTEGER size;
    HANDLE m = NULL;
    if (GetFileSizeEx(h, &size) && size.QuadPart > 0) m = CreateFileMappingW(h, NULL, PAGE_READONLY, 0, 0, NULL);
    CloseHandle(h);
    if (m == NULL) return 0;
    const void *view = MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0);
    CloseHandle(m);
    unsigned char pdb_guid[16];
    if (view == NULL) return 0;
    if (!hero_pdb_open(&hero_calls_pdb, (const unsigned char *)view, (size_t)size.QuadPart) ||
        !hero_pdb_guid(&hero_calls_pdb, pdb_guid) || memcmp(guid, pdb_guid, 16) != 0) {
        UnmapViewOfFile(view);
        return 0;
    }
    return 1;
}

/* The name of the executable's function whose bytes hold `addr`, into a room
 * the next call writes over, or NULL; in `*file` the address the file gives
 * it. */
static const char *hero_calls_symbol(uintptr_t addr, uintptr_t *file) {
    static char name[HERO_CALLS_NAME];
    if (hero_calls_pdb_state == 0) hero_calls_pdb_state = hero_calls_pdb_read() ? 1 : -1;
    if (hero_calls_pdb_state != 1) return NULL;
    uintptr_t base = (uintptr_t)&__ImageBase;
    if (addr < base || addr - base >= hero_calls_image.image_size) return NULL;
    uint32_t rva = (uint32_t)(addr - base);
    uint16_t seg = 0;
    uint32_t off = 0;
    HeroPdbProc proc;
    if (!hero_pe_section_of(&hero_calls_image, rva, &seg, &off)) return NULL;
    if (!hero_pdb_proc_at(&hero_calls_pdb, seg, off, &proc, name, sizeof name)) return NULL;
    *file = (uintptr_t)(hero_calls_file_base + rva);
    return name;
}

#endif

/* A Heroes symbol whose component is the compiler's own marker, `0`
 * (`emit/ctype.hero`'s `SYNTHETIC`, `hero_stack_marked`): a callback's thunk,
 * `h_0cb_<module>_<name>`, which C calls and which calls the function it
 * names, inlined into it at `-O2`. Its frame is told only where it holds that
 * function's code (`hero_calls_choose`): at `-O0` it is a call no line of the
 * program wrote, and told it reads as a second call of the function it enters
 * (the sitting's ffi-pragmatist). A component led by `1` is a package's
 * module, whose every frame is the program's own (defect 3244). */
static int hero_calls_is_glue(const char *sym) {
    if (sym[0] == '_') sym++;
    return hero_stack_marked(sym + 2);
}

/* A function of the Heroes library, whose stops name its caller's place
 * (`emit/stop_place.hero`, `in_library`): `h_library_...`, the component
 * `source.LIBRARY_MODULE` gives every one of them in every program. */
static int hero_calls_in_library(const char *sym) {
    if (sym[0] == '_') sym++;
    return strncmp(sym, "h_library_", 10) == 0;
}

/* A name as the walk tells it, into a buffer on the stack: the guard's
 * spelling (`hero_stack_say_heroes_name`), the program's own spellings first,
 * cut where the buffer ends. `*invented` says whether the name was one the
 * compiler made beside the module's, an instance's among them. */
typedef struct {
    char text[HERO_CALLS_NAME];
    size_t used;
} HeroCallsName;

static void hero_calls_put(HeroCallsName *n, const char *s, size_t len) {
    size_t room = sizeof n->text - 1 - n->used;
    if (len > room) len = room;
    memcpy(n->text + n->used, s, len);
    n->used += len;
    n->text[n->used] = '\0';
}

static void hero_calls_spell(HeroCallsName *n, const char *sym, int *invented) {
    n->used = 0;
    n->text[0] = '\0';
    *invented = 0;
    if (sym[0] == '_') sym++;
    size_t whole = 0;
    const char *spelled = hero_stack_spelled(sym, strlen(sym), &whole);
    if (spelled != NULL) {
        hero_calls_put(n, spelled, whole);
        return;
    }
    const char *rest = sym + 2;
    /* A thunk is told by the function it enters, its marker left out, as the
     * guard tells it (defect 2277); a package's module, led by `1`, is kept
     * (defect 3244). */
    if (hero_stack_marked(rest)) {
        const char *marker = strchr(rest, '_');
        if (marker != NULL && marker[1] != '\0') rest = marker + 1;
    }
    const char *us = strchr(rest, '_');
    if (us == NULL || us[1] == '\0') {
        hero_calls_put(n, sym, strlen(sym));
        return;
    }
    size_t len = 0;
    const char *module = hero_stack_spelled(rest, (size_t)(us - rest), &len);
    if (module != NULL) {
        hero_calls_put(n, module, len);
    } else {
        hero_calls_put(n, rest, (size_t)(us - rest));
    }
    hero_calls_put(n, ".", 1);
    const char *named = us + 1;
    if (hero_stack_marked(named) && named[1] != '\0') {
        named++;
        *invented = 1;
    }
    hero_calls_put(n, named, strlen(named));
}

/* Whether the spelled name is the function the place names: the same text, or
 * for an instance of a generic function, the place's name with the instance's
 * `_<hash>` after it (`emit/mangle.hero`'s `instance_of`), since a place
 * names an instance by its template's name (`ir/mono.hero`). */
static int hero_calls_names_place(const HeroCallsName *n, int invented) {
    const char *place = atomic_load(&hero_calls_place);
    if (place == NULL) return 0;
    size_t p = strlen(place);
    if (n->used < p || memcmp(n->text, place, p) != 0) return 0;
    if (n->used == p) return 1;
    if (!invented || n->text[p] != '_' || n->used == p + 1) return 0;
    for (size_t i = p + 1; i < n->used; i++) {
        char c = n->text[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return 0;
    }
    return 1;
}

/* One call: the return address less one, inside the call instruction, which
 * is what every symbolizer is asked; the file's address of it; its symbol; how
 * many frames in a row returned there. */
typedef struct {
    uintptr_t file;
    const char *sym;
    uint64_t times;
} HeroCall;

typedef struct {
    HeroCall calls[HERO_CALLS_KEPT];
    int count;
    uint64_t beyond; /* calls past the kept ones */
    int cut;         /* the walk stopped at its bound, not at the stack's end */
} HeroCalls;

/* Whether a frame returning to `ret` opens a call of its own, kept: not the
 * call before it again, and room left. */
__attribute__((unused)) static int hero_calls_fresh(const HeroCalls *out, uintptr_t last, uintptr_t ret) {
    int again = out->count > 0 && last == ret - 1;
    return !again && out->beyond == 0 && out->count < HERO_CALLS_KEPT;
}

/* A Heroes function's frame returning to `ret`: a call kept, a recursion's
 * count, or one past the kept. */
static void hero_calls_keep(HeroCalls *out, uintptr_t *last, uintptr_t ret, uintptr_t file, const char *sym) {
    int again = out->count > 0 && *last == ret - 1;
    if (again && out->beyond == 0) {
        out->calls[out->count - 1].times++;
    } else if (out->beyond == 0 && out->count < HERO_CALLS_KEPT) {
        out->calls[out->count].file = file;
        out->calls[out->count].sym = sym;
        out->calls[out->count].times = 1;
        out->count++;
    } else if (!again) {
        out->beyond++;
    }
    *last = ret - 1;
}

#if !defined(_WIN32)

/* An AArch64 return address a C library built with pointer authentication
 * saved is signed in its upper bits; a user address is under 2^48 on both
 * AArch64 platforms. x86-64 signs nothing. */
static uintptr_t hero_calls_plain(uintptr_t ret) {
#if defined(__aarch64__)
    return ret & (((uintptr_t)1 << 48) - 1);
#else
    return ret;
#endif
}

/* `parts/cbstack.c`, included later: where a callback runs on a stack of the
 * runtime's own (panel 263's route (b'')), the record whose next leaves the
 * stack it stands on for another is one of the route's, and the range of the
 * stack it leads to. */
static bool hero_cb_walk_crosses(uintptr_t fp, uintptr_t next, uintptr_t tlo, uintptr_t thi, uintptr_t *lo,
                                 uintptr_t *hi);

#if defined(HERO_CFI)
/* Where the walk stands on Linux: in the function holding `pc`, a return
 * address where `called` and else where a signal stopped it, on the stack
 * `[lo, hi)`, its frame register `reg`, its stack pointer `sp`, or, where
 * `sp_known` is false, no lower than `sp`; `lr` is AArch64's link register,
 * a signal's alone. */
typedef struct {
    uintptr_t pc, sp, reg, lr, lo, hi;
    bool called, sp_known;
} HeroCallsAt;

/* `parts/cbstack.c`, included later: the stack `at` lies on, of those a walk
 * may read; and whether the record at `at->reg` is one a callback's entry
 * made, and then where C called the callback from, as the entry kept it. */
static bool hero_cb_walk_range(uintptr_t at, uintptr_t tlo, uintptr_t thi, uintptr_t *lo, uintptr_t *hi);
static bool hero_cb_walk_entered(HeroCallsAt *at, uintptr_t tlo, uintptr_t thi);

/* One frame up by the table of the image that holds it; the rows are kept by
 * return address, as `hero_stack_up_through_c` keeps them. */
static bool hero_calls_table_up(HeroCallsAt *at, HeroStackRowRead *read) {
    HeroCfiRow row;
    if (at->called) {
        HeroStackRowRead *r = &read[(at->pc ^ (at->pc >> 5)) & (HERO_STACK_ROWS - 1)];
        if (r->at != at->pc) {
            r->at = at->pc;
            r->ok = hero_own_cfi_row(at->pc, 1, &r->row);
        }
        if (!r->ok) return false;
        row = r->row;
    } else if (!hero_own_cfi_row(at->pc, 0, &row)) {
        return false;
    }
    if (row.cfa_reg == HERO_CFI_SP && !at->sp_known) return false;
    if (!hero_stack_c_step(&row, &at->pc, &at->sp, &at->reg, &at->lr, !at->called, at->lo, at->hi)) return false;
    at->called = true;
    at->sp_known = true;
    return true;
}

/* On to what a signal interrupted, where a handler of C's returns to its
 * delivery (`hero_stack_delivered`). */
static bool hero_calls_signal_up(HeroCallsAt *at, uintptr_t tlo, uintptr_t thi) {
    uintptr_t kept = at->called && at->sp_known ? hero_stack_delivered(at->pc, at->sp, at->hi) : 0;
    if (kept == 0) return false;
    uintptr_t pc = 0, reg = 0, sp = 0, lr = 0, lo = 0, hi = 0;
    hero_stack_regs((void *)kept, &pc, &reg, &sp, &lr);
    if (!hero_cb_walk_range(sp, tlo, thi, &lo, &hi)) return false;
    *at = (HeroCallsAt){pc, sp, reg, lr, lo, hi, false, true};
    return true;
}

/* One frame up by the record at `at->reg`, that of a function of the program's
 * or this runtime's: on the same stack, or on the one an open door of the
 * callbacks' route leads to (`hero_cb_walk_crosses`). */
static bool hero_calls_record_up(HeroCallsAt *at, uintptr_t tlo, uintptr_t thi) {
    if (!at->called) return false;
    if (at->reg < at->lo || at->reg >= at->hi) {
        if (!hero_cb_walk_crosses(0, at->reg, tlo, thi, &at->lo, &at->hi)) return false;
        at->sp = at->lo;
    }
    if (hero_cb_walk_entered(at, tlo, thi)) return true;
    if (at->reg < at->sp || at->hi - at->reg < 2 * sizeof(uintptr_t) || (at->reg & (sizeof(uintptr_t) - 1)) != 0) {
        return false;
    }
    uintptr_t next = hero_stack_word(at->reg);
    at->pc = hero_calls_plain(hero_stack_word(at->reg + sizeof(uintptr_t)));
    at->sp = at->reg + 2 * sizeof(uintptr_t);
    at->sp_known = false;
    at->reg = next;
    return at->pc != 0;
}

/* The frames from this runtime's own at `at` up, the thread's own stack
 * `[tlo, thi)`. */
static void hero_calls_walk(HeroCallsAt at, uintptr_t tlo, uintptr_t thi, HeroCalls *out) {
    out->count = 0;
    out->beyond = 0;
    out->cut = 0;
    uintptr_t last = 0;
    HeroStackRowRead read[HERO_STACK_ROWS];
    for (int k = 0; k < HERO_STACK_ROWS; k++) read[k].at = 0;
    for (int i = 0; i < HERO_CALLS_WALKED; i++) {
        uintptr_t file = 0, ret = at.pc + (at.called ? 0u : 1u);
        const char *sym = hero_calls_symbol(ret - 1, &file);
        int own = sym != NULL && hero_stack_is_heroes(sym);
        if (own) hero_calls_keep(out, &last, ret, file, sym);
        if (hero_calls_table_up(&at, read) || hero_calls_signal_up(&at, tlo, thi)) continue;
        if (!own && (sym == NULL || strncmp(sym, "hero_", 5) != 0)) return;
        if (!hero_calls_record_up(&at, tlo, thi)) return;
    }
    out->cut = 1;
}
#else
/* The frame records from `fp` up, within [lo, hi), crossing to another stack
 * only at the route's records, the thread's own stack `[tlo, thi)`. */
static void hero_calls_walk(uintptr_t fp, uintptr_t lo, uintptr_t hi, uintptr_t tlo, uintptr_t thi, HeroCalls *out) {
    out->count = 0;
    out->beyond = 0;
    out->cut = 0;
    uintptr_t last = 0;
    for (int i = 0;; i++) {
        if (i == HERO_CALLS_WALKED) {
            out->cut = 1;
            return;
        }
        if (fp < lo || fp >= hi || hi - fp < 2 * sizeof(uintptr_t) || (fp & (sizeof(uintptr_t) - 1)) != 0) return;
        uintptr_t next = hero_stack_word(fp);
        uintptr_t ret = hero_calls_plain(hero_stack_word(fp + sizeof(uintptr_t)));
        if (ret == 0) return;
        uintptr_t file = 0;
        const char *sym = hero_calls_symbol(ret - 1, &file);
        if (sym != NULL && hero_stack_is_heroes(sym)) hero_calls_keep(out, &last, ret, file, sym);
        if ((next <= fp || next >= hi) && !hero_cb_walk_crosses(fp, next, tlo, thi, &lo, &hi)) return;
        fp = next;
    }
}
#endif

#else

/* One return address the walk read, named from the PDB and kept where it is a
 * Heroes function's; a kept call's name copied into a room of its own, since
 * the PDB's reader hands each name in one room. */
static void hero_calls_read(HeroCalls *out, uintptr_t *last, uintptr_t ret) {
    static char names[HERO_CALLS_KEPT][HERO_CALLS_NAME];
    uintptr_t file = 0;
    const char *sym = hero_calls_symbol(ret - 1, &file);
    if (sym == NULL || !hero_stack_is_heroes(sym)) return;
    if (hero_calls_fresh(out, *last, ret)) {
        size_t len = strlen(sym);
        if (len >= HERO_CALLS_NAME) len = HERO_CALLS_NAME - 1;
        memcpy(names[out->count], sym, len);
        names[out->count][len] = '\0';
        sym = names[out->count];
    }
    hero_calls_keep(out, last, ret, file, sym);
}

#if defined(__x86_64__)

/* `parts/cbstack.c`, included later: where a callback runs on a stack of the
 * runtime's own (panel 263's route (b'')), the frame the walk stands in that
 * leaves the stack it is bounded by for another, one of the route's two, and
 * the bounds of the stack it leads to. */
static int hero_cb_walk_crosses_win(CONTEXT *ctx, uintptr_t begin, uintptr_t *lo, uintptr_t *hi, const void **at);

/* THE RETURN ADDRESSES FROM THIS FRAME UP, READ BY THE SYSTEM'S UNWINDER
 * ACROSS THE ROUTE'S STACKS (defect d-lane-ci13-triage-3, lane winsan). Each
 * frame is unwound by the tables every x64 image carries, a function with no
 * entry there a leaf whose return address its stack pointer names, within the
 * stack the walk stands on, climbing, and from one stack to another only at
 * the route's two crossings, each told by its identity (`parts/cbstack.c`,
 * `hero_cb_walk_crosses_win`): the stub's frame on a runtime stack, which
 * returns into C where C called the callback, and a door's return on C's
 * stack, where the door's caller goes on on the runtime stack. Until then the
 * walk was `RtlCaptureStackBackTrace`, which reads no frame outside the stack
 * the thread information block names: an abort inside a callback C called
 * told the function that stopped and no call above it, the walk ending at the
 * stub (the box, `run/abort-calls-through-a-callback-from-c` at `-O0`: `pick`
 * alone where `outer` and `main` were owed), since step 221q put every
 * callback on a runtime stack the block names while it runs. */
static void hero_calls_walk(HeroCalls *out) {
    out->count = 0;
    out->beyond = 0;
    out->cut = 0;
    uintptr_t last = 0;
    CONTEXT ctx;
    RtlCaptureContext(&ctx);
    const NT_TIB *tib = (const NT_TIB *)NtCurrentTeb();
    uintptr_t lo = (uintptr_t)tib->StackLimit, hi = (uintptr_t)tib->StackBase;
    const void *at = NULL;
    for (int i = 0;; i++) {
        if (i == HERO_CALLS_WALKED) {
            out->cut = 1;
            return;
        }
        uintptr_t sp = (uintptr_t)ctx.Rsp;
        if (ctx.Rip == 0 || sp < lo || sp >= hi || hi - sp < sizeof(uintptr_t) || (sp & 7) != 0) return;
        if (i > 0) hero_calls_read(out, &last, (uintptr_t)ctx.Rip);
        DWORD64 image = 0;
        PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(ctx.Rip, &image, NULL);
        if (f == NULL) {
            ctx.Rip = *(const DWORD64 *)sp;
            ctx.Rsp = sp + sizeof(uintptr_t);
            continue;
        }
        int crossed = hero_cb_walk_crosses_win(&ctx, (uintptr_t)image + f->BeginAddress, &lo, &hi, &at);
        if (crossed < 0) return;
        if (crossed > 0) continue;
        PVOID data = NULL;
        DWORD64 established = 0;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER, image, ctx.Rip, f, &ctx, &data, &established, NULL);
        if ((uintptr_t)ctx.Rsp <= sp) return;
    }
}

#else

/* The return addresses the system's unwinder reads from this frame up, within
 * the stack the thread information block names. */
static void hero_calls_walk(HeroCalls *out) {
    static void *frames[HERO_CALLS_WALKED];
    out->count = 0;
    out->beyond = 0;
    out->cut = 0;
    USHORT n = RtlCaptureStackBackTrace(0, HERO_CALLS_WALKED, frames, NULL);
    if (n >= HERO_CALLS_WALKED) out->cut = 1;
    uintptr_t last = 0;
    for (USHORT i = 0; i < n; i++) {
        uintptr_t ret = (uintptr_t)frames[i];
        if (ret == 0) break;
        hero_calls_read(out, &last, ret);
    }
}

#endif

#endif

/* WHICH CALLS ARE TOLD, a mark for each kept one: 0 not told; 1 told; 2 told,
 * the place's own function inlined into it, so the parent leaves out of its
 * inlined calls the ones up to the place (`cli/abort_calls.hero`).
 *
 * The report already says its place, so the walk starts above it: past the
 * library's own functions, which stop at their caller's place
 * (`emit/stop_place.hero`), the first frame is the place's function, left
 * out, or a frame it was inlined into, a caller as well and told with its
 * mark. A stop that names no place leaves out nothing but the library's.
 * A thunk is told only where the frame under it is not the function it
 * enters, which is where that function was inlined into it. */
static void hero_calls_choose(const HeroCalls *c, unsigned char *told) {
    int at = 0;
    while (at < c->count && hero_calls_in_library(c->calls[at].sym)) told[at++] = 0;
    if (at < c->count && atomic_load(&hero_calls_place) != NULL) {
        HeroCallsName name;
        int invented = 0;
        hero_calls_spell(&name, c->calls[at].sym, &invented);
        told[at] = hero_calls_names_place(&name, invented) ? 0 : 2;
        at++;
    }
    for (; at < c->count; at++) {
        told[at] = 1;
        if (at > 0 && hero_calls_is_glue(c->calls[at].sym)) {
            HeroCallsName name, under;
            int invented = 0;
            hero_calls_spell(&name, c->calls[at].sym, &invented);
            hero_calls_spell(&under, c->calls[at - 1].sym, &invented);
            if (strcmp(name.text, under.text) == 0) told[at] = 0;
        }
    }
}

/* A number in decimal, into `buf`, its length returned. */
static size_t hero_calls_decimal(uint64_t v, char buf[24]) {
    char digits[24];
    size_t at = sizeof digits;
    do {
        digits[--at] = (char)('0' + (int)(v % 10));
        v /= 10;
    } while (v > 0);
    size_t n = sizeof digits - at;
    memcpy(buf, digits + at, n);
    return n;
}

/* The lines on stderr, as a binary run alone says them. */
static void hero_calls_say(const HeroCalls *c, const unsigned char *told) {
    for (int i = 0; i < c->count; i++) {
        if (told[i] == 0) continue;
        HeroCallsName name;
        int invented = 0;
        char hex[HERO_HEX_BUF];
        hero_calls_spell(&name, c->calls[i].sym, &invented);
        hero_stack_hex(c->calls[i].file, hex);
        hero_stack_say("  called from ");
        hero_stack_say(hex);
        hero_stack_say(", in ");
        hero_stack_say(name.text);
        if (c->calls[i].times > 1) {
            char count[24];
            size_t n = hero_calls_decimal(c->calls[i].times, count);
            hero_stack_say(", ");
            hero_stack_say_n(count, n);
            hero_stack_say(" times");
        }
        hero_stack_say("\n");
    }
    if (c->beyond > 0 || c->cut) {
        hero_stack_say("  and more calls above these");
        if (!c->cut) {
            char count[24];
            size_t n = hero_calls_decimal(c->beyond, count);
            hero_stack_say(", ");
            hero_stack_say_n(count, n);
        }
        hero_stack_say("\n");
    }
}

/* THE FILE THE PARENT ASKED FOR, created, never opened if it is there, and
 * no link followed, so a file named by an environment cannot be written
 * over: POSIX's `O_EXCL` and `O_NOFOLLOW`, Windows' `CREATE_NEW` and
 * `FILE_FLAG_OPEN_REPARSE_POINT`. */
#if !defined(_WIN32)
typedef int HeroCallsSink;

static int hero_calls_sink_open(HeroCallsSink *out) {
    int fd = open(hero_calls_file, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (fd < 0) return 0;
    *out = fd;
    return 1;
}

static void hero_calls_sink_close(HeroCallsSink fd) { close(fd); }

/* Every byte of `s` to `fd`, or false. */
static int hero_calls_write(HeroCallsSink fd, const char *s, size_t n) {
    while (n > 0) {
        ssize_t put = write(fd, s, n);
        if (put < 0 && errno == EINTR) continue;
        if (put <= 0) return 0;
        s += (size_t)put;
        n -= (size_t)put;
    }
    return 1;
}
#else
typedef HANDLE HeroCallsSink;

static int hero_calls_sink_open(HeroCallsSink *out) {
    HANDLE h = CreateFileW(hero_calls_file, GENERIC_WRITE, 0, NULL, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    *out = h;
    return 1;
}

static void hero_calls_sink_close(HeroCallsSink h) { CloseHandle(h); }

static int hero_calls_write(HeroCallsSink h, const char *s, size_t n) {
    while (n > 0) {
        DWORD ask = n > (1u << 20) ? (1u << 20) : (DWORD)n;
        DWORD put = 0;
        if (!WriteFile(h, s, ask, &put, NULL) || put == 0) return 0;
        s += put;
        n -= put;
    }
    return 1;
}
#endif

static int hero_calls_write_text(HeroCallsSink fd, const char *s) { return hero_calls_write(fd, s, strlen(s)); }

/* THE PARENT'S FILE (`compiler/cli/abort_calls.hero` reads it), one record a
 * line, every frame the walk kept and whether a binary alone would tell it:
 *
 *     heroes-calls 1
 *     spell <key>\t<spelling>          the program's spellings, as handed
 *     call <mark> <times> 0x<file address> <name>       `hero_calls_choose`'s mark
 *     beyond <count>                    or `cut`
 *
 * False where it could not be written, and the lines go to stderr instead. */
static int hero_calls_to_file(const HeroCalls *c, const unsigned char *told) {
    HeroCallsSink fd;
    if (!hero_calls_sink_open(&fd)) return 0;
    int ok = hero_calls_write_text(fd, "heroes-calls 1\n");
    const char *row = hero_stack_spellings;
    while (ok && row != NULL && *row != '\0') {
        const char *end = row;
        while (*end != '\0' && *end != '\n') end++;
        ok = hero_calls_write_text(fd, "spell ") && hero_calls_write(fd, row, (size_t)(end - row)) && hero_calls_write_text(fd, "\n");
        row = *end == '\n' ? end + 1 : end;
    }
    for (int i = 0; ok && i < c->count; i++) {
        HeroCallsName name;
        int invented = 0;
        char hex[HERO_HEX_BUF];
        char count[24];
        hero_calls_spell(&name, c->calls[i].sym, &invented);
        hero_stack_hex(c->calls[i].file, hex);
        size_t n = hero_calls_decimal(c->calls[i].times, count);
        const char *mark = told[i] == 2 ? "call 2 " : told[i] == 1 ? "call 1 " : "call 0 ";
        ok = hero_calls_write_text(fd, mark) && hero_calls_write(fd, count, n) && hero_calls_write_text(fd, " ") &&
             hero_calls_write_text(fd, hex) && hero_calls_write_text(fd, " ") && hero_calls_write(fd, name.text, name.used) &&
             hero_calls_write_text(fd, "\n");
    }
    if (ok && c->cut) ok = hero_calls_write_text(fd, "cut\n");
    if (ok && !c->cut && c->beyond > 0) {
        char count[24];
        size_t n = hero_calls_decimal(c->beyond, count);
        ok = hero_calls_write_text(fd, "beyond ") && hero_calls_write(fd, count, n) && hero_calls_write_text(fd, "\n");
    }
    hero_calls_sink_close(fd);
    return ok;
}

/* Told once per process, by the thread whose report this is. */
static _Atomic int hero_calls_told = 0;

/* The calls kept, chosen and told: to the parent's file where it asked for
 * one and it could be written, else on stderr. */
static void hero_calls_tell_kept(const HeroCalls *c) {
    if (c->count == 0) return;
    unsigned char told[HERO_CALLS_KEPT];
    hero_calls_choose(c, told);
    if (hero_calls_asked() && hero_calls_to_file(c, told)) return;
    hero_calls_say(c, told);
}

/* `parts/cbstack.c`, included later. */
static bool hero_cb_bounds_of(uintptr_t at, uintptr_t *lo, uintptr_t *hi);

/* Not inlined, so its own frame is a frame record the walk starts from. */
__attribute__((noinline)) static void hero_calls_tell(void) {
    if (atomic_exchange(&hero_calls_told, 1) != 0) return;
    HeroCalls c;
#if !defined(_WIN32)
#if defined(HERO_STACK_GUARD_YIELDS_TO_ASAN)
    uintptr_t lo = hero_stack_walk_lo, hi = hero_stack_walk_hi;
#else
    uintptr_t lo = hero_stack_lo, hi = hero_stack_hi;
#endif
    uintptr_t fp = (uintptr_t)__builtin_frame_address(0);
    uintptr_t tlo = lo, thi = hi;
    /* On a stack of this runtime's own a callback runs on (panel 263's route
     * (b''), `parts/cbstack.c`), the walk starts bounded by that stack and
     * crosses to the stack C entered the callback on at the entry's record. */
    if ((hi == 0 || fp < lo || fp >= hi) && !hero_cb_bounds_of(fp, &lo, &hi)) return;
#if defined(HERO_CFI)
    HeroCallsAt at = {0, 0, fp, 0, lo, hi, false, true};
    HERO_STACK_HERE(at.pc, at.sp);
    hero_calls_walk(at, tlo, thi, &c);
#else
    hero_calls_walk(fp, lo, hi, tlo, thi, &c);
#endif
#else
    if (atomic_load(&hero_stack_handler_stop)) return;
    hero_calls_walk(&c);
#endif
    hero_calls_tell_kept(&c);
}
