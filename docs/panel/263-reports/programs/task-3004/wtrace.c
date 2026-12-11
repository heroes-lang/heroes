/* Task 3004's counter on Windows x86-64, `mcount.py`'s definition (panel
 * 263's R18, lane wincost's): for each pair of markers, the instructions the
 * thread executes from the one after `w_mark_a` returns to the call that
 * enters `w_mark_b`, that call not counted. Written again 2026-12-11 on lane
 * bpp-winedge's tracer (the Win32 debugging interface and the trap flag),
 * whose copy survived on the box, its markers made `wcost.h`'s functions in
 * place of its `int3`s.
 *
 *   wtrace.exe [-by] -- <program> <args...>
 *
 * The program runs under DEBUG_ONLY_THIS_PROCESS. Once its image is mapped,
 * dbghelp finds `w_mark_a` and `w_mark_b` in its .pdb and an `int3` is
 * written over `w_mark_a`'s first byte. At that breakpoint the byte is put
 * back, the return address read at the stack pointer, and the trap flag set
 * after every instruction (each EXCEPTION_SINGLE_STEP one instruction retired
 * by that thread in user mode; a system call's kernel work is not counted):
 * uncounted until the thread stands at the return address, then counted until
 * it stands at `w_mark_b`, the count less the call that entered it. The
 * `int3` is then written again for the next pair. `-by` tallies the third
 * pair's instructions by function, as `mcount by` does. Prints `pair K N`
 * for each pair, then `per callback` ((pair 2 - pair 1) / 100) where there
 * are three, or `calibration` where there are two. */
#include <windows.h>
#include <dbghelp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HBITS 18
#define HSIZE (1u << HBITS)
typedef struct {
    uint64_t rip;
    uint64_t count;
} Slot;
static Slot *table;

static Slot *slot(uint64_t rip) {
    uint32_t h = (uint32_t)((rip * 0x9E3779B97F4A7C15ull) >> (64 - HBITS));
    for (;;) {
        Slot *s = &table[h];
        if (s->rip == rip || s->rip == 0) {
            s->rip = rip;
            return s;
        }
        h = (h + 1) & (HSIZE - 1);
    }
}

typedef struct {
    char name[256];
    uint64_t count;
} Fn;
static Fn fns[4096];
static int nfns;
static HANDLE process;

