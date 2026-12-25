/* A program or a text handed to what the author's `-o` names and is no file,
 * `/dev/null`, `NUL`, a FIFO (declared in `hero_compiler.h`, bound by
 * `compiler/cli/pour.hero`; defect 3414).
 *
 * The linker wrote into it itself until 2026-12-23, which MSVC's `link.exe`
 * cannot, reading its output as it writes it, and Apple's `ld` does not,
 * putting a file in a FIFO's place. So the program is linked in a folder of
 * the build's own, and its bytes come here.
 *
 * **A FIFO nothing reads never holds the build.** An open for writing waits
 * for a reader that may never come, so it is made without waiting and asked
 * again until the caller's bound, for the reader started just after the
 * build. A reader that leaves with every byte still there has read nothing,
 * and the next one gets them whole, so the bound goes on being spent on that
 * one: on macOS whatever opens a new file to watch it is counted as a FIFO's
 * reader, and one that came and went was told as the author's own reader
 * leaving (defect 3470). A FIFO nothing reads by then answers
 * HERO_POUR_UNREAD, and one whose reader left after its first byte
 * HERO_POUR_LEFT.
 *
 * **A reader that holds it and reads nothing is never told gone**, since the
 * system tells no slow reader from one that will never read: the pour answers
 * HERO_POUR_WAITS once nothing was taken for as long as the bound, so its
 * caller can say so, and `hero_fs_pour_on` goes on with it. Until defect 3470
 * the wait said nothing, and a file watcher that stayed held a build for
 * minutes.
 *
 * Not waiting is the open file's, which a descriptor the process was started
 * with may share (`/dev/stdout`), so it is never turned back: a full pipe is
 * waited for by `poll`. A reader that leaves early raises SIGPIPE, which would
 * end the compiler with its folder left behind: `hero_pour_hush` says how none
 * is raised. */

/* What a put that took nothing for as long as the bound answers: no number of
 * the system's. */
#define HERO_POUR_FULL (-1)

#if defined(_WIN32)
typedef FILE *HeroPourInto;
#define HERO_POUR_WHY_OPEN ERROR_OPEN_FAILED
#define HERO_POUR_WHY_READ ERROR_READ_FAULT

/* The system's own number, `hero_fs_own_why`'s (parts/fs.c). */
static void hero_pour_ask(void) { hero_fs_own_ask(); }

static int hero_pour_why(int otherwise) { return hero_fs_own_why(otherwise); }

static int hero_pour_open(HeroPourInto *to, const char *into, int64_t wait_ms) {
    (void)wait_ms;
    hero_pour_ask();
    *to = fopen(into, "wb");
    return *to == NULL ? hero_pour_why(HERO_POUR_WHY_OPEN) : 0;
}

static int hero_pour_put(HeroPourInto *to, const char **bytes, size_t *left) {
    hero_pour_ask();
    if (fwrite(*bytes, 1, *left, *to) != *left) return hero_pour_why(ERROR_WRITE_FAULT);
    *left = 0;
    return 0;
}

static int hero_pour_close(HeroPourInto *to) {
    hero_pour_ask();
    return fclose(*to) == 0 ? 0 : hero_pour_why(ERROR_WRITE_FAULT);
}

/* A write there raises no signal and waits by itself, and no reader's leaving
 * is asked. */
static int hero_pour_hush(HeroPourInto *to) {
    (void)to;
    return 0;
}

static void hero_pour_unhush(HeroPourInto *to) { (void)to; }

static int hero_pour_rest(HeroPourInto *to) {
    (void)to;
    return 0;
}
#else
#include <poll.h>
#include <signal.h>
#include <time.h>
#if defined(__APPLE__)
#include <sys/event.h> /* and no `<sys/ioctl.h>`, which reads `<net/if.h>` */
#else
#include <sys/ioctl.h>
#if defined(__linux__)
#include <sys/vfs.h>
#endif
#endif

typedef struct {
    int fd;
    int again;        /* a FIFO another reader may open: one with a name */
    int blocks;       /* and whose open file waits by itself (`hero_pour_most`) */
    int64_t wait_ms;  /* the caller's bound */
    int64_t alone_ms; /* how long it stood with no reader, all told */
    int64_t held;     /* `hero_pour_level` before the first byte */
    int64_t put;      /* how many bytes it has taken */
    int marked;       /* `hero_pour_hush`'s, on Darwin */
    int before;       /* and on Linux, */
    int raised;
    sigset_t was;
} HeroPourInto;

/* How long between two questions of whether a reader has come. */
#define HERO_POUR_ASK_MS 20

/* How long a full FIFO is waited for before it is written to again: on Darwin
 * 27.2 its reader leaving wakes no `poll`, as a pipe's or Linux's does, and a
 * wait with no bound held the build for ever, where the write says it at once
 * (2026-12-23). */
