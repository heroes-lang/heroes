/* `hss_generate_private_key` of `hash-sigs`, its two callbacks as its `hss.h`
 * declares them, over a key of eight bytes: the random source fills the
 * library's buffer, and the update hands the key to whoever keeps it. */
#ifndef FIXEDBUGS_3345_HSS_H
#define FIXEDBUGS_3345_HSS_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

static unsigned char hss_state[8];

static inline bool hss_generate_private_key(
    bool (*generate_random)(void *output, size_t length),
    unsigned levels,
    bool (*update_private_key)(unsigned char *private_key, size_t len_private_key, void *context),
    void *context) {
    unsigned char key[8];
    if (levels != 1 || !generate_random(key, sizeof key)) return false;
    key[0] = 0;
    return update_private_key(key, sizeof key, context);
}

/* Where a program keeps the key, for a file: eight bytes and no more. */
static inline bool hss_store(const unsigned char *private_key, size_t len) {
    if (len != sizeof hss_state) return false;
    memcpy(hss_state, private_key, len);
    return true;
}

static inline unsigned hss_stored(unsigned at) { return hss_state[at % 8]; }

#endif