static void name_of(uint64_t addr, char *out, size_t size) {
    char buf[sizeof(SYMBOL_INFO) + 512];
    SYMBOL_INFO *sym = (SYMBOL_INFO *)buf;
    memset(buf, 0, sizeof buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 500;
    DWORD64 disp = 0;
    if (SymFromAddr(process, addr, &disp, sym)) snprintf(out, size, "%s", sym->Name);
    else snprintf(out, size, "?");
}

static Fn *fn_of(const char *name) {
    for (int i = 0; i < nfns; i++)
        if (strcmp(fns[i].name, name) == 0) return &fns[i];
    if (nfns == 4096) return &fns[4095];
    Fn *f = &fns[nfns++];
    snprintf(f->name, sizeof f->name, "%s", name);
    f->count = 0;
    return f;
}

static int by_count(const void *a, const void *b) {
    const Fn *x = a, *y = b;
    return x->count < y->count ? 1 : x->count > y->count ? -1 : 0;
}

static uint64_t address_of(const char *name) {
    char buf[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO *sym = (SYMBOL_INFO *)buf;
    memset(buf, 0, sizeof buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    return SymFromName(process, name, sym) ? (uint64_t)sym->Address : 0;
}

static int poke(uint64_t at, unsigned char byte, unsigned char *old) {
    SIZE_T n = 0;
    if (old != NULL && !ReadProcessMemory(process, (void *)at, old, 1, &n)) return 0;
    if (!WriteProcessMemory(process, (void *)at, &byte, 1, &n)) return 0;
    FlushInstructionCache(process, (void *)at, 1);
    return 1;
}

static void path_of(HANDLE file, char *path) {
    char raw[MAX_PATH] = "";
    path[0] = 0;
    if (file == NULL || GetFinalPathNameByHandleA(file, raw, MAX_PATH, 0) == 0) return;
    const char *p = strncmp(raw, "\\\\?\\", 4) == 0 ? raw + 4 : raw;
    snprintf(path, MAX_PATH, "%s", p);
}

int main(int argc, char **argv) {
    int i = 1, by = 0;
    while (i < argc && strcmp(argv[i], "--") != 0) {
        if (strcmp(argv[i], "-by") == 0) {
            by = 1;
            i++;
            continue;
        }
        fprintf(stderr, "wtrace: unknown word %s\n", argv[i]);
        return 2;
    }
    if (i + 1 >= argc) {
        fprintf(stderr, "usage: wtrace [-by] -- program args...\n");
        return 2;
    }
    char cmd[8192] = "";
    for (int k = i + 1; k < argc; k++) {
        strcat(cmd, "\"");
        strcat(cmd, argv[k]);
        strcat(cmd, "\" ");
    }
    table = calloc(HSIZE, sizeof(Slot));
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, DEBUG_ONLY_THIS_PROCESS, NULL, NULL, &si, &pi)) {
        fprintf(stderr, "wtrace: CreateProcess failed %lu\n", GetLastError());
        return 2;
    }
    process = pi.hProcess;
    SymSetOptions(SYMOPT_UNDNAME);
    SymInitialize(process, NULL, FALSE);
    HANDLE threads[256];
    DWORD tids[256];
    int nthreads = 0, phase = 0, npairs = 0, exit_code = -1;
    uint64_t mark_a = 0, mark_b = 0, ret = 0, n = 0, pairs[64];
    unsigned char saved = 0;
    DWORD traced = 0;
    DEBUG_EVENT ev;
    for (;;) {
        if (!WaitForDebugEvent(&ev, INFINITE)) break;
        DWORD status = DBG_CONTINUE;
        switch (ev.dwDebugEventCode) {
        case CREATE_PROCESS_DEBUG_EVENT: {
            char path[MAX_PATH] = "";
            path_of(ev.u.CreateProcessInfo.hFile, path);
            SymLoadModuleEx(process, NULL, path[0] ? path : NULL, NULL,
                            (DWORD64)ev.u.CreateProcessInfo.lpBaseOfImage, 0, NULL, 0);
            threads[nthreads] = ev.u.CreateProcessInfo.hThread;
            tids[nthreads++] = ev.dwThreadId;
            if (ev.u.CreateProcessInfo.hFile) CloseHandle(ev.u.CreateProcessInfo.hFile);
            mark_a = address_of("w_mark_a");
            mark_b = address_of("w_mark_b");
            printf("wtrace: %s, w_mark_a %016llx, w_mark_b %016llx\n", path, (unsigned long long)mark_a,
                   (unsigned long long)mark_b);
            if (mark_a == 0 || mark_b == 0 || !poke(mark_a, 0xCC, &saved)) {
                printf("wtrace: no markers to break at (%lu)\n", GetLastError());
                TerminateProcess(process, 3);
            }
            break;
        }
        case CREATE_THREAD_DEBUG_EVENT:
            if (nthreads < 256) {
                threads[nthreads] = ev.u.CreateThread.hThread;
                tids[nthreads++] = ev.dwThreadId;
            }
            break;
        case LOAD_DLL_DEBUG_EVENT:
            if (ev.u.LoadDll.hFile) CloseHandle(ev.u.LoadDll.hFile);
            break;
        case EXIT_PROCESS_DEBUG_EVENT:
            exit_code = (int)ev.u.ExitProcess.dwExitCode;
            break;
        case EXCEPTION_DEBUG_EVENT: {
            DWORD code = ev.u.Exception.ExceptionRecord.ExceptionCode;
            uint64_t at = (uint64_t)ev.u.Exception.ExceptionRecord.ExceptionAddress;
            HANDLE th = NULL;
            for (int k = 0; k < nthreads; k++)
                if (tids[k] == ev.dwThreadId) th = threads[k];
            CONTEXT ctx;
            memset(&ctx, 0, sizeof ctx);
            ctx.ContextFlags = CONTEXT_CONTROL;
            if (code == EXCEPTION_BREAKPOINT && at == mark_a && phase == 0 && th != NULL) {
                poke(mark_a, saved, NULL);
                GetThreadContext(th, &ctx);
                ctx.Rip = mark_a;
                SIZE_T got = 0;
                ReadProcessMemory(process, (void *)ctx.Rsp, &ret, sizeof ret, &got);
                traced = ev.dwThreadId;
                phase = 1;
                ctx.EFlags |= 0x100;
                SetThreadContext(th, &ctx);
                break;
            }
            if (code == EXCEPTION_BREAKPOINT && phase == 0) break; /* the loader's */
            if (code == EXCEPTION_SINGLE_STEP && phase != 0 && ev.dwThreadId == traced) {
                GetThreadContext(th, &ctx);
                if (phase == 1) {
                    if (ctx.Rip == ret) {
                        phase = 2;
                        n = 0;
                        if (npairs == 2) {
                            memset(table, 0, HSIZE * sizeof(Slot));
                            slot(ctx.Rip)->count++;
                        }
                    }
                } else {
                    n++;
                    if (ctx.Rip == mark_b) {
                        if (npairs < 64) pairs[npairs] = n - 1;
                        npairs++;
                        phase = 0;
                        ctx.EFlags &= ~0x100u;
                        SetThreadContext(th, &ctx);
                        poke(mark_a, 0xCC, NULL);
                        break;
                    }
                    if (npairs == 2) slot(ctx.Rip)->count++;
                }
                ctx.EFlags |= 0x100;
                SetThreadContext(th, &ctx);
                break;
            }
            printf("  (exception %08lx at %016llx, %s chance)\n", code, (unsigned long long)at,
                   ev.u.Exception.dwFirstChance ? "first" : "second");
            status = DBG_EXCEPTION_NOT_HANDLED;
            break;
        }
        default:
            break;
        }
        ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, status);
        if (ev.dwDebugEventCode == EXIT_PROCESS_DEBUG_EVENT) break;
    }
    for (int k = 0; k < npairs && k < 64; k++) printf("pair %d %llu\n", k, (unsigned long long)pairs[k]);
    if (npairs >= 3) printf("per callback %.2f\n", (double)(pairs[2] - pairs[1]) / 100.0);
    if (npairs == 2) printf("calibration %llu %llu\n", (unsigned long long)pairs[0], (unsigned long long)pairs[1]);
    if (by && npairs >= 3) {
        nfns = 0;
        for (uint32_t h = 0; h < HSIZE; h++) {
            if (table[h].rip == 0) continue;
            char nm[300];
            name_of(table[h].rip, nm, sizeof nm);
            fn_of(nm)->count += table[h].count;
        }
        qsort(fns, (size_t)nfns, sizeof(Fn), by_count);
        for (int k = 0; k < nfns && k < 30; k++) printf("  %8llu %s\n", (unsigned long long)fns[k].count, fns[k].name);
    }
    printf("wtrace: exit %d (0x%x)\n", exit_code, (unsigned)exit_code);
    return 0;
}
