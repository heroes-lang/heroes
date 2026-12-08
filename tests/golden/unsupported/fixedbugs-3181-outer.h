/* Defect 3181, lane blk-msg, 2026-12-08: a header that reaches C++'s standard
   library through a header no group names. */
#include "fixedbugs-3181-inner.h"
int32_t box_area(int32_t w, int32_t h);
