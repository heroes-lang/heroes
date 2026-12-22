/* Defect 3362: one line feed written straight to descriptor 1, past C's
 * stdio and its buffer, for the two cases of a piece written with no newline
 * before a stack runs out. What stdout's buffer still holds when this runs
 * comes out after this line feed, or never. So a piece that reads before it
 * on stdout left stdio at its own call. Returns what the write returned, 1
 * where the line feed went out. */
#include <stdint.h>
#if defined(_WIN32)
#include <io.h>
static inline int64_t lf_past_stdio(void) { return (int64_t)_write(1, "\n", 1); }
#else
#include <unistd.h>
static inline int64_t lf_past_stdio(void) { return (int64_t)write(1, "\n", 1); }
#endif
