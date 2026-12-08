#ifndef FIXEDBUGS_3179_BASE_H
#define FIXEDBUGS_3179_BASE_H
#include <stdio.h>
__attribute__((constructor)) static void base_init(void) { fputs("base_init ran\n", stderr); }
#endif
