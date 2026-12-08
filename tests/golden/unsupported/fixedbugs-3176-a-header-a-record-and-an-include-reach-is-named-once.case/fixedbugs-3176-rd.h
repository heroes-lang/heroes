#ifndef FIXEDBUGS_3176_RD_H
#define FIXEDBUGS_3176_RD_H
#include "fixedbugs-3176-st.h"
static inline int64_t rd_get(void) { return counter; }
#endif
