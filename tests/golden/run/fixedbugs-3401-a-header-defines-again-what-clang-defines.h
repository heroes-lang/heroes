/* Defect 3401, 2026-12-23: two macros every clang defines before a unit's
   first line, each defined again here the way this header wants it.
   `__VERSION__` is clang's own name, a string, at every level;
   `__NO_INLINE__` is there at `-O0` alone, where a build judges a header's
   own code whatever level it builds at. The first is asked for before it is
   defined: the platform's definition stands until this header's. */
#ifdef __VERSION__
#define FIXEDBUGS_3401_STOOD 1
#else
#define FIXEDBUGS_3401_STOOD 0
#endif

#define __VERSION__ 7
#define __NO_INLINE__ 40

static inline int fixedbugs_3401_stood(void) { return FIXEDBUGS_3401_STOOD; }
static inline int fixedbugs_3401_version(void) { return __VERSION__; }
static inline int fixedbugs_3401_no_inline(void) { return __NO_INLINE__; }
