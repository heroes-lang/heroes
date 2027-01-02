/* Three functions whose frames name three personalities, as a C++ library's, an Objective-C one's and a Rust one's do:
 * stand-ins, none of which any unwind asks here. Apple's linker gives an image three and refuses a fourth. On Windows
 * plain C. */
#include <stdint.h>
#define LA_C __attribute__((noinline, unused)) static
#if defined(_WIN32)
LA_C int64_t la_first(int64_t n) { return n + 1; }
LA_C int64_t la_second(int64_t n) { return n + 1; }
LA_C int64_t la_third(int64_t n) { return n + 1; }
#else
#include <unwind.h>
#if defined(__APPLE__)
#define LA_NAMES(p) ".cfi_personality 155, " p "\n"
#else
#define LA_NAMES(p) ".cfi_personality 27, " p "\n"
#endif
#if defined(__aarch64__)
#define LA_BODY "add x0, x0, #1\nret\n"
#else
#define LA_BODY "leaq 1(%rdi), %rax\nretq\n"
#endif
#define LA_LANGUAGE(name)                                                                                              \
    __attribute__((used)) static _Unwind_Reason_Code name##_answers(                                                   \
        int version, _Unwind_Action does, _Unwind_Exception_Class kind, struct _Unwind_Exception *raised,              \
        struct _Unwind_Context *at) __asm__(#name "_answers");                                                         \
    static _Unwind_Reason_Code name##_answers(int version, _Unwind_Action does, _Unwind_Exception_Class kind,          \
                                              struct _Unwind_Exception *raised, struct _Unwind_Context *at) {          \
        (void)version, (void)does, (void)kind, (void)raised, (void)at;                                                 \
        return _URC_CONTINUE_UNWIND;                                                                                   \
    }                                                                                                                  \
    __asm__(".text\n.p2align 4\n" #name "_asm:\n.cfi_startproc\n" LA_NAMES(#name "_answers") LA_BODY ".cfi_endproc\n"); \
    int64_t name(int64_t n) __asm__(#name "_asm")
LA_LANGUAGE(la_first);
LA_LANGUAGE(la_second);
LA_LANGUAGE(la_third);
#endif
