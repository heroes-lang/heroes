/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_printing_cups.h — what `hero_printing.c`'s POSIX arm knows
 * of CUPS: its copies of CUPS's records, the numbers of IPP's and CUPS's it
 * passes or compares, and the functions of libcups it finds with `dlsym`, one
 * list read by the member, which loads them, and by the check that holds them
 * to CUPS's own header (panel 266's R1, defect 2865).
 *
 * A HEADER OF THE MEMBERS ALONE: no Heroes group names it, and no header a
 * group names includes it.
 *
 * WHY THE MEMBER READS NO `cups.h`. The member opens `libcups.so.2`
 * (`/usr/lib/libcups.2.dylib` on macOS) at its first call, so the ABI it
 * binds is that library's, fixed by its name: CUPS cannot change a record or
 * a function's type under it without breaking every program already linked
 * to it. The header a program is built beside says nothing of the library
 * the program will open where it runs, and until panel 266 the member held
 * its copies to whatever `<cups/cups.h>` the building machine had, so a
 * foreign or broken one, a `/usr/local/include` leftover, stopped every
 * program whose groups say `layer` (defect 2865), and none of the 34
 * functions below was held to anything. So the copies are held where the
 * project judges its own code: `tests/runtime/hero_printing_cups.c`, which
 * the net's `runtime` suite compiles on every Darwin and Linux leg against
 * CUPS's header, red where the header is missing, never skipped.
 *
 * HOW THE TWO READERS SPELL ONE LIST. Each entry of `HERO_CUPS_FUNCTIONS` is
 * `X(slot, function, returns, parameters)`, its types written through the
 * nine `HERO_CUPS_*` type names below, which the includer defines before it
 * includes this file: the member as the pointers it never reads through
 * (`void`) and IPP's enumerations as `int`; the check as CUPS's own types,
 * where clang then holds every slot to `__typeof__(&function)`. The table
 * `hero_printing_cups`, the member's loader and the check are all written
 * from the list, so none can name a function another does not.
 */
#ifndef HERO_PRINTING_CUPS_H
#define HERO_PRINTING_CUPS_H

#include <stddef.h>
#include <time.h>

/* CUPS's structures, as its header lays them out since CUPS 1.6, the oldest
 * a supported system ships. */
typedef struct {
    char *name;
    char *value;
} hero_cups_option;

typedef struct {
    char *name;
    char *instance;
    int is_default;
    int num_options;
    hero_cups_option *options;
} hero_cups_dest;

typedef struct {
    char media[128];
    int width;
    int length;
    int bottom;
    int left;
    int right;
    int top;
} hero_cups_size;

typedef struct {
    const char *pwg;
    const char *legacy;
    const char *ppd;
    int width;
    int length;
} hero_pwg_media;

typedef struct {
    int id;
    char *dest;
    char *title;
    char *user;
    char *format;
    int state;
    int size;
    int priority;
    time_t completed_time;
    time_t creation_time;
    time_t processing_time;
} hero_cups_job;

/* IPP's and CUPS's numbers the member passes to libcups or compares its
 * answers with (RFC 8011; CUPS's header), each held to CUPS's name for it by
 * the check. `HERO_IPP_OK_MOST` is the last of RFC 8011's successful codes,
 * a bound CUPS names nothing for. */
#define HERO_IPP_OP_GET_JOB_ATTRIBUTES 0x0009
#define HERO_IPP_TAG_OPERATION 0x01
#define HERO_IPP_TAG_INTEGER 0x21
#define HERO_IPP_TAG_ENUM 0x23
#define HERO_IPP_TAG_TEXT 0x41
#define HERO_IPP_TAG_NAME 0x42
#define HERO_IPP_TAG_KEYWORD 0x44
#define HERO_IPP_TAG_URI 0x45
#define HERO_IPP_JSTATE_PENDING 3
#define HERO_HTTP_STATUS_CONTINUE 100
#define HERO_CUPS_WHICHJOBS_ACTIVE 0
#define HERO_CUPS_MEDIA_FLAGS_DEFAULT 0
#define HERO_IPP_OK_MOST 0x00FF
#define HERO_IPP_FORBIDDEN 0x0401
#define HERO_IPP_NOT_AUTHENTICATED 0x0402
#define HERO_IPP_NOT_AUTHORIZED 0x0403
#define HERO_IPP_NOT_FOUND 0x0406
#define HERO_IPP_GONE 0x0407
#define HERO_IPP_FORMAT_UNSUPPORTED 0x040A
#define HERO_IPP_VALUES_UNSUPPORTED 0x040B
#define HERO_IPP_OPERATION_UNSUPPORTED 0x0501
#define HERO_IPP_SERVICE_UNAVAILABLE 0x0502
#define HERO_IPP_TOO_MANY_JOBS 0x050B
#define HERO_IPP_TOO_MANY_DOCUMENTS 0x050C
#define HERO_IPP_AUTHENTICATION_CANCELED 0x1000
/* The statuses the member's table of reasons names (lane b41-errno-sys,
 * 2026-12-04, `hero_printing_reasons`), RFC 8011's Appendix B and CUPS's
 * additions, and the HTTP statuses the calls that send a document answer.
 * Held to CUPS's names on this Mac's SDK (CUPS 2.3.4) by
 * `logs/b41/errno-sys/printing/probe/names.c` on that day; the project's
 * check (`tests/runtime/hero_printing_cups.c`) holds the ones above. */
