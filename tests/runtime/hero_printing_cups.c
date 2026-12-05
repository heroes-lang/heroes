/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_printing_cups.c — `runtime/platform/hero_printing.c`'s
 * copies of CUPS held to CUPS's own header (panel 266's R1, defect 2865).
 *
 * COMPILED BY THE NET'S `runtime` SUITE ALONE, never by a program's build:
 * `clang -fsyntax-only -I runtime` of this file on every Darwin and Linux leg
 * (`tests/harness/suite_runtime.hero`, Rule 6). The member reads no
 * `cups.h`, so a foreign or broken one on a building machine stops no
 * program; what it knows of CUPS is `hero_printing_cups.h`'s, and here every
 * part of that is spelled with CUPS's own types and held to them:
 *
 * - the five records, their sizes and the offsets the member reads last;
 * - every number the member passes to libcups or compares its answers with,
 *   to CUPS's name for it;
 * - each enumeration the member spells `int` as compatible with `int`, so
 *   the member's spelling and CUPS's are one ABI;
 * - each of the functions the member finds with `dlsym`, its slot's type to
 *   `__typeof__(&function)`, the list the loader reads being the list held
 *   here, so neither names a function the other does not.
 *
 * WHERE CUPS'S HEADER IS MISSING THIS FILE DOES NOT COMPILE, and the suite is
 * red, never a skip: the project's CI installs `libcups2-dev` on both Linux
 * legs, and macOS's SDK carries the header. A pointer the member never reads
 * through is `void *` there and CUPS's own pointer here: every target the
 * layer builds for passes a pointer to one object type as it passes a pointer
 * to any other, so the two spellings call alike.
 */
#include <cups/cups.h>
#include <stddef.h>

#define HERO_CUPS_HTTP http_t
#define HERO_CUPS_IPP ipp_t
#define HERO_CUPS_ATTR ipp_attribute_t
#define HERO_CUPS_INFO cups_dinfo_t
#define HERO_CUPS_DEST cups_dest_t
#define HERO_CUPS_OPTION cups_option_t
#define HERO_CUPS_SIZE cups_size_t
#define HERO_CUPS_MEDIA pwg_media_t
#define HERO_CUPS_JOB cups_job_t
#define HERO_CUPS_OP ipp_op_t
#define HERO_CUPS_TAG ipp_tag_t
#define HERO_CUPS_IPP_STATUS ipp_status_t
#define HERO_CUPS_HTTP_STATUS http_status_t
#include "platform/hero_printing_cups.h"

/* The records. */
_Static_assert(sizeof(hero_cups_option) == sizeof(cups_option_t) && offsetof(hero_cups_option, value) == offsetof(cups_option_t, value), "cups_option_t's layout");
_Static_assert(sizeof(hero_cups_dest) == sizeof(cups_dest_t) && offsetof(hero_cups_dest, num_options) == offsetof(cups_dest_t, num_options) && offsetof(hero_cups_dest, options) == offsetof(cups_dest_t, options), "cups_dest_t's layout");
_Static_assert(sizeof(hero_cups_size) == sizeof(cups_size_t) && offsetof(hero_cups_size, top) == offsetof(cups_size_t, top), "cups_size_t's layout");
_Static_assert(sizeof(hero_pwg_media) == sizeof(pwg_media_t) && offsetof(hero_pwg_media, length) == offsetof(pwg_media_t, length), "pwg_media_t's layout");
_Static_assert(sizeof(hero_cups_job) == sizeof(cups_job_t) && offsetof(hero_cups_job, state) == offsetof(cups_job_t, state) && offsetof(hero_cups_job, processing_time) == offsetof(cups_job_t, processing_time), "cups_job_t's layout");

