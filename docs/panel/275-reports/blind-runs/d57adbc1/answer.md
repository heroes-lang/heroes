I can't write files here (I have no write tool), so, as the brief allows, the whole report is below instead of in `report.md`.

# report.md

## answer

1. **No, the tools refuse `main.hero`.** They refuse line 10, `cell_close(c: a)`, because main still reads `kept` at line 13. Section 13 says this, in the sentence that begins "Giving one back ends it…":
   - Giving a handle back to C (`cell_close`, the function `acquires cell_close` names) ends its life.
   - Then: "…and so is the call that ends it, a thread's `wait` aside, where the function reads after that call, on any path but a `for` loop's advance, a copy it made before: another name bound to that handle…".
   - `kept = a` (line 9) is a copy made before the ending call. `main` reads `kept` after that call, at line 13. So the call at line 10 is a compile error.

   Nothing else in the file is refused:
   - The group names its header and needs no `link`, because the functions are `static inline` in the header. It includes no `hero_` file, so it needs no `layer`.
   - `record Cell tag cell` is a handle, `cell *`, and its tag matches `struct cell`.
   - `cell_value` returns `int64_t`, which matches `i64`.
   - The labelled one-argument calls are allowed, every binding is used, and `print` takes a `str` and an `i64`.

2. **Not applicable, since the tools refuse it.** If the line were accepted anyway (see the choice points), the run would print `the new cell reads 2`. Then `cell_close(c: kept)` would hand C a copy whose life had ended. The runtime abort for that is waived, because "C has since handed its address out again" (`cell_open` always returns `&the_cell`). So that line would quietly close `b`'s cell, and the program would print `done`. At the return from `main` it would then most likely abort, because `b`'s life was never ended by `b` itself; that last step is my inference.

3. **The program is not correct.** It closes the first cell twice, through `a` and then through `kept`, and never closes the second. The smallest change is to delete line 9 (`kept = a`) and close `b` instead of `kept` at line 13:
   ```
   extern "cell.h"
       record Cell tag cell
       function cell_open() -> Cell acquires cell_close
       function cell_close(c: Cell consumes)
       function cell_value(c: Cell) -> i64

   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   This prints `the new cell reads 2`, then `done`, and exits with status 0. I made no change to the files, as the task asked.

## verdict

**object**

## choice_points

1. **Does the compile-time "copy read after the ending call" rule cover a call that gives the handle back to C, or only a program function's `@ … consumes` parameter?**
   - The sentence names both, and "a thread's `wait` aside" shows "the call that ends it" means any ending call. I read it as covering C too.
   - The other reading says the program compiles, and only the runtime clause applies. Its abort is waived because C reuses the address. The result would be a wrong close that goes unnoticed at that line.
2. **Which line is "refused": 10 (the ending call) or 13 (the read of `kept`)?**
   - The text makes the *call* the error, so I chose line 10.
   - Choosing line 13 names the symptom rather than the rule. Either way the tool refuses the program, so the difference matters only to the report.
3. **What happens at the return from `main` in the hypothetical run?**
   - The spec doesn't say whether the runtime counts `b`'s life as ended by the close through `kept`. I guessed it does not, so the program would abort. This is my inference, not the text's.
   - The other reading is a clean exit 0, and the wrong close goes completely unnoticed.
4. **The fix: close `b` and drop `kept`, or keep `kept` and close it before line 10?**
   - I chose to close `b` and drop `kept`, which is the minimal change that also frees the second cell.
   - Keeping `kept` and closing through it before line 10 would still leave `b` unclosed (an abort when `main` returns), and `kept` itself would be an extra name for the same handle.

## argument

The specification does decide the case: a copy of a handle that is read after the call ending its life makes that call a compile error. But that rule sits inside one very long sentence. Its antecedents ("it", "the function") are ambiguous, and it runs straight on into a runtime clause whose exception ("unless C has since handed its address out again") exactly fits this header. A model that misses the compile-time half concludes the program is accepted and that the double close silently hits `b`. That is a plausible first-try answer, and it is wrong. The right answer is reachable, but only by close parsing, so the model is left to guess rather than misled.

## prediction

About 50% (±15%) of models given these files will say the tools refuse the program, citing the copy-read rule. Of those, under half will name line 10 rather than line 13. About 85% will give a fix equivalent to closing `b` and dropping `kept`.

## condition

- If more than 80% of fresh runs say the tools refuse the program, citing this rule, I would change the verdict to approve.
- If the real tools accept the program, or most runs confidently conclude "accepted, silent wrong close", the spec misleads, and I would change the verdict to veto.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` from this directory reached me, plus the standard agent system prompt (the working directory and date). No other rules, memory or documents did.