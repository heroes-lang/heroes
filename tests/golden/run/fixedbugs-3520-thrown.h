/* fixedbugs-3520-thrown.h: a library that calls the program back and catches what is raised over it, as one written in
 * C++ does, with no C++ in it: a net builds C alone beside a case. What is raised goes through the platform's own
 * unwinder in both its passes, `_Unwind_RaiseException` in Linux and on macOS and `RaiseException` on Windows, and the
 * frame that catches is found by it as a `try` is: on Windows by `__except`, elsewhere by a function of assembly,
 * `th_catch`, whose personality answers for it. What it raises, plus 1000, is what the catching call returns, as if the
 * function it called had returned that. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
typedef int64_t (*th_call_t)(int64_t);
#define TH_C __attribute__((noinline, unused)) static
#if defined(_WIN32)
#include <windows.h>
#define TH_KIND 0xE0003520u
static _Thread_local int64_t th_value;
TH_C int64_t th_raise(int64_t n) {
    th_value = n;
    RaiseException(TH_KIND, 0, 0, NULL);
    return n;
}
TH_C int64_t th_catch(th_call_t call, int64_t n) {
    __try {
        return call(n);
    } __except (GetExceptionCode() == TH_KIND ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return th_value + 1000;
    }
}
#else
#include <unwind.h>
#define TH_KIND 0x4865726F33353230ull
struct th_raised {
    struct _Unwind_Exception head;
    int64_t value;
};
/* The catching frame's answers: yes to the first pass, and in the second its call returns what was raised. */
__attribute__((used)) static _Unwind_Reason_Code th_answers(int version, _Unwind_Action does, _Unwind_Exception_Class kind,
                                                            struct _Unwind_Exception *raised,
                                                            struct _Unwind_Context *at) __asm__("th_answers");
static _Unwind_Reason_Code th_answers(int version, _Unwind_Action does, _Unwind_Exception_Class kind,
                                      struct _Unwind_Exception *raised, struct _Unwind_Context *at) {
    (void)version;
    if (kind != TH_KIND) return _URC_CONTINUE_UNWIND;
    if ((does & _UA_SEARCH_PHASE) != 0) return _URC_HANDLER_FOUND;
    if ((does & _UA_HANDLER_FRAME) == 0) return _URC_CONTINUE_UNWIND;
    int64_t value = ((struct th_raised *)raised)->value;
    free(raised);
    _Unwind_SetGR(at, 0, (uintptr_t)(value + 1000));
    _Unwind_SetIP(at, _Unwind_GetIP(at));
    return _URC_INSTALL_CONTEXT;
}
#if defined(__APPLE__)
#define TH_ANSWERS ".cfi_personality 155, th_answers\n"
#else
#define TH_ANSWERS ".cfi_personality 27, th_answers\n"
#endif
#if defined(__aarch64__)
__asm__(".text\n.p2align 2\nth_catch_asm:\n.cfi_startproc\n" TH_ANSWERS
        "stp x29, x30, [sp, #-16]!\n.cfi_def_cfa_offset 16\n.cfi_offset w30, -8\n.cfi_offset w29, -16\n"
        "mov x29, sp\nmov x9, x0\nmov x0, x1\nblr x9\n"
        "ldp x29, x30, [sp], #16\n.cfi_def_cfa_offset 0\n.cfi_restore w29\n.cfi_restore w30\nret\n.cfi_endproc\n");
#else
__asm__(".text\n.p2align 4\nth_catch_asm:\n.cfi_startproc\n" TH_ANSWERS
        "pushq %rbp\n.cfi_def_cfa_offset 16\n.cfi_offset %rbp, -16\n"
        "movq %rsp, %rbp\nmovq %rdi, %rax\nmovq %rsi, %rdi\ncallq *%rax\n"
        "popq %rbp\n.cfi_def_cfa_offset 8\n.cfi_restore %rbp\nretq\n.cfi_endproc\n");
#endif
int64_t th_catch(th_call_t call, int64_t n) __asm__("th_catch_asm");
TH_C int64_t th_raise(int64_t n) {
    struct th_raised *one = aligned_alloc(_Alignof(struct th_raised), sizeof *one);
    *one = (struct th_raised){.head = {.exception_class = TH_KIND}, .value = n};
    _Unwind_Reason_Code why = _Unwind_RaiseException(&one->head);
    fprintf(stderr, "nothing caught %lld: %d\n", (long long)n, (int)why);
    abort();
}
#endif
/* The same caught one frame further out than the function that calls the program. */
static _Thread_local th_call_t th_next;
TH_C int64_t th_between(int64_t n) { return th_next(n) + 1; }
TH_C int64_t th_catch_above(th_call_t call, int64_t n) {
    th_next = call;
    return th_catch(th_between, n);
}
/* It calls the program and catches nothing. */
TH_C int64_t th_through(th_call_t call, int64_t n) { return call(n) + 1; }
/* It catches, and raises the same again. */
TH_C int64_t th_again(th_call_t call, int64_t n) {
    int64_t got = th_catch(call, n);
    return got < 1000 ? got : th_raise(got - 1000);
}
/* How far the process's peak of resident memory rose since it was last asked, in KiB, by `getrusage`, which only rises;
 * 0 on Windows. */
#if !defined(_WIN32)
#include <sys/resource.h>
#endif
TH_C int64_t th_rose(void) {
#if defined(_WIN32)
    return 0;
#else
    static int64_t before;
    struct rusage used;
    getrusage(RUSAGE_SELF, &used);
    int64_t now = (int64_t)used.ru_maxrss;
#if defined(__APPLE__)
    now /= 1024;
#endif
    int64_t rose = now - before;
    before = now;
    return rose;
#endif
}
/* How many threads to start where `n` are asked: a twentieth under AddressSanitizer, which keeps some 40 KiB for each
 * thread that ended and gives them back when it likes. */
TH_C int64_t th_threads(int64_t n) {
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
    return n / 20;
#endif
#endif
    return n;
}
