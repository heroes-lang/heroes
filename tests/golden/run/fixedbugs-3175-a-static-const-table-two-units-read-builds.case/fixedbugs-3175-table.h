#ifndef FIXEDBUGS_3175_TABLE_H
#define FIXEDBUGS_3175_TABLE_H
#include <stdint.h>
static const int64_t table[4] = {10, 20, 30, 40};
static char *const nothing = 0;
static inline int64_t table_at(int64_t i) { return table[i & 3] + (nothing != 0); }
#endif
