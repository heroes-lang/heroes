// Numbers, an enumeration and a callback whose names are above ASCII.
#pragma once
#include <stdint.h>
typedef int32_t númeroo;
typedef enum été { COLD_DAY = -4, WARM_DAY = 4 } été;
typedef void (*pour_chaqueé)(númeroo, été);
struct holder { númeroo two[2]; été day; };
static inline void lib_fill(númeroo *é, été *è) { *é = 5; *è = WARM_DAY; }
static inline númeroo lib_sum(const númeroo *é, númeroo è) { númeroo s = 0; for (númeroo i = 0; i < è; i++) s += é[i]; return s; }
static inline été lib_day(été é) { return é; }
static inline été lib_night(été é) { return é; }
static inline struct holder lib_holder(void) { struct holder é = {{1, 2}, WARM_DAY}; return é; }
static inline void lib_each(pour_chaqueé é) { é(1, WARM_DAY); }
