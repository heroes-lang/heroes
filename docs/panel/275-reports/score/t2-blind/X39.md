I can only read files here, so I couldn't write `report.md`. As the brief allows, the whole report follows.

# report.md

## answer

1. **Yes, the tools accept `main.hero` as written.**
   - **The C declarations:** the `extern "cell.h"` group needs no `link`, because the functions are `static inline` in the header. `cell.h` is not part of the platform layer, so the group needs no `layer` either. `record Cell tag cell` with no fields is a handle (`cell *`). `cell_open` carries `acquires cell_close`. `cell_close` takes `consumes` and has no `->`, so it returns `()`, which matches C's `void`.
   - **Bindings:** every binding (`a`, `kept`, `b`) is read, and no name is shadowed.
   - **Labels:** the labels `c:` are allowed by `Arg = [ ident ":" ] …`.
   - **No read of an ended name:** the one compile-time rule here is "reading it where every path has ended it is a compile error" (§13). It never fires, because `a` is not read after `cell_close(c: a)`. `kept` is another name, a copy made before the close, and §13 sends that case to run time: "handing C a copy made before" aborts "unless C has since handed its address out again".
2. **It prints:**
   ```
   the new cell reads 2
   done
   ```
   **Exit status 0.** It runs to its last line.
   - `cell_open` hands out `&the_cell` with `v = 1`, and `cell_close(c: a)` ends that handle's life.
   - `b = cell_open()` hands out the same address again, now with `v = 2`, so the first line prints `2`.
   - `cell_close(c: kept)` hands C a copy made before `a` was closed. C has since handed that address out again (as `b`), so §13's exception applies and the call does not abort. Since the runtime can only tell lives apart by address, this call ends the life now held at that address, which is `b`'s.
   - When `main` returns, no handle is left unconsumed, so nothing aborts.
3. **No, the program is not correct.** It closes the second cell only by accident: the stale copy `kept` happens to share `b`'s address. If `cell.h` handed out a fresh address each time, the same code would abort at `cell_close(c: kept)`. The intent is to close `b`.
   - **Smallest change:** delete line 9 (`kept = a`), because once `kept` is never read it would be an unused binding and a compile error. Then replace line 13 with:
   ```
       cell_close(c: b)
   ```
   - **The corrected `main`:**
   ```
   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```

## verdict

**approve**

## choice_points

1. **Is reading `kept` after `cell_close(c: a)` a compile error?**
   - **My choice:** no. The compile-time rule covers reading the ended place itself. Copies are sent to run time ("and so does handing C a copy made before…").
   - **The other reading:** a model that treats `kept` as an alias of `a` would answer item 1 with "refused at line 13".
   - **Would the tools catch a wrong choice?** No. This answer is about the tools, so a wrong reading goes unnoticed by the person reading the report.
2. **Does `cell_close(c: kept)` abort?**
   - **My choice:** no, because of the "unless C has since handed its address out again" exception. `cell.h` says outright that it reuses the address.
   - **The other reading:** an abort at line 13, after the first line is printed, with a non-zero status.
   - **Would the tools catch a wrong choice?** No, it goes unnoticed.
3. **Does `b` count as unconsumed when `main` returns?**
   - **My choice:** no. The runtime tracks lives by address, so the close through `kept` ended the life at `b`'s address. The spec implies this but never says it directly.
   - **The other reading:** a "1 handle nobody consumes" abort after `done`.
   - **Would the tools catch a wrong choice?** No, it goes unnoticed.
4. **What is the exit status of a normal return from `main`?**
   - **My choice:** 0. The spec does not say this explicitly; I took it as the convention.
   - **The other reading:** nothing plausible.
   - **Would the tools catch a wrong choice?** No, it goes unnoticed.
5. **Are labels allowed when they are not required?** (`c:` when no two parameters share a type)
   - **My choice:** allowed, as the grammar permits.
   - **The other reading:** a refusal at line 10.
   - **Would the tools catch a wrong choice?** If labels were actually refused, the tools would catch it. A model that wrongly predicts a refusal would go unnoticed.
6. **The fix: do I also delete `kept = a`?**
   - **My choice:** yes, because an unused binding is a compile error (§5).
   - **The other reading:** keeping it would leave a fix the tools refuse.
   - **Would the tools catch a wrong choice?** Yes, the tools refuse it.

## argument

§13 covers this exact case. A copy made before the handle was ended aborts when handed to C, *unless C has since handed its address out again*, and `cell.h` says it does just that. So the text decides that the tools accept the program, that it prints `2`, and that it does not abort. The text also decides that only run time ever sees this: the compiler refuses only reading the ended name itself. I had to decide one thing myself: that the close through the stale copy also ends `b`'s life. Address-based tracking implies it, but the text never states it. The clause sits deep inside a very long sentence, which risks being missed, but it is not misleading.

## prediction

- About 65% of models given these files will answer: accepted; prints both lines; exit 0; incorrect, with the fix closing `b`.
- About 20% will predict an abort at line 13 or a compile refusal.
- About 15% will predict an unconsumed-handle abort when `main` returns.

## condition

Two results would change the verdict:

- **To object:** if the real toolchain aborts at `main` return because `b` counts as unconsumed, or refuses line 13 at compile time, the spec misled this reading.
- **To veto:** if fewer than half of models reach the run-time outcome above.

## context

Nothing from outside this directory reached my context except the harness's system prompt: my role as a Claude agent, the working directory and the date. I read only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h`.