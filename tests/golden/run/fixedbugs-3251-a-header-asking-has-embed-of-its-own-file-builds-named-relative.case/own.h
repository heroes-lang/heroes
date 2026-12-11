/* The program's own header, asking after its own data file with
   `__has_embed`, quoted, which C searches for from this header's own folder
   first (defect 3251). A clang before 19 knows no `__has_embed` and answers
   as one that finds the file, so the case reads the same at the floor. */
#include <stdint.h>
#if defined(__has_embed)
#if __has_embed("data.bin")
#define OWN_FOUND 2
#else
#define OWN_FOUND 1
#endif
#else
#define OWN_FOUND 2
#endif