/* The numbers. */
_Static_assert(HERO_IPP_OP_GET_JOB_ATTRIBUTES == IPP_OP_GET_JOB_ATTRIBUTES, "IPP's Get-Job-Attributes");
_Static_assert(HERO_IPP_TAG_OPERATION == IPP_TAG_OPERATION && HERO_IPP_TAG_INTEGER == IPP_TAG_INTEGER && HERO_IPP_TAG_ENUM == IPP_TAG_ENUM, "IPP's tags");
_Static_assert(HERO_IPP_TAG_TEXT == IPP_TAG_TEXT && HERO_IPP_TAG_NAME == IPP_TAG_NAME && HERO_IPP_TAG_KEYWORD == IPP_TAG_KEYWORD && HERO_IPP_TAG_URI == IPP_TAG_URI, "IPP's tags");
_Static_assert(HERO_IPP_JSTATE_PENDING == IPP_JSTATE_PENDING, "IPP's pending job");
_Static_assert(HERO_HTTP_STATUS_CONTINUE == HTTP_STATUS_CONTINUE, "HTTP's Continue");
_Static_assert(HERO_CUPS_WHICHJOBS_ACTIVE == CUPS_WHICHJOBS_ACTIVE && HERO_CUPS_MEDIA_FLAGS_DEFAULT == CUPS_MEDIA_FLAGS_DEFAULT, "CUPS's flags");
_Static_assert(HERO_IPP_FORBIDDEN == IPP_STATUS_ERROR_FORBIDDEN && HERO_IPP_NOT_AUTHENTICATED == IPP_STATUS_ERROR_NOT_AUTHENTICATED && HERO_IPP_NOT_AUTHORIZED == IPP_STATUS_ERROR_NOT_AUTHORIZED, "IPP's statuses");
_Static_assert(HERO_IPP_NOT_FOUND == IPP_STATUS_ERROR_NOT_FOUND && HERO_IPP_GONE == IPP_STATUS_ERROR_GONE, "IPP's statuses");
_Static_assert(HERO_IPP_FORMAT_UNSUPPORTED == IPP_STATUS_ERROR_DOCUMENT_FORMAT_NOT_SUPPORTED && HERO_IPP_VALUES_UNSUPPORTED == IPP_STATUS_ERROR_ATTRIBUTES_OR_VALUES, "IPP's statuses");
_Static_assert(HERO_IPP_OPERATION_UNSUPPORTED == IPP_STATUS_ERROR_OPERATION_NOT_SUPPORTED && HERO_IPP_SERVICE_UNAVAILABLE == IPP_STATUS_ERROR_SERVICE_UNAVAILABLE, "IPP's statuses");
_Static_assert(HERO_IPP_TOO_MANY_JOBS == IPP_STATUS_ERROR_TOO_MANY_JOBS && HERO_IPP_TOO_MANY_DOCUMENTS == IPP_STATUS_ERROR_TOO_MANY_DOCUMENTS, "IPP's statuses");
_Static_assert(HERO_IPP_AUTHENTICATION_CANCELED == IPP_STATUS_ERROR_CUPS_AUTHENTICATION_CANCELED, "IPP's statuses");
_Static_assert(HERO_IPP_OK_MOST < IPP_STATUS_ERROR_BAD_REQUEST && IPP_STATUS_OK_EVENTS_COMPLETE <= HERO_IPP_OK_MOST, "IPP's successful codes");

/* The statuses the table of reasons compares CUPS's answers with
 * (`hero_printing_reasons`, lane b41-errno-sys, held here by lane b41-tail). */
