/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_printing.c — the system's printers, one member of the
 * archive the compiler puts on every program's link line (M-rebel-library,
 * 2026-11-22; `compiler/cli/layer.hero` builds, keys and links it). Its
 * header, `hero_printing.h`, says what each function answers; this file says
 * how.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so a definition
 * with another signature than the header's is `conflicting types` where it
 * is compiled.
 *
 * TWO ARMS. POSIX (macOS and Linux): CUPS's library, opened with `dlopen` at
 * the first call, as `hero_keyring.c` opens libsecret, so a build needs
 * neither its headers nor the library, a machine without it answers
 * `HERO_PRINTING_UNSUPPORTED`, and one code reaches the scheduler on both
 * systems: the destinations' calls for the printers and their papers, the
 * document calls for a job (`cupsCreateJob`, `cupsStartDocument`,
 * `cupsWriteRequestData`, `cupsFinishDocument`), and IPP's
 * Get-Job-Attributes for a job's state, its reasons, its words and its pages.
 * The copies of CUPS's records and the types of the functions found are
 * `hero_printing_cups.h`'s, held to CUPS's own header by the project's CI
 * and never by a program's build (panel 266's R1). Windows: the spooler's
 * calls (`EnumPrintersW`, `DeviceCapabilitiesW`, `GetJobW`, `SetJobW`,
 * `EnumJobsW`) for the printers, their papers and their jobs, and for a
 * document the system's own PDF
 * renderer (`Windows.Data.Pdf`, through `PdfCreateRenderer`) drawing each
 * page through Direct2D's print control into a print job the spooler opens
 * from a print ticket the printer's driver writes from the job's settings
 * (`PTConvertDevModeToPrintTicket`), its number told by the package's status
 * event. Those libraries but the spooler's, OLE's and the shell's light ones
 * are found with `GetProcAddress` at the first submission, so a program that
 * only lists printers loads none of them.
 *
 * THE LIBRARIES ARE LINKED BY THE MEMBER ITSELF, as `hero_keyring.c` links
 * its own: on Windows `winspool`, `gdi32`, `ole32` and `shlwapi` by `#pragma
 * comment(lib)`, and nothing on macOS or Linux. So a program that never calls
 * this member links none of them.
 *
 * MEMORY: a list is gathered in a block of `hero_layer_alloc`'s and copied
 * into the caller's buffer where it fits, so a short buffer gets nothing
 * written; every block is given back before the call returns.
 *
 * EVERY FAILURE THE SYSTEM GAVE IS TOLD BY ITS REASON, a row of one table in
 * each arm (`hero_printing_reasons`, lane b41-errno-sys, 2026-12-04): the
 * stage it is met at, the system's number, its kind and its words, the shape
 * every member of the layer shares (`platform/hero_layer_reasons.h`). A
 * refusal the layer words itself keeps its own words and no reason.
 *
 * Written from the platforms' documentation: CUPS's programming manual and
 * header reference, RFC 8011 and PWG 5100.13 and 5101.1 for IPP's attributes
 * and the papers' names, and Microsoft's reference for the spooler, the print
 * ticket, Direct2D's printing and `Windows.Data.Pdf`; no other library's
 * source.
 */

#include "hero_printing.h"

#include "hero_layer_alloc.h"
#include "hero_layer_reasons.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ==========================================================================
 * WHAT BOTH ARMS SHARE: the failure of the last call, the checks of what a
 * caller hands in, and the list a call writes.
 * ========================================================================== */

#define HERO_PRINTING_WORDS_MOST 1024

/* The last failure on this thread: its kind, the system's number, and its
 * words. Per thread, as `errno` is, so two threads' calls never read each
 * other's. */
static _Thread_local int64_t hero_printing_kind;
static _Thread_local int64_t hero_printing_os;
static _Thread_local char hero_printing_words[HERO_PRINTING_WORDS_MOST];
/* The reason of the last failure, a row of the arm's `hero_printing_reasons`,
 * 0 for a refusal the layer words itself. */
static _Thread_local int64_t hero_printing_why;

static void hero_printing_clear(void) {
    hero_printing_kind = HERO_PRINTING_OK;
    hero_printing_os = 0;
    hero_printing_why = 0;
    hero_printing_words[0] = '\0';
}

#if !defined(_WIN32)
/* The last failure as it stands, kept across a call that must not change it
 * (CUPS's job cancelled after a failed submission), and given back. */
typedef struct {
    int64_t kind;
    int64_t os;
    int64_t why;
    char words[HERO_PRINTING_WORDS_MOST];
} hero_printing_failure;

static void hero_printing_keep_failure(hero_printing_failure *kept) {
    kept->kind = hero_printing_kind;
    kept->os = hero_printing_os;
    kept->why = hero_printing_why;
    memcpy(kept->words, hero_printing_words, sizeof kept->words);
}

static void hero_printing_give_failure(const hero_printing_failure *kept) {
    hero_printing_kind = kept->kind;
    hero_printing_os = kept->os;
    hero_printing_why = kept->why;
    memcpy(hero_printing_words, kept->words, sizeof hero_printing_words);
}
#endif

/* Records a failure the layer words itself, with no reason, and answers -1,
 * the value every failing call answers. */
static int64_t hero_printing_fail(int64_t kind, int64_t os, const char *format, ...) {
    va_list words;

    hero_printing_kind = kind;
    hero_printing_os = os;
    hero_printing_why = 0;
    va_start(words, format);
    (void)vsnprintf(hero_printing_words, sizeof hero_printing_words, format, words);
    va_end(words);
    return -1;
}

/* Records a failure the system gave, of the reason `why` (a row of `rows`,
 * the arm's table) and the system's number `os`: the row's kind,
 * `HERO_PRINTING_OTHER` where no row holds it; and as its words the system's
 * own, `own`, where the row is its stage's last or CUPS's library's, which
 * name what no row names, else none, the row's words saying it all. Answers
 * -1. */
static int64_t hero_printing_fail_reason(const hero_reason *rows, size_t count, int64_t why, int64_t os, const char *own) {
    const hero_reason *row = hero_reason_row(rows, count, why);
    bool told = row != NULL && own != NULL && (row->number == HERO_REASON_ANY || row->stage == HERO_PRINTING_AT_LAYER);

    hero_printing_kind = row != NULL ? row->kind : HERO_PRINTING_OTHER;
    hero_printing_os = os;
    hero_printing_why = row != NULL ? why : 0;
    (void)snprintf(hero_printing_words, sizeof hero_printing_words, "%s", told ? own : "");
    return -1;
}

int64_t hero_printing_last_error(void) {
    return hero_printing_kind;
}

int64_t hero_printing_last_os_error(void) {
    return hero_printing_os;
}

int64_t hero_printing_last_message(void *buffer, uint64_t count) {
    size_t length = strlen(hero_printing_words);

    if (buffer != NULL && (uint64_t)length <= count) {
        memcpy(buffer, hero_printing_words, length);
    }
    return (int64_t)length;
}

/* Whether the `n` bytes at `s` are UTF-8: no overlong form, no surrogate,
 * nothing past U+10FFFF. */
static bool hero_printing_utf8(const unsigned char *s, size_t n) {
    size_t i = 0;

    while (i < n) {
        unsigned char c = s[i];
        size_t more;
        uint32_t code;

        if (c < 0x80) {
            i += 1;
            continue;
        }
        if (c >= 0xC2 && c <= 0xDF) {
            more = 1;
            code = c & 0x1Fu;
        } else if (c >= 0xE0 && c <= 0xEF) {
            more = 2;
            code = c & 0x0Fu;
        } else if (c >= 0xF0 && c <= 0xF4) {
            more = 3;
            code = c & 0x07u;
        } else {
            return false;
        }
        if (n - i <= more) {
            return false;
        }
        for (size_t k = 1; k <= more; k++) {
            if ((s[i + k] & 0xC0u) != 0x80u) {
                return false;
            }
            code = (code << 6) | (s[i + k] & 0x3Fu);
        }
        if ((more == 2 && (code < 0x800 || (code >= 0xD800 && code <= 0xDFFF))) || (more == 3 && (code < 0x10000 || code > 0x10FFFF))) {
            return false;
        }
        i += more + 1;
    }
    return true;
}

/* Whether `s` is a name this layer takes: not NULL, UTF-8, at most
 * `HERO_PRINTING_NAME_MOST` bytes, and empty only where `may_be_empty`;
 * where it is not, the failure is recorded with `what` in its words. */
static bool hero_printing_name(const char *what, const char *s, bool may_be_empty) {
    size_t length;

    if (s == NULL) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "no %s was given", what);
        return false;
    }
    length = strlen(s);
    if (length == 0 && !may_be_empty) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "the %s is empty", what);
        return false;
    }
    if (length > HERO_PRINTING_NAME_MOST) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "the %s is %zu bytes long, past the %d a name may hold", what, length, HERO_PRINTING_NAME_MOST);
        return false;
    }
    if (!hero_printing_utf8((const unsigned char *)s, length)) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "the %s is not UTF-8", what);
        return false;
    }
    return true;
}

/* Whether a buffer and its count agree: a count with no bytes behind it is
 * refused. */
static bool hero_printing_room(const void *buffer, uint64_t count) {
    if (buffer == NULL && count > 0) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "a count of %llu bytes was given with no buffer", (unsigned long long)count);
        return false;
    }
    return true;
}

/* Whether a job's settings are within their values (`hero_printing_submit`
 * in the header), every arm asking the same before the system is reached. */
static bool hero_printing_settings(const void *pdf, uint64_t size, int64_t copies, int64_t orientation, int64_t sides, int64_t color, int64_t collate, const int64_t *ranges, uint64_t range_count) {
    static const char signature[] = "%PDF-";
    uint64_t look = size < 1024 ? size : 1024;
    bool found = false;

    if (pdf == NULL && size > 0) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "a document of %llu bytes was given with no bytes", (unsigned long long)size);
        return false;
    }
    /* A PDF's header stands in its first 1024 bytes (ISO 32000-1, 7.5.2's
     * implementation note, which readers honour). */
    for (uint64_t i = 0; pdf != NULL && i + 5 <= look && !found; i++) {
        found = memcmp((const char *)pdf + i, signature, 5) == 0;
    }
    if (!found) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "the document is not a PDF: no %%PDF- header in its first %llu bytes", (unsigned long long)look);
        return false;
    }
    if (copies < 1 || copies > HERO_PRINTING_COPIES_MOST) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "%lld copies were asked, and a job takes 1 to %d", (long long)copies, HERO_PRINTING_COPIES_MOST);
        return false;
    }
    if (orientation < HERO_PRINTING_PORTRAIT || orientation > HERO_PRINTING_REVERSE_PORTRAIT) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "orientation %lld is none of the four", (long long)orientation);
        return false;
    }
    if (sides < HERO_PRINTING_ONE_SIDED || sides > HERO_PRINTING_TWO_SIDED_SHORT_EDGE) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "sides %lld is none of the three", (long long)sides);
        return false;
    }
    if (color < HERO_PRINTING_COLOR_DEFAULT || color > HERO_PRINTING_MONOCHROME) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "colour %lld is none of the three", (long long)color);
        return false;
    }
    if (collate != 0 && collate != 1) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "collate is %lld, where it is 0 or 1", (long long)collate);
        return false;
    }
    if ((ranges == NULL && range_count > 0) || range_count % 2 != 0 || range_count > 2 * (uint64_t)HERO_PRINTING_RANGES_MOST) {
        hero_printing_fail(HERO_PRINTING_INVALID, 0, "%llu numbers were given as page ranges, where they are pairs, at most %d", (unsigned long long)range_count, HERO_PRINTING_RANGES_MOST);
        return false;
    }
    for (uint64_t i = 0; i < range_count; i += 2) {
        int64_t first = ranges[i];
        int64_t last = ranges[i + 1];

        if (first < 1 || last < first || (i > 0 && first <= ranges[i - 1] + 1)) {
            hero_printing_fail(HERO_PRINTING_INVALID, 0, "page range %lld-%lld is out of order: a range runs from page 1 or later to a page not before its first, each after the one before it and not touching it", (long long)first, (long long)last);
            return false;
        }
        /* In order, and past the largest page number IPP's `page-ranges`
         * and the spooler's counts hold (lane b41-errno-sys, which found it
         * told out of order). */
        if (last > INT32_MAX) {
            hero_printing_fail(HERO_PRINTING_INVALID, 0, "page range %lld-%lld names page %lld, past %d, the last page a job may name", (long long)first, (long long)last, (long long)last, INT32_MAX);
            return false;
        }
    }
    return true;
}

/* A list gathered field by field (WHAT CROSSES in the header). Where the
 * system has no memory for it, `short_of_memory` holds and the call answers
 * `HERO_PRINTING_LIMIT`. */
typedef struct {
    char *bytes;
    size_t used;
    size_t room;
    bool short_of_memory;
} hero_printing_list;

static void hero_printing_add_bytes(hero_printing_list *list, const char *field, size_t length) {
    if (list->short_of_memory) {
        return;
    }
    if (list->used + length + 1 > list->room) {
        size_t room = list->room == 0 ? 1024 : list->room;
        char *grown;

        while (room < list->used + length + 1) {
            room *= 2;
        }
        grown = hero_layer_grow(list->bytes, room);
        if (grown == NULL) {
            list->short_of_memory = true;
            return;
        }
        list->bytes = grown;
        list->room = room;
    }
    memcpy(list->bytes + list->used, field, length);
    list->bytes[list->used + length] = '\0';
    list->used += length + 1;
}

/* A field of text; NULL is the empty field. */
static void hero_printing_add(hero_printing_list *list, const char *field) {
    hero_printing_add_bytes(list, field == NULL ? "" : field, field == NULL ? 0 : strlen(field));
}

static void hero_printing_add_number(hero_printing_list *list, int64_t n) {
    char digits[32];
    int length = snprintf(digits, sizeof digits, "%lld", (long long)n);

    hero_printing_add_bytes(list, digits, (size_t)length);
}

/* Hands the list to the caller (WHAT CROSSES) and gives its block back. */
static int64_t hero_printing_hand(hero_printing_list *list, void *buffer, uint64_t count) {
    int64_t answer;

    if (list->short_of_memory) {
        answer = hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for the list");
    } else {
        if (buffer != NULL && (uint64_t)list->used <= count && list->used > 0) {
            memcpy(buffer, list->bytes, list->used);
        }
        answer = (int64_t)list->used;
    }
    hero_layer_free(list->bytes);
    list->bytes = NULL;
    return answer;
}

/* The word of a job's state, by IPP's `job-state` number (RFC 8011,
 * 5.3.7), which the Windows arm writes too. */
static const char *hero_printing_job_word(int state) {
    switch (state) {
    case 3:
        return "pending";
    case 4:
        return "held";
    case 5:
        return "processing";
    case 6:
        return "stopped";
    case 7:
        return "cancelled";
    case 8:
        return "aborted";
    case 9:
        return "completed";
    default:
        return "pending";
    }
}

static bool hero_printing_ended(int state) {
    return state >= 7 && state <= 9;
}

/* The arms each define these three: a job's IPP state number with its
 * fields, the system asked once; a pause of `ms` milliseconds; and a
 * monotonic clock in milliseconds. `hero_printing_wait` is written once,
 * over them. */
static int64_t hero_printing_job_state(const char *printer, int64_t job, int *state, hero_printing_list *fields);
static void hero_printing_pause(int64_t ms);
static int64_t hero_printing_clock(void);

int64_t hero_printing_wait(const char *printer, int64_t job, int64_t within_ms) {
    int64_t deadline;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false)) {
        return -1;
    }
    if (within_ms < 0 || within_ms > 3600000) {
        return hero_printing_fail(HERO_PRINTING_INVALID, 0, "a wait of %lld ms was asked, where it is 0 to an hour", (long long)within_ms);
    }
    deadline = hero_printing_clock() + within_ms;
    for (;;) {
        int state = 0;
        int64_t now;

        if (hero_printing_job_state(printer, job, &state, NULL) < 0) {
            return -1;
        }
        if (hero_printing_ended(state)) {
            return 1;
        }
        now = hero_printing_clock();
        if (now >= deadline) {
            return 0;
        }
        hero_printing_pause(deadline - now < 250 ? deadline - now : 250);
    }
}

int64_t hero_printing_job(const char *printer, int64_t job, void *buffer, uint64_t count) {
    hero_printing_list list = {0};
    int state = 0;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count)) {
        return -1;
    }
    if (hero_printing_job_state(printer, job, &state, &list) < 0) {
        hero_layer_free(list.bytes);
        return -1;
    }
    return hero_printing_hand(&list, buffer, count);
}

#if defined(_WIN32)

/* ==========================================================================
 * WINDOWS: the spooler, and the system's PDF renderer through Direct2D.
 * ========================================================================== */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winspool.h>
#include <objbase.h>
#include <ocidl.h>
#include <shlwapi.h>
#include <documenttarget.h>
#if defined(_MSC_VER)
/* What only a program that takes this member links. MSVC's word; a MinGW
 * target links them by `-l`. */
#pragma comment(lib, "winspool.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "shlwapi.lib")
#endif

/* -- why a call failed: the one table --------------------------------------- */

/* HRESULTs this arm's table names that mingw-w64's headers this member reads
 * do not define: Direct2D's (`d2derr.h`) and the timeout `hero_printing_await`
 * gives itself. Numbers from Microsoft's pages of
 * `ID2D1Device::CreatePrintControl` and `ID2D1PrintControl::AddPage`. */
#define HERO_D2DERR_PRINT_JOB_CLOSED ((HRESULT)0x8899002BL)
#define HERO_D2DERR_PRINT_FORMAT_NOT_SUPPORTED ((HRESULT)0x8899002CL)
/* An HRESULT as the number a row holds and `hero_printing_last_os_error`
 * answers: its 32 bits unsigned. */
#define HERO_PRINTING_HR(hr) ((int64_t)(DWORD)(hr))
/* A Win32 error as an HRESULT, a constant a static row can hold (defect
 * 3130). The Windows SDK's `HRESULT_FROM_WIN32` is an inline function in C
 * (`winerror.h` of 10.0.26100.0, lines 30333 to 30349: *if you still need
 * the macro, you can use __HRESULT_FROM_WIN32(x)*), which C refuses in a
 * static initializer, and mingw-w64's is the same macro or an inline function
 * by `INLINE_HRESULT_FROM_WIN32`; `__HRESULT_FROM_WIN32` is the constant
 * macro in both (mingw-w64's `winerror.h`, as zig 0.15.2 carries it, line
 * 3393). The rows and the timeout `hero_printing_await` gives itself are
 * spelled by it alike, so the number the call answers is the row's. */
#define HERO_PRINTING_HR_WIN32(code) __HRESULT_FROM_WIN32(code)

