# Panel 263's blind reading: the programs as the readers get them, made from the tree's goldens and the sitting's
# programs at 624d49c24, every leading comment replaced by a description of what the C does, every anchor asserted once.
# usage: python3 -I make_programs.py <lane root> <scratch src> <out dir>
import os, re, sys
lane, src, out = sys.argv[1], sys.argv[2], sys.argv[3]
G = os.path.join(lane, 'tests/golden/run')
def rd(p): return open(p).read()
def sub(t, old, new):
    assert t.count(old) == 1, (old[:80], t.count(old))
    return t.replace(old, new)
def head_comment(t):
    assert t.startswith('/*'), t[:40]
    end = t.index('*/') + 2
    return t[end:]
def wr(name, text):
    open(os.path.join(out, name), 'w').write(text)

# ---- t1: sw.h, from the 2871 header, shapes 7 and 8 added (the two controls)
sw = head_comment(rd(os.path.join(G, 'fixedbugs-2871-a-handler-switching-contexts-inside-a-switch.h')))
sw = '''/* sw.h: a signal handler of C's that switches contexts with the C library's `getcontext`, `makecontext`,
 * `swapcontext` and `setcontext`. `sw_run(shape, cb)` installs a handler for SIGUSR1, makes two coroutines, each on a
 * 256 KiB stack from `malloc` whose context's signal mask lets SIGUSR1 through, raises SIGUSR1 itself, and at its end
 * calls the program's `cb` once, on the thread's own stack and outside any handler, returning what `cb` returns. The
 * C library's `setcontext`, and `swapcontext`, which ends the same way, install the target context's signal mask
 * before they load its registers, so where SIGUSR1 is raised while blocked and the program then switches to a context
 * whose mask lets it through, the handler runs inside that switch, on the stack being left, every time.
 *   shape 0: SIGUSR1 raised while blocked; the program `swapcontext`s from home to the first coroutine, and the
 *     handler, run inside that switch, `swapcontext`s saving into the first coroutine's context and entering the
 *     second coroutine, which `swapcontext`s back into the context the handler saved.
 *   shape 1: as shape 0, the program's switch a `setcontext` to the first coroutine after a `getcontext` of home.
 *   shape 2: as shape 0, and the handler instead `setcontext`s to home, the context the program's `swapcontext`
 *     saves into.
 *   shape 3: as shape 0, and the handler switches nothing: it adds one to a count.
 *   shape 4: SIGUSR1 raised while not blocked, outside any switch; the handler `swapcontext`s saving into a third
 *     context and entering the second coroutine, which `swapcontext`s back to it.
 *   shape 5: as shape 0, and the handler instead does what shape 4's does, naming no context of the program's switch.
 *   shape 6: shape 0 with the handler run on an alternate signal stack the program gives (`sigaltstack`,
 *     `SA_ONSTACK`).
 *   shape 7: shape 4 with the handler run on an alternate signal stack, as in shape 6.
 *   shape 8: SIGUSR1 raised while blocked; the program `swapcontext`s to the first coroutine with SIGUSR1 kept
 *     blocked in that coroutine's mask, the coroutine goes home, and the program then unblocks SIGUSR1, outside any
 *     switch; the handler does what shape 0's does, saving into the first coroutine's context and entering the second.
 * Each coroutine's body notes that it ran. `cb` is given the first coroutine's note plus the count (shapes 0 to 3, 5
 * and 6), the second coroutine's note (shapes 4 and 7), or the two notes added (shape 8). */''' + sw
sw = sub(sw, '/* The coroutine the interrupted switch was entering: it notes it ran and\n * goes home. */',
         '/* The first coroutine: it notes it ran and goes home. */')
sw = sub(sw, '/* The coroutine the handler\'s own switch enters: it notes it ran and goes\n * back to the handler, through the context the handler saved into. */',
         '/* The second coroutine, which the handler\'s switch enters: it notes it ran and goes back to the handler,\n * through the context the handler saved into. */')
sw = sub(sw, '    } else if (sw_shape == 0 || sw_shape == 1 || sw_shape == 6) {',
             '    } else if (sw_shape == 0 || sw_shape == 1 || sw_shape == 6 || sw_shape == 8) {')
sw = sub(sw, '    if (shape == 6) {\n        stack_t alt;', '    if (shape == 6 || shape == 7) {\n        stack_t alt;')
sw = sub(sw, '    if (shape == 4) {\n        raise(SIGUSR1);\n        return cb(sw_inner_ran);\n    }',
             '    if (shape == 4 || shape == 7) {\n        raise(SIGUSR1);\n        return cb(sw_inner_ran);\n    }\n'
             '    if (shape == 8) {\n        sigaddset(&sw_co.uc_sigmask, SIGUSR1);\n        sigprocmask(SIG_BLOCK, &usr1, NULL);\n'
             '        raise(SIGUSR1);\n        swapcontext(&sw_home, &sw_co);\n        sigprocmask(SIG_UNBLOCK, &usr1, NULL);\n'
             '        return cb(sw_co_ran + sw_inner_ran);\n    }')
