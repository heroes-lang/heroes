/* Defect 3190, lane blk-msg2, 2026-12-08: a header of C, which includes a
   header clang finds neither reading C nor reading C++ and uses a type it
   would declare. Read with the missing header stood in for, C and C++ stop
   at the same line, so it is no header only C++ reads, and the header it
   needs is one to install. */
#include <stdint.h>
#include <fixedbugs_3190_found_nowhere.h>
static inline int32_t fixedbugs_3190_width(fixedbugs_3190_box *b) {
    return b == 0 ? 0 : 1;
}
