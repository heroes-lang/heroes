/* A library that keeps its texts in C's other kinds of byte: a field of each,
 * a struct inside a struct, a union's member, and a constant. */
#ifndef FIXEDBUGS_3461_H
#define FIXEDBUGS_3461_H

struct label {
    const unsigned char *name;
    signed char *unit;
    char *note;
    const char *plain;
};

struct shelf {
    int row;
    struct label tag;
};

typedef union {
    const unsigned char *text;
    long long number;
} Cell;

static signed char lib_unit[3] = {'k', 'g', 0};
static char lib_note[4] = "new";

static inline struct label lib_label(void)
{
    struct label made = {(const unsigned char *)"flour", lib_unit, lib_note, "plain"};
    return made;
}

static inline struct shelf lib_shelf(int row)
{
    struct shelf made = {row, lib_label()};
    return made;
}

static inline Cell lib_cell(void)
{
    Cell made;
    made.text = (const unsigned char *)"cell";
    return made;
}

static inline const char *lib_word(int n) { return n == 0 ? "sugar" : "salt"; }

static inline int lib_first(const struct label *l) { return l->name[0] + l->note[0]; }

#define LIB_VERSION ((const unsigned char *)"1.2")

#endif