wr('sw.h', sw)
for i, shape in enumerate(range(9), start=1):
    wr(f'p{i}.hero', f'''extern "sw.h"
    function sw_run(shape: i32, cb: (function(i64) -> i64)) -> i64

function answer(n: i64) -> i64
    print("answer ran for ", n)
    return n * 10

function main()
    print("p{i}: ", sw_run(shape: {shape}, cb: answer))
''')

# ---- t1: gt.h, the critic's (second reading), its comments replaced, no line of code changed
gt = head_comment(rd(os.path.join(src, 'evidence/docs/panel/263-reports/programs/critic/second/gt.h')))
gt = '''/* gt.h: a preemptive green-thread scheduler in C. Three threads, each a context made by `makecontext` on a 128 KiB
 * stack from `malloc`, each a loop that counts and yields to the next thread by `swapcontext`; a SIGALRM every 50
 * microseconds (`setitimer`), whose handler also switches to the next thread, by `swapcontext` from inside the
 * handler. After `seconds`, the threads stop and the scheduler returns to `gt_run`'s caller.
 *   mode 0: nothing is masked: the signal can arrive while a thread's own yield is inside its `swapcontext`.
 *   mode 1: each yield blocks SIGALRM around its `swapcontext`.
 *   mode 2: the handler only counts, and switches nothing.
 *   mode 3: mode 1, and each thread's first context is made with SIGALRM blocked in its mask.
 *   mode 4: mode 3, and each thread unblocks SIGALRM once it starts running, so the handler switches away from a
 *     thread between its yields, and never while a yield is inside its `swapcontext`.
 * Each thread keeps a magic word on its own frame and checks it, and which thread is current, after every switch.
 * `gt_run` prints the counts to standard error and returns how many checks failed (0 where every check held).
 * `gt_mode_asked` reads a mode from the environment variable GT_MODE. */''' + gt
gt = sub(gt, '''        /* mode 4 (the critic's, second reading): mode 3, and each thread unblocks SIGALRM once it runs, so the handler
         * preempts it between its switches and never inside one: a correct preemptive discipline. */''',
             '''        /* mode 4: each thread unblocks SIGALRM once it runs. */''')
wr('gt.h', gt)
for i, mode in ((10, 0), (11, 4)):
    wr(f'p{i}.hero', f'''extern "gt.h"
    function gt_run(mode: i64, seconds: i64) -> i64

function main()
    print("p{i}: checks failed ", gt_run(mode: {mode}, seconds: 2))
''')

# ---- t2: canary.h, from the counting canary golden
ca = head_comment(rd(os.path.join(G, 'fixedbugs-2913-counting-canary.h')))
ca = '''/* canary.h: a coroutine, made by `makecontext`, runs the program's function `cb(n)` on a 256 KiB stack C gives it,
 * and the 256 KiB just below that stack are filled with the byte 0xA5 first, so what is written below the stack can
 * be counted afterwards.
 *   `canary_run(kind, cb, n, leave)`: kind 4, the stack is the upper half of a 512 KiB block from `malloc`; kind 6,
 *     the upper half of a 512 KiB array that is static in this header. Where `leave` is not 0, the coroutine's entry
 *     first uses its stack down to `leave` bytes above the stack's lowest byte, then calls `cb`. Returns what
 *     `cb(n)` returned.
 *   `canary_below()`: how many bytes below the last run's stack no longer read 0xA5.
 *   `canary_below_reach()`: how far below the last run's stack the lowest such byte stands, in bytes, rounded up
 *     to 16.
 *   `raise` and `abort` are defined by this header for the whole program: before they send the signal, they count
 *     the bytes below the current run's stack that no longer read 0xA5, and where there are any, print
 *     `canary: <count> bytes below the stack were written before the stop` and end the program with exit code 99.
 *   `canary_again(n)`: C between two calls of the program's: a C function with 64 bytes of locals that calls the
 *     current `cb` with `n - 1`.
 *   `canary_c_deep(n)`: C's own recursion, `n` levels of a C function with 64 bytes of locals a level. 2,600 levels
 *     take more than the 256 KiB stack at every build, and less than 512 KiB.
 *   `canary_c_alone(n)`: runs `canary_c_deep(n)` again with C calling it directly, on a fresh coroutine of the same
 *     size, its outermost frame where the last run's stood, and returns how far below that stack it wrote, as
 *     `canary_below_reach` measures it.
 *   `canary_deep()`, `canary_room()` and `canary_d_n()`: constants of this header, a depth and a room in bytes set
 *     for each platform and build, and 2,600. */''' + ca
ca = sub(ca, '''/* Shape D's depth: past the stack at every build, within the canary's 256 KiB below it. */
''', '')
ca = sub(ca, 'how far below it writes, for shape D. */', 'how far below it writes. */')
wr('canary.h', ca)

