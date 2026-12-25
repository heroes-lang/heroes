/* The program's own header: the lines the messages give, and the reads its
 * bodies ask of C. */
#ifndef FIXEDBUGS_3345_OWN_H
#define FIXEDBUGS_3345_OWN_H

#include "fixedbugs-3345-a-callback-written-as-its-message-says-is-the-header-s.h"

typedef unsigned char paired_key;
typedef unsigned char paired_value;
typedef const void compared_left;
typedef const void compared_right;
typedef char *rowed_values;
typedef const unsigned char made_make_result;
typedef const char named_name_result;

static inline uint8_t byte_of(const unsigned char *bytes, int32_t at) { return bytes[at]; }

static inline uint8_t key_of(const paired_key *key) { return *key; }

static inline uint8_t value_of(const paired_value *value) { return *value; }

static inline int32_t held_in(const box_t *it) { return it->held; }

static inline int32_t left_of(compared_left *left) { return *(const int32_t *)left; }

static inline int32_t right_of(compared_right *right) { return *(const int32_t *)right; }

static inline const char *text_at(char **values, int32_t at) { return values[at]; }

static inline const char *text_from(int32_t n) { return "x*yz" + n - 1; }

static inline const unsigned char *bytes_from(int32_t n) {
    static const unsigned char bytes[3] = {4, 5, 6};
    return bytes + n;
}

#endif
