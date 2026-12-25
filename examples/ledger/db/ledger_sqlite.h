/* One name `sqlite3.h` does not give: what `SQLITE_TRANSIENT` points at, a
 * destructor, so `sqlite.hero` holds the constant as a handle of its own. A
 * `ptr` is C's `void *` and nothing else (spec section 13). */
#include <sqlite3.h>

typedef void ledger_destructor(void *);