#define HERO_POUR_LOOK_MS 100

static int64_t hero_pour_clock(void) {
    struct timespec now = {0, 0};
    (void)clock_gettime(CLOCK_MONOTONIC, &now);
    return (int64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

/* One wait, and how long it was. A build stopped at its terminal, or a machine
 * that slept, is not a wait, so one counts for no more than HERO_POUR_LOOK_MS:
 * the reader started just after it goes on is waited for still. */
static int64_t hero_pour_nap(void) {
    int64_t from = hero_pour_clock();
    struct timespec one = {.tv_sec = 0, .tv_nsec = HERO_POUR_ASK_MS * 1000000L};
    (void)nanosleep(&one, NULL);
    int64_t took = hero_pour_clock() - from;
    return took < HERO_POUR_LOOK_MS ? took : HERO_POUR_LOOK_MS;
}

/* Whether anything holds it to read. The open file is asked and no path, which
 * may name another file by now: Linux's `poll` says a FIFO nothing reads is in
 * error, and Darwin's says nothing, where a write of no byte is refused. */
static int hero_pour_read_by(int fd) {
#if defined(__APPLE__)
    return write(fd, "", 0) >= 0 || errno != EPIPE;
#else
    struct pollfd one = {.fd = fd, .events = POLLOUT, .revents = 0};
    return poll(&one, 1, 0) < 0 || (one.revents & POLLERR) == 0;
#endif
}

/* How much stands in it unread, to be compared with another answer of the
 * same, or HERO_POUR_UNSAID. Darwin answers FIONREAD with 0 at the end that
 * writes, and says there how much room is left, so the level is that room
 * taken from nothing. */
#define HERO_POUR_UNSAID INT64_MIN
static int64_t hero_pour_level(int fd) {
#if defined(__APPLE__)
    int queue = kqueue();
    if (queue < 0) return HERO_POUR_UNSAID;
    struct kevent one, room;
    struct timespec now = {0, 0};
    EV_SET(&one, fd, EVFILT_WRITE, EV_ADD, NOTE_LOWAT, 1, NULL);
    int got = kevent(queue, &one, 1, &room, 1, &now);
    (void)close(queue);
    if (got < 0 || (got == 1 && (room.flags & EV_ERROR) != 0)) return HERO_POUR_UNSAID;
    return got == 0 ? 0 : -(int64_t)room.data;
#else
    int waits = 0;
    return ioctl(fd, FIONREAD, &waits) == 0 ? (int64_t)waits : HERO_POUR_UNSAID;
#endif
}

/* Whether every byte it took is there still, for the next reader to have. */
static int hero_pour_whole(const HeroPourInto *to) {
    if (to->put == 0) return 1;
    int64_t level = hero_pour_level(to->fd);
    return to->held != HERO_POUR_UNSAID && level != HERO_POUR_UNSAID && level - to->held == to->put;
}

/* Whether the open file is a FIFO with a name. A pipe between two processes
 * has none for another reader to open: Darwin knows no path of it, and Linux
 * keeps it in a filesystem of its own. */
static int hero_pour_named(int fd) {
    struct stat info;
    if (fstat(fd, &info) != 0 || !S_ISFIFO(info.st_mode)) return 0;
#if defined(__APPLE__)
    char path[PATH_MAX];
    return fcntl(fd, F_GETPATH, path) == 0;
#elif defined(__linux__)
    struct statfs on;
    return fstatfs(fd, &on) == 0 && on.f_type != 0x50495045; /* PIPEFS_MAGIC */
#else
    return 0;
#endif
}

/* ENXIO is a FIFO's with no reader, and a device's that is not there, which
 * nobody is about to start: only the first is asked again. */
static int hero_pour_open(HeroPourInto *to, const char *into, int64_t wait_ms) {
    *to = (HeroPourInto){.wait_ms = wait_ms};
    for (;;) {
        do {
            to->fd = open(into, O_WRONLY | O_NONBLOCK | O_NOCTTY | O_CLOEXEC);
        } while (to->fd < 0 && errno == EINTR);
        if (to->fd >= 0) break;
        int why = errno;
        struct stat info;
        if (why != ENXIO || to->alone_ms >= wait_ms || stat(into, &info) != 0 || !S_ISFIFO(info.st_mode)) return why;
        to->alone_ms += hero_pour_nap();
    }
    to->again = hero_pour_named(to->fd);
    to->blocks = to->again && (fcntl(to->fd, F_GETFL) & O_NONBLOCK) == 0;
    to->held = to->again ? hero_pour_level(to->fd) : HERO_POUR_UNSAID;
    return 0;
}

/* How many of `left` bytes a write hands over without waiting: all of them,
 * the open file refusing what it has no room for. But on Darwin a name under
 * `/dev/fd` is the descriptor the process was started with, whose file waits
 * as whoever opened it asked, so a FIFO reached so is handed what there is
 * room for, and no byte, which asks whether it is read, where there is none. */
static size_t hero_pour_most(const HeroPourInto *to, size_t left) {
#if defined(__APPLE__)
    int64_t level = to->blocks ? hero_pour_level(to->fd) : HERO_POUR_UNSAID;
    if (level != HERO_POUR_UNSAID && (size_t)-level < left) return (size_t)-level;
#else
    (void)to;
#endif
    return left;
}

/* What becomes of a FIFO nothing reads any more: 0 once a reader has come to
 * all that was put there, ENXIO where the bound was spent and none did, and
 * EPIPE where what left had read of it, since the next would get a part. */
static int hero_pour_next(HeroPourInto *to) {
    while (to->again && hero_pour_whole(to)) {
        if (to->alone_ms >= to->wait_ms) return ENXIO;
        to->alone_ms += hero_pour_nap();
        if (hero_pour_read_by(to->fd)) return 0;
    }
    return EPIPE;
}

/* `*left` bytes at `*bytes` written whole, or why not. HERO_POUR_FULL where a
 * FIFO with a name took none, and nothing was read of it, for as long as the
 * bound: what is left is the caller's to hand in again. A pipe between two
 * processes and a terminal are waited for without a word, since nothing but
 * what reads them holds them, and their reader is on the author's screen. */
static int hero_pour_put(HeroPourInto *to, const char **bytes, size_t *left) {
    int64_t since = -1, level = HERO_POUR_UNSAID; /* when it last moved, once it is full */
    int refused = 0;                              /* and whether it was said to have room */
    while (*left > 0) {
        ssize_t put = write(to->fd, *bytes, hero_pour_most(to, *left));
        if (put > 0) {
            *bytes += put;
            *left -= (size_t)put;
            to->put += put;
            since = -1;
            refused = 0;
            continue;
        }
        if (put < 0 && errno == EINTR) continue;
        if (put < 0 && errno == EPIPE) {
            to->raised = 1;
            int why = hero_pour_next(to);
            if (why != 0) return why;
            since = -1;
            continue;
        }
        if (put < 0 && errno != EAGAIN && errno != EWOULDBLOCK) return errno;
        struct pollfd full = {.fd = to->fd, .events = POLLOUT, .revents = 0};
        int room = poll(&full, 1, HERO_POUR_LOOK_MS);
        if (room < 0 && errno != EINTR) return errno;
        /* Darwin's `poll` answers at once for a byte of room, and its write
         * refuses less than 2048: a reader of a byte a second had the two ask
         * each other without rest, 3.9 s of processor in 6.7 (2026-12-25). */
        if (room > 0 && refused) (void)hero_pour_nap();
        refused = room > 0;
        int64_t stands = hero_pour_level(to->fd), now = hero_pour_clock();
        if (since < 0 || stands != level) since = now;
        level = stands;
        if (to->again && now - since >= to->wait_ms) return HERO_POUR_FULL;
    }
    return 0;
}

/* The last byte put, a FIFO whose every reader left with all of it unread was
 * read by nobody, and the bytes go with the last close: the next reader is
 * waited for. One that had read of it, or holds it still, had what it wanted
 * or will. */
static int hero_pour_rest(HeroPourInto *to) {
    int why = 0;
    while (why == 0 && to->again && to->put > 0 && !hero_pour_read_by(to->fd) && hero_pour_whole(to)) {
        why = hero_pour_next(to);
    }
    return why == EPIPE ? 0 : why;
}

/* No SIGPIPE raised between these two, the two systems' own two ways
 * (`runtime/platform/hero_stream.c`, measured 2026-11-15). Darwin sends the
 * signal to the process, whichever of the compiler's threads takes it, so the
 * open file is marked while this writes and left as it was found. Linux sends
 * it to the thread that wrote, which holds it back and takes the one its own
 * write raised, one already waiting being somebody else's. */
#if defined(__APPLE__)
static int hero_pour_hush(HeroPourInto *to) {
    to->marked = fcntl(to->fd, F_GETNOSIGPIPE) == 0 && fcntl(to->fd, F_SETNOSIGPIPE, 1) == 0;
    return 0;
}

static void hero_pour_unhush(HeroPourInto *to) {
    if (to->marked) (void)fcntl(to->fd, F_SETNOSIGPIPE, 0);
}
#else
static int hero_pour_hush(HeroPourInto *to) {
    sigset_t one, held;
    sigemptyset(&one);
    sigaddset(&one, SIGPIPE);
    sigemptyset(&held);
    sigpending(&held);
    to->before = sigismember(&held, SIGPIPE) == 1;
    to->raised = 0;
    return pthread_sigmask(SIG_BLOCK, &one, &to->was) != 0 ? EINVAL : 0;
}

static void hero_pour_unhush(HeroPourInto *to) {
    if (to->raised && !to->before) {
        sigset_t one, held;
        sigemptyset(&one);
        sigaddset(&one, SIGPIPE);
        sigemptyset(&held);
        sigpending(&held);
        int taken = 0;
        if (sigismember(&held, SIGPIPE) == 1) (void)sigwait(&one, &taken);
    }
    pthread_sigmask(SIG_SETMASK, &to->was, NULL);
}
#endif

static int hero_pour_close(HeroPourInto *to) {
    return close(to->fd) == 0 || errno == EINTR ? 0 : errno;
}

/* The system's number is `errno` itself. */
#define HERO_POUR_WHY_OPEN EIO
#define HERO_POUR_WHY_READ EIO

static void hero_pour_ask(void) { errno = 0; }

static int hero_pour_why(int otherwise) { return errno != 0 ? errno : otherwise; }
#endif

/* One pour, kept between two calls where nothing takes its bytes: a file read
 * by chunks, or a text. One thread pours one thing at a time. */
#define HERO_POUR_CHUNK 65536
typedef struct {
    int open;
    HeroPourInto to;
    FILE *in;          /* the file read, NULL for a text */
    char *chunk;       /* what it is read into */
    HeroStr text;      /* the text, held */
    const char *bytes; /* what is read and not written yet */
    size_t left;
} HeroPour;

static _Thread_local HeroPour hero_pour_kept;

/* What a pour that ended with `why`, the system's number or 0, answers. */
static int64_t hero_pour_answer(int why) {
    if (why == 0) return HERO_OS_OK;
    if (why == HERO_POUR_FULL) return HERO_POUR_WAITS;
    hero_fs_why_code = (int64_t)why;
#if defined(_WIN32)
    return HERO_OS_FAILED;
#else
    if (why == EPIPE) return HERO_POUR_LEFT;
    return why == ENXIO ? HERO_POUR_UNREAD : HERO_OS_FAILED;
#endif
}

/* Everything the pour has still to hand over, and why it stopped. */
static int hero_pour_through(HeroPour *p) {
    for (;;) {
        if (p->left == 0 && p->in != NULL) {
            hero_pour_ask();
            p->bytes = p->chunk;
            p->left = fread(p->chunk, 1, HERO_POUR_CHUNK, p->in);
            if (p->left == 0 && ferror(p->in)) return hero_pour_why(HERO_POUR_WHY_READ);
        }
        if (p->left == 0) return hero_pour_rest(&p->to);
        int why = hero_pour_put(&p->to, &p->bytes, &p->left);
        if (why != 0) return why;
    }
}

int64_t hero_fs_pour_on(void) {
    HeroPour *p = &hero_pour_kept;
    hero_fs_why_code = 0;
    if (!p->open) return hero_pour_answer(HERO_POUR_WHY_READ);
    int why = hero_pour_hush(&p->to);
    if (why == 0) {
        why = hero_pour_through(p);
        hero_pour_unhush(&p->to);
    }
    if (why == HERO_POUR_FULL) return hero_pour_answer(why);
    int closed = hero_pour_close(&p->to);
    if (p->in != NULL) {
        fclose(p->in);
        hero_release(p->chunk);
    } else {
        hero_str_decref(p->text);
    }
    p->open = 0;
    return hero_pour_answer(why != 0 ? why : closed);
}

int64_t hero_fs_pour_text(HeroStr text, const char *into, int64_t wait_ms) {
    hero_fs_why_code = 0;
    HeroPour *p = &hero_pour_kept;
    int why = hero_pour_open(&p->to, into, wait_ms);
    if (why != 0) return hero_pour_answer(why);
    hero_str_incref(text);
    p->in = NULL;
    p->text = text;
    p->bytes = hero_str_cstr(text);
    p->left = (size_t)hero_str_len(text);
    p->open = 1;
    return hero_fs_pour_on();
}

int64_t hero_fs_pour(const char *from, const char *into, int64_t wait_ms) {
    hero_fs_why_code = 0;
    HeroPour *p = &hero_pour_kept;
    hero_pour_ask();
    p->in = fopen(from, "rb");
    if (p->in == NULL) return hero_pour_answer(hero_pour_why(HERO_POUR_WHY_OPEN));
    int why = hero_pour_open(&p->to, into, wait_ms);
    if (why != 0) {
        fclose(p->in);
        return hero_pour_answer(why);
    }
    p->chunk = hero_alloc(HERO_POUR_CHUNK);
    p->left = 0;
    p->open = 1;
    return hero_fs_pour_on();
}
