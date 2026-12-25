/* A library that keeps nodes: the values a program may hold as constants of a
   handle's type, and the ones it may not (defect NNN18). */
#ifndef HERO_FIXEDBUGS_NNN18_NODES_H
#define HERO_FIXEDBUGS_NNN18_NODES_H

#include <stddef.h>

struct node {
    int value;
};

typedef void lib_done(int value);

static struct node lib_first = {1};
static struct node lib_second = {2};
static struct node lib_table[3] = {{10}, {11}, {12}};

/* Values: a null, a sentinel, addresses, and an object that never changes. */
#define LIB_NONE ((struct node *)0)
#define LIB_ALL ((struct node *)-1)
#define LIB_FIRST (&lib_first)
#define LIB_ROW (lib_table + 1)
#define LIB_DONE (&lib_ignore)
#define LIB_KEY ((void *)&lib_table[2])
static struct node *const lib_fixed = &lib_second;

static inline void lib_ignore(int value) { (void)value; }

/* No values: a variable, a macro over it, a call, a cell another variable
   picks, and an object another file fills. */
static struct node *lib_now = &lib_first;
static int lib_at = 0;
static inline struct node *lib_made(void) { return lib_now; }
extern struct node *const lib_elsewhere;
static void *lib_memory = &lib_first;
#define LIB_NOW lib_now
#define LIB_MADE lib_made()
#define LIB_PICKED (&lib_table[lib_at])

/* A number the program calls a node. */
static int lib_count = 3;

static inline void lib_turn(void) { lib_now = &lib_second; lib_memory = lib_now; }
static inline void *lib_key(void) { return &lib_table[2]; }
static inline int lib_value(const struct node *n) { return n->value; }
static inline struct node *lib_current(void) { return lib_now; }

#endif
