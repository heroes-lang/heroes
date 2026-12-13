/* Defect 3291: a datagram socket keeps a record of the groups it joined
 * through the platform layer, which answers a second join and the leave of a
 * group not joined before any system call. A socket `hero_net_adopt` took may
 * hold groups joined before, in C, which no record knows: a leave of a group
 * its record lacks is asked of the system, and a join of a group joined
 * before is the system's to refuse.
 *
 * `adopted_groups` makes an IPv4 datagram socket in C, bound to the any
 * address, joins two groups on the loopback in C, and hands the socket to the
 * layer. Then, through the layer: the leave of a group joined before is the
 * system's to take; a second leave of it the system's refusal,
 * `HERO_NET_WHY_GROUP_NOT_JOINED` with the system's number; a join of the
 * other group joined before the system's refusal, `HERO_NET_IN_USE` on Darwin
 * and Linux, `HERO_NET_INVALID` on Windows, whose WSAEINVAL a second join is
 * (measured 2026-12-13 on the box); a group joined through the layer and
 * joined again the record's refusal, `HERO_NET_WHY_GROUP_JOINED` with no
 * system number; and a group never joined, left, the system's refusal again.
 * 1 where every step held, else the negative number of the first that did
 * not. The loopback's index is read from the layer's list of interfaces, as
 * `net/hero_net.hero`'s `test_loopback_index` reads it. */
#include "hero_net.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET adopted_fd;
typedef int adopted_len;
#define ADOPTED_NO_FD INVALID_SOCKET
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int adopted_fd;
typedef socklen_t adopted_len;
#define ADOPTED_NO_FD (-1)
#endif

/* The index of the interface holding 127.0.0.1 with the loopback's flag, or
 * 0. */
static uint32_t adopted_loopback(void) {
    int64_t need = hero_net_interfaces(NULL, 0);

    if (need <= 0) {
        return 0;
    }
    uint64_t room = (uint64_t)need + 1024;
    char *list = malloc((size_t)room);

    if (list == NULL) {
        return 0;
    }
    int64_t used = hero_net_interfaces(list, room);
    uint32_t found = 0;

    if (used > 0 && (uint64_t)used <= room) {
        const char *field[5] = {NULL, NULL, NULL, NULL, NULL};
        int n = 0;
        size_t from = 0;

        for (size_t at = 0; at < (size_t)used && found == 0; at += 1) {
            if (list[at] != '\0') {
                continue;
            }
            field[n] = list + from;
            n += 1;
            from = at + 1;
            if (n == 5) {
                long long flags = strtoll(field[2], NULL, 10);

                if (strcmp(field[3], "127.0.0.1") == 0 && (flags & HERO_NET_INTERFACE_LOOPBACK) != 0) {
                    found = (uint32_t)strtoul(field[1], NULL, 10);
                }
                n = 0;
            }
        }
    }
    free(list);
    return found;
}

/* The IPv4 address `text` with its family, and its length where Darwin
 * reads one. */
static struct sockaddr_in adopted_four(const char *text) {
    struct sockaddr_in four;

    memset(&four, 0, sizeof four);
    four.sin_family = AF_INET;
#if defined(__APPLE__)
    four.sin_len = (uint8_t)sizeof four;
#endif
    if (text != NULL) {
        (void)inet_pton(AF_INET, text, &four.sin_addr);
    }
    return four;
}

/* 0 where the socket `fd` joined `group` on the interface `index` in C. */
static int adopted_join(adopted_fd fd, const char *group, uint32_t index) {
    struct group_req asked;
    struct sockaddr_in four = adopted_four(group);

    memset(&asked, 0, sizeof asked);
    asked.gr_interface = index;
    memcpy(&asked.gr_group, &four, sizeof four);
    return setsockopt(fd, IPPROTO_IP, MCAST_JOIN_GROUP, (const char *)&asked, (adopted_len)sizeof asked) == 0 ? 0 : -1;
}

static void adopted_close_fd(adopted_fd fd) {
#if defined(_WIN32)
    (void)closesocket(fd);
#else
    (void)close(fd);
#endif
}

/* Whether the last failure was `kind` for the reason `why`, the system's
 * number read (`by_system`) or none. */
static int adopted_told(int64_t kind, int64_t why, int by_system) {
    return hero_net_last_error() == kind && hero_net_last_why() == why &&
           (hero_net_last_os_error() != 0) == (by_system != 0);
}

static int64_t adopted_steps(hero_net_socket *s, uint32_t loopback) {
    int64_t index = (int64_t)loopback;

    if (hero_net_leave_group(s, "239.255.77.85", index) != 0) {
        return -7;
    }
    if (hero_net_leave_group(s, "239.255.77.85", index) != -1 ||
        !adopted_told(HERO_NET_NOT_FOUND, HERO_NET_WHY_GROUP_NOT_JOINED, 1)) {
        return -8;
    }
#if defined(_WIN32)
    int64_t twice = HERO_NET_INVALID;
#else
    int64_t twice = HERO_NET_IN_USE;
#endif
    if (hero_net_join_group(s, "239.255.77.86", index) != -1 || hero_net_last_error() != twice ||
        hero_net_last_os_error() == 0) {
        return -9;
    }
    if (hero_net_join_group(s, "239.255.77.87", index) != 0) {
        return -10;
    }
    if (hero_net_join_group(s, "239.255.77.87", index) != -1 ||
        !adopted_told(HERO_NET_IN_USE, HERO_NET_WHY_GROUP_JOINED, 0)) {
        return -11;
    }
    if (hero_net_leave_group(s, "239.255.77.87", index) != 0) {
        return -12;
    }
    if (hero_net_leave_group(s, "239.255.77.88", index) != -1 ||
        !adopted_told(HERO_NET_NOT_FOUND, HERO_NET_WHY_GROUP_NOT_JOINED, 1)) {
        return -13;
    }
    return 1;
}

static int64_t adopted_groups(void) {
    uint32_t loopback = adopted_loopback();

    if (loopback == 0) {
        return -1;
    }
#if defined(_WIN32)
    WSADATA started;

    if (WSAStartup(MAKEWORD(2, 2), &started) != 0) {
        return -2;
    }
#endif
    int64_t answer = 1;
    adopted_fd fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    struct sockaddr_in any = adopted_four(NULL);

    if (fd == ADOPTED_NO_FD) {
        answer = -2;
    } else if (bind(fd, (const struct sockaddr *)&any, (adopted_len)sizeof any) != 0) {
        answer = -3;
    } else if (adopted_join(fd, "239.255.77.85", loopback) != 0) {
        answer = -4;
    } else if (adopted_join(fd, "239.255.77.86", loopback) != 0) {
        answer = -5;
    }
    hero_net_socket *s = NULL;

    if (answer == 1) {
        int64_t kind = 0;

        s = hero_net_adopt((int64_t)fd, &kind);
        if (s == NULL || kind != HERO_NET_ADOPTED_DATAGRAM) {
            answer = -6;
        }
    }
    if (s != NULL) {
        if (answer == 1) {
            answer = adopted_steps(s, loopback);
        }
        if (hero_net_close(s) != 0 && answer == 1) {
            answer = -14;
        }
    } else if (fd != ADOPTED_NO_FD) {
        adopted_close_fd(fd);
    }
#if defined(_WIN32)
    (void)WSACleanup();
#endif
    return answer;
}
