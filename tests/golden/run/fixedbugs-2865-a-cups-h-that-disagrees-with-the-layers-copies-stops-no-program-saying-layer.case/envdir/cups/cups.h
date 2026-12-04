/* A cups.h that reads the system's, then widens cups_option_t past the
 * printing member's copy of it (defect 2865, panel 266). */
#include_next <cups/cups.h>
typedef struct { char *a; char *b; char *c; char *d; } hero_case_wide_option;
#define cups_option_t hero_case_wide_option
