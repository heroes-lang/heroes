/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_printing.h — the platform layer's printers: the printers this machine
 * knows listed with their state, the papers each takes and its default, a
 * PDF document submitted to one as a job with the settings a print dialog
 * asks (copies, paper, orientation, sides, colour, pages, collation), the
 * job's state and pages told while it runs and when it ends, and the job
 * cancelled (M-rebel-library, 2026-11-22; spec § 13).
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_net.h` is:
 * its functions are defined in `platform/hero_printing.c`, a member of the
 * archive on every program's link line, which the linker takes only into a
 * program that calls one; a group binds them by naming this header,
 * `extern "hero_printing.h"`, with no `link` word and no flag.
 *
 * THE SYSTEMS. On macOS and Linux, CUPS, the print system both ship: its
 * library, `libcups.2.dylib` or `libcups.so.2`, opened at the first call, and
 * the scheduler it speaks to, so a printer is a CUPS queue and its name the
 * queue's. On Windows, the print spooler: a printer is one `EnumPrinters`
 * lists, local or a connection, and its name the spooler's. Where the
 * library is not installed or no scheduler answers (a container, a server
 * with no print service), every call answers -1 with
 * `HERO_PRINTING_UNSUPPORTED`, and `hero_printing_last_message` says which.
 *
 * ONE DOCUMENT FORM, PDF, on every system: CUPS takes it as it is and
 * converts it for the printer; on Windows the system's own PDF renderer
 * (`Windows.Data.Pdf`) draws each page through Direct2D's print control into
 * an XPS print job, which the spooler converts for any driver. No shell verb
 * and no other program is started.
 *
 * WHAT CROSSES. A list is written into the caller's buffer as UTF-8 fields,
 * each followed by a zero byte, a fixed number of fields to each item
 * (`HERO_PRINTING_PRINTER_FIELDS`, `HERO_PRINTING_MEDIA_FIELDS`,
 * `HERO_PRINTING_JOB_FIELDS`), and the call answers how many bytes the whole
 * list takes: where that is more than `count`, nothing is written, and the
 * caller asks again with that many, the list being read anew. A number in a
 * field is decimal; a yes or no is `1` or `0`. A length is in hundredths of a
 * millimetre, IPP's unit, which Windows' tenths of a millimetre reach
 * exactly. A paper is named by its PWG 5101.1 self-describing name,
 * `iso_a4_210x297mm`, `na_letter_8.5x11in`, on every system.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a call answering -1, and
 * `hero_printing_last_error()` then names the kind, `hero_printing_last_why()`
 * the reason, a row of one table with its own words (WHY A CALL FAILED,
 * below), `hero_printing_last_os_error()` the system's number (IPP's status
 * on CUPS, the Win32 error or the HRESULT on Windows), and
 * `hero_printing_last_message` the layer's or the system's own words; each
 * held per thread. No call hands out a handle:
 * a job is its printer's name and its number, and every call is whole.
 *
 * NO CONDITIONAL BUT THE GUARD (held by the net's `runtime` suite): every
 * platform's arm of the member is compiled against these prototypes.
 */

#ifndef HERO_PRINTING_H
#define HERO_PRINTING_H

#include <stdint.h>

/* The kinds of failure, the same numbers on every platform. */
#define HERO_PRINTING_OK 0
/* An argument the layer refuses: a name NULL, empty, longer than its bound
 * or no UTF-8; a document that is not a PDF; a setting outside its values;
 * page ranges out of order; a count with no bytes behind it. */
#define HERO_PRINTING_INVALID 1
/* No printer of that name, no paper of that name on the printer, or no job
 * of that number on the printer. */
#define HERO_PRINTING_NOT_FOUND 2
/* The system refuses this to the program: the job belongs to another user,
 * or the print service asks for credentials the program has not given. */
#define HERO_PRINTING_DENIED 3
/* The system has no memory, or the printer no room for another job. */
#define HERO_PRINTING_LIMIT 4
/* This machine has no print system this layer reaches (THE SYSTEMS, above),
 * or the printer takes no such setting. */
#define HERO_PRINTING_UNSUPPORTED 5
/* The system refused for a reason none of the above names, a printer that
 * takes no job now among them; the message carries its words. */
#define HERO_PRINTING_OTHER 6

/* WHY A CALL FAILED, ONE TABLE (lane b41-errno-sys, 2026-12-04; the shape of
 * `platform/hero_layer_reasons.h`). Every reason a call of this member fails
 * for once it has asked the system is a row of one table in
 * `platform/hero_printing.c`: its reason (`HERO_PRINTING_WHY_*`, the same
 * number on every platform), the stage it is met at, the system's number
 * (IPP's status on CUPS, HTTP's at the stage `SEND`, the Win32 error or the
 * HRESULT on Windows), its kind, whether a call can meet it, and its words.
 * The last failure's reason is `hero_printing_last_why`; its kind is
 * `hero_printing_last_error`'s. A refusal the layer words itself, an argument
 * out of its values, a printer or a paper or a job its own search does not
 * find, a printer that does not say it takes a setting, has none, and
 * `hero_printing_last_message` holds its words. */

/* Where a call met its reason. */
/* Every stage: a reason worded the same wherever it is met. */
#define HERO_PRINTING_AT_EVERY 0
/* The layer's own finding before the system is asked: CUPS's library
 * absent or older than the layer takes. A row's number is 0. */
#define HERO_PRINTING_AT_LAYER 1
/* This machine's printers listed: CUPS's `cupsGetDests2`, the spooler's
 * `EnumPrintersW`. */
#define HERO_PRINTING_AT_LIST 2
/* A printer asked what it supports and what it takes: CUPS's
 * `cupsCopyDestInfo`, the spooler's `GetPrinterW`. */
#define HERO_PRINTING_AT_PRINTER 3
/* A job made: CUPS's `cupsCreateJob`. */
#define HERO_PRINTING_AT_CREATE 4
/* The document sent: CUPS's `cupsStartDocument` and
 * `cupsWriteRequestData`, whose numbers are HTTP's statuses. */
#define HERO_PRINTING_AT_SEND 5
/* The document's end, the scheduler's answer to it: CUPS's
 * `cupsFinishDocument`. */
#define HERO_PRINTING_AT_FINISH 6
/* A job's state read: IPP's Get-Job-Attributes through CUPS's
 * `cupsDoRequest`, the spooler's `GetJobW`. */
#define HERO_PRINTING_AT_JOB 7
/* A printer's jobs listed: CUPS's `cupsGetJobs2`, the spooler's
 * `EnumJobsW`. */
#define HERO_PRINTING_AT_JOBS 8
/* A job cancelled: CUPS's `cupsCancelJob2`, the spooler's `SetJobW`. */
#define HERO_PRINTING_AT_CANCEL 9
/* A name turned into the system's UTF-16 (`MultiByteToWideChar`). */
#define HERO_PRINTING_AT_TEXT 10
/* A printer opened (`OpenPrinterW`). */
#define HERO_PRINTING_AT_OPEN 11
/* A printer's papers asked of its driver (`DeviceCapabilitiesW`). */
#define HERO_PRINTING_AT_PAPERS 12
/* A printer's settings read from its driver (`DocumentPropertiesW`). */
#define HERO_PRINTING_AT_SETTINGS 13
/* Whether a printer prints on both sides or in colour, asked of its
 * driver (`DeviceCapabilitiesW`). */
#define HERO_PRINTING_AT_ABILITIES 14
/* A job's settings handed to the printer's driver
 * (`DocumentPropertiesW`). */
#define HERO_PRINTING_AT_JOB_SETTINGS 15
/* The job's paper measured (`CreateICW`). */
#define HERO_PRINTING_AT_MEASURE 16
/* The job's print ticket written (`PTOpenProvider`,
 * `PTConvertDevModeToPrintTicket`). */
#define HERO_PRINTING_AT_TICKET 17
/* The thread that prints the document made (`CreateThread`). */
#define HERO_PRINTING_AT_THREAD 18
/* That thread's apartment entered (`RoInitialize`). */
#define HERO_PRINTING_AT_APARTMENT 19
/* The document held and opened by the system's PDF renderer. */
#define HERO_PRINTING_AT_DOCUMENT 20
/* The renderer's reading of the document awaited
 * (`LoadFromStreamAsync`). */
#define HERO_PRINTING_AT_LOAD 21
/* Direct3D's and Direct2D's devices and the print package's factory made. */
#define HERO_PRINTING_AT_DRAWING 22
/* The spooler's job opened for the package
 * (`CreateDocumentPackageTargetForPrintJob`). */
#define HERO_PRINTING_AT_SPOOL 23
/* The document's pages drawn into the job. */
#define HERO_PRINTING_AT_PAGES 24
/* The job's number awaited from the spooler's status event. */
#define HERO_PRINTING_AT_NUMBER 25
/* A document not printed with no step having said why. */
#define HERO_PRINTING_AT_PRINT 26

/* The reasons. Each says, in its row's words, the cause; the message Rebel's
 * face begins with names the printer, the job and the call. */
#define HERO_PRINTING_WHY_LIBRARY_ABSENT 1
#define HERO_PRINTING_WHY_LIBRARY_OLD 2
#define HERO_PRINTING_WHY_BAD_REQUEST 3
#define HERO_PRINTING_WHY_FORBIDDEN 4
#define HERO_PRINTING_WHY_NOT_AUTHENTICATED 5
#define HERO_PRINTING_WHY_NOT_AUTHORIZED 6
#define HERO_PRINTING_WHY_REQUEST_TIMEOUT 7
#define HERO_PRINTING_WHY_PRINTER_GONE 8
#define HERO_PRINTING_WHY_VALUE_TOO_LONG 9
#define HERO_PRINTING_WHY_URI_SCHEME 10
#define HERO_PRINTING_WHY_CHARSET 11
#define HERO_PRINTING_WHY_COMPRESSION 12
#define HERO_PRINTING_WHY_DOCUMENT_ACCESS 13
#define HERO_PRINTING_WHY_INTERNAL 14
#define HERO_PRINTING_WHY_OPERATION 15
#define HERO_PRINTING_WHY_NO_SCHEDULER 16
#define HERO_PRINTING_WHY_VERSION 17
#define HERO_PRINTING_WHY_DEVICE 18
#define HERO_PRINTING_WHY_TEMPORARY 19
#define HERO_PRINTING_WHY_BUSY 20
#define HERO_PRINTING_WHY_ACCOUNT_INFO 21
#define HERO_PRINTING_WHY_ACCOUNT_CLOSED 22
#define HERO_PRINTING_WHY_ACCOUNT_LIMIT 23
#define HERO_PRINTING_WHY_ACCOUNT_REFUSED 24
#define HERO_PRINTING_WHY_AUTH_CANCELED 25
#define HERO_PRINTING_WHY_PKI 26
#define HERO_PRINTING_WHY_UPGRADE 27
#define HERO_PRINTING_WHY_LIST_REFUSED 28
#define HERO_PRINTING_WHY_PRINTER_SILENT 29
#define HERO_PRINTING_WHY_PRINTER_REFUSED 30
#define HERO_PRINTING_WHY_NOT_ACCEPTING 31
#define HERO_PRINTING_WHY_SETTING_REFUSED 32
#define HERO_PRINTING_WHY_CONFLICTING 33
#define HERO_PRINTING_WHY_TOO_MANY_JOBS 34
#define HERO_PRINTING_WHY_DEACTIVATED 35
#define HERO_PRINTING_WHY_CREATE_REFUSED 36
#define HERO_PRINTING_WHY_CONNECTION 37
#define HERO_PRINTING_WHY_SEND_UNAUTHORIZED 38
#define HERO_PRINTING_WHY_SEND_FORBIDDEN 39
#define HERO_PRINTING_WHY_TOO_LARGE 40
#define HERO_PRINTING_WHY_SEND_CANCELED 41
#define HERO_PRINTING_WHY_SEND_PKI 42
#define HERO_PRINTING_WHY_SEND_REFUSED 43
#define HERO_PRINTING_WHY_FORMAT 44
#define HERO_PRINTING_WHY_ENTITY 45
#define HERO_PRINTING_WHY_DOCUMENT_ERROR 46
#define HERO_PRINTING_WHY_PASSWORD 47
#define HERO_PRINTING_WHY_DOCUMENT_PERMISSION 48
#define HERO_PRINTING_WHY_DOCUMENT_SECURITY 49
#define HERO_PRINTING_WHY_UNPRINTABLE 50
#define HERO_PRINTING_WHY_TOO_MANY_DOCUMENTS 51
#define HERO_PRINTING_WHY_JOB_CANCELED 52
#define HERO_PRINTING_WHY_MULTIPLE 53
#define HERO_PRINTING_WHY_FINISH_REFUSED 54
#define HERO_PRINTING_WHY_JOB_GONE 55
#define HERO_PRINTING_WHY_JOB_REFUSED 56
#define HERO_PRINTING_WHY_JOBS_REFUSED 57
#define HERO_PRINTING_WHY_NOT_POSSIBLE 58
#define HERO_PRINTING_WHY_CANCEL_REFUSED 59
#define HERO_PRINTING_WHY_NO_MEMORY 60
#define HERO_PRINTING_WHY_DENIED 61
#define HERO_PRINTING_WHY_UNKNOWN_PRINTER 62
#define HERO_PRINTING_WHY_SPOOLER_DOWN 63
#define HERO_PRINTING_WHY_DRIVER_FILE 64
#define HERO_PRINTING_WHY_HR_NO_MEMORY 65
#define HERO_PRINTING_WHY_HR_DENIED 66
#define HERO_PRINTING_WHY_HR_UNKNOWN_PRINTER 67
#define HERO_PRINTING_WHY_CLASS_MISSING 68
#define HERO_PRINTING_WHY_NO_INTERFACE 69
#define HERO_PRINTING_WHY_NOT_UTF8 70
#define HERO_PRINTING_WHY_TEXT_ROOM 71
#define HERO_PRINTING_WHY_TEXT_FLAGS 72
#define HERO_PRINTING_WHY_TEXT_ARGUMENT 73
#define HERO_PRINTING_WHY_TEXT_REFUSED 74
#define HERO_PRINTING_WHY_OPEN_NO_PRINTER 75
#define HERO_PRINTING_WHY_OPEN_REFUSED 76
#define HERO_PRINTING_WHY_CANCEL_GONE 77
#define HERO_PRINTING_WHY_PAPERS_SILENT 78
#define HERO_PRINTING_WHY_PAPERS_REFUSED 79
#define HERO_PRINTING_WHY_SETTINGS_SILENT 80
#define HERO_PRINTING_WHY_SETTINGS_REFUSED 81
#define HERO_PRINTING_WHY_ABILITIES_SILENT 82
#define HERO_PRINTING_WHY_ABILITIES_REFUSED 83
#define HERO_PRINTING_WHY_JOB_SETTINGS_SILENT 84
#define HERO_PRINTING_WHY_JOB_SETTINGS_REFUSED 85
#define HERO_PRINTING_WHY_MEASURE_SILENT 86
#define HERO_PRINTING_WHY_MEASURE_REFUSED 87
#define HERO_PRINTING_WHY_TICKET_REFUSED 88
#define HERO_PRINTING_WHY_THREAD_NO_RESOURCES 89
#define HERO_PRINTING_WHY_THREAD_REFUSED 90
#define HERO_PRINTING_WHY_APARTMENT_MODE 91
#define HERO_PRINTING_WHY_APARTMENT_REFUSED 92
#define HERO_PRINTING_WHY_DOCUMENT_REFUSED 93
#define HERO_PRINTING_WHY_LOAD_SLOW 94
#define HERO_PRINTING_WHY_LOAD_CANCELLED 95
#define HERO_PRINTING_WHY_LOAD_REFUSED 96
#define HERO_PRINTING_WHY_DRAWING_REFUSED 97
#define HERO_PRINTING_WHY_SPOOL_REFUSED 98
#define HERO_PRINTING_WHY_PAGES_FORMAT 99
#define HERO_PRINTING_WHY_PAGES_CLOSED 100
#define HERO_PRINTING_WHY_PAGES_ARGUMENT 101
#define HERO_PRINTING_WHY_PAGES_REFUSED 102
#define HERO_PRINTING_WHY_NUMBER_UNTOLD 103
#define HERO_PRINTING_WHY_PRINT_UNTOLD 104

/* The most bytes a printer's name, a paper's name or a job's title holds,
 * its zero byte not counted: IPP's bound on a name, `name(MAX)`. */
#define HERO_PRINTING_NAME_MOST 255
/* The most copies a job asks: IPP's common `copies-supported` bound. */
#define HERO_PRINTING_COPIES_MOST 999
/* The most page ranges a job names. */
#define HERO_PRINTING_RANGES_MOST 100

/* The fields of one printer, in this order: its name, which every other call
 * takes; the words a person reads for it (CUPS' `printer-info`, the name
 * again on Windows); where it stands; its make and model (the driver's name
 * on Windows); its state, `idle`, `processing` or `stopped`; why, as IPP's
 * `printer-state-reasons` keywords joined by commas (`media-empty`,
 * `offline-report`), empty where nothing is wrong; the system's own words
 * about its state, empty where it has none; whether it takes jobs now; and
 * whether it is the default printer. */
#define HERO_PRINTING_PRINTER_FIELDS 9
/* The fields of one paper: its PWG name; the words a person reads for it,
 * the system's own (`A4`, `Letter`); its width and its length; its unprinted
 * margins at the left, the right, the top and the bottom; and whether it is
 * the printer's default. */
#define HERO_PRINTING_MEDIA_FIELDS 9
/* The fields of one job's state: its state, `pending`, `held`,
 * `processing`, `stopped`, `cancelled`, `aborted` or `completed`; why, as
 * IPP's `job-state-reasons` keywords joined by commas, empty where the
 * system names none; the system's own words about it, empty where it has
 * none; and the pages printed so far, IPP's `job-impressions-completed`. */
#define HERO_PRINTING_JOB_FIELDS 4
/* The fields of what a printer can do: whether it prints on both sides,
 * whether it prints colour, and the most copies a job may ask of it, at most
 * `HERO_PRINTING_COPIES_MOST`. */
#define HERO_PRINTING_CAPABILITY_FIELDS 3

/* The orientations a job asks, IPP's `orientation-requested` numbers. */
#define HERO_PRINTING_PORTRAIT 3
#define HERO_PRINTING_LANDSCAPE 4
#define HERO_PRINTING_REVERSE_LANDSCAPE 5
#define HERO_PRINTING_REVERSE_PORTRAIT 6
/* The sides a job asks, IPP's `sides` keywords. */
#define HERO_PRINTING_ONE_SIDED 1
#define HERO_PRINTING_TWO_SIDED_LONG_EDGE 2
#define HERO_PRINTING_TWO_SIDED_SHORT_EDGE 3
/* The colour a job asks, IPP's `print-color-mode`: the printer's own
 * default, colour, or shades of grey. */
#define HERO_PRINTING_COLOR_DEFAULT 0
#define HERO_PRINTING_COLOR 1
#define HERO_PRINTING_MONOCHROME 2

/* The printers this machine knows, `HERO_PRINTING_PRINTER_FIELDS` fields
 * each, in the system's order, written into `buffer` (WHAT CROSSES, above),
 * and answers the bytes the list takes; 0 where it knows none. -1:
 * `INVALID`, `UNSUPPORTED`, `LIMIT`, `OTHER`. */
int64_t hero_printing_printers(void *buffer, uint64_t count);

/* The papers `printer` takes, `HERO_PRINTING_MEDIA_FIELDS` fields each, in
 * the system's order, written into `buffer`, and answers the bytes the list
 * takes; 0 where the printer names none. Asked of the printer's driver or of
 * the printer itself, so it may take a second. -1: `INVALID`, `NOT_FOUND`,
 * `UNSUPPORTED`, `LIMIT`, `OTHER`. */
int64_t hero_printing_media(const char *printer, void *buffer, uint64_t count);

/* What `printer` can do, `HERO_PRINTING_CAPABILITY_FIELDS` fields written
 * into `buffer`, and answers the bytes they take: what `hero_printing_submit`
 * holds a job's sides, colour and copies to. Asked of the printer's driver or
 * of the printer itself. -1: `INVALID`, `NOT_FOUND`, `UNSUPPORTED`,
 * `OTHER`. */
int64_t hero_printing_capabilities(const char *printer, void *buffer, uint64_t count);

/* Submits the `size` bytes of the PDF document `pdf` to `printer` as one
 * job titled `title`, and answers the job's number, more than 0, once the
 * system holds the whole document: what is printed is the system's from
 * then on, and `hero_printing_job` tells how it goes.
 *
 * - `copies`: 1 to `HERO_PRINTING_COPIES_MOST`.
 * - `media`: a paper's PWG name, which the printer must take; empty for the
 *   printer's default.
 * - `orientation`, `sides`, `color`: one of the numbers above.
 * - `collate`: 1 for each copy whole before the next, 0 for each page's
 *   copies together.
 * - `ranges`: `range_count` numbers, pairs of a first and a last page,
 *   counted from 1, each pair after the one before it and not touching it;
 *   none for every page.
 *
 * -1: `INVALID`, `NOT_FOUND`, `DENIED`, `LIMIT`, `UNSUPPORTED`, `OTHER`; no
 * job stands then, the layer cancelling one the system had begun. */
int64_t hero_printing_submit(const char *printer, const char *title, const void *pdf, uint64_t size, int64_t copies, const char *media, int64_t orientation, int64_t sides, int64_t color, int64_t collate, const int64_t *ranges, uint64_t range_count);

/* The state of job `job` on `printer`, `HERO_PRINTING_JOB_FIELDS` fields,
 * written into `buffer`, and answers the bytes they take. CUPS keeps an
 * ended job's state; the Windows spooler forgets a job once it ends, so the
 * layer answers for a job this process submitted the end it saw last, and
 * `completed` for one that left the queue printed or with no error.
 * -1: `INVALID`, `NOT_FOUND`, `DENIED`, `UNSUPPORTED`, `OTHER`. */
int64_t hero_printing_job(const char *printer, int64_t job, void *buffer, uint64_t count);

/* The numbers of the jobs on `printer` that have not ended, the user's own
 * and the others' the system shows, each a decimal field, oldest first,
 * written into `buffer`, and answers the bytes they take; 0 where none
 * waits. -1: `INVALID`, `NOT_FOUND`, `UNSUPPORTED`, `OTHER`. */
int64_t hero_printing_jobs(const char *printer, void *buffer, uint64_t count);

/* Cancels job `job` on `printer` and answers 0; a job that had already
 * ended stays as it ended, and answers 0 all the same. -1: `INVALID`,
 * `NOT_FOUND`, `DENIED`, `UNSUPPORTED`, `OTHER`. */
int64_t hero_printing_cancel(const char *printer, int64_t job);

/* Waits at most `within_ms` milliseconds, 0 to an hour, for job `job` on
 * `printer` to end, asking its state every quarter of a second, and answers
 * 1 once it has ended, 0 where it has not when the time is up. -1:
 * `INVALID`, `NOT_FOUND`, `DENIED`, `UNSUPPORTED`, `OTHER`. */
int64_t hero_printing_wait(const char *printer, int64_t job, int64_t within_ms);

/* The kind of the last failure on this thread, `HERO_PRINTING_OK` where the
 * last call did not fail. */
int64_t hero_printing_last_error(void);

/* The system's number for the last failure on this thread: IPP's status
 * code on CUPS (HTTP's while a document is sent), the Win32 error or the
 * HRESULT on Windows, as an unsigned 32-bit number; 0 where the layer
 * refused the call itself. */
int64_t hero_printing_last_os_error(void);

/* The words of the last failure on this thread, UTF-8 with no zero byte,
 * written into `buffer` where they fit in `count`, and answers their length,
 * so a caller asks again with room: the layer's own where the failure has no
 * reason; where it has one, the system's own words (`cupsLastErrorString`,
 * `dlerror`, `FormatMessageW`) where its row is its stage's last or CUPS's
 * library's, which name what no row names, and none, 0, for every other
 * row, whose words say it all. */
int64_t hero_printing_last_message(void *buffer, uint64_t count);

/* The reason of the last call's failure on this thread, a
 * `HERO_PRINTING_WHY_*` (above); 0 where the last call did not fail, or
 * failed for a refusal the layer words itself, which no row holds. */
int64_t hero_printing_last_why(void);

/* How many rows the table holds on this platform, each a reason of its own,
 * and the reason at row `row`, from 0; 0 for a row past them. */
int64_t hero_printing_whys(void);
int64_t hero_printing_why_at(int64_t row);

/* The reason this member gives the platform's number `number` at the stage
 * `stage` (`HERO_PRINTING_AT_*`): the stage's row of that number, then the
 * row every stage shares, then the stage's last row. 0 for a stage this
 * platform does not meet. */
int64_t hero_printing_why_of(int64_t stage, int64_t number);

/* The kind of the reason `why` on this platform, and its stage, its number
 * (the system's; 0 at `HERO_PRINTING_AT_LAYER`; `INT64_MIN` where the row is
 * its stage's last, for every number) and 1 or 0 for whether a call of this
 * member can meet it, each set where its pointer is not NULL; -1 and nothing
 * set where this platform holds no row for it. */
int64_t hero_printing_why_kind(int64_t why, int64_t *stage, int64_t *number, int64_t *arises);

/* The words of the reason `why`, the platform's number `number` in them, into
 * `buffer`, with no zero after them: answers their length in bytes, an answer
 * greater than `count` saying the buffer was short, which then holds nothing;
 * -1 where this platform holds no row for `why`. */
int64_t hero_printing_why_words(int64_t why, int64_t number, void *buffer, uint64_t count);

#endif
