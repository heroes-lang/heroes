/* A library whose functions take several parameters of each kind (defect
   3468). */
#ifndef HERO_FIXEDBUGS_3468_H
#define HERO_FIXEDBUGS_3468_H

#include <stdint.h>
#include <stdlib.h>

struct node {
    int value;
};

struct other {
    int value;
};

typedef void lib_each(int32_t at, uint32_t size, double part);

static struct node lib_node_1 = {1};
static struct other lib_other_2 = {2};

static inline struct node *lib_node(void) { return &lib_node_1; }
static inline struct other *lib_other(void) { return &lib_other_2; }
static inline int32_t lib_both(int32_t a, uint32_t b, double c, const char *d) { return a + (int32_t)b + (int32_t)c + (d[0] == 'a'); }
static inline int32_t lib_kept(const char *name, int32_t n) { return (name[0] == 'a') + n; }
static inline int32_t lib_met(const struct node *a, const struct other *b) { return a->value * 10 + b->value; }
static inline void lib_called(lib_each *first, lib_each *then, uint8_t times) {
    first(1, times, 0.5);
    then(2, times, 1.5);
}
static inline const char *lib_text(void) { return "none"; }
static inline void lib_free(const char *text) { free((void *)(uintptr_t)text); }
static inline void lib_lent(const char **first, const char **then) {
    *first = "one";
    *then = "two";
}

#endif
