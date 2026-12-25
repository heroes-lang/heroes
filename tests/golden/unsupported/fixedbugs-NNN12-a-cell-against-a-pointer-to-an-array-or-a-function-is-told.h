/* Defect NNN12's case: pointers whose `*` stands inside a parenthesis. */
#include <stdint.h>
static inline void fill_grid(int32_t (*grid)[4]) { (*grid)[0] = 1; }
static inline void give_step(void (**out)(int32_t)) { *out = 0; }
static inline void take_step(void (*step)(int32_t)) { step(1); }
