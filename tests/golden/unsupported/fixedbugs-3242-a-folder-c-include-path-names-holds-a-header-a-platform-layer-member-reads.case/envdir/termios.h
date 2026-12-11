/* A termios.h foreign to the machine, found under C_INCLUDE_PATH ahead of the
 * system's: it reads the library's, then moves one constant, so a member of
 * the platform layer compiles and acts otherwise (defect 3242). */
#include_next <termios.h>
#undef TCSANOW
#define TCSANOW 2
