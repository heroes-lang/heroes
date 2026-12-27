/* A library that keeps nodes: the values a program holds as constants of a
   handle's type, and what it reads through a function (defect 3469). */
#ifndef HERO_FIXEDBUGS_3469_H
#define HERO_FIXEDBUGS_3469_H

#include <stddef.h>

struct node {
    int value;
};

typedef void lib_done(int value);
typedef struct node *node_ref;

static struct node lib_first = {1};
static struct node lib_second = {2};
static struct node lib_table[3] = {{10}, {11}, {12}};

/* Values: a null, a sentinel, addresses, and pointers that never change, alone,
   under a typedef, in a table and in a struct. */
#define LIB_NONE ((struct node *)0)
#define LIB_ALL ((struct node *)-1)
#define LIB_FIRST (&lib_first)
#define LIB_ROW (lib_table + 1)
#define LIB_DONE (&lib_ignore)
#define LIB_KEY ((void *)&lib_table[2])
static struct node *const lib_fixed = &lib_second;
static const node_ref lib_reference = &lib_second;
static struct node *const lib_both[2] = {&lib_first, &lib_second};
static const struct { struct node *kept; } lib_box = {&lib_second};
#define LIB_CHOSEN lib_both[1]
#define LIB_BOXED lib_box.kept

/* No value: the variable `lib_turn` moves, read by `lib_current`. */
static struct node *lib_now = &lib_first;

static inline void lib_ignore(int value) { (void)value; }
static inline void *lib_key(void) { return &lib_table[2]; }
static inline void lib_turn(void) { lib_now = &lib_second; }
static inline int lib_value(const struct node *n) { return n->value; }
static inline struct node *lib_current(void) { return lib_now; }
static inline struct node *lib_spare(void) { static struct node value = {7}; return &value; }
static inline struct node *lib_rows(void) { static struct node value[] = {{7}, {8}}; return value; }

#endif
