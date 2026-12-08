/* A connect woken for nothing, whose failure lands between the two looks its
 * loop takes, is told failed, never taken for a connection made
 * (M-rebel-library step 87b), on the one address a numeric name gives and on
 * each address a name with two of them is raced over (defect 2603).
 *
 * The loop looks at a connection's writability first and reads its pending
 * error after (`hero_net_settle` in `runtime/platform/hero_net.c`). Read the
 * other way, a look taken after a wake with nothing behind it read no error
 * while the connection was still being made, and one that failed before its
 * writability was asked was writable to `poll` (POLLHUP on Darwin, POLLOUT
 * with POLLERR and POLLHUP on Linux), so the connect answered a connection
 * its first send told RESET: measured on Darwin and on Linux arm64 before
 * step 87b's repair, every run.
 *
 * WHERE THE LOOP WAITS. Since defect 2603 a connect races the addresses its
 * name gives (`hero_net_race`) and waits on its attempts' own sockets in one
 * `poll` (`hero_net_wait_flight`): they belong to no slot and join no waiter
 * list while the connection is being made, and every attempt is looked at
 * whenever that wait ends, for something or for nothing: a slice's end, the
 * next address's turn, another attempt's end, a signal. Until 2026-12-05
 * this header looked for the connect in a slot's waiter list, where step
 * 87b's loop waited, and sent the poller's wake there; after defect 2603 it
 * found none, every line answered -2 on every run (batch 41's pre-gate), and
 * the case watched no loop at all. So the header now finds the connect in
 * the wait that runs, and answers -2 again the day it waits elsewhere.
 *
 * This header is the layer itself, compiled into the program under names of
 * its own (defect 3200, below) with five of the system's calls wrapped, so
 * the case does what no program of the layer's doors can:
 * - `connect`, to know each attempt's socket and the far end it asks;
 * - `poll`, to see the layer wait on every attempt's socket at once (a
 *   `poll` whose time is not 0, asking each to be writable): the connect
 *   seen waiting;
 * - `getsockopt`, which answers what the system said at its moment; once
 *   the case has armed an attempt, the first read of its pending error that
 *   reads none makes its connection fail and waits, at most 10 s, until its
 *   socket shows it, so only the time between that read and the attempt's
 *   next look is long;
 * - `getaddrinfo` and `freeaddrinfo`, which give the name `ORDER_NAME` two
 *   addresses, each with a far end of its own; every other name is the
 *   system's resolver's.
 * The wake is a signal to the connecting thread, `SIGUSR2` with a handler
 * that does nothing, which ends the layer's `poll` with EINTR, a wait ended
 * for nothing (measured on Darwin 27.2, with SA_RESTART and without; Linux
 * restarts no `poll`, signal(7), read).
 *
 * The far end holds the SYN unanswered: on Linux a listener of its own on
 * the loopback whose accept queue is full, which drops it, the listener then
 * closed so the next SYN is refused; on Darwin, which completes a loopback
 * connection past a full queue (measured), an address no interface of its
 * holds, 127.0.0.2 or 127.0.0.3 (both measured in progress past 700 ms), the
 * connection then given a time of 1 s (`TCP_CONNECTIONTIMEOUT`), so the
 * system times it out.
 *
 * Each function answers 1 where the connect was told failed with the far
 * end's kind (REFUSED on Linux, TIMED_OUT on Darwin) and, after the wake,
 * every attempt's failure landed inside its widened look; else the negative
 * number of the step that did not hold: -1 the far end not made, -2 the
 * connect never seen waiting on every address's socket at once, -3 a failure
 * never landed inside its look, -4 taken for a connection made, -5 told
 * failed with another kind. The connect is bounded at 10 s
 * (`hero_net_connect_within`), so a far end that never fails ends the case
 * all the same. Measured 2026-12-05 with `hero_net_settle`'s two looks
 * swapped in a scratch copy of the runtime: both wake lines -4, both
 * controls 1, on Darwin and on Linux arm64; with the tree's, every line 1.
 *
 * Windows: built, and not run (`tests/harness/platform_skips.hero`); each
 * function answers 0 there. */
#if !defined(_WIN32)

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define ORDER_FILLERS 64
/* The most addresses a connect of the case is raced over. */
#define ORDER_ADDRESSES 2
/* The name the wrapped resolver gives `order_count` addresses. `.invalid` is
 * reserved never to resolve (RFC 6761 § 6.4), so no resolver of the
 * system's answers it, and no other name is answered here. */
#define ORDER_NAME "connect-order.invalid"
/* How long a failure the case made has to show on its socket, in ms. */
#define ORDER_LAND_MS 10000

