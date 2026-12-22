I can't write `report.md` because the only tool I have here is Read. As the brief allows, the whole report follows as my answer.

# report.md

## answer

1. **No, the tools refuse `main.hero`.** They refuse line 10, `cell_close(c: a)`. The rule is in spec §13, in the passage about ending a handle's life: "Giving one back ends it … reading it where every path has ended it is a compile error, **and so is the call that ends it**, … **where the function reads after that call** … **a copy it made before: another name bound to that handle**".
   - `cell_close` is declared `c: Cell consumes`, so line 10 ends the life of the handle `a`.
   - Line 9, `kept = a`, made a copy of that handle before the call: another name bound to it.
   - Line 13, `cell_close(c: kept)`, reads that copy after the call.
   - So the error is reported at the call that ends the life (line 10), not at the later read (line 13).
   - Nothing else in the file is refused:
     - `cell.h` is not one of the `hero_` headers, so no `layer` is needed.
     - The C functions are `static inline` in the header, so no `link` is needed.
     - Leaving out `->` means C's `void`.
     - A single argument may carry its name.
     - Every binding is used.

2. **Not applicable: there is no binary, so nothing prints and there is no exit status.** For context only, here is what the spec's runtime rule would do if the program ran. A stale copy handed to C aborts "unless C has since handed its address out again". `cell_open` hands out the same address again, so line 13 would not abort.
   - It would print `the new cell reads 2`.
   - Line 13 would then close `b`'s cell through `kept`.
   - It would print `done`.
   - The handle `b`'s own life would never be ended through `b`. This is exactly the bug that the address check at run time cannot see and the compile-time rule catches.

3. **No, the program is not correct.** It closes the first cell twice: once as `a`, once through the stale copy `kept`. Because the address was reused, the second close really hits the new cell, `b`, and `b` itself is never closed. The smallest fix is two edits:
   - Delete line 9 (`kept = a`). If you keep it, `kept` becomes an unused binding, which is also a compile error.
   - Change line 13 to close `b`.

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
   The fixed program prints `the new cell reads 2`, then `done`, and exits with status 0.

## verdict

approve

## choice_points

- **Does the compile-time "copy made before" rule cover an `extern` `consumes` call?** In the sentence, "Giving one back ends it, and so does handing it to a function's `@` parameter marked `consumes` …: reading it … and so is the call that ends it", "it" could refer only to the `@ consumes` case.
  - I read it as covering both ways of ending a life, so line 10 is refused.
  - The other reading falls back to the runtime rule. Because the address was reused, that rule lets the program run and print two lines, and the bug goes unnoticed.
- **Which line is refused, 10 or 13?** The text says "the call that ends it" is the error, so I chose line 10. Saying line 13 would be a wrong report, but the tools would still refuse the program either way.
- **`cell_value(c: Cell)` without `lent`, so C is taken to keep the handle.** I took this as allowed for a handle. The other reading would refuse line 5. Neither choice affects the main finding.
- **The fix.** One option was to close `b` and drop `kept`, which is what I did. The other was to keep `kept` and close it instead of `a`, but `b` would then still need its own close, so that edit is bigger. If line 9 were left in place, the unused-binding rule would refuse it.
- **Item 2's counterfactual run.** I gave it only as context. The spec defines no output for a program that does not compile.

## argument

The program is the textbook case §13 describes: a copy made before a consuming call and read after it. The spec makes this a compile-time error at the consuming call. It also explains why the rule has to be static: at run time, the address reuse that `cell.h` sets up would get past the abort check ("unless C has since handed its address out again"). The text decides the answer, the line and the fix. Its one weakness is a long sentence in which a reader has to work out what "it" refers to. Still, the plain reading is that "the call that ends it" includes any `consumes` call. A model that reads carefully gets the answer right first time.

## prediction

About 65% of models given these files will say the program is refused, at line 10, under the §13 "copy made before" rule. About 20% will say it is refused but name line 13. About 15% will say it runs, printing `the new cell reads 2` and then `done`.

## condition

I would change my verdict to object if more than 35% of models said the program compiles and runs. That would show the referent of "it" in §13 is a real trap, not just a hard read.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` from this directory reached my context, along with the harness's general system prompt. No other instruction, rule, memory or document did.