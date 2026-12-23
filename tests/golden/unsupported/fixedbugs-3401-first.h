/* Defect 3401: the first header to define again a macro clang defines. */
#define __VERSION__ 7
static inline int fixedbugs_3401_first(void) { return __VERSION__; }
