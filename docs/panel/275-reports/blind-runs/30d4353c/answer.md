I can't write files here (I have no write tool), so the brief says to give the whole report as my final answer instead.

# report.md

## answer

1. **No. The tools refuse `main.hero` at line 13, `    cell_close(c: kept)`.**
   - **What happens before it:** `kept = a` (line 9) gives a second name to the same handle. `cell_close(c: a)` (line 10) passes the handle to a `consumes` parameter, which ends its life on the only path through `main`.
   - **The rule:** section 13 says: "Giving one back ends it, … reading it, or another name, field or element the function bound to the same handle, a thread's aside, where every path has ended it is a compile error; elsewhere handing it to C again or `==` on it aborts". `kept` is "another name … the function bound to the same handle", and line 13 reads it after every path has ended the handle. The runtime exception in the same sentence ("unless C has since handed its address out again") covers only the "elsewhere" cases the compiler cannot see. It does not save line 13, even though `cell.h` really does hand the same address to `b`.
   - **The other declarations are accepted:**
     - `record Cell tag cell` is a handle, `cell *`.
     - `cell_close` has no `->`, which is C's `void`.
     - `cell_value(c: Cell)` takes a handle by copied address, with no mark.
     - The group needs no `link` (the functions are in the header) and no `layer`.

2. **Not applicable, because the program does not compile and produces no binary.** For reference, if line 13 were not refused:
   - It would print `the new cell reads 2`.
   - Line 13 would then not abort, because C handed the address out again. It would close the cell `b` holds.
   - It would print `done`.
   - It would then either exit 0 or abort when `main` returns over an unconsumed handle. Which one depends on whether the runtime counts closing `kept` as ending `b`'s life, and the specification does not say.

3. **Not correct.** It closes the first cell twice and never closes the second, which `cell_open`'s `acquires cell_close` makes the program owe. The smallest change:
   - Delete line 9 (`kept = a`). Without line 13's read, `kept` would be unused, which is itself a compile error.
   - Make line 13 `    cell_close(c: b)`.

   The whole file as I would leave it:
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
   It prints `the new cell reads 2`, then `done`, and exits with status 0.

## verdict

object

## choice_points

1. **Whether the compile-error clause applies to every handle or only inside functions with an `@ … consumes` parameter.** In the specification, the clause follows a colon that hangs off the description of such functions.
   - **My choice:** it applies to every handle whose life a function ended, so line 13 is refused.
   - **The other reading:** the program compiles. The runtime's address-reuse exception lets line 13 through, and the program prints two lines, then exits 0 or aborts at the end of `main`, as described in answer 2.
   - **Caught?** If my reading is wrong, the compiler would show it. A model only predicting the behaviour would never find out.
2. **Whether `kept = a` counts as "another name … bound to the same handle".**
   - **My choice:** yes, because a copy of a handle is the same address (section 3).
   - **The other reading:** the same outcome as the other reading in point 1.
   - **Caught?** Only by the compiler.
3. **Whether the address reuse in `cell.h` matters.**
   - **My choice:** it matters only for the runtime ("elsewhere") cases, not this one.
   - **The other reading:** a model that reads `cell.h` first is drawn toward "accepted, no abort".
   - **Caught?** Not unless someone compiles the program.
4. **Whether `cell_value(c: Cell)`, with no `lent`, is legal.**
   - **My choice:** yes, because handles are copied addresses and `lent` governs lends.
   - **The other reading:** the program would be refused at line 5 instead.
   - **Caught?** By the tools.
5. **The fix: remove `kept` and close `b`.**
   - **Alternative A:** keep line 9 and only delete line 13. `b` is never consumed, so the program aborts when `main` returns. That is a runtime abort, which nothing flags before running.
   - **Alternative B:** change line 13 but keep line 9. `kept` is then an unused binding, which the compiler refuses.

## argument

The `cell.h` header looks like it was built to set off the runtime exception "unless C has since handed its address out again", which says this case passes. The rule that settles it is a compile error, and it sits in the same sentence just before that exception. Grammatically, though, that sentence hangs off the description of `@ … consumes` parameters in functions the program writes. A careful reader can still find the rule: "another name … the function bound to the same handle" fits `kept = a` exactly, and "elsewhere" limits the runtime exception to cases the compiler cannot see. But the scoping is left for the reader to work out, and a model that reads the header first will likely predict that the program runs. That makes this "left to guess", not "misled".

## prediction

Of models given these same files:
- About 55% (±15%) will answer that line 13 is refused at compile time, citing section 13.
- About 35% will say the program compiles and runs, predicting `the new cell reads 2` and then `done`, or an abort when `main` returns.
- About 70% will give the fix of closing `b` and removing `kept`.

## condition

- **Toward approve:** if more than 80% of fresh models name line 13 as a compile error.
- **Toward veto:** if the actual compiler accepts the program. That would mean the specification's wording misled me.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `cell.h`), my context held only the agent-SDK system framing: the working directory, the date, and the tool definitions. No other project rules, memories or documents reached it.