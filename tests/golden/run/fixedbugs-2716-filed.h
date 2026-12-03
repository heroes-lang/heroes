/* The C the case of defect 2716 calls: a set of `hero_poll.h` holding a
 * regular file the program wrote, which is ready at every wait, its
 * descriptor asked once, and each step asked of it as a loop that waits on
 * readability alone would: `poll` with no wait, or on Windows, where the
 * descriptor is the HANDLE of an event the set owns, a wait of no time on
 * the handle. Each function answers 1 where the step held, else 0, or a
 * negative step. */
#ifndef FIXEDBUGS_2716_FILED_H
#define FIXEDBUGS_2716_FILED_H

#include "hero_poll.h"
#include "hero_stream.h"

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <poll.h>
#endif

static hero_poll_set *filed_set;
static hero_stream *filed_stream;
static int64_t filed_fd = -1;
static int64_t filed_key = -1;

/* The file at `path` opened to read and added to a new set, and the set's
 * descriptor asked. */
static int64_t filed_made(const char *path) {
    filed_stream = hero_stream_open(path, HERO_STREAM_ACCESS_READ, 0);
    if (filed_stream == NULL) {
        return -1;
    }
    filed_set = hero_poll_make(2);
    filed_key = filed_set == NULL ? -1 : hero_poll_add_stream(filed_set, filed_stream, HERO_POLL_READ);
    if (filed_key <= 0) {
        return -2;
    }
    filed_fd = hero_poll_descriptor(filed_set);
    return filed_fd >= 0 ? 1 : -3;
}

/* Whether the descriptor is readable now is `want`. */
static int64_t filed_readable(int64_t want) {
#if defined(_WIN32)
    int64_t now = WaitForSingleObject((HANDLE)(uintptr_t)filed_fd, 0) == WAIT_OBJECT_0 ? 1 : 0;
#else
    struct pollfd p = { (int)filed_fd, POLLIN, 0 };
    int64_t now = poll(&p, 1, 0) == 1 && (p.revents & POLLIN) != 0 ? 1 : 0;
#endif

    return now == want ? 1 : 0;
}

/* Whether a wait of no time tells the file READ, and it alone, is `want`. */
static int64_t filed_told(int64_t want) {
    int64_t events[6];
    int64_t count = hero_poll_wait(filed_set, 0, events, 6);
    int64_t told = count == 1 && events[0] == filed_key && (events[1] & HERO_POLL_READ) != 0 ? 1 : 0;

    return count >= 0 && told == want ? 1 : 0;
}

/* The file taken out of the set: a wait of no time then tells nothing. */
static int64_t filed_taken_out(void) {
    if (hero_poll_remove(filed_set, filed_key) != 0) {
        return -1;
    }
    return filed_told(0);
}

/* The set closed, which lets the stream go, and the stream closed. */
static int64_t filed_closed(void) {
    if (hero_poll_close(filed_set) != 0) {
        return -1;
    }
    return hero_stream_close(filed_stream) == 0 ? 1 : -2;
}

#endif