/* The far ends of this run, one for each address, as the resolver gives
 * them; on Linux each one's listener, and the connects that fill the
 * listeners' queues. */
static int order_count;
static struct sockaddr_in order_at[ORDER_ADDRESSES];
static struct addrinfo order_found[ORDER_ADDRESSES];
static int order_listeners[ORDER_ADDRESSES] = { -1, -1 };
static int order_fillers[ORDER_FILLERS];
static int order_filled;

/* An attempt's socket the layer connected to one of the far ends: the far
 * end it asks (`at`), how many of the layer's waits stand on it now
 * (`waiting`), its arm (0 nothing asked; 1 armed by the wake, the next read
 * of no error widened; 2 widened), and where the failure landed (1 inside
 * the widened look, -1 not within ORDER_LAND_MS). */
typedef struct {
    int fd;
    int at;
    int waiting;
    int armed;
    int landed;
} order_attempt;

static pthread_mutex_t order_lock = PTHREAD_MUTEX_INITIALIZER;
/* Under `order_lock`. */
static order_attempt order_attempts[ORDER_ADDRESSES];
static int order_known;
/* Whether the connect was seen waiting on every address's socket. */
static _Atomic int order_seen;
static int order_hint;
static pthread_t order_connecting;

/* The connection being made on `fd`, to the far end `at`, fails, by the far
 * end's way on this system. */
static void order_fail(int fd, int at) {
#if defined(__APPLE__)
    int secs = 1;

    (void)at;
    (void)setsockopt(fd, IPPROTO_TCP, TCP_CONNECTIONTIMEOUT, &secs, sizeof secs);
#else
    (void)fd;
    if (order_listeners[at] >= 0) {
        (void)close(order_listeners[at]);
        order_listeners[at] = -1;
    }
#endif
}

/* 1 where `fd` shows its connection ended within ORDER_LAND_MS, else -1: a
 * signal ending the wait, the case's own wake among them, waits again for
 * what is left. */
static int order_shows(int fd) {
    struct timespec start;
    struct timespec now;

    (void)clock_gettime(CLOCK_MONOTONIC, &start);
    for (;;) {
        (void)clock_gettime(CLOCK_MONOTONIC, &now);
        int64_t spent = (int64_t)(now.tv_sec - start.tv_sec) * 1000 + (int64_t)(now.tv_nsec - start.tv_nsec) / 1000000;

        if (spent >= ORDER_LAND_MS) {
            return -1;
        }
        struct pollfd one = { fd, POLLOUT, 0 };
        int said = poll(&one, 1, (int)(ORDER_LAND_MS - spent));

        if (said > 0) {
            return 1;
        }
        if (said == 0 || errno != EINTR) {
            return -1;
        }
    }
}

/* The far end `to` asks, or -1 where it is none of the case's. */
static int order_at_of(const struct sockaddr *to) {
    if (to == NULL || to->sa_family != AF_INET) {
        return -1;
    }
    const struct sockaddr_in *in = (const struct sockaddr_in *)to;

    for (int i = 0; i < order_count; i += 1) {
        if (in->sin_port == order_at[i].sin_port && in->sin_addr.s_addr == order_at[i].sin_addr.s_addr) {
            return i;
        }
    }
    return -1;
}

/* The attempt on `fd`, or -1. Under the lock. */
static int order_attempt_of(int fd) {
    for (int i = 0; i < order_known; i += 1) {
        if (order_attempts[i].fd == fd) {
            return i;
        }
    }
    return -1;
}

static int order_connect(int fd, const struct sockaddr *to, socklen_t size) {
    int at = order_at_of(to);

    if (at >= 0) {
        (void)pthread_mutex_lock(&order_lock);
        int i = order_attempt_of(fd);

        if (i < 0 && order_known < ORDER_ADDRESSES) {
            i = order_known;
            order_known += 1;
        }
        if (i >= 0) {
            order_attempt fresh = { fd, at, 0, 0, 0 };

            order_attempts[i] = fresh;
        }
        (void)pthread_mutex_unlock(&order_lock);
    }
    return connect(fd, to, size);
}

/* Each attempt `fds` asks to be writable joins (`by` 1) or leaves (-1) the
 * waits standing on it. */
static void order_mark(const struct pollfd *fds, nfds_t count, int by) {
    (void)pthread_mutex_lock(&order_lock);
    for (nfds_t j = 0; j < count; j += 1) {
        int i = (fds[j].events & POLLOUT) != 0 ? order_attempt_of(fds[j].fd) : -1;

        if (i >= 0 && order_attempts[i].waiting + by >= 0) {
            order_attempts[i].waiting += by;
        }
    }
    (void)pthread_mutex_unlock(&order_lock);
}

