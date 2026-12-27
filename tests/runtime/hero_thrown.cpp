/* A library in C++, of the shapes one throws over a program in: its own exception's class, objects with destructors
 * in the frames it leaves, one caught and thrown again, and a function of the program's called while an exception is on
 * its way. Built and linked by rule 15 of the `runtime` suite (`tests/harness/thrown_over.hero`, defect 3520). */
extern "C" {
#include "hero_thrown.h"
}
#include <atomic>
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
int64_t thrown_destroyed(void) { return destroyed.exchange(0); }
