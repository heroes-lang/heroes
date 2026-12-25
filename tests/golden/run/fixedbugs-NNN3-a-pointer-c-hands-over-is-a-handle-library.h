/* The library of defect NNN3's case, which hands the program a pointer to
   something of its own at every place C can: the header
   `tests/golden/unsupported/fixedbugs-NNN3-pointers.h`, and a struct whose
   text may be null. */
#pragma once
#include <stdint.h>
struct node { int32_t value; struct node *next; };
typedef void on_done(int32_t);
typedef struct entry { struct node *head; int32_t *counts; void (*done)(int32_t); struct node *two[2]; void *user; } entry;
typedef struct item { int32_t kind; union { struct node *node; int64_t n; } as; } item;
#define item_node as.node
#define LIB_DONE ((void (*)(int32_t))-1)
static struct node lib_held = { 7, 0 };
static int32_t lib_counts[2] = { 3, 4 };
static inline void lib_said(int32_t n) { (void)n; }
static inline struct node *lib_node(void) { return &lib_held; }
static inline const void *lib_blob(void) { return lib_counts; }
static inline int32_t *lib_numbers(void) { return lib_counts; }
static inline void (*lib_handler(void))(int32_t) { return lib_said; }
static inline void *lib_memory(void) { return lib_counts; }
static inline int32_t lib_value(const struct node *n) { return n ? n->value : -1; }
static inline int32_t lib_first(const void *blob) { return *(const int32_t *)blob; }
static inline int32_t lib_handled(void (*f)(int32_t)) { return f == lib_said ? 1 : f == LIB_DONE ? 2 : 0; }
static inline void lib_open(struct node **out) { *out = &lib_held; }
static inline void lib_peek(const void **out) { *out = lib_counts; }
static inline void lib_swap(void (**out)(int32_t)) { *out = lib_said; }
static inline const char *lib_no_text(void) { return 0; }
static inline void lib_text(const char **out) { *out = "text"; }
static inline void lib_room(void **out) { *out = lib_counts; }
static inline entry lib_entry(void) { return (entry){ &lib_held, lib_counts, lib_said, { &lib_held, 0 }, lib_counts }; }
static inline item lib_item(void) { item i = { 1, { &lib_held } }; return i; }
typedef struct note { char *text; const char *label; } note;
static inline int32_t lib_noted(note n) { return !n.text && !n.label; }