static int order_poll(struct pollfd *fds, nfds_t count, int timeout) {
    if (timeout == 0) {
        return poll(fds, count, timeout);
    }
    order_mark(fds, count, 1);
    int said = poll(fds, count, timeout);
    int saved = errno;

    order_mark(fds, count, -1);
    errno = saved;
    return said;
}

static int order_getsockopt(int fd, int level, int name, void *value, socklen_t *size) {
    int said = getsockopt(fd, level, name, value, size);
    int saved = errno;

    if (said == 0 && level == SOL_SOCKET && name == SO_ERROR && *(int *)value == 0) {
        int at = -1;

        (void)pthread_mutex_lock(&order_lock);
        int i = order_attempt_of(fd);

        if (i >= 0 && order_attempts[i].armed == 1) {
            order_attempts[i].armed = 2;
            at = order_attempts[i].at;
        }
        (void)pthread_mutex_unlock(&order_lock);
        if (at >= 0) {
            order_fail(fd, at);
            int landed = order_shows(fd);

            (void)pthread_mutex_lock(&order_lock);
            order_attempts[i].landed = landed;
            (void)pthread_mutex_unlock(&order_lock);
        }
    }
    errno = saved;
    return said;
}

static int order_getaddrinfo(const char *node, const char *service, const struct addrinfo *hints, struct addrinfo **found) {
    if (node == NULL || strcmp(node, ORDER_NAME) != 0 || order_count < 1) {
        return getaddrinfo(node, service, hints, found);
    }
    memset(order_found, 0, sizeof order_found);
    for (int i = 0; i < order_count; i += 1) {
        order_found[i].ai_family = AF_INET;
        order_found[i].ai_socktype = SOCK_STREAM;
        order_found[i].ai_protocol = IPPROTO_TCP;
        order_found[i].ai_addrlen = (socklen_t)sizeof order_at[i];
        order_found[i].ai_addr = (struct sockaddr *)&order_at[i];
        order_found[i].ai_next = i + 1 < order_count ? &order_found[i + 1] : NULL;
    }
    *found = order_found;
    return 0;
}

static void order_freeaddrinfo(struct addrinfo *found) {
    if (found != order_found) {
        freeaddrinfo(found);
    }
}

/* The layer's doors under names of the case's own, every function
 * `hero_net.h` declares, so the copy compiled here stands beside the
 * runtime's own and replaces none of them (defect 3200): until 2026-12-08
 * the copy defined the runtime's names, which the link put in the place of
 * the runtime's, and a header defining a name the runtime defines is refused
 * since defect 3178 (`ffi_defined_twice`), which refused this case. A door
 * added to the header and not to this list is refused so, loudly. The names
 * stay renamed below, where the case calls the copy. */
#define hero_net_last_error order_hero_net_last_error
#define hero_net_last_os_error order_hero_net_last_os_error
#define hero_net_listen order_hero_net_listen
#define hero_net_connect order_hero_net_connect
#define hero_net_accept order_hero_net_accept
#define hero_net_port order_hero_net_port
#define hero_net_send order_hero_net_send
#define hero_net_recv order_hero_net_recv
#define hero_net_close order_hero_net_close
#define hero_net_number order_hero_net_number
#define hero_net_of order_hero_net_of
#define hero_net_catch_stop order_hero_net_catch_stop
#define hero_net_stop_asked order_hero_net_stop_asked
#define hero_net_ask_stop order_hero_net_ask_stop
#define hero_net_count_signal order_hero_net_count_signal
#define hero_net_set_deadline order_hero_net_set_deadline
#define hero_net_last_why order_hero_net_last_why
#define hero_net_whys order_hero_net_whys
#define hero_net_why_at order_hero_net_why_at
#define hero_net_why_of order_hero_net_why_of
#define hero_net_why_kind order_hero_net_why_kind
#define hero_net_why_words order_hero_net_why_words
#define hero_net_udp order_hero_net_udp
#define hero_net_udp_shared order_hero_net_udp_shared
#define hero_net_send_to order_hero_net_send_to
#define hero_net_recv_from order_hero_net_recv_from
#define hero_net_lookup order_hero_net_lookup
#define hero_net_name_of order_hero_net_name_of
#define hero_net_local order_hero_net_local
#define hero_net_remote order_hero_net_remote
#define hero_net_connect_within order_hero_net_connect_within
#define hero_net_shutdown order_hero_net_shutdown
#define hero_net_set_option order_hero_net_set_option
#define hero_net_option order_hero_net_option
#define hero_net_join_group order_hero_net_join_group
#define hero_net_leave_group order_hero_net_leave_group
#define hero_net_interfaces order_hero_net_interfaces
#define hero_net_ping order_hero_net_ping
#define hero_net_hold order_hero_net_hold
#define hero_net_unhold order_hero_net_unhold
#define hero_net_when_stopped order_hero_net_when_stopped
#define hero_net_adopt order_hero_net_adopt
#define connect order_connect
#define poll order_poll
#define getsockopt order_getsockopt
#define getaddrinfo order_getaddrinfo
#define freeaddrinfo order_freeaddrinfo
#include "platform/hero_net.c"
#undef freeaddrinfo
#undef getaddrinfo
#undef getsockopt
#undef poll
#undef connect

