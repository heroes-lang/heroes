/* The three pointers `sqlite3.h` spells and gives no name, named, so that
 * `hero_sqlite3.hero` holds each as a handle of its own: a program holds what
 * C hands it as a `ptr` only where C says `void *` (spec section 13). */
#include <sqlite3.h>

/* What `SQLITE_TRANSIENT` points at, a destructor. */
typedef void rebel_sqlite3_destructor(void *);

/* The bytes `sqlite3_column_blob` answers, SQLite's own, read only. */
typedef const void rebel_sqlite3_bytes;

/* The text `sqlite3_prepare_v2` left unread, inside the text it was given. */
typedef const char rebel_sqlite3_text;
