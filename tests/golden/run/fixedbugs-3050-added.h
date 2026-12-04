/* The C the case of defect 3050 calls: a set of `hero_poll.h` whose
 * descriptor was handed out while it was empty, and entries added to it
 * after, each asked as a loop that waits on readability alone would: `poll`
 * with no wait, or on Windows, where the descriptor is the HANDLE of an event
 * the set owns, a wait of no time on the handle. A regular file and a mailbox
 * that holds a value already stand on no descriptor the system tells, so the
 * add itself must ring the set's doorbell. Each function answers 1 where the
 * step held, else 0, or a negative step. */
#ifndef FIXEDBUGS_3050_ADDED_H
#define FIXEDBUGS_3050_ADDED_H

#include "hero_poll.h"
#include "hero_stream.h"

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <poll.h>
#endif

static hero_poll_set *added_set;
static hero_stream *added_stream;
static int64_t added_fd = -1;
static int64_t added_key = -1;

/* An empty set made and its descriptor asked. */
static int64_t added_made(void) {
    added_set = hero_poll_make(3);
    if (added_set == NULL) {
        return -1;
    }
    added_fd = hero_poll_descriptor(added_set);
    return added_fd >= 0 ? 1 : -2;
}

/* Whether the descriptor is readable now is `want`. */
static int64_t added_readable(int64_t want) {
#if defined(_WIN32)
    int64_t now = WaitForSingleObject((HANDLE)(uintptr_t)added_fd, 0) == WAIT_OBJECT_0 ? 1 : 0;
#else
    struct pollfd p = { (int)added_fd, POLLIN, 0 };
    int64_t now = poll(&p, 1, 0) == 1 && (p.revents & POLLIN) != 0 ? 1 : 0;
#endif

    return now == want ? 1 : 0;
}

/* Whether a wait of no time tells the last entry added READ, and it alone,
 * is `want`. */
static int64_t added_told(int64_t want) {
    int64_t events[6];
    int64_t count = hero_poll_wait(added_set, 0, events, 6);
    int64_t told = count == 1 && events[0] == added_key && (events[1] & HERO_POLL_READ) != 0 ? 1 : 0;

    if (want == 0) {
        told = count == 0 ? 0 : 1;
    }
    return count >= 0 && told == want ? 1 : 0;
}

/* The regular file at `path` opened to read and added to the set. */
static int64_t added_file(const char *path) {
    added_stream = hero_stream_open(path, HERO_STREAM_ACCESS_READ, 0);
    if (added_stream == NULL) {
        return -1;
    }
    added_key = hero_poll_add_stream(added_set, added_stream, HERO_POLL_READ);
    return added_key > 0 ? 1 : -2;
}

/* The mailbox `number` names added to the set. */
static int64_t added_mailbox(int64_t number) {
    added_key = hero_poll_add_mailbox(added_set, number);
    return added_key > 0 ? 1 : -1;
}

/* The last entry added taken out of the set. */
static int64_t added_taken_out(void) {
    return hero_poll_remove(added_set, added_key) == 0 ? 1 : -1;
}

/* The set closed, which lets the stream go, and the stream closed. */
static int64_t added_closed(void) {
    if (hero_poll_close(added_set) != 0) {
        return -1;
    }
    return hero_stream_close(added_stream) == 0 ? 1 : -2;
}

#endif