/* Whether the layer waits on every address's socket at once. Under the
 * lock. */
static int order_all_waiting(void) {
    if (order_known != order_count) {
        return 0;
    }
    for (int i = 0; i < order_known; i += 1) {
        if (order_attempts[i].waiting <= 0) {
            return 0;
        }
    }
    return 1;
}

/* Whether the layer is seen waiting on every address's socket within 5 s,
 * looked at every 10 ms: true holding the lock, so the wait it was seen in
 * is not over until the caller lets the lock go. A look may fall between two
 * of the layer's waits, which follow each other every slice, a look taken
 * once after a sleep falling there in 1 run of 25 on Darwin (measured
 * 2026-12-05), so a look that misses is taken again. */
static int order_waiting_held(void) {
    for (int i = 0; i < 500; i += 1) {
        (void)pthread_mutex_lock(&order_lock);
        if (order_all_waiting()) {
            return 1;
        }
        (void)pthread_mutex_unlock(&order_lock);
        usleep(10000);
    }
    return 0;
}

/* Once the connect waits on every address's socket, and 200 ms more so it
 * sleeps, seen waiting again: the wake, every attempt armed and the
 * connecting thread sent the signal, or, with no wake, every attempt's
 * connection made to fail while it waits. Both are sent under the lock, the
 * layer seen waiting. */
static void *order_waker(void *unused) {
    (void)unused;
    int seen = order_waiting_held();

    if (seen) {
        (void)pthread_mutex_unlock(&order_lock);
        usleep(200000);
        seen = order_waiting_held();
    }
    if (seen) {
        for (int i = 0; i < order_known; i += 1) {
            if (order_hint) {
                order_attempts[i].armed = 1;
            } else {
                order_fail(order_attempts[i].fd, order_attempts[i].at);
            }
        }
        if (order_hint) {
            (void)pthread_kill(order_connecting, SIGUSR2);
        }
        (void)pthread_mutex_unlock(&order_lock);
    }
    atomic_store(&order_seen, seen);
    return NULL;
}

/* Everything the far ends hold, given back. */
static void order_far_ends_gone(void) {
    for (int i = 0; i < ORDER_ADDRESSES; i += 1) {
        if (order_listeners[i] >= 0) {
            (void)close(order_listeners[i]);
            order_listeners[i] = -1;
        }
    }
    for (int i = 0; i < order_filled; i += 1) {
        (void)close(order_fillers[i]);
    }
    order_filled = 0;
}

#if !defined(__APPLE__)
/* A connect of the header's own to the listener on `port`: 1 where it stays
 * in progress past 300 ms, the queue full; 0 where it was made and is kept,
 * filling the queue; -1 where it failed or no room is left to keep it. */
static int order_filler(in_port_t port) {
    if (order_filled == ORDER_FILLERS) {
        return -1;
    }
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in to;

    if (fd < 0) {
        return -1;
    }
    memset(&to, 0, sizeof to);
    to.sin_family = AF_INET;
    to.sin_port = port;
    to.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    (void)fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
    if (connect(fd, (struct sockaddr *)&to, sizeof to) != 0) {
        if (errno != EINPROGRESS) {
            (void)close(fd);
            return -1;
        }
        struct pollfd one = { fd, POLLOUT, 0 };

        if (poll(&one, 1, 300) == 0) {
            (void)close(fd);
            return 1;
        }
        int err = 0;
        socklen_t size = sizeof err;

        if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &err, &size) != 0 || err != 0) {
            (void)close(fd);
            return -1;
        }
    }
    order_fillers[order_filled] = fd;
    order_filled += 1;
    return 0;
}
#endif

/* The `count` far ends that hold the SYN unanswered, in `order_at`; false
 * where one cannot be made. */