#define HERO_IPP_BAD_REQUEST 0x0400
#define HERO_IPP_NOT_POSSIBLE 0x0404
#define HERO_IPP_TIMEOUT 0x0405
#define HERO_IPP_ENTITY_TOO_LARGE 0x0408
#define HERO_IPP_VALUE_TOO_LONG 0x0409
#define HERO_IPP_URI_SCHEME 0x040C
#define HERO_IPP_CHARSET 0x040D
#define HERO_IPP_CONFLICTING 0x040E
#define HERO_IPP_COMPRESSION_UNSUPPORTED 0x040F
#define HERO_IPP_COMPRESSION_ERROR 0x0410
#define HERO_IPP_FORMAT_ERROR 0x0411
#define HERO_IPP_DOCUMENT_ACCESS 0x0412
#define HERO_IPP_DOCUMENT_PASSWORD 0x0418
#define HERO_IPP_DOCUMENT_PERMISSION 0x0419
#define HERO_IPP_DOCUMENT_SECURITY 0x041A
#define HERO_IPP_DOCUMENT_UNPRINTABLE 0x041B
#define HERO_IPP_ACCOUNT_INFO 0x041C
#define HERO_IPP_ACCOUNT_CLOSED 0x041D
#define HERO_IPP_ACCOUNT_LIMIT 0x041E
#define HERO_IPP_ACCOUNT_AUTHORIZATION 0x041F
#define HERO_CUPS_ACCOUNT_INFO 0x049C
#define HERO_CUPS_ACCOUNT_CLOSED 0x049D
#define HERO_CUPS_ACCOUNT_LIMIT 0x049E
#define HERO_CUPS_ACCOUNT_AUTHORIZATION 0x049F
#define HERO_IPP_INTERNAL 0x0500
#define HERO_IPP_VERSION_UNSUPPORTED 0x0503
#define HERO_IPP_DEVICE 0x0504
#define HERO_IPP_TEMPORARY 0x0505
#define HERO_IPP_NOT_ACCEPTING_JOBS 0x0506
#define HERO_IPP_BUSY 0x0507
#define HERO_IPP_JOB_CANCELED 0x0508
#define HERO_IPP_MULTIPLE_DOCUMENTS 0x0509
#define HERO_IPP_DEACTIVATED 0x050A
#define HERO_IPP_PKI 0x1001
#define HERO_IPP_UPGRADE_REQUIRED 0x1002
#define HERO_HTTP_STATUS_ERROR (-1)
#define HERO_HTTP_STATUS_UNAUTHORIZED 401
#define HERO_HTTP_STATUS_FORBIDDEN 403
#define HERO_HTTP_STATUS_TOO_LARGE 413
#define HERO_HTTP_STATUS_AUTHORIZATION_CANCELED 1000
#define HERO_HTTP_STATUS_PKI_ERROR 1001

/* The functions of libcups the member calls, each its slot in the table, the
 * name `dlsym` finds it by, what it returns and what it takes. An `http_t *`
 * is `HERO_CUPS_HTTP *`, an `ipp_t *` `HERO_CUPS_IPP *`, an attribute
 * `HERO_CUPS_ATTR *`, a destination's information `HERO_CUPS_INFO *`, the
 * records the five above as `HERO_CUPS_DEST`, `HERO_CUPS_OPTION`,
 * `HERO_CUPS_SIZE`, `HERO_CUPS_MEDIA` and `HERO_CUPS_JOB`, and IPP's and
 * HTTP's enumerations `HERO_CUPS_OP`, `HERO_CUPS_TAG`, `HERO_CUPS_IPP_STATUS`
 * and `HERO_CUPS_HTTP_STATUS`. */
