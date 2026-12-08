/* Defect 3190, the shape beside, lane blk-msg2, 2026-12-08: a header of C
   that defines a struct and names it bare, the typedef standing in a header
   found nowhere. C++ reads a struct's tag as a type, so clang reading this
   as C++ reads it whole where reading it as C stops at the bare name. */
#include <stdint.h>
#include <fixedbugs_3190_types_found_nowhere.h>
struct fixedbugs_3190_box { int32_t w; int32_t h; };
fixedbugs_3190_box *fixedbugs_3190_box_new(void);
int32_t fixedbugs_3190_box_count(void);
