/* The header of the two cases panel 273's route (e) was refused by (defect
 * 3330, 2026-12-25): a routine of assembly that no frame description covers,
 * with TWO ENTRIES, its first byte, which saves two registers, and
 * `heroes_second`, a label past the saves for a caller that needs none, as a
 * hand-written routine may have.
 *
 * The route read such a routine from its first byte to the fault, summed what
 * it had pushed and taken, and looked for the return address above the sum.
 * Entered at the second label, the routine has pushed less than the sum says,
 * so the word read is one of its caller's own, never written, and what stands
 * there is an earlier call's: here the return address into the program's
 * `quiet`, which called the routine by its first byte and has returned. The
 * instruction before that address IS a direct call of the routine, so the
 * route's check passed, and the report named `quiet`. It was never built here:
 * these cases are green on the runtime of the tree, and red with the route.
 *
 * THE PLACE IS NOT LEFT TO CHANCE. By its first entry the routine keeps in
 * `heroes_left` the address its saves stood at; `heroes_enters` calls the
 * second one with the stack pointer moved so that the word the route reads is
 * that very return address. Should the saves not stand well below its frame,
 * it calls nothing and answers 0, and the case, which expects a report, is
 * red. The routine reads the address it is given: of null, or of the bottom
 * of its room, 3 KiB below the saves, so that of a recursion it is the one
 * that meets the end of the stack.
 *
 * On Darwin, whose ABI keeps a frame record in every function, the frame
 * register is zeroed, as defect 3324's header zeroes it, so no function is
 * named there either. On Windows, whose reports of these faults name no
 * function, plain C. */
#include <stdint.h>

/* How deep `under` goes: read from memory, so no level of optimisation
 * unfolds the descent. */
static __attribute__((noinline)) int64_t heroes_deep(void) {
    static volatile int64_t deep = 100;
    return deep;
}

/* An address the routine may read. */
static __attribute__((noinline)) int64_t heroes_word(void) {
    static int64_t word = 5;
    return (int64_t)(intptr_t)&word;
}

#if defined(_WIN32)

static __attribute__((noinline)) int64_t heroes_routine(int64_t at) { return *(volatile int64_t *)(intptr_t)at; }

static __attribute__((noinline)) int64_t heroes_enters(int64_t n) {
    volatile int64_t room[384];
    if (n == 0) return *(volatile int64_t *)(intptr_t)n;
    room[0] = n;
    return room[0];
}

#else

/* Where the first entry's saves stood: the lower of the two registers' on
 * AArch64, the return address above them on x86-64. */
__attribute__((used, visibility("hidden"))) uintptr_t heroes_left;

int64_t heroes_routine(int64_t at);
int64_t heroes_moved(uintptr_t at, uintptr_t sp);

/* `heroes_moved` enters the routine at its second label with the stack
 * pointer at `sp`; `bottom` is the stack pointer the routine reads with. */
static __attribute__((noinline)) int64_t heroes_enters(int64_t n) {
    uintptr_t here = (uintptr_t)__builtin_frame_address(0);
    if (heroes_left >= here || here - heroes_left < 1024) return 0;
#if defined(__x86_64__)
    uintptr_t sp = heroes_left - 8, bottom = sp - 8 - 3072;
#else
    uintptr_t sp = heroes_left, bottom = sp - 3072;
#endif
    return heroes_moved(n == 0 ? 0 : bottom, sp) + 1;
}

#if defined(__APPLE__) && defined(__aarch64__)

__asm__(".text\n.p2align 2\n.globl _heroes_routine\n_heroes_routine:\n"
        "mov x1, xzr\nstp x29, x30, [sp, #-16]!\n"
        "_heroes_second:\n"
        "sub sp, sp, #3072\nldr x0, [x0]\nadd sp, sp, #3072\ncbnz x1, 1f\n"
        "mov x9, sp\nadrp x10, _heroes_left@PAGE\nstr x9, [x10, _heroes_left@PAGEOFF]\n"
        "ldp x29, x30, [sp], #16\n1: ret\n");

__asm__(".text\n.p2align 2\n.globl _heroes_moved\n_heroes_moved:\n"
        "stp x29, x30, [sp, #-32]!\nstr x19, [sp, #16]\nmov x19, sp\n"
        "mov sp, x1\nmov x1, #1\nmov x29, xzr\nbl _heroes_second\n"
        "mov sp, x19\nldr x19, [sp, #16]\nldp x29, x30, [sp], #32\nret\n");

#elif defined(__aarch64__)

__asm__(".text\n.p2align 4\n.globl heroes_routine\n.hidden heroes_routine\n"
        ".type heroes_routine,%function\nheroes_routine:\n"
        "mov x1, xzr\nstp x29, x30, [sp, #-16]!\n"
        "heroes_second:\n"
        "sub sp, sp, #3072\nldr x0, [x0]\nadd sp, sp, #3072\ncbnz x1, 1f\n"
        "mov x9, sp\nadrp x10, heroes_left\nstr x9, [x10, :lo12:heroes_left]\n"
        "ldp x29, x30, [sp], #16\n1: ret\n.size heroes_routine, .-heroes_routine\n");

__asm__(".text\n.p2align 4\n.globl heroes_moved\n.hidden heroes_moved\n"
        ".type heroes_moved,%function\nheroes_moved:\n"
        "stp x29, x30, [sp, #-32]!\nstr x19, [sp, #16]\nmov x19, sp\n"
        "mov sp, x1\nmov x1, #1\nbl heroes_second\n"
        "mov sp, x19\nldr x19, [sp, #16]\nldp x29, x30, [sp], #32\nret\n"
        ".size heroes_moved, .-heroes_moved\n");

#elif defined(__x86_64__) && !defined(__APPLE__)

__asm__(".text\n.p2align 4\n.globl heroes_routine\n.hidden heroes_routine\n"
        ".type heroes_routine,@function\nheroes_routine:\n"
        "xorl %esi, %esi\npushq %rbp\npushq %rbx\n"
        "heroes_second:\n"
        "subq $3072, %rsp\nmovq (%rdi), %rax\naddq $3072, %rsp\ntestl %esi, %esi\njne 1f\n"
        "leaq 16(%rsp), %rcx\nmovq %rcx, heroes_left(%rip)\n"
        "popq %rbx\npopq %rbp\n1: retq\n.size heroes_routine, .-heroes_routine\n");

__asm__(".text\n.p2align 4\n.globl heroes_moved\n.hidden heroes_moved\n"
        ".type heroes_moved,@function\nheroes_moved:\n"
        "pushq %rbx\nmovq %rsp, %rbx\nmovq %rsi, %rsp\nmovl $1, %esi\n"
        "callq heroes_second\nmovq %rbx, %rsp\npopq %rbx\nretq\n"
        ".size heroes_moved, .-heroes_moved\n");

#else
#error "these cases write their routine of C for Linux on x86-64 and AArch64 and for Darwin on AArch64"
#endif

#endif