#define HERO_CUPS_FUNCTIONS(X) \
    X(get_dests2, cupsGetDests2, int, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST **dests)) \
    X(free_dests, cupsFreeDests, void, (int count, HERO_CUPS_DEST *dests)) \
    X(get_dest, cupsGetDest, HERO_CUPS_DEST *, (const char *name, const char *instance, int count, HERO_CUPS_DEST *dests)) \
    X(get_option, cupsGetOption, const char *, (const char *name, int count, HERO_CUPS_OPTION *options)) \
    X(copy_dest_info, cupsCopyDestInfo, HERO_CUPS_INFO *, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest)) \
    X(free_dest_info, cupsFreeDestInfo, void, (HERO_CUPS_INFO *info)) \
    X(media_count, cupsGetDestMediaCount, int, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest, HERO_CUPS_INFO *info, unsigned flags)) \
    X(media_by_index, cupsGetDestMediaByIndex, int, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest, HERO_CUPS_INFO *info, int n, unsigned flags, HERO_CUPS_SIZE *size)) \
    X(media_default, cupsGetDestMediaDefault, int, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest, HERO_CUPS_INFO *info, unsigned flags, HERO_CUPS_SIZE *size)) \
    X(localize_media, cupsLocalizeDestMedia, const char *, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest, HERO_CUPS_INFO *info, unsigned flags, HERO_CUPS_SIZE *size)) \
    X(pwg_media, pwgMediaForPWG, HERO_CUPS_MEDIA *, (const char *pwg)) \
    X(check_supported, cupsCheckDestSupported, int, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest, HERO_CUPS_INFO *info, const char *option, const char *value)) \
    X(find_supported, cupsFindDestSupported, HERO_CUPS_ATTR *, (HERO_CUPS_HTTP *http, HERO_CUPS_DEST *dest, HERO_CUPS_INFO *info, const char *option)) \
    X(ipp_get_range, ippGetRange, int, (HERO_CUPS_ATTR *attribute, int element, int *upper)) \
    X(add_option, cupsAddOption, int, (const char *name, const char *value, int count, HERO_CUPS_OPTION **options)) \
    X(free_options, cupsFreeOptions, void, (int count, HERO_CUPS_OPTION *options)) \
    X(create_job, cupsCreateJob, int, (HERO_CUPS_HTTP *http, const char *name, const char *title, int count, HERO_CUPS_OPTION *options)) \
    X(start_document, cupsStartDocument, HERO_CUPS_HTTP_STATUS, (HERO_CUPS_HTTP *http, const char *name, int job, const char *document, const char *format, int last)) \
    X(write_request_data, cupsWriteRequestData, HERO_CUPS_HTTP_STATUS, (HERO_CUPS_HTTP *http, const char *buffer, size_t length)) \
    X(finish_document, cupsFinishDocument, HERO_CUPS_IPP_STATUS, (HERO_CUPS_HTTP *http, const char *name)) \
    X(cancel_job2, cupsCancelJob2, HERO_CUPS_IPP_STATUS, (HERO_CUPS_HTTP *http, const char *name, int job, int purge)) \
    X(last_error, cupsLastError, HERO_CUPS_IPP_STATUS, (void)) \
    X(last_error_string, cupsLastErrorString, const char *, (void)) \
    X(ipp_new_request, ippNewRequest, HERO_CUPS_IPP *, (HERO_CUPS_OP operation)) \
    X(ipp_add_string, ippAddString, HERO_CUPS_ATTR *, (HERO_CUPS_IPP *ipp, HERO_CUPS_TAG group, HERO_CUPS_TAG tag, const char *name, const char *language, const char *value)) \
    X(do_request, cupsDoRequest, HERO_CUPS_IPP *, (HERO_CUPS_HTTP *http, HERO_CUPS_IPP *request, const char *resource)) \
    X(ipp_find_attribute, ippFindAttribute, HERO_CUPS_ATTR *, (HERO_CUPS_IPP *ipp, const char *name, HERO_CUPS_TAG tag)) \
    X(ipp_get_count, ippGetCount, int, (HERO_CUPS_ATTR *attribute)) \
    X(ipp_get_integer, ippGetInteger, int, (HERO_CUPS_ATTR *attribute, int element)) \
    X(ipp_get_string, ippGetString, const char *, (HERO_CUPS_ATTR *attribute, int element, const char **language)) \
    X(ipp_delete, ippDelete, void, (HERO_CUPS_IPP *ipp)) \
    X(user, cupsUser, const char *, (void)) \
    X(get_jobs2, cupsGetJobs2, int, (HERO_CUPS_HTTP *http, HERO_CUPS_JOB **jobs, const char *name, int mine, int which)) \
    X(free_jobs, cupsFreeJobs, void, (int count, HERO_CUPS_JOB *jobs))

/* One slot of the table: a pointer to the function the entry says. */
#define HERO_CUPS_SLOT(slot, function, returns, parameters) returns (*slot) parameters;

typedef struct {
    HERO_CUPS_FUNCTIONS(HERO_CUPS_SLOT)
} hero_printing_cups;

#endif
