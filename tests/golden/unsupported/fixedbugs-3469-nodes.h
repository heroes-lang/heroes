/* A library that keeps nodes: what a program may not hold as a constant of a
   handle's type (defect 3469). */
#ifndef HERO_FIXEDBUGS_3469_NODES_H
#define HERO_FIXEDBUGS_3469_NODES_H

#include <stddef.h>

struct node {
    int value;
};

typedef void lib_done(int value);
typedef const struct node node_view;

static struct node lib_first = {1};
static struct node lib_second = {2};
static struct node lib_table[3] = {{10}, {11}, {12}};

/* No values: a variable, one to nodes nobody writes through, one a device
   writes, one inside a function; a macro over a variable, a call, a cell a
   variable picks, an object of each thread's own, one another file fills, and
   one that ends with the function reading it. */
static struct node *lib_now = &lib_first;
static node_view *lib_view = &lib_first;
static struct node *volatile lib_watched = &lib_first;
static struct node *const volatile lib_register = &lib_first;
static _Thread_local struct node lib_mine;
static int lib_at = 0;
static void *lib_memory = &lib_first;
extern struct node *const lib_elsewhere;
static inline struct node *lib_made(void) { return lib_now; }
static inline struct node **lib_cell(void) { static struct node *held = &lib_first; return &held; }
#define LIB_NOW lib_now
#define LIB_MADE lib_made()
#define LIB_PICKED (&lib_table[lib_at])
#define LIB_MINE (&lib_mine)
#define LIB_HELD (*lib_cell())
#define LIB_SPARE (&(struct node){7})
#define LIB_ROWS ((struct node *)(struct node[]){{7}, {8}})

/* A number the program calls a node. */
static int lib_count = 3;

#define LIB_FIRST (&lib_first)

#endif