/* **EVERY REASON A CALL OF THIS ARM FAILS FOR, ITS KIND AND ITS WORDS, IN ONE
 * TABLE** (lane b41-errno-sys, 2026-12-04; the shape of
 * `platform/hero_layer_reasons.h`). Until then `hero_printing_win_kind` and
 * `hero_printing_hr_kind` gave a number its kind and the step and the
 * system's words were the message, so a stopped spooler read only the RPC's
 * words, a printer's driver missing a file *not found* as a printer is, an
 * HRESULT of 0 (a refusal with no number) the success sentence of error 0, a
 * renderer that timed out *refused the document*, a duplex the driver could
 * not tell *prints on one side only*, and `RoInitialize`'s want of memory
 * `failed`. Each row is one reason: its stage, the number, its kind, whether a
 * call can meet it, and words naming the cause; a stage's last row keeps the
 * system's own words (`FormatMessageW`) after its own.
 *
 * THE SOURCES, READ 2026-12-04 (`logs/b41/errno-sys/inventory-scm-printing.md`
 * names each page and its date): Microsoft's pages of `OpenPrinterW`,
 * `EnumPrintersW`, `GetPrinterW`, `GetJobW`, `EnumJobsW`, `SetJobW` ("GetLastError
 * returns INVALID_PARAMETER when a JobID does not exist"),
 * `DeviceCapabilitiesW`, `DocumentPropertiesW` and `CreateICW` (none of the
 * three promises a GetLastError, so each is asked with the error set to 0
 * first, and a refusal with none is a row of its own), `CreateThread`,
 * `MultiByteToWideChar`, `SHCreateMemStream`, `RoInitialize`,
 * `PdfDocument.LoadFromStreamAsync`, `PTOpenProvider`,
 * `PTConvertDevModeToPrintTicket`, `D3D11CreateDevice`, `CoCreateInstance`,
 * `PdfCreateRenderer`, `CreateDocumentPackageTargetForPrintJob`,
 * `ID2D1Device::CreatePrintControl`, `ID2D1PrintControl::AddPage` and
 * `::Close`; the numbers mingw-w64's `winerror.h` as zig 0.15.2 carries it.
 * Every row of this arm is unrun on the day: no Windows box answered. */
