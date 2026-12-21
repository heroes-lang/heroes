/* Defect 3340, lane dt-musl, 2026-12-21: an external overload, marked
   `overloadable`, in a header two modules bind. Its symbol is mangled and
   still one symbol, so each unit holds a definition of it and the link
   would find two. */
#ifndef FIXEDBUGS_3340_SHARED_H
#define FIXEDBUGS_3340_SHARED_H
#include <stdint.h>
__attribute__((__overloadable__)) int32_t fixedbugs_3340_shared(int32_t x) { return x + 1; }
static inline int32_t fixedbugs_3340_door(void) { return fixedbugs_3340_shared(1); }
#endif
