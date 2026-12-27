/* The C interface of a library written in C++ (`hero_thrown.cpp`): it calls the program back, throws where the program
 * calls it, and catches what is thrown over the program's functions. */
#include <stdint.h>
typedef int64_t (*thrown_call_t)(int64_t);
/* Throws, its message `n` characters long. */
int64_t thrown_refuses(int64_t n);
/* Calls back and catches in the same function: 1000 and the message's length where one was thrown. */
int64_t thrown_caught(thrown_call_t call, int64_t n);
/* The same, caught one function further out. */
int64_t thrown_caught_above(thrown_call_t call, int64_t n);
/* Calls back, catching nothing; an object of this function's is destroyed on the way out. */
int64_t thrown_through(thrown_call_t call, int64_t n);
/* Catches, and throws the same again. */
int64_t thrown_again(thrown_call_t call, int64_t n);
/* Calls back, and calls `undo` back as an object of its own is destroyed, on the way out of an exception too. */
int64_t thrown_undone(thrown_call_t call, thrown_call_t undo, int64_t n);
/* Calls back from the function `how` names, `apart` plain ones further in, and lands a C `longjmp` of
 * `thrown_leaps`: 1000 and `n`. 0 is plain, 1 says `noexcept`, 2 catches everything, 3 catches an `int`, 4 calls
 * twice, the second time where it catches everything. None has an object to destroy, so C++ defines the jump. */
int64_t thrown_jumped_over(thrown_call_t call, int64_t how, int64_t n, int64_t apart);
int64_t thrown_leaps(int64_t n);
/* How many objects of the library's were destroyed since this was last asked. */
int64_t thrown_destroyed(void);
