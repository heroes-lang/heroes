/* Defect 3190, lane blk-msg2, 2026-12-08: a header only C++ reads, which
   includes a header clang finds neither reading C nor reading C++, as
   `<string>` is on a machine with no C++ standard library for the target,
   and then opens a `namespace`. */
#include <stdint.h>
#include <fixedbugs_3190_found_nowhere>
namespace fixedbugs_3190 {
int32_t box_area(int32_t w, int32_t h);
}