static int order_far_ends(int count) {
    memset(order_at, 0, sizeof order_at);
    order_count = count;
    for (int i = 0; i < count; i += 1) {
        order_at[i].sin_family = AF_INET;
#if defined(__APPLE__)
        order_at[i].sin_len = (uint8_t)sizeof order_at[i];
        /* 127.0.0.2, 127.0.0.3. */
        order_at[i].sin_addr.s_addr = htonl(INADDR_LOOPBACK + 1 + (uint32_t)i);
        order_at[i].sin_port = htons(9);
#else
        struct sockaddr_in at;
        socklen_t at_size = sizeof at;

        order_listeners[i] = socket(AF_INET, SOCK_STREAM, 0);
        memset(&at, 0, sizeof at);
        at.sin_family = AF_INET;
        at.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (order_listeners[i] < 0 || bind(order_listeners[i], (struct sockaddr *)&at, sizeof at) != 0 || listen(order_listeners[i], 1) != 0 ||
            getsockname(order_listeners[i], (struct sockaddr *)&at, &at_size) != 0) {
            return 0;
        }
        order_at[i].sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        order_at[i].sin_port = at.sin_port;
        int got = 0;

        while (got == 0) {
            got = order_filler(at.sin_port);
        }
        if (got != 1) {
            return 0;
        }
#endif
    }
    return 1;
}

#if defined(__APPLE__)
#define ORDER_KIND HERO_NET_TIMED_OUT
#else
#define ORDER_KIND HERO_NET_REFUSED
#endif

static void order_woken(int sig) {
    (void)sig;
}

/* The wake's signal, answered by a handler that does nothing, kept for the
 * program's life; false where it cannot be. */
static int order_wake_heard(void) {
    struct sigaction quiet;

    memset(&quiet, 0, sizeof quiet);
    quiet.sa_handler = order_woken;
    (void)sigemptyset(&quiet.sa_mask);
    return sigaction(SIGUSR2, &quiet, NULL) == 0;
}

/* A connect to `count` far ends, the one address of a numeric name or the
 * two of `ORDER_NAME`, failed by the waker (`hint` 0) or woken for nothing
 * and failed between its looks (`hint` 1). */
static int64_t order_run(int count, int hint) {
    pthread_t waker;
    char address[INET_ADDRSTRLEN];

    (void)pthread_mutex_lock(&order_lock);
    memset(order_attempts, 0, sizeof order_attempts);
    order_known = 0;
    (void)pthread_mutex_unlock(&order_lock);
    atomic_store(&order_seen, 0);
    order_hint = hint;
    order_connecting = pthread_self();
    if (!order_wake_heard() || !order_far_ends(count) || inet_ntop(AF_INET, &order_at[0].sin_addr, address, sizeof address) == NULL ||
        pthread_create(&waker, NULL, order_waker, NULL) != 0) {
        order_far_ends_gone();
        return -1;
    }
    const char *name = count == 1 ? address : ORDER_NAME;
    hero_net_socket *made = hero_net_connect_within(name, (int64_t)ntohs(order_at[0].sin_port), 10000);
    int64_t kind = hero_net_last_error();
    int64_t answer = 1;
    int landed = 1;

    (void)pthread_join(waker, NULL);
    (void)pthread_mutex_lock(&order_lock);
    for (int i = 0; i < order_known; i += 1) {
        landed = landed && order_attempts[i].landed == 1;
    }
    (void)pthread_mutex_unlock(&order_lock);
    if (atomic_load(&order_seen) != 1) {
        answer = -2;
    } else if (made != NULL) {
        answer = -4;
    } else if (hint && !landed) {
        answer = -3;
    } else if (kind != ORDER_KIND) {
        answer = -5;
    }
    if (made != NULL) {
        (void)hero_net_close(made);
    }
    order_far_ends_gone();
    order_count = 0;
    return answer;
}

static inline int64_t connect_failed_while_it_waits(void) {
    return order_run(1, 0);
}

static inline int64_t connect_failed_between_two_looks_after_a_wake_for_nothing(void) {
    return order_run(1, 1);
}

static inline int64_t connect_raced_over_two_addresses_failed_while_it_waits(void) {
    return order_run(2, 0);
}

static inline int64_t connect_raced_over_two_addresses_each_failed_between_its_looks_after_a_wake_for_nothing(void) {
    return order_run(2, 1);
}

#else

#include <stdint.h>

static inline int64_t connect_failed_while_it_waits(void) {
    return 0;
}

static inline int64_t connect_failed_between_two_looks_after_a_wake_for_nothing(void) {
    return 0;
}

static inline int64_t connect_raced_over_two_addresses_failed_while_it_waits(void) {
    return 0;
}

static inline int64_t connect_raced_over_two_addresses_each_failed_between_its_looks_after_a_wake_for_nothing(void) {
    return 0;
}

#endif
