/* A program or a text handed to what the author's `-o` names and is no file,
 * `/dev/null`, `NUL`, a FIFO (declared in `hero_compiler.h`, bound by
 * `compiler/cli/pour.hero`; defect 3414).
 *
 * The linker wrote into it itself until 2026-12-23, which MSVC's `link.exe`
 * cannot, reading its output as it writes it, and Apple's `ld` does not,
 * putting a file in a FIFO's place. So the program is linked in a folder of
 * the build's own, and its bytes come here.
 *
 * **A FIFO never holds the build.** An open for writing waits for a reader
 * that may never come, so it is made without waiting and asked again until
 * the caller's bound, for the reader started just after the build, and a FIFO
 * nothing reads by then answers HERO_POUR_UNREAD. Not waiting is the open
 * file's, which a descriptor the process was started with may share
 * (`/dev/stdout`), so it is never turned back: a full pipe is waited for by
 * `poll`. A reader that leaves early raises SIGPIPE, which would end the
 * compiler with its folder left behind: `hero_pour_put` says how none is
 * raised. */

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

static int hero_pour_put(HeroPourInto to, const char *bytes, size_t left) {
    hero_pour_ask();
    return fwrite(bytes, 1, left, to) == left ? 0 : hero_pour_why(ERROR_WRITE_FAULT);
}

static int hero_pour_close(HeroPourInto to) {
    hero_pour_ask();
    return fclose(to) == 0 ? 0 : hero_pour_why(ERROR_WRITE_FAULT);
}
#else
#include <poll.h>
#include <signal.h>
#include <time.h>

typedef int HeroPourInto;

/* How long between two questions of whether a reader has come. */
#define HERO_POUR_ASK_MS 20

/* ENXIO is a FIFO's with no reader, and a device's that is not there, which
 * nobody is about to start: only the first is asked again. */
static int hero_pour_open(HeroPourInto *to, const char *into, int64_t wait_ms) {
    for (int64_t waited = 0;; waited += HERO_POUR_ASK_MS) {
        do {
            *to = open(into, O_WRONLY | O_NONBLOCK | O_NOCTTY | O_CLOEXEC);
        } while (*to < 0 && errno == EINTR);
        if (*to >= 0) return 0;
        int why = errno;
        struct stat info;
        if (why != ENXIO || waited >= wait_ms || stat(into, &info) != 0 || !S_ISFIFO(info.st_mode)) return why;
        struct timespec one = {.tv_sec = 0, .tv_nsec = HERO_POUR_ASK_MS * 1000000L};
        (void)nanosleep(&one, NULL);
    }
}

/* How long a full FIFO is waited for before it is written to again: on Darwin
 * 27.2 its reader leaving wakes no `poll`, as a pipe's or Linux's does, and a
 * wait with no bound held the build for ever, where the write says it at once
 * (2026-12-23). */
#define HERO_POUR_LOOK_MS 100

/* `left` bytes written whole, or why not. */
static int hero_pour_all(int fd, const char *bytes, size_t left) {
    while (left > 0) {
        ssize_t put = write(fd, bytes, left);
        if (put >= 0) {
            bytes += put;
            left -= (size_t)put;
        } else if (errno == EAGAIN || errno == EWOULDBLOCK) {
            struct pollfd full = {.fd = fd, .events = POLLOUT, .revents = 0};
            if (poll(&full, 1, HERO_POUR_LOOK_MS) < 0 && errno != EINTR) return errno;
        } else if (errno != EINTR) {
            return errno;
        }
    }
    return 0;
}

/* `left` bytes written with no SIGPIPE raised, the two systems' own two ways
 * (`runtime/platform/hero_stream.c`, measured 2026-11-15). Darwin sends the
 * signal to the process, whichever of the compiler's threads takes it, so the
 * open file is marked while this writes and left as it was found. Linux sends
 * it to the thread that wrote, which holds it back and takes the one its own
 * write raised, one already waiting being somebody else's. */
#if defined(__APPLE__)
static int hero_pour_put(HeroPourInto to, const char *bytes, size_t left) {
    int marked = fcntl(to, F_GETNOSIGPIPE) == 0 && fcntl(to, F_SETNOSIGPIPE, 1) == 0;
    int why = hero_pour_all(to, bytes, left);
    if (marked) (void)fcntl(to, F_SETNOSIGPIPE, 0);
    return why;
}
#else
static int hero_pour_put(HeroPourInto to, const char *bytes, size_t left) {
    sigset_t one, was, held;
    sigemptyset(&one);
    sigaddset(&one, SIGPIPE);
    sigemptyset(&held);
    sigpending(&held);
    int before = sigismember(&held, SIGPIPE) == 1;
    if (pthread_sigmask(SIG_BLOCK, &one, &was) != 0) return EINVAL;
    int why = hero_pour_all(to, bytes, left);
    if (why == EPIPE && !before) {
        sigemptyset(&held);
        sigpending(&held);
        int taken = 0;
        if (sigismember(&held, SIGPIPE) == 1) (void)sigwait(&one, &taken);
    }
    pthread_sigmask(SIG_SETMASK, &was, NULL);
    return why;
}
#endif

static int hero_pour_close(HeroPourInto to) {
    return close(to) == 0 || errno == EINTR ? 0 : errno;
}

/* The system's number is `errno` itself. */
#define HERO_POUR_WHY_OPEN EIO
#define HERO_POUR_WHY_READ EIO

static void hero_pour_ask(void) { errno = 0; }

static int hero_pour_why(int otherwise) { return errno != 0 ? errno : otherwise; }
#endif

/* What a pour that ended with `why`, the system's number or 0, answers. */
static int64_t hero_pour_answer(int why) {
    if (why == 0) return HERO_OS_OK;
    hero_fs_why_code = (int64_t)why;
#if defined(_WIN32)
    return HERO_OS_FAILED;
#else
    if (why == EPIPE) return HERO_POUR_LEFT;
    return why == ENXIO ? HERO_POUR_UNREAD : HERO_OS_FAILED;
#endif
}

int64_t hero_fs_pour_text(HeroStr text, const char *into, int64_t wait_ms) {
    hero_fs_why_code = 0;
    HeroPourInto to;
    int why = hero_pour_open(&to, into, wait_ms);
    if (why != 0) return hero_pour_answer(why);
    why = hero_pour_put(to, hero_str_cstr(text), (size_t)hero_str_len(text));
    int closed = hero_pour_close(to);
    return hero_pour_answer(why != 0 ? why : closed);
}

#define HERO_POUR_CHUNK 65536
int64_t hero_fs_pour(const char *from, const char *into, int64_t wait_ms) {
    hero_fs_why_code = 0;
    hero_pour_ask();
    FILE *in = fopen(from, "rb");
    if (in == NULL) return hero_pour_answer(hero_pour_why(HERO_POUR_WHY_OPEN));
    HeroPourInto to;
    int why = hero_pour_open(&to, into, wait_ms);
    if (why != 0) {
        fclose(in);
        return hero_pour_answer(why);
    }
    char *chunk = hero_alloc(HERO_POUR_CHUNK);
    size_t got = 0;
    hero_pour_ask();
    while (why == 0 && (got = fread(chunk, 1, HERO_POUR_CHUNK, in)) > 0) {
        why = hero_pour_put(to, chunk, got);
        hero_pour_ask();
    }
    if (why == 0 && ferror(in)) why = hero_pour_why(HERO_POUR_WHY_READ);
    hero_release(chunk);
    fclose(in);
    int closed = hero_pour_close(to);
    return hero_pour_answer(why != 0 ? why : closed);
}
