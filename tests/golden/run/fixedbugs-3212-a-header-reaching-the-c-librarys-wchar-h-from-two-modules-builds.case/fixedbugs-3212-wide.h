/* Defect 3212, lane c-windows, 2026-12-09: a header of the program's own
   that reaches the C library's `wchar.h`. On Windows the SDK's `wchar.h`
   defines `_Avx2WmemEnabledWeakValue` `__declspec(selectany)` at its line
   209, so every unit reading it holds that definition, the runtime's unit
   too; no program wrote it. */
#ifndef FIXEDBUGS_3212_WIDE_H
#define FIXEDBUGS_3212_WIDE_H
#include <stdint.h>
#include <wchar.h>
static inline int32_t fixedbugs_3212_width(void) { return (int32_t)wcslen(L"four"); }
#endif
