/* Defect 3407's header: functions of one parameter with a name and without,
   and a variadic one, whose wrong counts clang tells in four ways. */
#ifndef FIXEDBUGS_3407_ARITY_H
#define FIXEDBUGS_3407_ARITY_H
#include <stdint.h>

int64_t f3407_named(int64_t value);
int64_t f3407_unnamed(int64_t);
int64_t f3407_twice(int64_t value);
int64_t f3407_open(int64_t first, ...);

#endif
