#ifndef FIXEDBUGS_3175_RD_H
#define FIXEDBUGS_3175_RD_H
#include "fixedbugs-3175-st.h"
static inline int64_t rd_get(void) { return st_get(); }
#endif
