# report.md

I couldn't write `report.md` because no file-writing tool was available to me, so the whole report is below as the brief allows. I changed no file.

## answer

1. **Yes, the tools accept `main.hero` as written.** No rule of the specification refuses any line:
   - The `extern "cell.h"` group needs no `link`, because the functions are `static inline` in the header.
   - `record Cell tag cell` is a handle: it has a tag and no fields (§13).
   - `cell_open` names its disposer with `acquires cell_close`, and `cell_close` takes `consumes`.
   - Every binding (`a`, `kept`, `b`) is read, so none is unused.
   - The `()` result of `cell_close` stands alone on its line.
   - Named arguments on a one-parameter call are allowed, because `Arg = [ ident ":" ] ...` makes the name optional.
   - `kept = a` copies a handle, and no rule forbids that.
   - The compile-time rule "reading it where every path has ended it is a compile error" covers the ended name itself, here `a`. `a` is never read after line 10, and `kept` is a different name.

2. **What it prints:**
   ```
   the new cell reads 2
   done
   ```
   **Exit status: 0.** It does not stop early. Step by step:
   - Line 8: `cell_open` sets `cells_made` to 1 and returns `&the_cell`.
   - Line 10 ends `a`'s life, and C sets `v` to -1.
   - Line 11: `cell_open` returns the same address with `v = 2`, which begins a new life.
   - Line 12 prints `the new cell reads 2`.
   - Line 13 hands C `kept`, a copy made before `a` was ended. §13 says that aborts "unless C has since handed its address out again". C has: `b` has the same address. So there is no abort. The call reaches C with `b`'s address and ends the live handle at that address, which is `b`'s life.
   - Line 14 prints `done`. When `main` returns, no handle is left unconsumed, so the program does not abort.

3. **The program is not correct.** It closes `b` through a stale copy of `a`, and it never closes `b` by its own name. The answer is only right because C happens to reuse the address. The smallest fix is to delete line 9 (`kept = a`) and change line 13 so the program reads:
   ```
   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   Line 9 has to go: once line 13 no longer reads `kept`, an unused `kept` would be a compile error. The output stays the same, and the exit status is still 0.

## verdict

object

## choice_points

- **Scope of "reading it where every path has ended it is a compile error".**
  - My choice: it covers only the ended name (here `a`), not copies made earlier.
  - The other reading: it extends to `kept`, so line 13 would be refused at compile time.
  - A wrong choice: goes unnoticed. It only changes the predicted answer to item 1.
- **Whether line 13 aborts.**
  - My choice: no abort. The text decides this: "unless C has since handed its address out again", and `cell.h` reuses the address.
  - The other reading: an abort at line 13, after `the new cell reads 2` and before `done`.
- **Whose life the close on line 13 ends.** The spec does not say this outright.
  - My choice: lives are tracked by address, so it ends `b`'s life and `main` returns cleanly.
  - The other reading: `b` counts as unconsumed, so the program aborts when `main` returns ("1 handle nobody consumes"), with a non-zero status, after printing both lines.
  - A wrong choice: goes unnoticed by the compiler, and only the runtime would tell.
- **Value printed on line 12.**
  - My choice: `2`, because the header increments `cells_made` before setting `v`.
  - This is decided by `cell.h`, not by the spec.
- **Named argument on a single-parameter call.**
  - My choice: allowed, since the grammar makes the name optional.
  - The other reading: refused, which the spec does not support.
- **The fix.**
  - My choice: delete `kept`, because an unused binding is a compile error.
  - The other option: keep `kept` and close `b` as well. That would be a second close at the same address, which aborts or is refused.
  - A wrong choice: the tools refuse it (unused binding) or it aborts at run time.

## argument

The specification names this exact hazard: a copy made before is handed to C after C has reused the address. It also says that this does not abort, so the main outcome is decided by the text. What it does not say is how lives are tracked after that point. That leaves open whether closing through `kept` ends `b`'s life, or whether `b` is reported unconsumed when `main` returns. That one guess sets the exit status. The bug itself, closing the wrong name, goes on unnoticed by the tools, and the spec admits as much. One dense sentence carries the whole case, so a model can read it and still have to guess the ending.

## prediction

Of models given these same files:
- about 85% will say the tools accept the program;
- about 60% will give exactly the two lines with exit status 0;
- about 25% will predict an abort, either at line 13 or when `main` returns;
- about 80% will give the fix of deleting `kept` and closing `b`.

## condition

Running the real tools could change the verdict:
- If they show exit 0 with both lines printed, and the spec is amended to state that a close through a reused address ends the live handle at that address, the verdict becomes approve.
- If the tools abort when `main` returns, the specification misled me, and the verdict becomes veto.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` from this directory reached my context, along with the standard system and tool instructions for the agent. No other project rule, memory or document reached it.