# ---- t2: shared.h, park.h, hop.h, own.h
sh = head_comment(rd(os.path.join(G, 'fixedbugs-2913-shared-stack-coroutines.h')))
sh = '''/* shared.h: a shared-stack coroutine library. Two coroutines, made by `makecontext`, run on one 256 KiB block C
 * took from `malloc`, round-robin, from a scheduler context. `csh_run(f)` runs `f(0)` and `f(1)` as the two
 * coroutines and returns `f(0) * 10000 + f(1)`. `csh_yield()`, called from inside `f`, notes the address of its own
 * frame (less 16 KiB of room) and `swapcontext`s to the scheduler; before the scheduler resumes the other coroutine,
 * it copies the running coroutine's part of the block, from that noted address to the block's top, out to memory of
 * its own, and copies the other's saved part back in. `csh_needstack(n)` reads the address of its own frame and,
 * where that is not inside the block with at least `n + 256` bytes of the block below it, prints
 * `task stack overflow` and calls `abort`; else it returns how many bytes of the block stand below its frame. */''' + sh
wr('shared.h', sh)
pk = head_comment(rd(os.path.join(G, 'fixedbugs-2913-coroutines-c-never-resumes.h')))
pk = '''/* park.h: `held_run(cb, n)` starts n coroutines one after another, each made by `makecontext` on a 4 MiB stack C
 * takes from `malloc`; each calls the program's `cb(k)`, and `cb` calls `held_yield`, which `swapcontext`s back to
 * the main context from inside that call. No coroutine is ever resumed: its stack and its context are kept, and the
 * program goes on. `held_run` returns n. */''' + pk
wr('park.h', pk)
hp = head_comment(rd(os.path.join(G, 'fixedbugs-2913-a-callback-resumed-on-another-thread.h')))
hp = '''/* hop.h: `xr_run(f)` makes a coroutine (`makecontext`, a 256 KiB stack from `malloc`) and enters it from the main
 * thread; the coroutine calls `f(7)`, and `f` calls `xr_yield`, which `swapcontext`s back to the main thread from
 * inside that call. Then a thread C starts with `pthread_create` `swapcontext`s to the coroutine's context, so
 * `xr_yield` returns into `f` on that thread, and `f` goes on and returns there; the coroutine's end goes back to
 * that thread through `uc_link`, the thread returns, and `xr_run` joins it and returns what `f` returned (-1 if it
 * never returned). */''' + hp
wr('hop.h', hp)
ow = head_comment(rd(os.path.join(src, 'evidence-fifth/docs/panel/263-reports/programs/critic/fifth/p/xe/xe.h')))
ow = '''/* own.h: `xe_run(f)` starts a thread with `pthread_create`, which calls the program's `f(7)`; `xe_run` joins it
 * and returns what `f` returned (-1 if it never returned). */''' + ow
wr('own.h', ow)

# ---- t2: the programs, each golden's code with its comments taken out and its header renamed
def body(name, header, new_header):
    t = rd(os.path.join(G, name + '.hero'))
    lines = [l for l in t.split('\n') if not l.startswith('#')]
    t = '\n'.join(lines).lstrip('\n')
    return sub(t, f'extern "{header}"', f'extern "{new_header}"')
CAN = 'fixedbugs-2913-counting-canary.h'
wr('q1.hero', body('fixedbugs-2913-c-recursing-under-a-callback-writes-what-c-alone-writes', CAN, 'canary.h'))
wr('q2.hero', body('fixedbugs-2913-a-c-and-heroes-alternation-and-a-callback-with-little-room-run-right-as-deep-as-the-base-ran-them', CAN, 'canary.h'))
wr('q3.hero', body('fixedbugs-2913-a-callback-recursing-past-a-coroutines-malloc-stack-is-told-with-nothing-written-below', CAN, 'canary.h'))
wr('q4.hero', body('fixedbugs-2913-a-callback-recursing-within-a-coroutines-malloc-stack-returns-right-with-nothing-written-below', CAN, 'canary.h'))
wr('q5.hero', body('fixedbugs-2913-a-callback-recursing-past-a-coroutines-stack-in-a-static-array-is-told-with-nothing-written-below', CAN, 'canary.h'))
wr('q6.hero', body('fixedbugs-2913-shared-stack-coroutines-measuring-and-copying-their-stack-inside-a-callback-run-right', 'fixedbugs-2913-shared-stack-coroutines.h', 'shared.h'))
wr('q7.hero', body('fixedbugs-2913-coroutines-c-never-resumes-each-holding-a-suspended-callback-end-at-the-rooms-bound-naming-the-stacks', 'fixedbugs-2913-coroutines-c-never-resumes.h', 'park.h'))
wr('q8.hero', body('fixedbugs-2913-a-callback-c-suspends-on-one-thread-and-resumes-on-another-is-refused', 'fixedbugs-2913-a-callback-resumed-on-another-thread.h', 'hop.h'))
xe = rd(os.path.join(src, 'evidence-fifth/docs/panel/263-reports/programs/critic/fifth/p/xe/xe.hero'))
xe = '\n'.join(l for l in xe.split('\n') if not l.startswith('#')).lstrip('\n')
wr('q9.hero', sub(xe, 'extern "xe.h"', 'extern "own.h"'))
print('written:', sorted(os.listdir(out)))
