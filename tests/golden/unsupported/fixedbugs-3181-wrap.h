/* Defect 3181, lane blk-msg, 2026-12-08: a C++ header, as snappy's `snappy.h`
   is, which includes C++'s `<string>`, a header clang finds only when it reads
   C++. */
#include <stdint.h>
#include <string>
int32_t box_area(int32_t w, int32_t h);
