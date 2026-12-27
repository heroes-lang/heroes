/* A library in C++, of the shapes one throws over a program in: its own exception's class, objects with destructors
 * in the frames it leaves, one caught and thrown again, and a function of the program's called while an exception is on
 * its way. Built and linked by the `runtime` suite (`tests/harness/thrown_over.hero`, defect 3520). */
extern "C" {
#include "hero_thrown.h"
}
#include <atomic>
#include <csetjmp>
#include <cstring>
#include <stdexcept>
#include <string>
#if defined(_MSC_VER)
#define APART __declspec(noinline)
#else
#define APART __attribute__((noinline))
#endif
namespace {
std::atomic<int64_t> destroyed{0};
struct refused : std::runtime_error {
    using std::runtime_error::runtime_error;
};
struct counted {
    volatile char held[40];
    counted() { held[0] = 1; }
    ~counted() { destroyed += held[0]; }
};
struct undoes {
    thrown_call_t undo;
    int64_t n;
    ~undoes() { destroyed += undo(n); }
};
APART int64_t between(thrown_call_t call, int64_t n) { return call(n) + 1; }
/* The functions a C jump passes over (defect 3530). A jump runs none of them; one that is caught or that ends the
 * program answers otherwise. On Windows the system's own jump unwinds them, so there every one is the plain one. */
thread_local std::jmp_buf home;
APART int64_t says_noexcept(thrown_call_t call, int64_t n) noexcept { return call(n) + 1; }
APART int64_t catches_all(thrown_call_t call, int64_t n) {
    try {
        return call(n) + 1;
    } catch (...) {
        return -7;
    }
}
APART int64_t catches_int(thrown_call_t call, int64_t n) {
    try {
        return call(n) + 1;
    } catch (int) {
        return -8;
    }
}
APART int64_t catches_beside(thrown_call_t call, int64_t n) {
    int64_t first = call(n);
    try {
        return first + call(n);
    } catch (...) {
        return -9;
    }
}
APART int64_t further_in(thrown_call_t call, int64_t how, int64_t n, int64_t apart) {
    if (apart > 0) {
        volatile int64_t got = further_in(call, how, n, apart - 1);
        return got + 1;
    }
#if defined(_WIN32)
    how = 0;
#endif
    switch (how) {
        case 1: return says_noexcept(call, n);
        case 2: return catches_all(call, n);
        case 3: return catches_int(call, n);
        case 4: return catches_beside(call, n);
        default: return between(call, n);
    }
}
}  // namespace
int64_t thrown_refuses(int64_t n) {
    if (n >= 0) throw refused(std::string((size_t)n, 'x'));
    return n;
}
int64_t thrown_caught(thrown_call_t call, int64_t n) {
    try {
        return call(n);
    } catch (std::exception const &e) {
        return 1000 + (int64_t)std::strlen(e.what());
    }
}
int64_t thrown_caught_above(thrown_call_t call, int64_t n) {
    try {
        return between(call, n);
    } catch (refused const &e) {
        return 1000 + (int64_t)std::strlen(e.what());
    }
}
int64_t thrown_through(thrown_call_t call, int64_t n) {
    counted one;
    return call(n) + one.held[0];
}
int64_t thrown_again(thrown_call_t call, int64_t n) {
    try {
        return call(n) + 1;
    } catch (std::logic_error const &) {
        return 0;
    } catch (std::runtime_error const &) {
        destroyed++;
        throw;
    }
}
int64_t thrown_undone(thrown_call_t call, thrown_call_t undo, int64_t n) {
    undoes one{undo, n};
    return call(n) + 1;
}
int64_t thrown_jumped_over(thrown_call_t call, int64_t how, int64_t n, int64_t apart) {
    if (setjmp(home) != 0) return 1000 + n;
    return further_in(call, how, n, apart);
}
int64_t thrown_leaps(int64_t n) {
    if (n >= 0) std::longjmp(home, 1);
    return n;
}
int64_t thrown_destroyed(void) { return destroyed.exchange(0); }
