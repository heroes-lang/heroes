/* The header of the case beside it: C before 1999 had no `bool`, and a header
 * of that age makes its own, an `int` here and an enumeration there. Neither
 * is C's `_Bool`: each keeps the number it is handed. */
#undef bool
typedef int bool;
typedef enum { NO = -1, YES = 1 } yes_no;

static inline int lib_own(bool on) { return on; }
static inline int lib_answer(yes_no on) { return on; }
