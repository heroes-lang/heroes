#ifndef FIXEDBUGS_3175_ST_DEF_H
#define FIXEDBUGS_3175_ST_DEF_H
#include "fixedbugs-3175-st.h"
/* the one definition, in a header one module alone names */
int64_t counter = 0;
static inline int64_t st_def_present(void) { return 1; }
#endif
