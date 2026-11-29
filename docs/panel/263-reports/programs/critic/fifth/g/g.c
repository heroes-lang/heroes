/* Lane bpp-win: does this emulator deliver SIGSEGV, on the alternate stack, for a recursion that runs off a stack
 * of mmap's own into the 64 KiB of no access below it, as route (b'')'s runtime stacks are made? */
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
__attribute__((noinline)) static long walk(long n) {
    if (n == 0) return 1;
    long r = walk(n - 1);
    return r * 3 % 1000003 + n % 7;
}
static long result;
static long depth;
__attribute__((noinline)) static void body(void) { result = walk(depth); }
int main(int argc, char **argv) {
    depth = argc > 1 ? atol(argv[1]) : 100000;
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
    char *top = map + guard + size;
    __asm__ volatile("movq %%rsp, %%rbx\n movq %0, %%rsp\n call *%1\n movq %%rbx, %%rsp\n" : : "r"(top), "r"(body) : "rbx", "memory", "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11");
    printf("returned %ld\n", result);
    return 0;
}
