/* Defines `lib.h`'s switch and includes it through the folder `sub` and back
 * out of it, `sub/../lib.h`, which `clang -M` lists as written (defect 3203). */
#define WANT_EXTRA 1
#include "sub/../lib.h"