static const hero_reason hero_printing_reasons[] = {
    /* Every stage. */
    {HERO_PRINTING_WHY_NO_MEMORY, HERO_PRINTING_AT_EVERY, HERO_PRINTING_LIMIT, true, ERROR_NOT_ENOUGH_MEMORY,
     ERROR_OUTOFMEMORY, "the system had no memory left for the call (system error {number})"},
    {HERO_PRINTING_WHY_DENIED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true, ERROR_ACCESS_DENIED,
     HERO_REASON_NONE,
     "the spooler refuses this to the program: the printer's security, or the job's, does not let it (system error "
     "{number})"},
    {HERO_PRINTING_WHY_UNKNOWN_PRINTER, HERO_PRINTING_AT_EVERY, HERO_PRINTING_NOT_FOUND, true,
     ERROR_INVALID_PRINTER_NAME, HERO_REASON_NONE,
     "no printer of that name is known to the spooler, local or connected (system error {number})"},
    {HERO_PRINTING_WHY_SPOOLER_DOWN, HERO_PRINTING_AT_EVERY, HERO_PRINTING_UNSUPPORTED, true,
     RPC_S_SERVER_UNAVAILABLE, ERROR_SERVICE_NOT_ACTIVE,
     "the print spooler does not answer: its service is stopped, or this program cannot reach it (system error "
     "{number})"},
    {HERO_PRINTING_WHY_DRIVER_FILE, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, ERROR_FILE_NOT_FOUND,
     HERO_REASON_NONE,
     "the spooler or the printer's driver could not find a file it needs (system error {number})"},
    {HERO_PRINTING_WHY_HR_NO_MEMORY, HERO_PRINTING_AT_EVERY, HERO_PRINTING_LIMIT, true, HERO_PRINTING_HR(E_OUTOFMEMORY),
     HERO_REASON_NONE, "the system had no memory left for the call (HRESULT {number}, E_OUTOFMEMORY)"},
    {HERO_PRINTING_WHY_HR_DENIED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true,
     HERO_PRINTING_HR(E_ACCESSDENIED), HERO_REASON_NONE,
     "the system refuses this to the program: the printer's security does not let it (HRESULT {number}, "
     "E_ACCESSDENIED)"},
    {HERO_PRINTING_WHY_HR_UNKNOWN_PRINTER, HERO_PRINTING_AT_EVERY, HERO_PRINTING_NOT_FOUND, true,
     HERO_PRINTING_HR(HERO_PRINTING_HR_WIN32(ERROR_INVALID_PRINTER_NAME)), HERO_REASON_NONE,
     "no printer of that name is known to the spooler, local or connected (HRESULT {number})"},
    {HERO_PRINTING_WHY_CLASS_MISSING, HERO_PRINTING_AT_EVERY, HERO_PRINTING_UNSUPPORTED, true,
     HERO_PRINTING_HR(REGDB_E_CLASSNOTREG), HERO_REASON_NONE,
     "a component the layer prints a PDF through is not registered on this Windows (HRESULT {number}, "
     "REGDB_E_CLASSNOTREG)"},
    {HERO_PRINTING_WHY_NO_INTERFACE, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true,
     HERO_PRINTING_HR(E_NOINTERFACE), HERO_REASON_NONE,
     "a component of the system's printing does not offer an interface its documentation names (HRESULT {number}, "
     "E_NOINTERFACE)"},
    /* A name turned into UTF-16: every name is checked UTF-8 and fits the
     * room first, so none of these arises. */
    {HERO_PRINTING_WHY_NOT_UTF8, HERO_PRINTING_AT_TEXT, HERO_PRINTING_INVALID, false, ERROR_NO_UNICODE_TRANSLATION,
     HERO_REASON_NONE,
     "a name the layer was handed is not UTF-8, which the layer checks before (system error {number})"},
    {HERO_PRINTING_WHY_TEXT_ROOM, HERO_PRINTING_AT_TEXT, HERO_PRINTING_OTHER, false, ERROR_INSUFFICIENT_BUFFER,
     HERO_REASON_NONE,
     "a name did not fit the room the layer gives its UTF-16, which holds the longest name it takes (system error "
     "{number})"},
    {HERO_PRINTING_WHY_TEXT_FLAGS, HERO_PRINTING_AT_TEXT, HERO_PRINTING_OTHER, false, ERROR_INVALID_FLAGS,
     HERO_REASON_NONE,
     "the system refused the flags of a name's conversion to UTF-16, the ones its page allows for UTF-8 (system "
     "error {number})"},
    {HERO_PRINTING_WHY_TEXT_ARGUMENT, HERO_PRINTING_AT_TEXT, HERO_PRINTING_OTHER, false, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "the system refused the arguments of a name's conversion to UTF-16, which this layer hands it valid (system "
     "error {number})"},
    {HERO_PRINTING_WHY_TEXT_REFUSED, HERO_PRINTING_AT_TEXT, HERO_PRINTING_OTHER, false, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system could not turn a name into UTF-16 (system error {number})"},
    /* A printer opened. */
    {HERO_PRINTING_WHY_OPEN_NO_PRINTER, HERO_PRINTING_AT_OPEN, HERO_PRINTING_NOT_FOUND, true, ERROR_FILE_NOT_FOUND,
     HERO_REASON_NONE,
     "no printer of that name is known to the spooler, local or connected (system error {number})"},
    {HERO_PRINTING_WHY_OPEN_REFUSED, HERO_PRINTING_AT_OPEN, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler refused to open the printer (system error {number})"},
    /* The printers listed, a printer read, a job read, the jobs listed, a
     * job cancelled. */
    {HERO_PRINTING_WHY_LIST_REFUSED, HERO_PRINTING_AT_LIST, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler refused to list this machine's printers (system error {number})"},
    {HERO_PRINTING_WHY_PRINTER_REFUSED, HERO_PRINTING_AT_PRINTER, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler refused to tell the printer's settings and port (system error {number})"},
    {HERO_PRINTING_WHY_JOB_GONE, HERO_PRINTING_AT_JOB, HERO_PRINTING_NOT_FOUND, true, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "the spooler holds no job of that number, and this process saw none of that number end: it never had one, or "
     "the job ended and left the queue (system error {number})"},
    {HERO_PRINTING_WHY_JOB_REFUSED, HERO_PRINTING_AT_JOB, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler refused to tell the job's state (system error {number})"},
    {HERO_PRINTING_WHY_JOBS_REFUSED, HERO_PRINTING_AT_JOBS, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler refused to list the printer's jobs (system error {number})"},
    {HERO_PRINTING_WHY_CANCEL_GONE, HERO_PRINTING_AT_CANCEL, HERO_PRINTING_NOT_FOUND, true, ERROR_INVALID_PARAMETER,
     HERO_REASON_NONE,
     "the job left the spooler's queue between the layer's reading its state and cancelling it (system error "
     "{number})"},
    {HERO_PRINTING_WHY_CANCEL_REFUSED, HERO_PRINTING_AT_CANCEL, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler refused to cancel the job (system error {number})"},
    /* The printer's driver asked: none of these calls promises an error, so
     * one that gives none is a row of its own. */
    {HERO_PRINTING_WHY_PAPERS_SILENT, HERO_PRINTING_AT_PAPERS, HERO_PRINTING_OTHER, true, 0, HERO_REASON_NONE,
     "the printer's driver could not tell its papers, and the system gave no reason"},
    {HERO_PRINTING_WHY_PAPERS_REFUSED, HERO_PRINTING_AT_PAPERS, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the printer's driver could not tell its papers (system error {number})"},
    {HERO_PRINTING_WHY_SETTINGS_SILENT, HERO_PRINTING_AT_SETTINGS, HERO_PRINTING_OTHER, true, 0, HERO_REASON_NONE,
     "the printer's driver could not tell the printer's settings, and the system gave no reason"},
    {HERO_PRINTING_WHY_SETTINGS_REFUSED, HERO_PRINTING_AT_SETTINGS, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the printer's driver could not tell the printer's settings (system error {number})"},
    {HERO_PRINTING_WHY_ABILITIES_SILENT, HERO_PRINTING_AT_ABILITIES, HERO_PRINTING_OTHER, true, 0, HERO_REASON_NONE,
     "the printer's driver could not tell whether the printer prints on both sides or in colour, and the system "
     "gave no reason"},
    {HERO_PRINTING_WHY_ABILITIES_REFUSED, HERO_PRINTING_AT_ABILITIES, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the printer's driver could not tell whether the printer prints on both sides or in colour (system error "
     "{number})"},
    {HERO_PRINTING_WHY_JOB_SETTINGS_SILENT, HERO_PRINTING_AT_JOB_SETTINGS, HERO_PRINTING_OTHER, true, 0,
     HERO_REASON_NONE, "the printer's driver refused the job's settings, and the system gave no reason"},
    {HERO_PRINTING_WHY_JOB_SETTINGS_REFUSED, HERO_PRINTING_AT_JOB_SETTINGS, HERO_PRINTING_OTHER, true,
     HERO_REASON_ANY, HERO_REASON_NONE, "the printer's driver refused the job's settings (system error {number})"},
    {HERO_PRINTING_WHY_MEASURE_SILENT, HERO_PRINTING_AT_MEASURE, HERO_PRINTING_OTHER, true, 0, HERO_REASON_NONE,
     "the printer's paper could not be measured for the job, and the system gave no reason"},
    {HERO_PRINTING_WHY_MEASURE_REFUSED, HERO_PRINTING_AT_MEASURE, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the printer's paper could not be measured for the job (system error {number})"},
    /* The job's print ticket, and the thread that prints. */
    {HERO_PRINTING_WHY_TICKET_REFUSED, HERO_PRINTING_AT_TICKET, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the printer's driver could not write the job's print ticket (HRESULT {number})"},
    {HERO_PRINTING_WHY_THREAD_NO_RESOURCES, HERO_PRINTING_AT_THREAD, HERO_PRINTING_LIMIT, true,
     ERROR_NO_SYSTEM_RESOURCES, ERROR_COMMITMENT_LIMIT,
     "the system had no resources left for the thread that prints the document (system error {number})"},
    {HERO_PRINTING_WHY_THREAD_REFUSED, HERO_PRINTING_AT_THREAD, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "no thread could be made to print the document (system error {number})"},
    {HERO_PRINTING_WHY_APARTMENT_MODE, HERO_PRINTING_AT_APARTMENT, HERO_PRINTING_OTHER, false,
     HERO_PRINTING_HR(RPC_E_CHANGED_MODE), HERO_REASON_NONE,
     "the printing thread's apartment was set otherwise before, which a thread this layer makes for the job never "
     "is (HRESULT {number}, RPC_E_CHANGED_MODE)"},
    {HERO_PRINTING_WHY_APARTMENT_REFUSED, HERO_PRINTING_AT_APARTMENT, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the printing thread's apartment could not be entered (HRESULT {number})"},
    /* The document read by the system's PDF renderer. */
    {HERO_PRINTING_WHY_DOCUMENT_REFUSED, HERO_PRINTING_AT_DOCUMENT, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system's PDF renderer could not open the document (HRESULT {number})"},
    {HERO_PRINTING_WHY_LOAD_SLOW, HERO_PRINTING_AT_LOAD, HERO_PRINTING_OTHER, true,
     HERO_PRINTING_HR(HERO_PRINTING_HR_WIN32(ERROR_TIMEOUT)), HERO_REASON_NONE,
     "the system's PDF renderer did not finish reading the document in the 120 seconds this layer waits (HRESULT "
     "{number}, a timeout)"},
    {HERO_PRINTING_WHY_LOAD_CANCELLED, HERO_PRINTING_AT_LOAD, HERO_PRINTING_OTHER, true, HERO_PRINTING_HR(E_ABORT),
     HERO_REASON_NONE,
     "the system's PDF renderer's reading of the document was cancelled (HRESULT {number}, E_ABORT)"},
    {HERO_PRINTING_WHY_LOAD_REFUSED, HERO_PRINTING_AT_LOAD, HERO_PRINTING_INVALID, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the system's PDF renderer could not read the document as a PDF (HRESULT {number})"},
    /* Direct2D's drawing, the spooler's job, the pages and the number. */
    {HERO_PRINTING_WHY_DRAWING_REFUSED, HERO_PRINTING_AT_DRAWING, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the system's drawing for printing, Direct3D's and Direct2D's devices and the print package, could not be made "
     "(HRESULT {number})"},
    {HERO_PRINTING_WHY_SPOOL_REFUSED, HERO_PRINTING_AT_SPOOL, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the spooler did not open the job for the document (HRESULT {number})"},
    {HERO_PRINTING_WHY_PAGES_FORMAT, HERO_PRINTING_AT_PAGES, HERO_PRINTING_OTHER, true,
     HERO_PRINTING_HR(HERO_D2DERR_PRINT_FORMAT_NOT_SUPPORTED), HERO_REASON_NONE,
     "the printer's job takes no print format Direct2D's print control offers (HRESULT {number}, "
     "D2DERR_PRINT_FORMAT_NOT_SUPPORTED)"},
    {HERO_PRINTING_WHY_PAGES_CLOSED, HERO_PRINTING_AT_PAGES, HERO_PRINTING_OTHER, false,
     HERO_PRINTING_HR(HERO_D2DERR_PRINT_JOB_CLOSED), HERO_REASON_NONE,
     "the job was closed before its pages were added, which this layer never does (HRESULT {number}, "
     "D2DERR_PRINT_JOB_CLOSED)"},
    {HERO_PRINTING_WHY_PAGES_ARGUMENT, HERO_PRINTING_AT_PAGES, HERO_PRINTING_OTHER, false,
     HERO_PRINTING_HR(E_INVALIDARG), HERO_REASON_NONE,
     "Direct2D refused the arguments of a page, which this layer hands it valid (HRESULT {number}, E_INVALIDARG)"},
    {HERO_PRINTING_WHY_PAGES_REFUSED, HERO_PRINTING_AT_PAGES, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the document's pages could not be drawn for the printer (HRESULT {number})"},
    {HERO_PRINTING_WHY_NUMBER_UNTOLD, HERO_PRINTING_AT_NUMBER, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the spooler told no number for the job in the 10 seconds this layer waits after its pages were handed over "
     "(HRESULT {number})"},
    {HERO_PRINTING_WHY_PRINT_UNTOLD, HERO_PRINTING_AT_PRINT, HERO_PRINTING_OTHER, false, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the document was not printed and no step said why, which every step of this layer says (HRESULT {number})"},
};

#define HERO_PRINTING_REASONS (sizeof hero_printing_reasons / sizeof hero_printing_reasons[0])

/* The failure of the reason `why`, the system's number `os`, the system's
 * own words `own` (`hero_printing_fail_reason`). Answers -1. */
static int64_t hero_printing_fail_why(int64_t why, int64_t os, const char *own) {
    return hero_printing_fail_reason(hero_printing_reasons, HERO_PRINTING_REASONS, why, os, own);
}

/* The failure the system's number `number` is at `stage`. Answers -1. */
static int64_t hero_printing_failed_at(int64_t stage, int64_t number, const char *own) {
    return hero_printing_fail_why(hero_reason_of(hero_printing_reasons, HERO_PRINTING_REASONS, stage, number), number, own);
}

/* The failure the system's `code` (a Win32 error or an HRESULT) is at
 * `stage`, the system's own words for it kept for a stage's last row. */
static int64_t hero_printing_win_failed(int64_t stage, DWORD code) {
    WCHAR wide[512];
    char words[512];
    DWORD n = code == 0 ? 0 : FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, code, 0, wide, 512, NULL);
    int m;

    while (n > 0 && (wide[n - 1] == L'\r' || wide[n - 1] == L'\n' || wide[n - 1] == L' ' || wide[n - 1] == L'.')) {
        n--;
    }
    m = n == 0 ? 0 : WideCharToMultiByte(CP_UTF8, 0, wide, (int)n, words, (int)sizeof words - 1, NULL, NULL);
    words[m < 0 ? 0 : m] = '\0';
    return hero_printing_failed_at(stage, (int64_t)code, words);
}

/* `s`, UTF-8 the caller checked, as UTF-16 into `wide` of `room` units. */
static bool hero_printing_wide(const char *s, WCHAR *wide, int room) {
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, wide, room);

    if (n <= 0) {
        hero_printing_win_failed(HERO_PRINTING_AT_TEXT, GetLastError());
        return false;
    }
    return true;
}

/* `wide` as a UTF-8 field of the list; NULL is the empty field. */
static void hero_printing_add_wide(hero_printing_list *list, const WCHAR *wide) {
    char narrow[1024];
    int n;

    if (wide == NULL || wide[0] == L'\0') {
        hero_printing_add(list, "");
        return;
    }
    n = WideCharToMultiByte(CP_UTF8, 0, wide, -1, narrow, (int)sizeof narrow, NULL, NULL);
    hero_printing_add(list, n > 0 ? narrow : "");
}

static void hero_printing_pause(int64_t ms) {
    Sleep((DWORD)ms);
}

static int64_t hero_printing_clock(void) {
    return (int64_t)GetTickCount64();
}

/* Opens `printer` for reading, its name checked by the caller. */
static HANDLE hero_printing_open(const char *printer) {
    WCHAR name[HERO_PRINTING_NAME_MOST + 1];
    HANDLE handle = NULL;

    if (!hero_printing_wide(printer, name, HERO_PRINTING_NAME_MOST + 1)) {
        return NULL;
    }
    if (!OpenPrinterW(name, &handle, NULL)) {
        hero_printing_win_failed(HERO_PRINTING_AT_OPEN, GetLastError());
        return NULL;
    }
    return handle;
}

/* A block the spooler fills, asked for again while it grows between the two
 * calls; NULL with the failure recorded, the system's told at `stage`. `ask`
 * answers whether the spooler filled `size` bytes, setting `*needed`. */
typedef BOOL (*hero_printing_asker)(void *context, BYTE *block, DWORD size, DWORD *needed);

static BYTE *hero_printing_ask(hero_printing_asker ask, void *context, int64_t stage, const char *what) {
    DWORD needed = 0;
    BYTE *block = NULL;

    if (ask(context, NULL, 0, &needed)) {
        needed = needed == 0 ? 1 : needed;
    }
    for (int round = 0; round < 8; round++) {
        DWORD code = GetLastError();

        if (needed == 0) {
            hero_printing_win_failed(stage, code);
            return NULL;
        }
        block = hero_layer_alloc(needed);
        if (block == NULL) {
            hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for %s", what);
            return NULL;
        }
        if (ask(context, block, needed, &needed)) {
            return block;
        }
        code = GetLastError();
        hero_layer_free(block);
        block = NULL;
        if (code != ERROR_INSUFFICIENT_BUFFER) {
            hero_printing_win_failed(stage, code);
            return NULL;
        }
    }
    hero_printing_fail(HERO_PRINTING_OTHER, 0, "%s kept growing", what);
    return NULL;
}

static BOOL hero_printing_ask_printers(void *context, BYTE *block, DWORD size, DWORD *needed) {
    DWORD *returned = context;

    return EnumPrintersW(PRINTER_ENUM_LOCAL | PRINTER_ENUM_CONNECTIONS, NULL, 2, block, size, needed, returned);
}

/* The state word and the reasons of a printer, by its status bits and
 * attributes, in IPP's words (PWG 5100.13's `printer-state-reasons`). */
static void hero_printing_printer_state(DWORD status, DWORD attributes, DWORD jobs, hero_printing_list *list) {
    static const struct {
        DWORD bit;
        const char *reason;
        bool stops;
    } reasons[] = {
        {PRINTER_STATUS_PAUSED, "paused", true},
        {PRINTER_STATUS_ERROR, "other", true},
        {PRINTER_STATUS_PAPER_JAM, "media-jam", true},
        {PRINTER_STATUS_PAPER_OUT, "media-empty", true},
        {PRINTER_STATUS_MANUAL_FEED, "media-needed", false},
        {PRINTER_STATUS_PAPER_PROBLEM, "media-needed", true},
        {PRINTER_STATUS_OFFLINE, "offline-report", true},
        {PRINTER_STATUS_NOT_AVAILABLE, "offline-report", true},
        {PRINTER_STATUS_OUTPUT_BIN_FULL, "output-area-full", true},
        {PRINTER_STATUS_TONER_LOW, "toner-low", false},
        {PRINTER_STATUS_NO_TONER, "toner-empty", true},
        {PRINTER_STATUS_USER_INTERVENTION, "other", true},
        {PRINTER_STATUS_OUT_OF_MEMORY, "other", true},
        {PRINTER_STATUS_DOOR_OPEN, "door-open", true},
        {PRINTER_STATUS_PENDING_DELETION, "deactivated", true},
    };
    char joined[512] = "";
    size_t used = 0;
    bool stopped = false;
    const char *word;

    for (size_t i = 0; i < sizeof reasons / sizeof reasons[0]; i++) {
        if ((status & reasons[i].bit) != 0 && (strstr)(joined, reasons[i].reason) == NULL) {
            int n = snprintf(joined + used, sizeof joined - used, "%s%s", used == 0 ? "" : ",", reasons[i].reason);

            used += n > 0 ? (size_t)n : 0;
            stopped = stopped || reasons[i].stops;
        }
    }
    if ((attributes & PRINTER_ATTRIBUTE_WORK_OFFLINE) != 0 && (strstr)(joined, "offline-report") == NULL) {
        int n = snprintf(joined + used, sizeof joined - used, "%soffline-report", used == 0 ? "" : ",");

        used += n > 0 ? (size_t)n : 0;
        stopped = true;
    }
    if (stopped) {
        word = "stopped";
    } else if ((status & (PRINTER_STATUS_PRINTING | PRINTER_STATUS_PROCESSING | PRINTER_STATUS_BUSY | PRINTER_STATUS_IO_ACTIVE | PRINTER_STATUS_WARMING_UP | PRINTER_STATUS_INITIALIZING)) != 0 || jobs > 0) {
        word = "processing";
    } else {
        word = "idle";
    }
    hero_printing_add(list, word);
    hero_printing_add(list, joined);
}

int64_t hero_printing_printers(void *buffer, uint64_t count) {
    hero_printing_list list = {0};
    DWORD returned = 0;
    WCHAR fallback[HERO_PRINTING_NAME_MOST + 1];
    DWORD fallback_length = HERO_PRINTING_NAME_MOST + 1;
    bool has_default;
    BYTE *block;

    hero_printing_clear();
    if (!hero_printing_room(buffer, count)) {
        return -1;
    }
    has_default = GetDefaultPrinterW(fallback, &fallback_length) != 0;
    block = hero_printing_ask(hero_printing_ask_printers, &returned, HERO_PRINTING_AT_LIST, "the printers' list");
    if (block == NULL) {
        return -1;
    }
    for (DWORD i = 0; i < returned; i++) {
        const PRINTER_INFO_2W *p = &((const PRINTER_INFO_2W *)block)[i];

        hero_printing_add_wide(&list, p->pPrinterName);
        hero_printing_add_wide(&list, p->pPrinterName);
        hero_printing_add_wide(&list, p->pLocation);
        hero_printing_add_wide(&list, p->pDriverName);
        hero_printing_printer_state(p->Status, p->Attributes, p->cJobs, &list);
        hero_printing_add(&list, "");
        hero_printing_add(&list, (p->Status & PRINTER_STATUS_PENDING_DELETION) != 0 ? "0" : "1");
        hero_printing_add(&list, has_default && p->pPrinterName != NULL && wcscmp(p->pPrinterName, fallback) == 0 ? "1" : "0");
    }
    hero_layer_free(block);
    return hero_printing_hand(&list, buffer, count);
}

/* The papers' PWG names by their size in tenths of a millimetre, Windows'
 * unit (PWG 5101.1's table, the sizes every driver lists). */
static const struct {
    int width;
    int length;
    const char *name;
} hero_printing_pwg[] = {
    {2159, 2794, "na_letter_8.5x11in"},
    {2159, 3556, "na_legal_8.5x14in"},
    {1842, 2667, "na_executive_7.25x10.5in"},
    {2794, 4318, "na_ledger_11x17in"},
    {1397, 2159, "na_invoice_5.5x8.5in"},
    {2159, 3302, "na_foolscap_8.5x13in"},
    {1048, 2413, "na_number-10_4.125x9.5in"},
    {984, 1905, "na_monarch_3.875x7.5in"},
    {4200, 5940, "iso_a2_420x594mm"},
    {2970, 4200, "iso_a3_297x420mm"},
    {2100, 2970, "iso_a4_210x297mm"},
    {1480, 2100, "iso_a5_148x210mm"},
    {1050, 1480, "iso_a6_105x148mm"},
    {2500, 3530, "iso_b4_250x353mm"},
    {1760, 2500, "iso_b5_176x250mm"},
    {2570, 3640, "jis_b4_257x364mm"},
    {1820, 2570, "jis_b5_182x257mm"},
    {1100, 2200, "iso_dl_110x220mm"},
    {1620, 2290, "iso_c5_162x229mm"},
    {2290, 3240, "iso_c4_229x324mm"},
    {1140, 1620, "iso_c6_114x162mm"},
    {1000, 1480, "jpn_hagaki_100x148mm"},
};

/* The papers a printer's driver lists: their numbers, names and sizes. */
typedef struct {
    int count;
    WORD *ids;
    WCHAR (*names)[64];
    POINT *sizes;
    char (*pwg)[HERO_PRINTING_NAME_MOST + 1];
} hero_printing_papers;

static void hero_printing_papers_free(hero_printing_papers *papers) {
    hero_layer_free(papers->ids);
    hero_layer_free(papers->names);
    hero_layer_free(papers->sizes);
    hero_layer_free(papers->pwg);
    memset(papers, 0, sizeof *papers);
}

/* Reads the papers of `name` on `port`, each given its PWG name: the
 * table's where its size is one of the table's and no paper before it took
 * the name, else `om_dmpaper-<number>_<w>x<h>mm`, so every paper's name is
 * one and names that paper alone. */
static bool hero_printing_papers_of(const WCHAR *name, const WCHAR *port, hero_printing_papers *papers) {
    int n;

    /* No error is promised by its page: one it does not set reads 0. */
    SetLastError(0);
    n = DeviceCapabilitiesW(name, port, DC_PAPERS, NULL, NULL);
    memset(papers, 0, sizeof *papers);
    if (n < 0) {
        hero_printing_win_failed(HERO_PRINTING_AT_PAPERS, GetLastError());
        return false;
    }
    if (n == 0) {
        return true;
    }
    papers->ids = hero_layer_alloc((size_t)n * sizeof *papers->ids);
    papers->names = hero_layer_alloc((size_t)n * sizeof *papers->names);
    papers->sizes = hero_layer_alloc((size_t)n * sizeof *papers->sizes);
    papers->pwg = hero_layer_alloc((size_t)n * sizeof *papers->pwg);
    if (papers->ids == NULL || papers->names == NULL || papers->sizes == NULL || papers->pwg == NULL) {
        hero_printing_papers_free(papers);
        hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for the printer's papers");
        return false;
    }
    if (DeviceCapabilitiesW(name, port, DC_PAPERS, (LPWSTR)papers->ids, NULL) != n || DeviceCapabilitiesW(name, port, DC_PAPERNAMES, (LPWSTR)papers->names, NULL) != n ||
        DeviceCapabilitiesW(name, port, DC_PAPERSIZE, (LPWSTR)papers->sizes, NULL) != n) {
        hero_printing_papers_free(papers);
        hero_printing_fail(HERO_PRINTING_OTHER, 0, "the printer's driver listed its papers in counts that disagree");
        return false;
    }
    papers->count = n;
    for (int i = 0; i < n; i++) {
        const char *known = NULL;

        papers->names[i][63] = L'\0';
        for (size_t k = 0; k < sizeof hero_printing_pwg / sizeof hero_printing_pwg[0] && known == NULL; k++) {
            int dw = papers->sizes[i].x - hero_printing_pwg[k].width;
            int dl = papers->sizes[i].y - hero_printing_pwg[k].length;

            if (dw >= -1 && dw <= 1 && dl >= -1 && dl <= 1) {
                known = hero_printing_pwg[k].name;
            }
        }
        for (int j = 0; j < i && known != NULL; j++) {
            if (strcmp(papers->pwg[j], known) == 0) {
                known = NULL;
            }
        }
        if (known != NULL) {
            snprintf(papers->pwg[i], sizeof papers->pwg[i], "%s", known);
        } else {
            snprintf(papers->pwg[i], sizeof papers->pwg[i], "om_dmpaper-%u_%d.%dx%d.%dmm", (unsigned)papers->ids[i], (int)(papers->sizes[i].x / 10), (int)(papers->sizes[i].x % 10), (int)(papers->sizes[i].y / 10), (int)(papers->sizes[i].y % 10));
        }
    }
    return true;
}

/* The printer's default settings, in a block of the caller's to give back. */
static DEVMODEW *hero_printing_devmode(HANDLE handle, WCHAR *name) {
    LONG size;
    DEVMODEW *mode;

    /* No error is promised by its page: one it does not set reads 0. */
    SetLastError(0);
    size = DocumentPropertiesW(NULL, handle, name, NULL, NULL, 0);
    if (size <= 0) {
        hero_printing_win_failed(HERO_PRINTING_AT_SETTINGS, GetLastError());
        return NULL;
    }
    mode = hero_layer_alloc((size_t)size);
    if (mode == NULL) {
        hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for the printer's settings");
        return NULL;
    }
    SetLastError(0);
    if (DocumentPropertiesW(NULL, handle, name, mode, NULL, DM_OUT_BUFFER) != IDOK) {
        DWORD code = GetLastError();

        hero_layer_free(mode);
        hero_printing_win_failed(HERO_PRINTING_AT_SETTINGS, code);
        return NULL;
    }
    return mode;
}

/* The port a printer prints to, which `DeviceCapabilitiesW` asks. */
static BOOL hero_printing_ask_printer(void *context, BYTE *block, DWORD size, DWORD *needed) {
    return GetPrinterW((HANDLE)context, 2, block, size, needed);
}

int64_t hero_printing_media(const char *printer, void *buffer, uint64_t count) {
    hero_printing_list list = {0};
    hero_printing_papers papers;
    HANDLE handle;
    PRINTER_INFO_2W *info;
    DEVMODEW *mode;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count)) {
        return -1;
    }
    handle = hero_printing_open(printer);
    if (handle == NULL) {
        return -1;
    }
    info = (PRINTER_INFO_2W *)hero_printing_ask(hero_printing_ask_printer, handle, HERO_PRINTING_AT_PRINTER, "the printer's settings");
    if (info == NULL) {
        ClosePrinter(handle);
        return -1;
    }
    mode = hero_printing_devmode(handle, info->pPrinterName);
    if (mode == NULL || !hero_printing_papers_of(info->pPrinterName, info->pPortName, &papers)) {
        hero_layer_free(mode);
        hero_layer_free(info);
        ClosePrinter(handle);
        return -1;
    }
    for (int i = 0; i < papers.count; i++) {
        int margins[4] = {0, 0, 0, 0};
        DEVMODEW *one = hero_layer_alloc((size_t)mode->dmSize + mode->dmDriverExtra);
        HDC context = NULL;

        /* The unprinted margins, read from an information context of the
         * printer set to this paper upright. */
        if (one != NULL) {
            memcpy(one, mode, (size_t)mode->dmSize + mode->dmDriverExtra);
            one->dmPaperSize = (short)papers.ids[i];
            one->dmOrientation = DMORIENT_PORTRAIT;
            one->dmFields |= DM_PAPERSIZE | DM_ORIENTATION;
            context = CreateICW(L"WINSPOOL", info->pPrinterName, NULL, one);
        }
        if (context != NULL) {
            int dpi_x = GetDeviceCaps(context, LOGPIXELSX);
            int dpi_y = GetDeviceCaps(context, LOGPIXELSY);
            int left = GetDeviceCaps(context, PHYSICALOFFSETX);
            int top = GetDeviceCaps(context, PHYSICALOFFSETY);
            int right = GetDeviceCaps(context, PHYSICALWIDTH) - GetDeviceCaps(context, HORZRES) - left;
            int bottom = GetDeviceCaps(context, PHYSICALHEIGHT) - GetDeviceCaps(context, VERTRES) - top;

            if (dpi_x > 0 && dpi_y > 0) {
                margins[0] = (int)((int64_t)left * 2540 / dpi_x);
                margins[1] = (int)((int64_t)(right < 0 ? 0 : right) * 2540 / dpi_x);
                margins[2] = (int)((int64_t)top * 2540 / dpi_y);
                margins[3] = (int)((int64_t)(bottom < 0 ? 0 : bottom) * 2540 / dpi_y);
            }
            DeleteDC(context);
        }
        hero_layer_free(one);
        hero_printing_add(&list, papers.pwg[i]);
        hero_printing_add_wide(&list, papers.names[i]);
        hero_printing_add_number(&list, (int64_t)papers.sizes[i].x * 10);
        hero_printing_add_number(&list, (int64_t)papers.sizes[i].y * 10);
        hero_printing_add_number(&list, margins[0]);
        hero_printing_add_number(&list, margins[1]);
        hero_printing_add_number(&list, margins[2]);
        hero_printing_add_number(&list, margins[3]);
        hero_printing_add(&list, (mode->dmFields & DM_PAPERSIZE) != 0 && mode->dmPaperSize == (short)papers.ids[i] ? "1" : "0");
    }
    hero_printing_papers_free(&papers);
    hero_layer_free(mode);
    hero_layer_free(info);
    ClosePrinter(handle);
    return hero_printing_hand(&list, buffer, count);
}

int64_t hero_printing_capabilities(const char *printer, void *buffer, uint64_t count) {
    hero_printing_list list = {0};
    HANDLE handle;
    PRINTER_INFO_2W *info;
    int copies;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count)) {
        return -1;
    }
    handle = hero_printing_open(printer);
    if (handle == NULL) {
        return -1;
    }
    info = (PRINTER_INFO_2W *)hero_printing_ask(hero_printing_ask_printer, handle, HERO_PRINTING_AT_PRINTER, "the printer's settings");
    ClosePrinter(handle);
    if (info == NULL) {
        return -1;
    }
    copies = DeviceCapabilitiesW(info->pPrinterName, info->pPortName, DC_COPIES, NULL, NULL);
    hero_printing_add(&list, DeviceCapabilitiesW(info->pPrinterName, info->pPortName, DC_DUPLEX, NULL, NULL) == 1 ? "1" : "0");
    hero_printing_add(&list, DeviceCapabilitiesW(info->pPrinterName, info->pPortName, DC_COLORDEVICE, NULL, NULL) == 1 ? "1" : "0");
    hero_printing_add_number(&list, copies < 1 ? 1 : copies > HERO_PRINTING_COPIES_MOST ? HERO_PRINTING_COPIES_MOST : copies);
    hero_layer_free(info);
    return hero_printing_hand(&list, buffer, count);
}

/* THE JOBS THIS PROCESS SUBMITTED, so a job the spooler has forgotten is
 * still told by how it ended: the spooler drops a job from its queue once it
 * has printed, been deleted or failed, and answers no state for it then.
 * A ring of the last `HERO_PRINTING_KEPT` jobs, each its printer's name's
 * hash, its number, the last state seen and whether this process cancelled
 * it, under a slim lock: a job submitted on one thread is asked about on
 * another. */
#define HERO_PRINTING_KEPT 256

typedef struct {
    uint64_t printer;
    int64_t job;
    int last;
    bool cancelled;
} hero_printing_kept_job;

static hero_printing_kept_job hero_printing_kept[HERO_PRINTING_KEPT];
static size_t hero_printing_kept_next;
static SRWLOCK hero_printing_kept_lock = SRWLOCK_INIT;

/* FNV-1a over the name's bytes: two printers' jobs of one number kept
 * apart. */
static uint64_t hero_printing_hash(const char *s) {
    uint64_t h = 14695981039346656037ull;

    for (; *s != '\0'; s++) {
        h = (h ^ (unsigned char)*s) * 1099511628211ull;
    }
    return h;
}

/* Remembers job `job` of `printer`, or updates what was kept: `last` its
 * state where it is more than 0, and its cancellation. Answers the kept
 * entry's copy through `out` where it is not NULL. */
static bool hero_printing_keep(const char *printer, int64_t job, int last, bool cancelled, bool add, hero_printing_kept_job *out) {
    uint64_t h = hero_printing_hash(printer);
    bool found = false;

    AcquireSRWLockExclusive(&hero_printing_kept_lock);
    for (size_t i = 0; i < HERO_PRINTING_KEPT && !found; i++) {
        hero_printing_kept_job *k = &hero_printing_kept[i];

        if (k->job == job && k->printer == h) {
            found = true;
            k->last = last > 0 ? last : k->last;
            k->cancelled = k->cancelled || cancelled;
            if (out != NULL) {
                *out = *k;
            }
        }
    }
    if (!found && add) {
        hero_printing_kept_job *k = &hero_printing_kept[hero_printing_kept_next];

        k->printer = h;
        k->job = job;
        k->last = last;
        k->cancelled = cancelled;
        hero_printing_kept_next = (hero_printing_kept_next + 1) % HERO_PRINTING_KEPT;
        found = true;
        if (out != NULL) {
            *out = *k;
        }
    }
    ReleaseSRWLockExclusive(&hero_printing_kept_lock);
    return found;
}

/* IPP's state number of a job the spooler still holds, by its status bits. */
static int hero_printing_win_job_state(DWORD status) {
    if ((status & (JOB_STATUS_DELETING | JOB_STATUS_DELETED)) != 0) {
        return 7;
    }
    if ((status & (JOB_STATUS_PRINTED | JOB_STATUS_COMPLETE)) != 0) {
        return 9;
    }
    if ((status & (JOB_STATUS_ERROR | JOB_STATUS_OFFLINE | JOB_STATUS_PAPEROUT | JOB_STATUS_USER_INTERVENTION | JOB_STATUS_BLOCKED_DEVQ)) != 0) {
        return 6;
    }
    if ((status & JOB_STATUS_PAUSED) != 0) {
        return 4;
    }
    if ((status & (JOB_STATUS_PRINTING | JOB_STATUS_SPOOLING)) != 0) {
        return 5;
    }
    return 3;
}

typedef struct {
    HANDLE handle;
    DWORD job;
} hero_printing_job_ask;

static BOOL hero_printing_ask_job(void *context, BYTE *block, DWORD size, DWORD *needed) {
    hero_printing_job_ask *ask = context;

    return GetJobW(ask->handle, ask->job, 1, block, size, needed);
}

static int64_t hero_printing_job_state(const char *printer, int64_t job, int *state, hero_printing_list *fields) {
    hero_printing_job_ask ask;
    hero_printing_kept_job kept;
    JOB_INFO_1W *info;
    DWORD needed = 0;

    if (job < 1 || job > (int64_t)UINT32_MAX) {
        return hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "no job %lld stands on printer \"%s\"", (long long)job, printer);
    }
    ask.handle = hero_printing_open(printer);
    ask.job = (DWORD)job;
    if (ask.handle == NULL) {
        return -1;
    }
    if (!GetJobW(ask.handle, ask.job, 1, NULL, 0, &needed) && GetLastError() == ERROR_INVALID_PARAMETER) {
        ClosePrinter(ask.handle);
        /* Gone from the queue: told by what this process saw of it. */
        if (!hero_printing_keep(printer, job, 0, false, false, &kept)) {
            return hero_printing_win_failed(HERO_PRINTING_AT_JOB, ERROR_INVALID_PARAMETER);
        }
        *state = kept.cancelled ? 7 : kept.last == 6 ? 8 : 9;
        if (fields != NULL) {
            hero_printing_add(fields, hero_printing_job_word(*state));
            hero_printing_add(fields, kept.cancelled ? "job-canceled-by-user" : kept.last == 6 ? "aborted-by-system" : "job-completed-successfully");
            hero_printing_add(fields, "");
            hero_printing_add_number(fields, 0);
        }
        return 0;
    }
    info = (JOB_INFO_1W *)hero_printing_ask(hero_printing_ask_job, &ask, HERO_PRINTING_AT_JOB, "the job's state");
    ClosePrinter(ask.handle);
    if (info == NULL) {
        return -1;
    }
    *state = hero_printing_win_job_state(info->Status);
    (void)hero_printing_keep(printer, job, *state, false, false, NULL);
    if (fields != NULL) {
        hero_printing_add(fields, hero_printing_job_word(*state));
        hero_printing_add(fields, *state == 6 ? "job-stopped" : *state == 5 ? "job-printing" : "");
        hero_printing_add_wide(fields, info->pStatus);
        hero_printing_add_number(fields, (int64_t)info->PagesPrinted);
    }
    hero_layer_free(info);
    return 0;
}

typedef struct {
    HANDLE handle;
    DWORD *returned;
} hero_printing_jobs_ask;

static BOOL hero_printing_ask_jobs(void *context, BYTE *block, DWORD size, DWORD *needed) {
    hero_printing_jobs_ask *ask = context;

    return EnumJobsW(ask->handle, 0, 0xFFFFFFFFu, 1, block, size, needed, ask->returned);
}

int64_t hero_printing_jobs(const char *printer, void *buffer, uint64_t count) {
    hero_printing_list list = {0};
    hero_printing_jobs_ask ask;
    DWORD returned = 0;
    BYTE *block;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count)) {
        return -1;
    }
    ask.handle = hero_printing_open(printer);
    ask.returned = &returned;
    if (ask.handle == NULL) {
        return -1;
    }
    block = hero_printing_ask(hero_printing_ask_jobs, &ask, HERO_PRINTING_AT_JOBS, "the printer's jobs");
    ClosePrinter(ask.handle);
    if (block == NULL) {
        return -1;
    }
    for (DWORD i = 0; i < returned; i++) {
        const JOB_INFO_1W *j = &((const JOB_INFO_1W *)block)[i];

        if (!hero_printing_ended(hero_printing_win_job_state(j->Status))) {
            hero_printing_add_number(&list, (int64_t)j->JobId);
        }
    }
    hero_layer_free(block);
    return hero_printing_hand(&list, buffer, count);
}

int64_t hero_printing_cancel(const char *printer, int64_t job) {
    HANDLE handle;
    int state = 0;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false)) {
        return -1;
    }
    if (hero_printing_job_state(printer, job, &state, NULL) < 0) {
        return -1;
    }
    if (hero_printing_ended(state)) {
        return 0;
    }
    handle = hero_printing_open(printer);
    if (handle == NULL) {
        return -1;
    }
    if (!SetJobW(handle, (DWORD)job, 0, NULL, JOB_CONTROL_DELETE)) {
        DWORD code = GetLastError();

        ClosePrinter(handle);
        return hero_printing_win_failed(HERO_PRINTING_AT_CANCEL, code);
    }
    ClosePrinter(handle);
    (void)hero_printing_keep(printer, job, 7, true, true, NULL);
    return 0;
}

/* ---- The document: Windows.Data.Pdf through Direct2D's print control ----
 *
 * COM and WinRT interfaces are reached by their vtables' slots, each read
 * from the Windows SDK's own C declarations (the D2D ones from MinGW's
 * `d2d1_1.h`, whose C vtables the SDK's header does not write), so this file
 * includes no C++ header. A slot is the function's index in the vtable,
 * `IUnknown`'s three first, `IInspectable`'s three after them. */

typedef void (STDMETHODCALLTYPE *hero_slot)(void);
#define HERO_SLOT(object, n) ((*(hero_slot **)(object))[n])

static void hero_printing_release(void *object) {
    if (object != NULL) {
        ((ULONG(STDMETHODCALLTYPE *)(void *))HERO_SLOT(object, 2))(object);
    }
}

static HRESULT hero_printing_query(void *object, const GUID *iid, void **out) {
    return ((HRESULT(STDMETHODCALLTYPE *)(void *, const GUID *, void **))HERO_SLOT(object, 0))(object, iid, out);
}

static const GUID hero_iid_unknown = {0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID hero_iid_dispatch = {0x00020400, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID hero_iid_async_info = {0x00000036, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID hero_iid_random_access_stream = {0x905a0fe1, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
static const GUID hero_iid_pdf_document_statics = {0x433a0b5f, 0xc007, 0x4788, {0x90, 0xf2, 0x08, 0x14, 0x3d, 0x92, 0x25, 0x99}};
static const GUID hero_iid_dxgi_device = {0x54ec77fa, 0x1377, 0x44e6, {0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c}};
static const GUID hero_iid_d2d_factory1 = {0xbb12d362, 0xdaee, 0x4b9a, {0xaa, 0x1d, 0x14, 0xba, 0x40, 0x1c, 0xfa, 0x1f}};
static const GUID hero_clsid_wic_factory = {0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const GUID hero_iid_wic_factory = {0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
static const GUID hero_clsid_package_factory = {0x348ef17d, 0x6c81, 0x4982, {0x92, 0xb4, 0xee, 0x18, 0x8a, 0x43, 0x86, 0x7a}};
static const GUID hero_iid_package_factory = {0xd2959bf7, 0xb31b, 0x4a3d, {0x96, 0x00, 0x71, 0x2e, 0xb1, 0x33, 0x5b, 0xa4}};
static const GUID hero_iid_package_status = {0xed90c8ad, 0x5c34, 0x4d05, {0xa1, 0xec, 0x0e, 0x8a, 0x9b, 0x3a, 0xd7, 0xaf}};
static const GUID hero_iid_connection_points = {0xb196b284, 0xbab4, 0x101a, {0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07}};

/* Direct2D's and the renderer's structures, as their headers lay them out. */
typedef struct {
    FLOAT width;
    FLOAT height;
} hero_d2d_size;

typedef struct {
    FLOAT m11, m12, m21, m22, dx, dy;
} hero_d2d_matrix;

typedef struct {
    FLOAT left, top, right, bottom;
} hero_d2d_rect;

typedef struct {
    FLOAT r, g, b, a;
} hero_d2d_color;

typedef struct {
    UINT32 font_subset;
    FLOAT raster_dpi;
    UINT32 color_space;
} hero_d2d_print_properties;

typedef struct {
    hero_d2d_rect source;
    UINT32 width;
    UINT32 height;
    hero_d2d_color background;
    BOOLEAN ignore_high_contrast;
} hero_pdf_render_params;

/* The functions found with `GetProcAddress`, once (`hero_printing_render_once`):
 * the WinRT runtime's, the shell's stream over a stream, Direct3D's,
 * Direct2D's, the PDF renderer's and the print ticket's. */
typedef struct {
    HRESULT(WINAPI *ro_initialize)(int kind);
    void(WINAPI *ro_uninitialize)(void);
    HRESULT(WINAPI *ro_get_factory)(void *class_id, const GUID *iid, void **factory);
    HRESULT(WINAPI *string_create)(const WCHAR *text, UINT32 length, void **out);
    HRESULT(WINAPI *string_delete)(void *string);
    HRESULT(WINAPI *stream_over_stream)(IStream *stream, int options, const GUID *iid, void **out);
    HRESULT(WINAPI *d3d_create)(void *adapter, int driver, HMODULE software, UINT flags, const void *levels, UINT level_count, UINT sdk, void **device, void *level, void **context);
    HRESULT(WINAPI *d2d_create)(int kind, const GUID *iid, const void *options, void **factory);
    HRESULT(WINAPI *pdf_renderer)(void *dxgi, void **renderer);
    HRESULT(WINAPI *pt_open)(const WCHAR *printer, DWORD version, HANDLE *provider);
    HRESULT(WINAPI *pt_close)(HANDLE provider);
    HRESULT(WINAPI *pt_from_devmode)(HANDLE provider, ULONG size, DEVMODEW *mode, int scope, IStream *ticket);
} hero_printing_render_functions;

/* Found once inside `InitOnceExecuteOnce` and only read after it, as
 * `hero_keyring.c`'s functions are: the functions are the process's. */
static hero_printing_render_functions hero_printing_render;
static bool hero_printing_render_found;
static INIT_ONCE hero_printing_render_once = INIT_ONCE_STATIC_INIT;
/* The first library or function the load did not find, named in the
 * failure's words (lane b41-errno-sys, which found three of the six
 * libraries named whichever was missing). */
static const char *hero_printing_render_missing_library;
static const char *hero_printing_render_missing_function;

static FARPROC hero_printing_find(const WCHAR *library, const char *name) {
    HMODULE module = LoadLibraryExW(library, NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);

    return module == NULL ? NULL : GetProcAddress(module, name);
}

/* `library` a narrow literal, read wide by the load and named as it is. */
#define HERO_PRINTING_FIND(field, library, name)                                                       \
    do {                                                                                              \
        FARPROC found = hero_printing_find(L"" library, name);                                        \
        if (found == NULL && ok) {                                                                    \
            hero_printing_render_missing_library = library;                                           \
            hero_printing_render_missing_function = name;                                             \
        }                                                                                             \
        ok = ok && found != NULL;                                                                     \
        if (found != NULL) {                                                                          \
            memcpy(&hero_printing_render.field, &found, sizeof hero_printing_render.field);          \
        }                                                                                             \
    } while (0)

static BOOL CALLBACK hero_printing_render_load(PINIT_ONCE once, void *parameter, void **context) {
    bool ok = true;

    (void)once;
    (void)parameter;
    (void)context;
    HERO_PRINTING_FIND(ro_initialize, "combase.dll", "RoInitialize");
    HERO_PRINTING_FIND(ro_uninitialize, "combase.dll", "RoUninitialize");
    HERO_PRINTING_FIND(ro_get_factory, "combase.dll", "RoGetActivationFactory");
    HERO_PRINTING_FIND(string_create, "combase.dll", "WindowsCreateString");
    HERO_PRINTING_FIND(string_delete, "combase.dll", "WindowsDeleteString");
    HERO_PRINTING_FIND(stream_over_stream, "shcore.dll", "CreateRandomAccessStreamOverStream");
    HERO_PRINTING_FIND(d3d_create, "d3d11.dll", "D3D11CreateDevice");
    HERO_PRINTING_FIND(d2d_create, "d2d1.dll", "D2D1CreateFactory");
    HERO_PRINTING_FIND(pdf_renderer, "Windows.Data.Pdf.dll", "PdfCreateRenderer");
    HERO_PRINTING_FIND(pt_open, "prntvpt.dll", "PTOpenProvider");
    HERO_PRINTING_FIND(pt_close, "prntvpt.dll", "PTCloseProvider");
    HERO_PRINTING_FIND(pt_from_devmode, "prntvpt.dll", "PTConvertDevModeToPrintTicket");
    hero_printing_render_found = ok;
    return TRUE;
}

/* THE STATUS SINK: the package target tells the job's number and how the
 * package went through `IPrintDocumentPackageStatusEvent`, an `IDispatch`
 * this file implements with the one method the target calls. Its fields are
 * written by the target's thread and read by the submitting one, so they are
 * interlocked. */
typedef struct hero_printing_sink_table hero_printing_sink_table;

typedef struct {
    const hero_printing_sink_table *vtable;
    volatile LONG references;
    volatile LONG job;
    volatile LONG completion;
    volatile LONG status;
} hero_printing_sink;

static HRESULT STDMETHODCALLTYPE hero_sink_query(void *self, const GUID *iid, void **out) {
    if (IsEqualGUID(iid, &hero_iid_unknown) || IsEqualGUID(iid, &hero_iid_dispatch) || IsEqualGUID(iid, &hero_iid_package_status)) {
        *out = self;
        InterlockedIncrement(&((hero_printing_sink *)self)->references);
        return S_OK;
    }
    *out = NULL;
    return E_NOINTERFACE;
}

static ULONG STDMETHODCALLTYPE hero_sink_add(void *self) {
    return (ULONG)InterlockedIncrement(&((hero_printing_sink *)self)->references);
}

static ULONG STDMETHODCALLTYPE hero_sink_release(void *self) {
    return (ULONG)InterlockedDecrement(&((hero_printing_sink *)self)->references);
}

static HRESULT STDMETHODCALLTYPE hero_sink_type_count(void *self, UINT *count) {
    (void)self;
    *count = 0;
    return S_OK;
}

static HRESULT STDMETHODCALLTYPE hero_sink_type_info(void *self, UINT index, LCID locale, void **info) {
    (void)self;
    (void)index;
    (void)locale;
    *info = NULL;
    return E_NOTIMPL;
}

static HRESULT STDMETHODCALLTYPE hero_sink_ids(void *self, const GUID *iid, LPOLESTR *names, UINT count, LCID locale, DISPID *ids) {
    (void)self;
    (void)iid;
    (void)names;
    (void)count;
    (void)locale;
    (void)ids;
    return E_NOTIMPL;
}

static HRESULT STDMETHODCALLTYPE hero_sink_invoke(void *self, DISPID id, const GUID *iid, LCID locale, WORD flags, void *params, void *result, void *exception, UINT *argument) {
    (void)self;
    (void)id;
    (void)iid;
    (void)locale;
    (void)flags;
    (void)params;
    (void)result;
    (void)exception;
    (void)argument;
    return E_NOTIMPL;
}

static HRESULT STDMETHODCALLTYPE hero_sink_updated(void *self, PrintDocumentPackageStatus *status) {
    hero_printing_sink *sink = self;

    if (status != NULL) {
        if (status->JobId != 0) {
            InterlockedExchange(&sink->job, (LONG)status->JobId);
        }
        InterlockedExchange(&sink->status, (LONG)status->PackageStatus);
        InterlockedExchange(&sink->completion, (LONG)status->Completion);
    }
    return S_OK;
}

struct hero_printing_sink_table {
    HRESULT(STDMETHODCALLTYPE *query)(void *self, const GUID *iid, void **out);
    ULONG(STDMETHODCALLTYPE *add)(void *self);
    ULONG(STDMETHODCALLTYPE *release)(void *self);
    HRESULT(STDMETHODCALLTYPE *type_count)(void *self, UINT *count);
    HRESULT(STDMETHODCALLTYPE *type_info)(void *self, UINT index, LCID locale, void **info);
    HRESULT(STDMETHODCALLTYPE *ids)(void *self, const GUID *iid, LPOLESTR *names, UINT count, LCID locale, DISPID *ids);
    HRESULT(STDMETHODCALLTYPE *invoke)(void *self, DISPID id, const GUID *iid, LCID locale, WORD flags, void *params, void *result, void *exception, UINT *argument);
    HRESULT(STDMETHODCALLTYPE *updated)(void *self, PrintDocumentPackageStatus *status);
};

static const hero_printing_sink_table hero_sink_vtable = {
    hero_sink_query, hero_sink_add, hero_sink_release, hero_sink_type_count, hero_sink_type_info, hero_sink_ids, hero_sink_invoke, hero_sink_updated,
};

/* What one submission hands its worker thread, and what the worker answers. */
typedef struct {
    WCHAR printer[HERO_PRINTING_NAME_MOST + 1];
    WCHAR title[HERO_PRINTING_NAME_MOST + 1];
    const BYTE *pdf;
    UINT size;
    IStream *ticket;
    hero_d2d_size paper;
    int64_t orientation;
    const int64_t *ranges;
    uint64_t range_count;
    int64_t job;
    /* How the work failed: the system's `failure` met at `stage`, or, where
     * `own`, the layer's own words `what` of the kind `kind`. A `stage` of 0
     * and no `own` is no failure told. */
    int64_t stage;
    HRESULT failure;
    bool own;
    int64_t kind;
    char what[160];
} hero_printing_render_work;

static bool hero_printing_render_failed(hero_printing_render_work *work, HRESULT hr, int64_t stage) {
    work->failure = hr;
    work->stage = stage;
    return false;
}

/* Waits for a WinRT operation to end, then answers its result through
 * `IAsyncOperation<T>::GetResults` (slot 8). */
static HRESULT hero_printing_await(void *operation, void **result) {
    void *info = NULL;
    HRESULT hr = hero_printing_query(operation, &hero_iid_async_info, &info);
    int status = 0;
    DWORD waited = 0;

    if (FAILED(hr)) {
        return hr;
    }
    for (;;) {
        /* IAsyncInfo::get_Status, slot 7: 0 started, 1 completed, 2
         * cancelled, 3 failed. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, int *))HERO_SLOT(info, 7))(info, &status);
        if (FAILED(hr) || status != 0 || waited >= 120000) {
            break;
        }
        Sleep(2);
        waited += 2;
    }
    if (SUCCEEDED(hr) && status == 3) {
        HRESULT code = E_FAIL;

        /* IAsyncInfo::get_ErrorCode, slot 8. */
        (void)((HRESULT(STDMETHODCALLTYPE *)(void *, HRESULT *))HERO_SLOT(info, 8))(info, &code);
        hr = FAILED(code) ? code : E_FAIL;
    } else if (SUCCEEDED(hr) && status != 1) {
        hr = status == 0 ? HERO_PRINTING_HR_WIN32(ERROR_TIMEOUT) : E_ABORT;
    }
    hero_printing_release(info);
    if (FAILED(hr)) {
        return hr;
    }
    return ((HRESULT(STDMETHODCALLTYPE *)(void *, void **))HERO_SLOT(operation, 8))(operation, result);
}

/* Whether page `number`, from 1, is one the ranges name; every page where
 * they name none. */
static bool hero_printing_page_named(const hero_printing_render_work *work, int64_t number) {
    if (work->range_count == 0) {
        return true;
    }
    for (uint64_t i = 0; i < work->range_count; i += 2) {
        if (number >= work->ranges[i] && number <= work->ranges[i + 1]) {
            return true;
        }
    }
    return false;
}

/* Loads the document, opens the job and draws its pages, on the worker's own
 * multithreaded apartment. Every object is given back on every path. */
static bool hero_printing_render_job(hero_printing_render_work *work) {
    const hero_printing_render_functions *f = &hero_printing_render;
    IStream *memory = NULL;
    void *stream = NULL, *class_name = NULL, *statics = NULL, *operation = NULL, *document = NULL;
    void *d3d = NULL, *dxgi = NULL, *factory = NULL, *device = NULL, *context = NULL, *wic = NULL;
    void *package_factory = NULL, *target = NULL, *points = NULL, *point = NULL, *control = NULL, *renderer = NULL;
    hero_printing_sink sink = {&hero_sink_vtable, 1, 0, 0, 0};
    DWORD cookie = 0;
    UINT32 pages = 0, drawn = 0;
    bool done = false, cancel = false;
    HRESULT hr;

    memory = SHCreateMemStream(work->pdf, work->size);
    if (memory == NULL) {
        /* Its page: "assume that the cause is E_OUTOFMEMORY". */
        return hero_printing_render_failed(work, E_OUTOFMEMORY, HERO_PRINTING_AT_DOCUMENT);
    }
    hr = f->stream_over_stream(memory, 0, &hero_iid_random_access_stream, &stream);
    if (SUCCEEDED(hr)) {
        static const WCHAR pdf_class[] = L"Windows.Data.Pdf.PdfDocument";

        hr = f->string_create(pdf_class, (UINT32)(sizeof pdf_class / sizeof pdf_class[0] - 1), &class_name);
    }
    if (SUCCEEDED(hr)) {
        hr = f->ro_get_factory(class_name, &hero_iid_pdf_document_statics, &statics);
    }
    if (SUCCEEDED(hr)) {
        /* IPdfDocumentStatics::LoadFromStreamAsync, slot 8. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, void *, void **))HERO_SLOT(statics, 8))(statics, stream, &operation);
    }
    if (SUCCEEDED(hr)) {
        hr = hero_printing_await(operation, &document);
        if (FAILED(hr)) {
            hero_printing_render_failed(work, hr, HERO_PRINTING_AT_LOAD);
            goto out;
        }
    }
    if (SUCCEEDED(hr)) {
        /* IPdfDocument::get_PageCount, slot 7. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, UINT32 *))HERO_SLOT(document, 7))(document, &pages);
    }
    if (FAILED(hr)) {
        hero_printing_render_failed(work, hr, HERO_PRINTING_AT_DOCUMENT);
        goto out;
    }
    for (UINT32 i = 0; i < pages; i++) {
        drawn += hero_printing_page_named(work, (int64_t)i + 1) ? 1 : 0;
    }
    /* The layer's own finding, worded with the document's page count (lane
     * b41-errno-sys, which found it told with the words of system error 0). */
    if (drawn == 0) {
        work->own = true;
        work->kind = HERO_PRINTING_INVALID;
        snprintf(work->what, sizeof work->what, "the page ranges name no page of the document, which has %lu", (unsigned long)pages);
        goto out;
    }
    /* Direct3D's device, WARP where the machine has no adapter, as a server
     * often has none; Direct2D's device over it. */
    hr = f->d3d_create(NULL, 1, NULL, 0x20, NULL, 0, 7, &d3d, NULL, NULL);
    if (FAILED(hr)) {
        hr = f->d3d_create(NULL, 5, NULL, 0x20, NULL, 0, 7, &d3d, NULL, NULL);
    }
    if (SUCCEEDED(hr)) {
        hr = hero_printing_query(d3d, &hero_iid_dxgi_device, &dxgi);
    }
    if (SUCCEEDED(hr)) {
        hr = f->d2d_create(1, &hero_iid_d2d_factory1, NULL, &factory);
    }
    if (SUCCEEDED(hr)) {
        /* ID2D1Factory1::CreateDevice, slot 17. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, void *, void **))HERO_SLOT(factory, 17))(factory, dxgi, &device);
    }
    if (SUCCEEDED(hr)) {
        /* ID2D1Device::CreateDeviceContext, slot 4. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, int, void **))HERO_SLOT(device, 4))(device, 0, &context);
    }
    if (SUCCEEDED(hr)) {
        hr = CoCreateInstance(&hero_clsid_wic_factory, NULL, CLSCTX_INPROC_SERVER, &hero_iid_wic_factory, &wic);
    }
    if (SUCCEEDED(hr)) {
        hr = f->pdf_renderer(dxgi, &renderer);
    }
    if (SUCCEEDED(hr)) {
        hr = CoCreateInstance(&hero_clsid_package_factory, NULL, CLSCTX_INPROC_SERVER, &hero_iid_package_factory, &package_factory);
    }
    if (FAILED(hr)) {
        hero_printing_render_failed(work, hr, HERO_PRINTING_AT_DRAWING);
        goto out;
    }
    /* IPrintDocumentPackageTargetFactory::CreateDocumentPackageTargetForPrintJob,
     * slot 3: from here a job stands, cancelled on every failing path. */
    hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, const WCHAR *, const WCHAR *, IStream *, IStream *, void **))HERO_SLOT(package_factory, 3))(package_factory, work->printer, work->title, NULL, work->ticket, &target);
    if (FAILED(hr)) {
        hero_printing_render_failed(work, hr, HERO_PRINTING_AT_SPOOL);
        goto out;
    }
    cancel = true;
    if (SUCCEEDED(hero_printing_query(target, &hero_iid_connection_points, &points))) {
        /* IConnectionPointContainer::FindConnectionPoint, slot 4;
         * IConnectionPoint::Advise, slot 5. */
        if (SUCCEEDED(((HRESULT(STDMETHODCALLTYPE *)(void *, const GUID *, void **))HERO_SLOT(points, 4))(points, &hero_iid_package_status, &point))) {
            (void)((HRESULT(STDMETHODCALLTYPE *)(void *, void *, DWORD *))HERO_SLOT(point, 5))(point, &sink, &cookie);
        }
    }
    {
        hero_d2d_print_properties properties = {0, 600.0f, 0};

        /* ID2D1Device::CreatePrintControl, slot 5. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, void *, void *, const hero_d2d_print_properties *, void **))HERO_SLOT(device, 5))(device, wic, target, &properties, &control);
    }
    for (UINT32 i = 0; SUCCEEDED(hr) && i < pages; i++) {
        void *page = NULL, *commands = NULL;
        hero_d2d_size size = {0, 0};
        hero_pdf_render_params params = {{0, 0, 0, 0}, 0, 0, {1.0f, 1.0f, 1.0f, 1.0f}, TRUE};
        hero_d2d_matrix place;
        FLOAT scale = 1.0f;
        bool reverse = work->orientation == HERO_PRINTING_REVERSE_LANDSCAPE || work->orientation == HERO_PRINTING_REVERSE_PORTRAIT;

        if (!hero_printing_page_named(work, (int64_t)i + 1)) {
            continue;
        }
        /* IPdfDocument::GetPage, slot 6; IPdfPage::get_Size, slot 10, in
         * device-independent pixels, 96 to the inch. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, UINT32, void **))HERO_SLOT(document, 6))(document, i, &page);
        if (SUCCEEDED(hr)) {
            hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, hero_d2d_size *))HERO_SLOT(page, 10))(page, &size);
        }
        if (SUCCEEDED(hr)) {
            /* ID2D1DeviceContext::CreateCommandList, slot 67; SetTarget, 74;
             * BeginDraw, 48. */
            hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, void **))HERO_SLOT(context, 67))(context, &commands);
        }
        if (SUCCEEDED(hr)) {
            ((void(STDMETHODCALLTYPE *)(void *, void *))HERO_SLOT(context, 74))(context, commands);
            ((void(STDMETHODCALLTYPE *)(void *))HERO_SLOT(context, 48))(context);
            /* The page fitted to the paper where it is larger, as CUPS's
             * `print-scaling` of `auto` fits it, centred, and turned half a
             * turn for a reverse orientation. SetTransform, slot 30. */
            if (size.width > 0 && size.height > 0 && (size.width > work->paper.width || size.height > work->paper.height)) {
                FLOAT across = work->paper.width / size.width;
                FLOAT down = work->paper.height / size.height;

                scale = across < down ? across : down;
            }
            place.m11 = reverse ? -scale : scale;
            place.m12 = 0;
            place.m21 = 0;
            place.m22 = reverse ? -scale : scale;
            place.dx = reverse ? (work->paper.width + size.width * scale) / 2 : (work->paper.width - size.width * scale) / 2;
            place.dy = reverse ? (work->paper.height + size.height * scale) / 2 : (work->paper.height - size.height * scale) / 2;
            ((void(STDMETHODCALLTYPE *)(void *, const hero_d2d_matrix *))HERO_SLOT(context, 30))(context, &place);
            /* IPdfRendererNative::RenderPageToDeviceContext, slot 4. */
            hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, void *, void *, hero_pdf_render_params *))HERO_SLOT(renderer, 4))(renderer, page, context, &params);
            /* EndDraw, slot 49, always after a BeginDraw. */
            {
                HRESULT ended = ((HRESULT(STDMETHODCALLTYPE *)(void *, void *, void *))HERO_SLOT(context, 49))(context, NULL, NULL);

                hr = FAILED(hr) ? hr : ended;
            }
            ((void(STDMETHODCALLTYPE *)(void *, void *))HERO_SLOT(context, 74))(context, NULL);
        }
        if (SUCCEEDED(hr)) {
            /* ID2D1CommandList::Close, slot 5; ID2D1PrintControl::AddPage,
             * slot 3. */
            hr = ((HRESULT(STDMETHODCALLTYPE *)(void *))HERO_SLOT(commands, 5))(commands);
        }
        if (SUCCEEDED(hr)) {
            hr = ((HRESULT(STDMETHODCALLTYPE *)(void *, void *, hero_d2d_size, IStream *, void *, void *))HERO_SLOT(control, 3))(control, commands, work->paper, NULL, NULL, NULL);
        }
        hero_printing_release(commands);
        hero_printing_release(page);
    }
    if (SUCCEEDED(hr)) {
        /* ID2D1PrintControl::Close, slot 4: the package is whole. */
        hr = ((HRESULT(STDMETHODCALLTYPE *)(void *))HERO_SLOT(control, 4))(control);
    }
    if (FAILED(hr)) {
        hero_printing_render_failed(work, hr, HERO_PRINTING_AT_PAGES);
        goto out;
    }
    /* The job's number arrives by the status event; the package is the
     * spooler's once closed, so it is waited for at most ten seconds. */
    for (DWORD waited = 0; InterlockedCompareExchange(&sink.job, 0, 0) == 0 && waited < 10000; waited += 10) {
        if (InterlockedCompareExchange(&sink.completion, 0, 0) >= 2) {
            break;
        }
        Sleep(10);
    }
    work->job = InterlockedCompareExchange(&sink.job, 0, 0);
    if (work->job == 0) {
        LONG status = InterlockedCompareExchange(&sink.status, 0, 0);

        hero_printing_render_failed(work, FAILED(status) ? status : E_FAIL, HERO_PRINTING_AT_NUMBER);
        goto out;
    }
    cancel = false;
    done = true;
out:
    if (cancel && target != NULL) {
        /* IPrintDocumentPackageTarget::Cancel, slot 5. */
        (void)((HRESULT(STDMETHODCALLTYPE *)(void *))HERO_SLOT(target, 5))(target);
    }
    if (point != NULL && cookie != 0) {
        /* IConnectionPoint::Unadvise, slot 6. */
        (void)((HRESULT(STDMETHODCALLTYPE *)(void *, DWORD))HERO_SLOT(point, 6))(point, cookie);
    }
    hero_printing_release(control);
    hero_printing_release(point);
    hero_printing_release(points);
    hero_printing_release(target);
    hero_printing_release(package_factory);
    hero_printing_release(renderer);
    hero_printing_release(wic);
    hero_printing_release(context);
    hero_printing_release(device);
    hero_printing_release(factory);
    hero_printing_release(dxgi);
    hero_printing_release(d3d);
    hero_printing_release(document);
    hero_printing_release(operation);
    hero_printing_release(statics);
    if (class_name != NULL) {
        (void)f->string_delete(class_name);
    }
    hero_printing_release(stream);
    if (memory != NULL) {
        memory->lpVtbl->Release(memory);
    }
    if (!done && work->stage == 0 && !work->own) {
        hero_printing_render_failed(work, FAILED(hr) ? hr : E_FAIL, HERO_PRINTING_AT_PRINT);
    }
    return done;
}

/* The worker: a thread of its own, so the job's COM objects live in a
 * multithreaded apartment whatever the calling thread's apartment is (a
 * window's thread is single-threaded, and a WinRT operation awaited there
 * by polling would wait on itself). */
static DWORD WINAPI hero_printing_render_thread(void *parameter) {
    hero_printing_render_work *work = parameter;
    HRESULT hr = hero_printing_render.ro_initialize(1);

    if (FAILED(hr)) {
        hero_printing_render_failed(work, hr, HERO_PRINTING_AT_APARTMENT);
        return 0;
    }
    (void)hero_printing_render_job(work);
    hero_printing_render.ro_uninitialize();
    return 0;
}

/* The DEVMODE `mode` changed to the job's settings, checked against what
 * the driver says the printer can do; false with the failure recorded. */
static bool hero_printing_settings_into(DEVMODEW *mode, const WCHAR *name, const WCHAR *port, const hero_printing_papers *papers, int64_t copies, const char *media, int64_t orientation, int64_t sides, int64_t color, int64_t collate) {
    if (copies > 1) {
        int most = DeviceCapabilitiesW(name, port, DC_COPIES, NULL, NULL);

        if (most >= 0 && copies > most) {
            hero_printing_fail(HERO_PRINTING_UNSUPPORTED, 0, "%lld copies were asked, and the printer makes at most %d", (long long)copies, most);
            return false;
        }
    }
    mode->dmCopies = (short)copies;
    mode->dmCollate = collate == 1 ? DMCOLLATE_TRUE : DMCOLLATE_FALSE;
    mode->dmFields |= DM_COPIES | DM_COLLATE;
    if (media[0] != '\0') {
        int found = -1;

        for (int i = 0; i < papers->count && found < 0; i++) {
            found = strcmp(papers->pwg[i], media) == 0 ? i : -1;
        }
        if (found < 0) {
            hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "the printer takes no paper named \"%s\"", media);
            return false;
        }
        mode->dmPaperSize = (short)papers->ids[found];
        mode->dmFields |= DM_PAPERSIZE;
        mode->dmFields &= ~(DWORD)(DM_PAPERLENGTH | DM_PAPERWIDTH);
    }
    mode->dmOrientation = orientation == HERO_PRINTING_LANDSCAPE || orientation == HERO_PRINTING_REVERSE_LANDSCAPE ? DMORIENT_LANDSCAPE : DMORIENT_PORTRAIT;
    mode->dmFields |= DM_ORIENTATION;
    /* `DeviceCapabilitiesW` answers -1 for a capability it does not know or
     * a general failure, 0 for a printer that has none (its page), so -1 is
     * the driver's failure, told by its reason (lane b41-errno-sys, which
     * found it told the printer prints on one side only). */
    if (sides != HERO_PRINTING_ONE_SIDED) {
        int duplex;

        SetLastError(0);
        duplex = DeviceCapabilitiesW(name, port, DC_DUPLEX, NULL, NULL);
        if (duplex < 0) {
            hero_printing_win_failed(HERO_PRINTING_AT_ABILITIES, GetLastError());
            return false;
        }
        if (duplex != 1) {
            hero_printing_fail(HERO_PRINTING_UNSUPPORTED, 0, "the printer prints on one side only");
            return false;
        }
    }
    mode->dmDuplex = sides == HERO_PRINTING_ONE_SIDED ? DMDUP_SIMPLEX : sides == HERO_PRINTING_TWO_SIDED_LONG_EDGE ? DMDUP_VERTICAL : DMDUP_HORIZONTAL;
    mode->dmFields |= DM_DUPLEX;
    if (color != HERO_PRINTING_COLOR_DEFAULT) {
        if (color == HERO_PRINTING_COLOR) {
            int colour;

            SetLastError(0);
            colour = DeviceCapabilitiesW(name, port, DC_COLORDEVICE, NULL, NULL);
            if (colour < 0) {
                hero_printing_win_failed(HERO_PRINTING_AT_ABILITIES, GetLastError());
                return false;
            }
            if (colour != 1) {
                hero_printing_fail(HERO_PRINTING_UNSUPPORTED, 0, "the printer prints no colour");
                return false;
            }
        }
        mode->dmColor = color == HERO_PRINTING_COLOR ? DMCOLOR_COLOR : DMCOLOR_MONOCHROME;
        mode->dmFields |= DM_COLOR;
    }
    return true;
}

int64_t hero_printing_submit(const char *printer, const char *title, const void *pdf, uint64_t size, int64_t copies, const char *media, int64_t orientation, int64_t sides, int64_t color, int64_t collate, const int64_t *ranges, uint64_t range_count) {
    hero_printing_render_work *work;
    hero_printing_papers papers;
    PRINTER_INFO_2W *info = NULL;
    DEVMODEW *mode = NULL;
    HANDLE handle, provider = NULL, thread;
    HDC context;
    int64_t answer = -1;
    HRESULT hr;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_name("job's title", title, true) || !hero_printing_name("paper's name", media, true) ||
        !hero_printing_settings(pdf, size, copies, orientation, sides, color, collate, ranges, range_count)) {
        return -1;
    }
    if (size > (uint64_t)UINT32_MAX) {
        return hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the document is %llu bytes, past the 4 GiB Windows' stream holds", (unsigned long long)size);
    }
    (void)InitOnceExecuteOnce(&hero_printing_render_once, hero_printing_render_load, NULL, NULL);
    if (!hero_printing_render_found) {
        return hero_printing_fail(HERO_PRINTING_UNSUPPORTED, 0, "this Windows has no `%s` in %s, one of the six libraries the layer prints a PDF through (combase.dll, shcore.dll, d3d11.dll, d2d1.dll, Windows.Data.Pdf.dll, prntvpt.dll), which Windows 10 and later ship", hero_printing_render_missing_function != NULL ? hero_printing_render_missing_function : "?", hero_printing_render_missing_library != NULL ? hero_printing_render_missing_library : "?");
    }
    handle = hero_printing_open(printer);
    if (handle == NULL) {
        return -1;
    }
    work = hero_layer_alloc(sizeof *work);
    if (work == NULL) {
        ClosePrinter(handle);
        return hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for the job");
    }
    memset(work, 0, sizeof *work);
    memset(&papers, 0, sizeof papers);
    info = (PRINTER_INFO_2W *)hero_printing_ask(hero_printing_ask_printer, handle, HERO_PRINTING_AT_PRINTER, "the printer's settings");
    if (info == NULL || (mode = hero_printing_devmode(handle, info->pPrinterName)) == NULL || !hero_printing_papers_of(info->pPrinterName, info->pPortName, &papers) ||
        !hero_printing_settings_into(mode, info->pPrinterName, info->pPortName, &papers, copies, media, orientation, sides, color, collate)) {
        goto out;
    }
    SetLastError(0);
    if (DocumentPropertiesW(NULL, handle, info->pPrinterName, mode, mode, DM_IN_BUFFER | DM_OUT_BUFFER) != IDOK) {
        hero_printing_win_failed(HERO_PRINTING_AT_JOB_SETTINGS, GetLastError());
        goto out;
    }
    /* The paper's size as the driver sets it for the job, turned for its
     * orientation, in Direct2D's units, 96 to the inch. */
    SetLastError(0);
    context = CreateICW(L"WINSPOOL", info->pPrinterName, NULL, mode);
    if (context == NULL) {
        hero_printing_win_failed(HERO_PRINTING_AT_MEASURE, GetLastError());
        goto out;
    }
    work->paper.width = (FLOAT)GetDeviceCaps(context, PHYSICALWIDTH) * 96.0f / (FLOAT)GetDeviceCaps(context, LOGPIXELSX);
    work->paper.height = (FLOAT)GetDeviceCaps(context, PHYSICALHEIGHT) * 96.0f / (FLOAT)GetDeviceCaps(context, LOGPIXELSY);
    DeleteDC(context);
    /* The print ticket the job opens with, written by the driver from the
     * settings. */
    hr = CreateStreamOnHGlobal(NULL, TRUE, &work->ticket);
    if (SUCCEEDED(hr)) {
        hr = hero_printing_render.pt_open(info->pPrinterName, 1, &provider);
    }
    if (SUCCEEDED(hr)) {
        hr = hero_printing_render.pt_from_devmode(provider, (ULONG)(mode->dmSize + mode->dmDriverExtra), mode, 2, work->ticket);
        (void)hero_printing_render.pt_close(provider);
    }
    if (SUCCEEDED(hr)) {
        LARGE_INTEGER start = {0};

        hr = work->ticket->lpVtbl->Seek(work->ticket, start, STREAM_SEEK_SET, NULL);
    }
    if (FAILED(hr)) {
        hero_printing_win_failed(HERO_PRINTING_AT_TICKET, (DWORD)hr);
        goto out;
    }
    for (size_t i = 0; i < HERO_PRINTING_NAME_MOST && info->pPrinterName[i] != L'\0'; i++) {
        work->printer[i] = info->pPrinterName[i];
    }
    if (!hero_printing_wide(title[0] == '\0' ? "Untitled" : title, work->title, HERO_PRINTING_NAME_MOST + 1)) {
        goto out;
    }
    work->pdf = pdf;
    work->size = (UINT)size;
    work->orientation = orientation;
    work->ranges = ranges;
    work->range_count = range_count;
    thread = CreateThread(NULL, 0, hero_printing_render_thread, work, 0, NULL);
    if (thread == NULL) {
        hero_printing_win_failed(HERO_PRINTING_AT_THREAD, GetLastError());
        goto out;
    }
    (void)WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    if (work->job > 0) {
        answer = work->job;
        (void)hero_printing_keep(printer, answer, 3, false, true, NULL);
    } else if (work->own) {
        hero_printing_fail(work->kind, 0, "%s", work->what);
    } else {
        hero_printing_win_failed(work->stage == 0 ? HERO_PRINTING_AT_PRINT : work->stage, (DWORD)work->failure);
    }
out:
    if (work->ticket != NULL) {
        work->ticket->lpVtbl->Release(work->ticket);
    }
    hero_layer_free(work);
    hero_printing_papers_free(&papers);
    hero_layer_free(mode);
    hero_layer_free(info);
    ClosePrinter(handle);
    return answer;
}

#else

/* ==========================================================================
 * POSIX: CUPS, opened at the first call.
 * ========================================================================== */

#include <dlfcn.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

/* What this arm knows of CUPS, its records, its numbers and the functions it
 * finds, is `hero_printing_cups.h`'s, spelled here as the pointers this file
 * never reads through and IPP's enumerations as `int`. **No `cups.h` is read
 * here** (panel 266's R1, defect 2865): the library this arm opens is
 * `libcups.so.2`'s ABI, fixed by its name, and a foreign or broken header on
 * the building machine stopped every program whose groups say `layer`. The
 * copies are held to CUPS's header by `tests/runtime/hero_printing_cups.c`,
 * which the net's `runtime` suite compiles on every Darwin and Linux leg. */
#define HERO_CUPS_HTTP void
#define HERO_CUPS_IPP void
#define HERO_CUPS_ATTR void
#define HERO_CUPS_INFO void
#define HERO_CUPS_DEST hero_cups_dest
#define HERO_CUPS_OPTION hero_cups_option
#define HERO_CUPS_SIZE hero_cups_size
#define HERO_CUPS_MEDIA hero_pwg_media
#define HERO_CUPS_JOB hero_cups_job
#define HERO_CUPS_OP int
#define HERO_CUPS_TAG int
#define HERO_CUPS_IPP_STATUS int
#define HERO_CUPS_HTTP_STATUS int
#include "hero_printing_cups.h"

/* -- why a call failed: the one table --------------------------------------- */

/* **EVERY REASON A CALL OF THIS ARM FAILS FOR, ITS KIND AND ITS WORDS, IN ONE
 * TABLE** (lane b41-errno-sys, 2026-12-04; the shape of
 * `platform/hero_layer_reasons.h`). Until then `hero_printing_cups_kind` gave
 * an IPP status its kind and the words were the step's and CUPS's own, so a
 * job the scheduler forgot and a printer taken away read alike, a library too
 * old *is not installed*, and a scheduler that did not answer *no print
 * scheduler answers* with `Bad file descriptor` beside it. Each row is one
 * reason: its stage, the status, its kind, whether a call can meet it, and
 * words naming the cause; a stage's last row keeps CUPS's own words
 * (`cupsLastErrorString`) after its own.
 *
 * THE SOURCES, READ 2026-12-04. CUPS has no page per call (`man
 * cupsCreateJob`: no entry on this Mac) and its programming manual (CUPS
 * 2.3.4's `cupspm.html`) ties no status to a call, so the statuses each stage
 * holds are the ones the IPP operation it sends can answer: RFC 8011's
 * Appendix B for what each status means (fetched that day), CUPS's own
 * keywords for them in this Mac's SDK (`cups/ipp.h`, CUPS 2.3.4) and its
 * HTTP statuses (`cups/http.h`), which the calls that send a document answer
 * (`cupsStartDocument`, `cupsWriteRequestData`). dlopen(3) and dlsym(3) for
 * the library (`dlerror`'s words kept). Measured on this Mac, read-only, that
 * day (`logs/b41/errno-sys/printing/probe/`): a job the scheduler never had,
 * 2147483647, answers 0x406; a scheduler named where none listens
 * (`CUPS_SERVER=127.0.0.1:1`) answers 0x502 with `Bad file descriptor`. The
 * account statuses are CUPS's legacy 0x49C to 0x49F beside IPP's 0x41C to
 * 0x41F. Rows that never arise: what this layer never sends (a URI of another
 * scheme, another character set, compression, a document by reference, a
 * second document). */
static const hero_reason hero_printing_reasons[] = {
    /* CUPS's library, before anything is asked. */
#if defined(__APPLE__)
    {HERO_PRINTING_WHY_LIBRARY_ABSENT, HERO_PRINTING_AT_LAYER, HERO_PRINTING_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "CUPS's library, `/usr/lib/libcups.2.dylib`, could not be opened, so this machine prints nothing through this "
     "layer"},
#else
    {HERO_PRINTING_WHY_LIBRARY_ABSENT, HERO_PRINTING_AT_LAYER, HERO_PRINTING_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "CUPS's library, `libcups.so.2`, could not be opened, so this machine prints nothing through this layer"},
#endif
    {HERO_PRINTING_WHY_LIBRARY_OLD, HERO_PRINTING_AT_LAYER, HERO_PRINTING_UNSUPPORTED, true, 0, HERO_REASON_NONE,
     "CUPS's library on this machine lacks a function this layer calls, which CUPS 2.0 and later have, so this "
     "machine prints nothing through this layer"},
    /* Every stage: what IPP's status says wherever the scheduler answers it. */
    {HERO_PRINTING_WHY_BAD_REQUEST, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_BAD_REQUEST,
     HERO_REASON_NONE, "the scheduler could not read the request libcups sent it (IPP status {number}, "
                       "client-error-bad-request)"},
    {HERO_PRINTING_WHY_FORBIDDEN, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true, HERO_IPP_FORBIDDEN,
     HERO_REASON_NONE,
     "the scheduler understood the request and refuses to fulfil it, its policy forbidding it to this program (IPP "
     "status {number}, client-error-forbidden)"},
    {HERO_PRINTING_WHY_NOT_AUTHENTICATED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true,
     HERO_IPP_NOT_AUTHENTICATED, HERO_REASON_NONE,
     "the scheduler asks who is asking, and this program gave no credentials it accepts (IPP status {number}, "
     "client-error-not-authenticated)"},
    {HERO_PRINTING_WHY_NOT_AUTHORIZED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true, HERO_IPP_NOT_AUTHORIZED,
     HERO_REASON_NONE,
     "the scheduler does not let the user this program runs as do what was asked (IPP status {number}, "
     "client-error-not-authorized)"},
    {HERO_PRINTING_WHY_REQUEST_TIMEOUT, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_TIMEOUT,
     HERO_REASON_NONE,
     "the request did not reach the scheduler in the time it waits for one (IPP status {number}, "
     "client-error-timeout)"},
    {HERO_PRINTING_WHY_PRINTER_GONE, HERO_PRINTING_AT_EVERY, HERO_PRINTING_NOT_FOUND, true, HERO_IPP_NOT_FOUND,
     HERO_IPP_GONE,
     "the printer the scheduler listed is not found when asked: taken away, or gone from the network, since the "
     "list was read (IPP status {number}, client-error-not-found or client-error-gone)"},
    {HERO_PRINTING_WHY_VALUE_TOO_LONG, HERO_PRINTING_AT_EVERY, HERO_PRINTING_INVALID, true, HERO_IPP_VALUE_TOO_LONG,
     HERO_REASON_NONE,
     "a value this layer sent, a name or a title, is longer than the scheduler takes (IPP status {number}, "
     "client-error-request-value-too-long)"},
    {HERO_PRINTING_WHY_URI_SCHEME, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, false, HERO_IPP_URI_SCHEME,
     HERO_REASON_NONE,
     "the scheduler does not take the scheme of a URI this layer sent, which is always its own `ipp` (IPP status "
     "{number}, client-error-uri-scheme-not-supported)"},
    {HERO_PRINTING_WHY_CHARSET, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, false, HERO_IPP_CHARSET,
     HERO_REASON_NONE,
     "the scheduler does not take the character set libcups names, which is UTF-8 (IPP status {number}, "
     "client-error-charset-not-supported)"},
    {HERO_PRINTING_WHY_COMPRESSION, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, false,
     HERO_IPP_COMPRESSION_UNSUPPORTED, HERO_IPP_COMPRESSION_ERROR,
     "the scheduler could not take or undo a compression of the document, which this layer never compresses (IPP "
     "status {number}, client-error-compression-not-supported or client-error-compression-error)"},
    {HERO_PRINTING_WHY_DOCUMENT_ACCESS, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, false, HERO_IPP_DOCUMENT_ACCESS,
     HERO_REASON_NONE,
     "the scheduler could not fetch a document by reference, and this layer sends the document itself (IPP status "
     "{number}, client-error-document-access-error)"},
    {HERO_PRINTING_WHY_INTERNAL, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_INTERNAL,
     HERO_REASON_NONE,
     "the scheduler met an unexpected condition and could not fulfil the request (IPP status {number}, "
     "server-error-internal-error)"},
    {HERO_PRINTING_WHY_OPERATION, HERO_PRINTING_AT_EVERY, HERO_PRINTING_UNSUPPORTED, true,
     HERO_IPP_OPERATION_UNSUPPORTED, HERO_REASON_NONE,
     "the scheduler or the printer does not do the operation asked (IPP status {number}, "
     "server-error-operation-not-supported)"},
    {HERO_PRINTING_WHY_NO_SCHEDULER, HERO_PRINTING_AT_EVERY, HERO_PRINTING_UNSUPPORTED, true,
     HERO_IPP_SERVICE_UNAVAILABLE, HERO_REASON_NONE,
     "no print scheduler answers: CUPS's cupsd is not running here, the server this machine names cannot be "
     "reached, or it is overloaded or in maintenance (IPP status {number}, server-error-service-unavailable)"},
    {HERO_PRINTING_WHY_VERSION, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_VERSION_UNSUPPORTED,
     HERO_REASON_NONE,
     "the scheduler does not take the version of IPP libcups speaks (IPP status {number}, "
     "server-error-version-not-supported)"},
    {HERO_PRINTING_WHY_DEVICE, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_DEVICE, HERO_REASON_NONE,
     "the printer reported an error of its own, such as a paper jam (IPP status {number}, server-error-device-error)"},
    {HERO_PRINTING_WHY_TEMPORARY, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_TEMPORARY,
     HERO_REASON_NONE,
     "the scheduler met a temporary error, such as a full buffer; asked again later it may answer (IPP status "
     "{number}, server-error-temporary-error)"},
    {HERO_PRINTING_WHY_BUSY, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_BUSY, HERO_REASON_NONE,
     "the printer or the scheduler is too busy with other jobs or requests to take this one now (IPP status "
     "{number}, server-error-busy)"},
    {HERO_PRINTING_WHY_ACCOUNT_INFO, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true, HERO_IPP_ACCOUNT_INFO,
     HERO_CUPS_ACCOUNT_INFO,
     "the printer asks for account information before it takes the job, which this program did not give (IPP "
     "status {number}, client-error-account-info-needed)"},
    {HERO_PRINTING_WHY_ACCOUNT_CLOSED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true, HERO_IPP_ACCOUNT_CLOSED,
     HERO_CUPS_ACCOUNT_CLOSED,
     "the account the printer charges for the job is closed (IPP status {number}, client-error-account-closed)"},
    {HERO_PRINTING_WHY_ACCOUNT_LIMIT, HERO_PRINTING_AT_EVERY, HERO_PRINTING_LIMIT, true, HERO_IPP_ACCOUNT_LIMIT,
     HERO_CUPS_ACCOUNT_LIMIT,
     "the account the printer charges for the job has reached its limit (IPP status {number}, "
     "client-error-account-limit-reached)"},
    {HERO_PRINTING_WHY_ACCOUNT_REFUSED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true,
     HERO_IPP_ACCOUNT_AUTHORIZATION, HERO_CUPS_ACCOUNT_AUTHORIZATION,
     "the account the printer charges for the job was not authorized (IPP status {number}, "
     "client-error-account-authorization-failed)"},
    {HERO_PRINTING_WHY_AUTH_CANCELED, HERO_PRINTING_AT_EVERY, HERO_PRINTING_DENIED, true,
     HERO_IPP_AUTHENTICATION_CANCELED, HERO_REASON_NONE,
     "the credentials the scheduler asked for were not given: their asking was cancelled (IPP status {number}, "
     "cups-authentication-canceled)"},
    {HERO_PRINTING_WHY_PKI, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_PKI, HERO_REASON_NONE,
     "a secure connection to the scheduler could not be agreed (IPP status {number}, cups-pki-error)"},
    {HERO_PRINTING_WHY_UPGRADE, HERO_PRINTING_AT_EVERY, HERO_PRINTING_OTHER, true, HERO_IPP_UPGRADE_REQUIRED,
     HERO_REASON_NONE,
     "the scheduler asks a secure connection, which libcups could not set up (IPP status {number}, "
     "cups-upgrade-required)"},
    /* This machine's printers listed. */
    {HERO_PRINTING_WHY_LIST_REFUSED, HERO_PRINTING_AT_LIST, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused to list this machine's printers (IPP status {number})"},
    /* A printer asked what it supports: the scheduler had listed it, so a
     * service unavailable now is the printer's or its server's. */
    {HERO_PRINTING_WHY_PRINTER_SILENT, HERO_PRINTING_AT_PRINTER, HERO_PRINTING_OTHER, true,
     HERO_IPP_SERVICE_UNAVAILABLE, HERO_REASON_NONE,
     "the printer, or the server that holds its queue, did not answer when asked what it supports, though the "
     "scheduler had listed it: it is overloaded, in maintenance or off the network (IPP status {number}, "
     "server-error-service-unavailable)"},
    {HERO_PRINTING_WHY_PRINTER_REFUSED, HERO_PRINTING_AT_PRINTER, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE,
     "the printer could not be asked what it supports and the papers it takes (IPP status {number})"},
    /* A job made. */
    {HERO_PRINTING_WHY_NOT_ACCEPTING, HERO_PRINTING_AT_CREATE, HERO_PRINTING_OTHER, true,
     HERO_IPP_NOT_ACCEPTING_JOBS, HERO_REASON_NONE,
     "the printer takes no job now: it was set to reject jobs, as `cupsreject` sets it (IPP status {number}, "
     "server-error-not-accepting-jobs)"},
    {HERO_PRINTING_WHY_SETTING_REFUSED, HERO_PRINTING_AT_CREATE, HERO_PRINTING_UNSUPPORTED, true,
     HERO_IPP_VALUES_UNSUPPORTED, HERO_REASON_NONE,
     "the printer does not take a setting of the job, or one of its values (IPP status {number}, "
     "client-error-attributes-or-values-not-supported)"},
    {HERO_PRINTING_WHY_CONFLICTING, HERO_PRINTING_AT_CREATE, HERO_PRINTING_UNSUPPORTED, true, HERO_IPP_CONFLICTING,
     HERO_REASON_NONE,
     "the printer cannot take two of the job's settings together (IPP status {number}, "
     "client-error-conflicting-attributes)"},
    {HERO_PRINTING_WHY_TOO_MANY_JOBS, HERO_PRINTING_AT_CREATE, HERO_PRINTING_LIMIT, true, HERO_IPP_TOO_MANY_JOBS,
     HERO_REASON_NONE,
     "the scheduler holds as many jobs as it allows, in all, for the printer or for this user (IPP status {number}, "
     "server-error-too-many-jobs)"},
    {HERO_PRINTING_WHY_DEACTIVATED, HERO_PRINTING_AT_CREATE, HERO_PRINTING_OTHER, true, HERO_IPP_DEACTIVATED,
     HERO_REASON_NONE,
     "the printer is deactivated and takes no job until it is activated again (IPP status {number}, "
     "server-error-printer-is-deactivated)"},
    {HERO_PRINTING_WHY_CREATE_REFUSED, HERO_PRINTING_AT_CREATE, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused to make the job (IPP status {number})"},
    /* The document sent: HTTP's statuses. */
    {HERO_PRINTING_WHY_CONNECTION, HERO_PRINTING_AT_SEND, HERO_PRINTING_OTHER, true, HERO_HTTP_STATUS_ERROR,
     HERO_REASON_NONE,
     "the connection to the scheduler failed while the document was sent (HTTP status {number}, an error of the "
     "connection)"},
    {HERO_PRINTING_WHY_SEND_UNAUTHORIZED, HERO_PRINTING_AT_SEND, HERO_PRINTING_DENIED, true,
     HERO_HTTP_STATUS_UNAUTHORIZED, HERO_REASON_NONE,
     "the scheduler asks credentials for the document, which this program did not give (HTTP status {number}, "
     "Unauthorized)"},
    {HERO_PRINTING_WHY_SEND_FORBIDDEN, HERO_PRINTING_AT_SEND, HERO_PRINTING_DENIED, true, HERO_HTTP_STATUS_FORBIDDEN,
     HERO_REASON_NONE, "the scheduler forbids this program to send the document (HTTP status {number}, Forbidden)"},
    {HERO_PRINTING_WHY_TOO_LARGE, HERO_PRINTING_AT_SEND, HERO_PRINTING_LIMIT, true, HERO_HTTP_STATUS_TOO_LARGE,
     HERO_REASON_NONE,
     "the document is larger than the scheduler takes, its `MaxRequestSize` (HTTP status {number}, Request Entity "
     "Too Large)"},
    {HERO_PRINTING_WHY_SEND_CANCELED, HERO_PRINTING_AT_SEND, HERO_PRINTING_DENIED, true,
     HERO_HTTP_STATUS_AUTHORIZATION_CANCELED, HERO_REASON_NONE,
     "the credentials the scheduler asked for the document were not given: their asking was cancelled (HTTP status "
     "{number})"},
    {HERO_PRINTING_WHY_SEND_PKI, HERO_PRINTING_AT_SEND, HERO_PRINTING_OTHER, true, HERO_HTTP_STATUS_PKI_ERROR,
     HERO_REASON_NONE,
     "a secure connection to the scheduler could not be agreed for the document (HTTP status {number})"},
    {HERO_PRINTING_WHY_SEND_REFUSED, HERO_PRINTING_AT_SEND, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused the document as it was sent (HTTP status {number})"},
    /* The document's end. */
    {HERO_PRINTING_WHY_FORMAT, HERO_PRINTING_AT_FINISH, HERO_PRINTING_UNSUPPORTED, true, HERO_IPP_FORMAT_UNSUPPORTED,
     HERO_REASON_NONE,
     "the printer, or the scheduler's filters for it, take no PDF (IPP status {number}, "
     "client-error-document-format-not-supported)"},
    {HERO_PRINTING_WHY_ENTITY, HERO_PRINTING_AT_FINISH, HERO_PRINTING_LIMIT, true, HERO_IPP_ENTITY_TOO_LARGE,
     HERO_REASON_NONE,
     "the document is larger than the scheduler takes, its `MaxRequestSize` (IPP status {number}, "
     "client-error-request-entity-too-large)"},
    {HERO_PRINTING_WHY_DOCUMENT_ERROR, HERO_PRINTING_AT_FINISH, HERO_PRINTING_INVALID, true, HERO_IPP_FORMAT_ERROR,
     HERO_REASON_NONE,
     "the scheduler or the printer found an error in the document's data: it is damaged, or no PDF they read (IPP "
     "status {number}, client-error-document-format-error)"},
    {HERO_PRINTING_WHY_PASSWORD, HERO_PRINTING_AT_FINISH, HERO_PRINTING_INVALID, true, HERO_IPP_DOCUMENT_PASSWORD,
     HERO_REASON_NONE,
     "the document is locked by a password, which the printer cannot open (IPP status {number}, "
     "client-error-document-password-error)"},
    {HERO_PRINTING_WHY_DOCUMENT_PERMISSION, HERO_PRINTING_AT_FINISH, HERO_PRINTING_INVALID, true,
     HERO_IPP_DOCUMENT_PERMISSION, HERO_REASON_NONE,
     "the document's own permissions forbid printing it (IPP status {number}, client-error-document-permission-error)"},
    {HERO_PRINTING_WHY_DOCUMENT_SECURITY, HERO_PRINTING_AT_FINISH, HERO_PRINTING_INVALID, true,
     HERO_IPP_DOCUMENT_SECURITY, HERO_REASON_NONE,
     "the document's security, its signature or its encryption, keeps the printer from printing it (IPP status "
     "{number}, client-error-document-security-error)"},
    {HERO_PRINTING_WHY_UNPRINTABLE, HERO_PRINTING_AT_FINISH, HERO_PRINTING_INVALID, true, HERO_IPP_DOCUMENT_UNPRINTABLE,
     HERO_REASON_NONE,
     "the printer cannot print the document as it is (IPP status {number}, client-error-document-unprintable-error)"},
    {HERO_PRINTING_WHY_TOO_MANY_DOCUMENTS, HERO_PRINTING_AT_FINISH, HERO_PRINTING_LIMIT, true,
     HERO_IPP_TOO_MANY_DOCUMENTS, HERO_REASON_NONE,
     "the scheduler holds as many documents as it allows (IPP status {number}, server-error-too-many-documents)"},
    {HERO_PRINTING_WHY_JOB_CANCELED, HERO_PRINTING_AT_FINISH, HERO_PRINTING_OTHER, true, HERO_IPP_JOB_CANCELED,
     HERO_REASON_NONE,
     "the job was cancelled by an operator or by the system while its document was sent (IPP status {number}, "
     "server-error-job-canceled)"},
    {HERO_PRINTING_WHY_MULTIPLE, HERO_PRINTING_AT_FINISH, HERO_PRINTING_OTHER, false, HERO_IPP_MULTIPLE_DOCUMENTS,
     HERO_REASON_NONE,
     "the printer takes one document a job, which is all this layer sends (IPP status {number}, "
     "server-error-multiple-document-jobs-not-supported)"},
    {HERO_PRINTING_WHY_FINISH_REFUSED, HERO_PRINTING_AT_FINISH, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused the document once it was sent (IPP status {number})"},
    /* A job's state read. */
    {HERO_PRINTING_WHY_JOB_GONE, HERO_PRINTING_AT_JOB, HERO_PRINTING_NOT_FOUND, true, HERO_IPP_NOT_FOUND,
     HERO_IPP_GONE,
     "the scheduler holds no job of that number: it never had one, or it forgot it after it ended (IPP status "
     "{number}, client-error-not-found or client-error-gone)"},
    {HERO_PRINTING_WHY_JOB_REFUSED, HERO_PRINTING_AT_JOB, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused to tell the job's state (IPP status {number})"},
    /* A printer's jobs listed. */
    {HERO_PRINTING_WHY_JOBS_REFUSED, HERO_PRINTING_AT_JOBS, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused to list the printer's jobs (IPP status {number})"},
    /* A job cancelled: one that ended meanwhile answers 0 (`hero_printing_cancel`). */
    {HERO_PRINTING_WHY_NOT_POSSIBLE, HERO_PRINTING_AT_CANCEL, HERO_PRINTING_OTHER, true, HERO_IPP_NOT_POSSIBLE,
     HERO_REASON_NONE,
     "the scheduler cannot cancel the job in the state it is in now (IPP status {number}, client-error-not-possible)"},
    {HERO_PRINTING_WHY_CANCEL_REFUSED, HERO_PRINTING_AT_CANCEL, HERO_PRINTING_OTHER, true, HERO_REASON_ANY,
     HERO_REASON_NONE, "the scheduler refused to cancel the job (IPP status {number})"},
};

#define HERO_PRINTING_REASONS (sizeof hero_printing_reasons / sizeof hero_printing_reasons[0])

/* The failure of the reason `why`, the system's number `os`, the system's
 * own words `own` (`hero_printing_fail_reason`). Answers -1. */
static int64_t hero_printing_fail_why(int64_t why, int64_t os, const char *own) {
    return hero_printing_fail_reason(hero_printing_reasons, HERO_PRINTING_REASONS, why, os, own);
}

/* The failure the system's number `number` is at `stage`. Answers -1. */
static int64_t hero_printing_failed_at(int64_t stage, int64_t number, const char *own) {
    return hero_printing_fail_why(hero_reason_of(hero_printing_reasons, HERO_PRINTING_REASONS, stage, number), number, own);
}


/* Found once inside `pthread_once` and only read after it, as
 * `hero_keyring.c`'s libsecret functions are: the functions are the
 * process's, the same on every thread, and libcups keeps its connection to
 * the scheduler and its last error per thread. */
static hero_printing_cups hero_printing_functions;
static bool hero_printing_found;
static pthread_once_t hero_printing_once = PTHREAD_ONCE_INIT;
/* Why the library is not here, written inside `pthread_once` and only read
 * after it: its reason, `HERO_PRINTING_WHY_LIBRARY_ABSENT` or `_OLD`, and
 * `dlerror`'s words for it, which name the file or the function. */
static int64_t hero_printing_missing;
static char hero_printing_missing_words[256];

static void hero_printing_note_missing(int64_t why) {
    const char *said = dlerror();

    hero_printing_missing = why;
    (void)snprintf(hero_printing_missing_words, sizeof hero_printing_missing_words, "%s", said != NULL ? said : "");
}

static bool hero_printing_find(void *library, const char *name, void *slot, size_t slot_size) {
    void *found = dlsym(library, name);

    if (found == NULL || slot_size != sizeof found) {
        hero_printing_note_missing(HERO_PRINTING_WHY_LIBRARY_OLD);
        return false;
    }
    memcpy(slot, &found, sizeof found);
    return true;
}

/* One entry of `HERO_CUPS_FUNCTIONS` found, by the name the list gives it. */
#define HERO_PRINTING_FIND(slot, function, returns, parameters) ok = ok && hero_printing_find(library, #function, &hero_printing_functions.slot, sizeof hero_printing_functions.slot);

static void hero_printing_load(void) {
    bool ok = true;
#if defined(__APPLE__)
    void *library = dlopen("/usr/lib/libcups.2.dylib", RTLD_NOW | RTLD_LOCAL);
#else
    void *library = dlopen("libcups.so.2", RTLD_NOW | RTLD_LOCAL);
#endif

    if (library == NULL) {
        hero_printing_note_missing(HERO_PRINTING_WHY_LIBRARY_ABSENT);
        return;
    }
    HERO_CUPS_FUNCTIONS(HERO_PRINTING_FIND)
    hero_printing_found = ok;
}

/* Whether libcups is here, recording its reason where it is not. */
static bool hero_printing_ready(void) {
    (void)pthread_once(&hero_printing_once, hero_printing_load);
    if (!hero_printing_found) {
        hero_printing_fail_why(hero_printing_missing != 0 ? hero_printing_missing : HERO_PRINTING_WHY_LIBRARY_ABSENT, 0, hero_printing_missing_words);
        return false;
    }
    return true;
}

/* Records CUPS's last failure on this thread, met at `stage`: its status
 * classed by the table, CUPS's own words kept for a stage's last row. */
static int64_t hero_printing_cups_failed(int64_t stage) {
    const hero_printing_cups *f = &hero_printing_functions;
    int status = f->last_error();

    return hero_printing_failed_at(stage, status, f->last_error_string());
}

static void hero_printing_pause(int64_t ms) {
    struct timespec span = {(time_t)(ms / 1000), (long)(ms % 1000) * 1000000L};

    while (nanosleep(&span, &span) != 0) {
    }
}

static int64_t hero_printing_clock(void) {
    struct timespec now;

    (void)clock_gettime(CLOCK_MONOTONIC, &now);
    return (int64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

/* The destinations, read once per call; the queue named `printer` in them,
 * where `printer` is not NULL. False with the failure recorded. */
static bool hero_printing_dests(const char *printer, int *count, hero_cups_dest **dests, hero_cups_dest **found) {
    const hero_printing_cups *f = &hero_printing_functions;

    *dests = NULL;
    *count = f->get_dests2(NULL, dests);
    if (*count == 0) {
        int status = f->last_error();

        /* No queue at all is an empty list, which CUPS tells as not found. */
        if (status > HERO_IPP_OK_MOST && status != HERO_IPP_NOT_FOUND) {
            hero_printing_cups_failed(HERO_PRINTING_AT_LIST);
            return false;
        }
    }
    if (printer != NULL) {
        *found = f->get_dest(printer, NULL, *count, *dests);
        if (*found == NULL) {
            f->free_dests(*count, *dests);
            hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "no printer named \"%s\"", printer);
            return false;
        }
    }
    return true;
}

int64_t hero_printing_printers(void *buffer, uint64_t count) {
    const hero_printing_cups *f;
    hero_printing_list list = {0};
    hero_cups_dest *dests = NULL;
    int n = 0;

    hero_printing_clear();
    if (!hero_printing_room(buffer, count) || !hero_printing_ready() || !hero_printing_dests(NULL, &n, &dests, NULL)) {
        return -1;
    }
    f = &hero_printing_functions;
    for (int i = 0; i < n; i++) {
        const hero_cups_dest *d = &dests[i];
        const char *info = f->get_option("printer-info", d->num_options, d->options);
        const char *state = f->get_option("printer-state", d->num_options, d->options);
        const char *reasons = f->get_option("printer-state-reasons", d->num_options, d->options);
        const char *accepting = f->get_option("printer-is-accepting-jobs", d->num_options, d->options);
        bool is_default = d->is_default != 0;

        /* An instance is a queue's saved options under another name, not a
         * printer: it is left out, and a default instance makes its queue
         * the default. */
        if (d->instance != NULL) {
            continue;
        }
        for (int k = 0; k < n && !is_default; k++) {
            is_default = dests[k].is_default != 0 && dests[k].instance != NULL && strcmp(dests[k].name, d->name) == 0;
        }
        hero_printing_add(&list, d->name);
        hero_printing_add(&list, info != NULL && info[0] != '\0' ? info : d->name);
        hero_printing_add(&list, f->get_option("printer-location", d->num_options, d->options));
        hero_printing_add(&list, f->get_option("printer-make-and-model", d->num_options, d->options));
        hero_printing_add(&list, state != NULL && strcmp(state, "5") == 0 ? "stopped" : state != NULL && strcmp(state, "4") == 0 ? "processing" : "idle");
        hero_printing_add(&list, reasons != NULL && strcmp(reasons, "none") != 0 ? reasons : "");
        hero_printing_add(&list, f->get_option("printer-state-message", d->num_options, d->options));
        hero_printing_add(&list, accepting != NULL && strcmp(accepting, "false") == 0 ? "0" : "1");
        hero_printing_add(&list, is_default ? "1" : "0");
    }
    f->free_dests(n, dests);
    return hero_printing_hand(&list, buffer, count);
}

/* The words a person reads for a paper: CUPS's localisation where the
 * printer gives one, else the paper's short name in PWG's table (`A4`,
 * `Letter`), else its PWG name. */
static const char *hero_printing_label(hero_cups_dest *dest, void *info, hero_cups_size *size) {
    const hero_printing_cups *f = &hero_printing_functions;
    const char *localized = f->localize_media(NULL, dest, info, HERO_CUPS_MEDIA_FLAGS_DEFAULT, size);
    const hero_pwg_media *known;

    if (localized != NULL && localized[0] != '\0') {
        return localized;
    }
    known = f->pwg_media(size->media);
    return known != NULL && known->ppd != NULL ? known->ppd : size->media;
}

/* CUPS keys a paper it lists with zero margins `<PWG name>_borderless`, its
 * own suffix and no PWG name, and lists a size twice where the printer
 * prints it with margins and without (measured 2026-11-23: a PPD queue of
 * Debian's cups-pdf named every paper so, A4 among them; an AirPrint queue
 * on macOS named `oe_photo-l_3.5x5in` and `oe_photo-l_3.5x5in_borderless`).
 * A paper's name here is the PWG name, which a job's `media` takes and CUPS
 * maps to the queue's own size. */
static const char hero_printing_borderless[] = "_borderless";

/* `key`, a paper's name of at most 127 bytes, made its PWG name where it
 * stands, its `_borderless` suffix cut; true where it had one. */
static bool hero_printing_pwg_name(char *key) {
    size_t length = strnlen(key, 127);
    size_t suffix = sizeof hero_printing_borderless - 1;
    bool borderless = length > suffix && memcmp(key + length - suffix, hero_printing_borderless, suffix) == 0;

    key[borderless ? length - suffix : length] = '\0';
    return borderless;
}

/* The papers of `dest`, each once by its PWG name: where a size is listed
 * with margins and without, the one with margins, which a job gets where it
 * asks no borderless printing. Answers how many `kept` holds, or -1 with the
 * failure recorded; `kept` is the caller's to give back. */
static int hero_printing_papers_of(hero_cups_dest *dest, void *info, hero_cups_size **kept) {
    const hero_printing_cups *f = &hero_printing_functions;
    int listed = f->media_count(NULL, dest, info, HERO_CUPS_MEDIA_FLAGS_DEFAULT);
    hero_cups_size *all;
    bool *edgeless;
    int count = 0;

    *kept = NULL;
    if (listed <= 0) {
        return 0;
    }
    all = hero_layer_alloc((size_t)listed * sizeof *all);
    edgeless = hero_layer_alloc((size_t)listed * sizeof *edgeless);
    if (all == NULL || edgeless == NULL) {
        hero_layer_free(all);
        hero_layer_free(edgeless);
        hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for the printer's papers");
        return -1;
    }
    for (int i = 0; i < listed; i++) {
        if (f->media_by_index(NULL, dest, info, i, HERO_CUPS_MEDIA_FLAGS_DEFAULT, &all[count]) != 0) {
            all[count].media[sizeof all[count].media - 1] = '\0';
            count++;
        }
    }
    for (int i = 0; i < count; i++) {
        edgeless[i] = hero_printing_pwg_name(all[i].media);
    }
    /* Each name once: the first entry with margins, else the first
     * without. */
    {
        int out = 0;

        for (int i = 0; i < count; i++) {
            bool keep = true;

            for (int j = 0; j < count && keep; j++) {
                if (j != i && strcmp(all[j].media, all[i].media) == 0) {
                    keep = edgeless[j] && !edgeless[i] ? true : edgeless[i] && !edgeless[j] ? false : j > i;
                }
            }
            if (keep) {
                all[out++] = all[i];
            }
        }
        count = out;
    }
    hero_layer_free(edgeless);
    *kept = all;
    return count;
}

int64_t hero_printing_media(const char *printer, void *buffer, uint64_t count) {
    const hero_printing_cups *f;
    hero_printing_list list = {0};
    hero_cups_dest *dests = NULL, *dest = NULL;
    hero_cups_size fallback;
    hero_cups_size *papers = NULL;
    void *info;
    int n = 0, kept;
    bool has_default;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count) || !hero_printing_ready() || !hero_printing_dests(printer, &n, &dests, &dest)) {
        return -1;
    }
    f = &hero_printing_functions;
    info = f->copy_dest_info(NULL, dest);
    if (info == NULL) {
        int64_t failed = hero_printing_cups_failed(HERO_PRINTING_AT_PRINTER);

        f->free_dests(n, dests);
        return failed;
    }
    has_default = f->media_default(NULL, dest, info, HERO_CUPS_MEDIA_FLAGS_DEFAULT, &fallback) != 0;
    if (has_default) {
        fallback.media[sizeof fallback.media - 1] = '\0';
        (void)hero_printing_pwg_name(fallback.media);
    }
    kept = hero_printing_papers_of(dest, info, &papers);
    for (int i = 0; i < kept; i++) {
        hero_cups_size *size = &papers[i];

        hero_printing_add(&list, size->media);
        hero_printing_add(&list, hero_printing_label(dest, info, size));
        hero_printing_add_number(&list, size->width);
        hero_printing_add_number(&list, size->length);
        hero_printing_add_number(&list, size->left);
        hero_printing_add_number(&list, size->right);
        hero_printing_add_number(&list, size->top);
        hero_printing_add_number(&list, size->bottom);
        hero_printing_add(&list, has_default && strcmp(size->media, fallback.media) == 0 ? "1" : "0");
    }
    hero_layer_free(papers);
    f->free_dest_info(info);
    f->free_dests(n, dests);
    if (kept < 0) {
        hero_layer_free(list.bytes);
        return -1;
    }
    return hero_printing_hand(&list, buffer, count);
}

int64_t hero_printing_capabilities(const char *printer, void *buffer, uint64_t count) {
    const hero_printing_cups *f;
    hero_printing_list list = {0};
    hero_cups_dest *dests = NULL, *dest = NULL;
    void *info, *copies;
    int n = 0, upper = 1;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count) || !hero_printing_ready() || !hero_printing_dests(printer, &n, &dests, &dest)) {
        return -1;
    }
    f = &hero_printing_functions;
    info = f->copy_dest_info(NULL, dest);
    if (info == NULL) {
        int64_t failed = hero_printing_cups_failed(HERO_PRINTING_AT_PRINTER);

        f->free_dests(n, dests);
        return failed;
    }
    /* `copies-supported` is a range (RFC 8011, 5.4.20); a printer that
     * names none makes one copy at a time. */
    copies = f->find_supported(NULL, dest, info, "copies");
    if (copies != NULL) {
        (void)f->ipp_get_range(copies, 0, &upper);
    }
    hero_printing_add(&list, f->check_supported(NULL, dest, info, "sides", "two-sided-long-edge") != 0 ? "1" : "0");
    hero_printing_add(&list, f->check_supported(NULL, dest, info, "print-color-mode", "color") != 0 ? "1" : "0");
    hero_printing_add_number(&list, upper < 1 ? 1 : upper > HERO_PRINTING_COPIES_MOST ? HERO_PRINTING_COPIES_MOST : upper);
    f->free_dest_info(info);
    f->free_dests(n, dests);
    return hero_printing_hand(&list, buffer, count);
}

/* Whether the printer takes `value` for `option`, recording `UNSUPPORTED`
 * where it does not say so: `cupsCheckDestSupported` answers 0 both where the
 * printer names other values and where it names none for the option (CUPS's
 * programming manual: "1 if supported, 0 otherwise"), so the words claim no
 * more than that (lane b41-errno-sys, which found a printer that tells
 * nothing of `sides` told it prints on one side only). */
static bool hero_printing_takes(hero_cups_dest *dest, void *info, const char *option, const char *value, const char *words) {
    if (hero_printing_functions.check_supported(NULL, dest, info, option, value) == 0) {
        hero_printing_fail(HERO_PRINTING_UNSUPPORTED, 0, "the printer does not say it %s (%s %s is not among the values it tells for %s)", words, option, value, option);
        return false;
    }
    return true;
}

int64_t hero_printing_submit(const char *printer, const char *title, const void *pdf, uint64_t size, int64_t copies, const char *media, int64_t orientation, int64_t sides, int64_t color, int64_t collate, const int64_t *ranges, uint64_t range_count) {
    static const char *const side_words[] = {"", "one-sided", "two-sided-long-edge", "two-sided-short-edge"};
    const hero_printing_cups *f;
    hero_cups_dest *dests = NULL, *dest = NULL;
    hero_cups_option *options = NULL;
    void *info = NULL;
    char number[32];
    char pages[HERO_PRINTING_RANGES_MOST * 24];
    size_t pages_used = 0;
    int n = 0, count = 0, job = 0;
    int64_t answer = -1;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_name("job's title", title, true) || !hero_printing_name("paper's name", media, true) ||
        !hero_printing_settings(pdf, size, copies, orientation, sides, color, collate, ranges, range_count) || !hero_printing_ready() || !hero_printing_dests(printer, &n, &dests, &dest)) {
        return -1;
    }
    f = &hero_printing_functions;
    info = f->copy_dest_info(NULL, dest);
    if (info == NULL) {
        hero_printing_cups_failed(HERO_PRINTING_AT_PRINTER);
        goto out;
    }
    if (media[0] != '\0') {
        hero_cups_size *papers = NULL;
        int kept = hero_printing_papers_of(dest, info, &papers);
        bool found = false;

        for (int i = 0; i < kept && !found; i++) {
            found = strcmp(papers[i].media, media) == 0;
        }
        hero_layer_free(papers);
        if (kept < 0) {
            goto out;
        }
        /* `cupsGetDestMediaCount` answers no paper both where the printer
         * names none and where its papers could not be read (lane
         * b41-errno-sys, which found either told as a paper of that name
         * missing). */
        if (kept == 0) {
            hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "printer \"%s\" lists no paper at all, \"%s\" among them: CUPS tells no paper both where a printer names none and where its papers could not be read", printer, media);
            goto out;
        }
        if (!found) {
            hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "printer \"%s\" takes no paper named \"%s\"", printer, media);
            goto out;
        }
    }
    snprintf(number, sizeof number, "%lld", (long long)copies);
    if ((copies > 1 && !hero_printing_takes(dest, info, "copies", number, "makes that many copies")) ||
        (sides != HERO_PRINTING_ONE_SIDED && !hero_printing_takes(dest, info, "sides", side_words[sides], "prints on both sides")) ||
        (color != HERO_PRINTING_COLOR_DEFAULT && !hero_printing_takes(dest, info, "print-color-mode", color == HERO_PRINTING_COLOR ? "color" : "monochrome", color == HERO_PRINTING_COLOR ? "prints in colour" : "prints in grey alone"))) {
        goto out;
    }
    count = f->add_option("copies", number, count, &options);
    if (media[0] != '\0') {
        count = f->add_option("media", media, count, &options);
    }
    snprintf(number, sizeof number, "%lld", (long long)orientation);
    count = f->add_option("orientation-requested", number, count, &options);
    count = f->add_option("sides", side_words[sides], count, &options);
    if (color != HERO_PRINTING_COLOR_DEFAULT) {
        count = f->add_option("print-color-mode", color == HERO_PRINTING_COLOR ? "color" : "monochrome", count, &options);
    }
    count = f->add_option("multiple-document-handling", collate == 1 ? "separate-documents-collated-copies" : "separate-documents-uncollated-copies", count, &options);
    for (uint64_t i = 0; i < range_count; i += 2) {
        int written = snprintf(pages + pages_used, sizeof pages - pages_used, "%s%lld-%lld", i == 0 ? "" : ",", (long long)ranges[i], (long long)ranges[i + 1]);

        pages_used += written > 0 ? (size_t)written : 0;
    }
    if (range_count > 0) {
        count = f->add_option("page-ranges", pages, count, &options);
    }
    job = f->create_job(NULL, printer, title[0] == '\0' ? "Untitled" : title, count, options);
    if (job <= 0) {
        hero_printing_cups_failed(HERO_PRINTING_AT_CREATE);
        goto out;
    }
    /* The two calls that send the document answer HTTP's status, which is
     * the number their failure is told by. */
    {
        int http = f->start_document(NULL, printer, job, title[0] == '\0' ? "Untitled" : title, "application/pdf", 1);

        if (http != HERO_HTTP_STATUS_CONTINUE) {
            hero_printing_failed_at(HERO_PRINTING_AT_SEND, http, f->last_error_string());
            goto cancel;
        }
    }
    for (uint64_t sent = 0; sent < size;) {
        size_t piece = size - sent < 65536 ? (size_t)(size - sent) : 65536;
        int http = f->write_request_data(NULL, (const char *)pdf + sent, piece);

        if (http != HERO_HTTP_STATUS_CONTINUE) {
            hero_printing_failed_at(HERO_PRINTING_AT_SEND, http, f->last_error_string());
            (void)f->finish_document(NULL, printer);
            goto cancel;
        }
        sent += piece;
    }
    if (f->finish_document(NULL, printer) > HERO_IPP_OK_MOST) {
        hero_printing_cups_failed(HERO_PRINTING_AT_FINISH);
        goto cancel;
    }
    answer = job;
    goto out;
cancel:
    /* No job stands after a failure: one the scheduler had begun is
     * cancelled and purged, the failure's words kept. */
    {
        hero_printing_failure kept;

        hero_printing_keep_failure(&kept);
        (void)f->cancel_job2(NULL, printer, job, 1);
        hero_printing_give_failure(&kept);
    }
out:
    if (options != NULL) {
        f->free_options(count, options);
    }
    if (info != NULL) {
        f->free_dest_info(info);
    }
    f->free_dests(n, dests);
    return answer;
}

/* Joins the keywords of `attribute` with commas, `none` left out. */
static void hero_printing_add_keywords(hero_printing_list *list, void *attribute) {
    const hero_printing_cups *f = &hero_printing_functions;
    char joined[1024] = "";
    size_t used = 0;
    int count = attribute == NULL ? 0 : f->ipp_get_count(attribute);

    for (int i = 0; i < count; i++) {
        const char *word = f->ipp_get_string(attribute, i, NULL);

        if (word != NULL && strcmp(word, "none") != 0 && used + strlen(word) + 2 < sizeof joined) {
            int written = snprintf(joined + used, sizeof joined - used, "%s%s", used == 0 ? "" : ",", word);

            used += written > 0 ? (size_t)written : 0;
        }
    }
    hero_printing_add(list, joined);
}

/* An ASCII letter in lower case; every other byte as it is. */
static int hero_printing_lower(int byte) {
    return byte >= 'A' && byte <= 'Z' ? byte - 'A' + 'a' : byte;
}

/* Whether the last part of `uri`, its `%XX` escapes read, is `name`, ASCII's
 * letters of either case one: CUPS's printer names are not case-sensitive
 * (lpadmin(8), 26 April 2019: "printer and class names are not
 * case-sensitive"; `cupsGetDest` found `hp_smart_tank_5100_series__f0e646_`
 * for this Mac's `HP_Smart_Tank_5100_series__F0E646_`, measured 2026-12-04),
 * so a job asked with its printer's name in another case is that printer's
 * (lane b41-errno-sys, which found it told no job). */
static bool hero_printing_uri_names(const char *uri, const char *name) {
    const char *last = (strrchr)(uri, '/');
    size_t k = 0;

    if (last == NULL) {
        return false;
    }
    for (const char *c = last + 1; *c != '\0'; c++, k++) {
        int byte = (unsigned char)*c;

        if (*c == '%' && c[1] != '\0' && c[2] != '\0') {
            char hex[3] = {c[1], c[2], '\0'};
            char *end = NULL;
            long value = strtol(hex, &end, 16);

            if (end != hex + 2) {
                return false;
            }
            byte = (int)value;
            c += 2;
        }
        if (name[k] == '\0' || hero_printing_lower((unsigned char)name[k]) != hero_printing_lower(byte)) {
            return false;
        }
    }
    return name[k] == '\0';
}

static int64_t hero_printing_job_state(const char *printer, int64_t job, int *state, hero_printing_list *fields) {
    const hero_printing_cups *f;
    char uri[64];
    void *request, *answer, *attribute;
    const char *where;
    int status;

    if (!hero_printing_ready()) {
        return -1;
    }
    if (job < 1 || job > INT32_MAX) {
        return hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "no job %lld stands on printer \"%s\"", (long long)job, printer);
    }
    f = &hero_printing_functions;
    snprintf(uri, sizeof uri, "ipp://localhost/jobs/%lld", (long long)job);
    request = f->ipp_new_request(HERO_IPP_OP_GET_JOB_ATTRIBUTES);
    if (request == NULL) {
        return hero_printing_fail(HERO_PRINTING_LIMIT, 0, "the system has no memory for the request");
    }
    (void)f->ipp_add_string(request, HERO_IPP_TAG_OPERATION, HERO_IPP_TAG_URI, "job-uri", NULL, uri);
    (void)f->ipp_add_string(request, HERO_IPP_TAG_OPERATION, HERO_IPP_TAG_NAME, "requesting-user-name", NULL, f->user());
    answer = f->do_request(NULL, request, "/");
    status = f->last_error();
    if (answer == NULL || status > HERO_IPP_OK_MOST) {
        if (answer != NULL) {
            f->ipp_delete(answer);
        }
        return hero_printing_failed_at(HERO_PRINTING_AT_JOB, status, f->last_error_string());
    }
    /* The job is the printer's where its printer's URI's last part, its
     * escapes read, is the printer's own name. */
    attribute = f->ipp_find_attribute(answer, "job-printer-uri", HERO_IPP_TAG_URI);
    where = attribute == NULL ? NULL : f->ipp_get_string(attribute, 0, NULL);
    if (where == NULL || !hero_printing_uri_names(where, printer)) {
        f->ipp_delete(answer);
        return hero_printing_fail(HERO_PRINTING_NOT_FOUND, 0, "no job %lld stands on printer \"%s\"", (long long)job, printer);
    }
    attribute = f->ipp_find_attribute(answer, "job-state", HERO_IPP_TAG_ENUM);
    *state = attribute == NULL ? HERO_IPP_JSTATE_PENDING : f->ipp_get_integer(attribute, 0);
    if (fields != NULL) {
        hero_printing_add(fields, hero_printing_job_word(*state));
        hero_printing_add_keywords(fields, f->ipp_find_attribute(answer, "job-state-reasons", HERO_IPP_TAG_KEYWORD));
        attribute = f->ipp_find_attribute(answer, "job-state-message", HERO_IPP_TAG_TEXT);
        hero_printing_add(fields, attribute == NULL ? "" : f->ipp_get_string(attribute, 0, NULL));
        attribute = f->ipp_find_attribute(answer, "job-impressions-completed", HERO_IPP_TAG_INTEGER);
        hero_printing_add_number(fields, attribute == NULL ? 0 : f->ipp_get_integer(attribute, 0));
    }
    f->ipp_delete(answer);
    return 0;
}

int64_t hero_printing_jobs(const char *printer, void *buffer, uint64_t count) {
    const hero_printing_cups *f;
    hero_printing_list list = {0};
    hero_cups_dest *dests = NULL, *dest = NULL;
    hero_cups_job *jobs = NULL;
    int n = 0, found;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || !hero_printing_room(buffer, count) || !hero_printing_ready() || !hero_printing_dests(printer, &n, &dests, &dest)) {
        return -1;
    }
    f = &hero_printing_functions;
    f->free_dests(n, dests);
    found = f->get_jobs2(NULL, &jobs, printer, 0, HERO_CUPS_WHICHJOBS_ACTIVE);
    if (found < 0 || (found == 0 && f->last_error() > HERO_IPP_OK_MOST && f->last_error() != HERO_IPP_NOT_FOUND)) {
        return hero_printing_cups_failed(HERO_PRINTING_AT_JOBS);
    }
    /* Oldest first: CUPS numbers its jobs in the order they came. The
     * entries are sorted where they stand, `cupsFreeJobs` freeing each by
     * its own pointers whatever its place. */
    for (int i = 1; i < found; i++) {
        hero_cups_job moving = jobs[i];
        int k = i;

        for (; k > 0 && jobs[k - 1].id > moving.id; k--) {
            jobs[k] = jobs[k - 1];
        }
        jobs[k] = moving;
    }
    for (int i = 0; i < found; i++) {
        if (!hero_printing_ended(jobs[i].state)) {
            hero_printing_add_number(&list, jobs[i].id);
        }
    }
    f->free_jobs(found, jobs);
    return hero_printing_hand(&list, buffer, count);
}

