/* fixedbugs, defect 3177: a library's header of the program's own, declaring
 * the function the program binds. Never linked: the program is refused
 * before any unit compiles. */
#ifndef FIXEDBUGS_3177_ROOT_H
#define FIXEDBUGS_3177_ROOT_H
double root3177(double x);
#endif
