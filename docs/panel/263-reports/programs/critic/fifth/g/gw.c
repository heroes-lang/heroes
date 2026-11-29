/* The critic's fifth reading, beside lane bpp-win's g.c: which write into a guard of no access below an mmap'd stack
 * does this emulator deliver SIGSEGV for, on the alternate stack? argv[1]: 0 a `push`, 1 a `mov` below the stack
 * pointer, 2 a `call` (its return address); argv[2]: 1 runs it on the mmap'd stack, 0 on the thread's own stack at a
 * guard made below the current stack pointer. Prints the handler's line and exits 7, or "no fault" (exit 0). */
#define _GNU_SOURCE
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
static void handler(int sig, siginfo_t *si, void *ctx) {
    (void)ctx;
    char m[120];
    int k = snprintf(m, sizeof m, "handler: sig %d addr %p\n", sig, si->si_addr);
    (void)!write(2, m, (size_t)k);
    _exit(7);
}
static int mode;
__attribute__((noinline)) static void leafcall(void) { __asm__ volatile(""); }
__attribute__((noinline)) static void body(void) {
    /* rsp is 8 bytes into the stack's top (the call's return address); move it to the guard's edge and write. */
    if (mode == 0) __asm__ volatile("movq %%rsp, %%rbx\n movq %0, %%rsp\n pushq %%rax\n movq %%rbx, %%rsp\n" : : "r"(getenv("EDGE") ? (char *)strtoull(getenv("EDGE"), 0, 16) : 0) : "rbx", "memory");
}
int main(int argc, char **argv) {
    mode = argc > 1 ? atoi(argv[1]) : 0;
    stack_t alt = {.ss_sp = malloc(256 << 10), .ss_size = 256 << 10, .ss_flags = 0};
    sigaltstack(&alt, NULL);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, NULL);
    size_t guard = 64 << 10, size = 256 << 10;
    char *map = mmap(NULL, guard + size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    mprotect(map, guard, PROT_NONE);
    char *edge = map + guard; /* the lowest byte of the stack; below it, no access */
    if (mode == 0) __asm__ volatile("movq %%rsp, %%rbx\n movq %0, %%rsp\n pushq %%rax\n movq %%rbx, %%rsp\n" : : "r"(edge) : "rbx", "rax", "memory");
    if (mode == 1) __asm__ volatile("movq %%rsp, %%rbx\n movq %0, %%rsp\n movq %%rax, -8(%%rsp)\n movq %%rbx, %%rsp\n" : : "r"(edge) : "rbx", "rax", "memory");
    if (mode == 2) __asm__ volatile("movq %%rsp, %%rbx\n movq %0, %%rsp\n call *%1\n movq %%rbx, %%rsp\n" : : "r"(edge), "r"(leafcall) : "rbx", "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "memory");
    printf("no fault, mode %d\n", mode);
    (void)body;
    return 0;
}
