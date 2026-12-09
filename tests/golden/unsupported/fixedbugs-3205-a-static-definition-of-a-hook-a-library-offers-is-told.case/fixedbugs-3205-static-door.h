/* Defines Darwin's C library's hook `_os_debug_log_redirect_func`, which
 * `libsystem_c.tbd` defines weak, `static`, so no use of the library's
 * reaches it; and the door the group binds (defect 3205). */
static _Bool _os_debug_log_redirect_func(const char *message) { (void)message; return 1; }
static inline long long door_one(void) { return 1; }