_Static_assert(HERO_IPP_BAD_REQUEST == IPP_STATUS_ERROR_BAD_REQUEST, "IPP's status IPP_STATUS_ERROR_BAD_REQUEST");
_Static_assert(HERO_IPP_NOT_POSSIBLE == IPP_STATUS_ERROR_NOT_POSSIBLE, "IPP's status IPP_STATUS_ERROR_NOT_POSSIBLE");
_Static_assert(HERO_IPP_TIMEOUT == IPP_STATUS_ERROR_TIMEOUT, "IPP's status IPP_STATUS_ERROR_TIMEOUT");
_Static_assert(HERO_IPP_ENTITY_TOO_LARGE == IPP_STATUS_ERROR_REQUEST_ENTITY, "IPP's status IPP_STATUS_ERROR_REQUEST_ENTITY");
_Static_assert(HERO_IPP_VALUE_TOO_LONG == IPP_STATUS_ERROR_REQUEST_VALUE, "IPP's status IPP_STATUS_ERROR_REQUEST_VALUE");
_Static_assert(HERO_IPP_URI_SCHEME == IPP_STATUS_ERROR_URI_SCHEME, "IPP's status IPP_STATUS_ERROR_URI_SCHEME");
_Static_assert(HERO_IPP_CHARSET == IPP_STATUS_ERROR_CHARSET, "IPP's status IPP_STATUS_ERROR_CHARSET");
_Static_assert(HERO_IPP_CONFLICTING == IPP_STATUS_ERROR_CONFLICTING, "IPP's status IPP_STATUS_ERROR_CONFLICTING");
_Static_assert(HERO_IPP_COMPRESSION_UNSUPPORTED == IPP_STATUS_ERROR_COMPRESSION_NOT_SUPPORTED, "IPP's status IPP_STATUS_ERROR_COMPRESSION_NOT_SUPPORTED");
_Static_assert(HERO_IPP_COMPRESSION_ERROR == IPP_STATUS_ERROR_COMPRESSION_ERROR, "IPP's status IPP_STATUS_ERROR_COMPRESSION_ERROR");
_Static_assert(HERO_IPP_FORMAT_ERROR == IPP_STATUS_ERROR_DOCUMENT_FORMAT_ERROR, "IPP's status IPP_STATUS_ERROR_DOCUMENT_FORMAT_ERROR");
_Static_assert(HERO_IPP_DOCUMENT_ACCESS == IPP_STATUS_ERROR_DOCUMENT_ACCESS, "IPP's status IPP_STATUS_ERROR_DOCUMENT_ACCESS");
_Static_assert(HERO_IPP_DOCUMENT_PASSWORD == IPP_STATUS_ERROR_DOCUMENT_PASSWORD, "IPP's status IPP_STATUS_ERROR_DOCUMENT_PASSWORD");
_Static_assert(HERO_IPP_DOCUMENT_PERMISSION == IPP_STATUS_ERROR_DOCUMENT_PERMISSION, "IPP's status IPP_STATUS_ERROR_DOCUMENT_PERMISSION");
_Static_assert(HERO_IPP_DOCUMENT_SECURITY == IPP_STATUS_ERROR_DOCUMENT_SECURITY, "IPP's status IPP_STATUS_ERROR_DOCUMENT_SECURITY");
_Static_assert(HERO_IPP_DOCUMENT_UNPRINTABLE == IPP_STATUS_ERROR_DOCUMENT_UNPRINTABLE, "IPP's status IPP_STATUS_ERROR_DOCUMENT_UNPRINTABLE");
_Static_assert(HERO_IPP_ACCOUNT_INFO == IPP_STATUS_ERROR_ACCOUNT_INFO_NEEDED, "IPP's account status IPP_STATUS_ERROR_ACCOUNT_INFO_NEEDED");
_Static_assert(HERO_IPP_ACCOUNT_CLOSED == IPP_STATUS_ERROR_ACCOUNT_CLOSED, "IPP's account status IPP_STATUS_ERROR_ACCOUNT_CLOSED");
_Static_assert(HERO_IPP_ACCOUNT_LIMIT == IPP_STATUS_ERROR_ACCOUNT_LIMIT_REACHED, "IPP's account status IPP_STATUS_ERROR_ACCOUNT_LIMIT_REACHED");
_Static_assert(HERO_IPP_ACCOUNT_AUTHORIZATION == IPP_STATUS_ERROR_ACCOUNT_AUTHORIZATION_FAILED, "IPP's account status IPP_STATUS_ERROR_ACCOUNT_AUTHORIZATION_FAILED");
_Static_assert(HERO_CUPS_ACCOUNT_INFO == IPP_STATUS_ERROR_CUPS_ACCOUNT_INFO_NEEDED, "CUPS's account status IPP_STATUS_ERROR_CUPS_ACCOUNT_INFO_NEEDED");
_Static_assert(HERO_CUPS_ACCOUNT_CLOSED == IPP_STATUS_ERROR_CUPS_ACCOUNT_CLOSED, "CUPS's account status IPP_STATUS_ERROR_CUPS_ACCOUNT_CLOSED");
_Static_assert(HERO_CUPS_ACCOUNT_LIMIT == IPP_STATUS_ERROR_CUPS_ACCOUNT_LIMIT_REACHED, "CUPS's account status IPP_STATUS_ERROR_CUPS_ACCOUNT_LIMIT_REACHED");
_Static_assert(HERO_CUPS_ACCOUNT_AUTHORIZATION == IPP_STATUS_ERROR_CUPS_ACCOUNT_AUTHORIZATION_FAILED, "CUPS's account status IPP_STATUS_ERROR_CUPS_ACCOUNT_AUTHORIZATION_FAILED");
_Static_assert(HERO_IPP_INTERNAL == IPP_STATUS_ERROR_INTERNAL, "IPP's status IPP_STATUS_ERROR_INTERNAL");
_Static_assert(HERO_IPP_VERSION_UNSUPPORTED == IPP_STATUS_ERROR_VERSION_NOT_SUPPORTED, "IPP's status IPP_STATUS_ERROR_VERSION_NOT_SUPPORTED");
_Static_assert(HERO_IPP_DEVICE == IPP_STATUS_ERROR_DEVICE, "IPP's status IPP_STATUS_ERROR_DEVICE");
_Static_assert(HERO_IPP_TEMPORARY == IPP_STATUS_ERROR_TEMPORARY, "IPP's status IPP_STATUS_ERROR_TEMPORARY");
_Static_assert(HERO_IPP_NOT_ACCEPTING_JOBS == IPP_STATUS_ERROR_NOT_ACCEPTING_JOBS, "IPP's status IPP_STATUS_ERROR_NOT_ACCEPTING_JOBS");
_Static_assert(HERO_IPP_BUSY == IPP_STATUS_ERROR_BUSY, "IPP's status IPP_STATUS_ERROR_BUSY");
_Static_assert(HERO_IPP_JOB_CANCELED == IPP_STATUS_ERROR_JOB_CANCELED, "IPP's status IPP_STATUS_ERROR_JOB_CANCELED");
_Static_assert(HERO_IPP_MULTIPLE_DOCUMENTS == IPP_STATUS_ERROR_MULTIPLE_JOBS_NOT_SUPPORTED, "IPP's status IPP_STATUS_ERROR_MULTIPLE_JOBS_NOT_SUPPORTED");
_Static_assert(HERO_IPP_DEACTIVATED == IPP_STATUS_ERROR_PRINTER_IS_DEACTIVATED, "IPP's status IPP_STATUS_ERROR_PRINTER_IS_DEACTIVATED");
_Static_assert(HERO_IPP_PKI == IPP_STATUS_ERROR_CUPS_PKI, "IPP's status IPP_STATUS_ERROR_CUPS_PKI");
_Static_assert(HERO_IPP_UPGRADE_REQUIRED == IPP_STATUS_ERROR_CUPS_UPGRADE_REQUIRED, "IPP's status IPP_STATUS_ERROR_CUPS_UPGRADE_REQUIRED");
_Static_assert(HERO_HTTP_STATUS_ERROR == HTTP_STATUS_ERROR, "HTTP's status HTTP_STATUS_ERROR");
_Static_assert(HERO_HTTP_STATUS_UNAUTHORIZED == HTTP_STATUS_UNAUTHORIZED, "HTTP's status HTTP_STATUS_UNAUTHORIZED");
_Static_assert(HERO_HTTP_STATUS_FORBIDDEN == HTTP_STATUS_FORBIDDEN, "HTTP's status HTTP_STATUS_FORBIDDEN");
_Static_assert(HERO_HTTP_STATUS_TOO_LARGE == HTTP_STATUS_REQUEST_TOO_LARGE, "HTTP's status HTTP_STATUS_REQUEST_TOO_LARGE");
_Static_assert(HERO_HTTP_STATUS_AUTHORIZATION_CANCELED == HTTP_STATUS_CUPS_AUTHORIZATION_CANCELED, "HTTP's status HTTP_STATUS_CUPS_AUTHORIZATION_CANCELED");
_Static_assert(HERO_HTTP_STATUS_PKI_ERROR == HTTP_STATUS_CUPS_PKI_ERROR, "HTTP's status HTTP_STATUS_CUPS_PKI_ERROR");

/* Every enumeration the member spells `int`. */
_Static_assert(__builtin_types_compatible_p(ipp_op_t, int) && __builtin_types_compatible_p(ipp_tag_t, int), "an enumeration that is not int");
_Static_assert(__builtin_types_compatible_p(ipp_status_t, int) && __builtin_types_compatible_p(http_status_t, int), "an enumeration that is not int");

/* Every function the member finds, its slot's type to CUPS's declaration.
 * CUPS marks some of them deprecated, which says nothing of their type. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#define HERO_CUPS_SAME(slot, function, returns, parameters) \
    _Static_assert(__builtin_types_compatible_p(__typeof__(((hero_printing_cups *)0)->slot), __typeof__(&function)), #function "'s type is not the member's slot `" #slot "`");
HERO_CUPS_FUNCTIONS(HERO_CUPS_SAME)
#pragma clang diagnostic pop