int64_t hero_printing_cancel(const char *printer, int64_t job) {
    int state = 0;
    int status;

    hero_printing_clear();
    if (!hero_printing_name("printer's name", printer, false) || hero_printing_job_state(printer, job, &state, NULL) < 0) {
        return -1;
    }
    if (hero_printing_ended(state)) {
        return 0;
    }
    status = hero_printing_functions.cancel_job2(NULL, printer, (int)job, 0);
    if (status > HERO_IPP_OK_MOST) {
        char words[HERO_PRINTING_WORDS_MOST];
        const char *said = hero_printing_functions.last_error_string();

        snprintf(words, sizeof words, "%s", said != NULL ? said : "");
        /* A job that ended between the two calls is told as it ended. */
        if (hero_printing_job_state(printer, job, &state, NULL) == 0 && hero_printing_ended(state)) {
            hero_printing_clear();
            return 0;
        }
        return hero_printing_failed_at(HERO_PRINTING_AT_CANCEL, status, words);
    }
    return 0;
}

#endif

/* ==========================================================================
 * WHY A CALL FAILED, asked of the arm's table (`hero_printing.h`).
 * ========================================================================== */

int64_t hero_printing_last_why(void) {
    return hero_printing_why;
}

int64_t hero_printing_whys(void) {
    return (int64_t)HERO_PRINTING_REASONS;
}

int64_t hero_printing_why_at(int64_t row) {
    return row >= 0 && (uint64_t)row < HERO_PRINTING_REASONS ? hero_printing_reasons[row].why : 0;
}

int64_t hero_printing_why_of(int64_t stage, int64_t number) {
    return hero_reason_of(hero_printing_reasons, HERO_PRINTING_REASONS, stage, number);
}

int64_t hero_printing_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises) {
    return hero_reason_kind(hero_reason_row(hero_printing_reasons, HERO_PRINTING_REASONS, why), stage, number, arises);
}

int64_t hero_printing_why_words(int64_t why, int64_t number, void *buffer, uint64_t count) {
    return hero_reason_words(hero_reason_row(hero_printing_reasons, HERO_PRINTING_REASONS, why), number, buffer, count);
}
