I can't write `report.md` because I only have a file-reading tool here. The full report follows as my final answer instead, as the brief allows.

# report.md

## answer

1. **Yes, the tools accept `main.hero` as written.**
   - **The extern group:**
     - `cell.h` defines its functions `static inline` and calls no library, so no `link` is needed.
     - It includes only `<stdint.h>` and nothing of the platform layer, so it needs no `layer` word.
     - `record Cell tag cell` is a handle (a tag and no fields), meaning `cell *`.
     - `cell_open` says `acquires cell_close`, which meets the rule that every call handing a handle back says which kind of call it is.
     - `cell_close(c: Cell consumes)` has no `->`, which matches `void`.
     - `int64_t` is matched by `i64`.
   - **`main`:** every binding (`a`, `kept`, `b`) is read. The `c:` labels are allowed by `Arg = [ ident ":" ] ...`.
   - **No compile-time refusal:** the rule "reading it where every path has ended it is a compile error" covers the place that was ended (`a`). `kept` is a different name holding a copy. For a copy, §13 gives a runtime rule, not a compile error.

2. **Output and exit status:**
   ```
   the new cell reads 2
   done
   ```
   - Exit status is 0, and the program runs to its last line.
   - Line 8: `cell_open` gives 1. Line 10 closes `a`. Line 11: `cell_open` sets `cells_made` to 2 and hands out the same address `&the_cell`, so `cell_value(b)` is 2.
   - **Line 13 does not abort.** `cell_close(c: kept)` hands C "a copy made before" its life ended. That normally aborts, but §13 makes an exception: "unless C has since handed its address out again". Line 11 did exactly that.
   - Handles compare "as an address and not as an identity" (§7). So that call ends the life at that address, which is `b`'s life.
   - At `main`'s return, no handle's life is still open, so the "handle nobody consumes" abort does not fire.

3. **The program is not correct.** It closes the cell through `kept`, a stale copy of a handle that is already closed. The runtime can't tell this apart from closing `b`, because the address was reused, so the bug passes silently. `b` is never closed under its own name.

   Smallest fix: delete line 9 (otherwise `kept` becomes an unused binding, which is a compile error) and close `b`:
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

approve

## choice_points

- **Whether line 13 aborts.**
  - What I decided: the spec decides this, through its "unless C has since handed its address out again" exception. Combined with the header's comment that the same address is handed out again, my answer is no abort.
  - The other choice: predicting "aborts at line 13, handing C a stale copy". That would be a wrong prediction about the program. The tools don't refuse anything either way; the bug goes unnoticed.
- **Whether `b`'s life is still open at `main`'s return**, which would mean an abort and a non-zero exit after printing `done`.
  - What I decided: lives are tracked by address, so `kept`'s close ended `b`'s life, and the exit status is 0.
  - Where this came from: I inferred it from "compare as an address and not as an identity" and from the exception clause. The spec doesn't state it outright, so this is the one place I decided rather than the text.
  - The other choice: predicting a leak abort at exit.
- **Whether copying a handle (`kept = a`) is a compile error.**
  - What I decided: no. The spec gives a compile-time rule for copies of threads, not handles. For handles, copies are governed at runtime.
  - The other choice: answering "refused at line 9 or 13", which would be wrong. The tools would show the mistake by accepting the file.
- **The fix.**
  - What I decided: delete `kept = a` along with retargeting the close.
  - The other choice: changing only line 13 to `cell_close(c: b)`. That leaves `kept` unused, and the compiler refuses it, so this mistake is caught.
- **Labels `c:`.** Optional here. Leaving them out changes nothing.

## argument

The spec covers the key case directly. Handing C a stale copy of a handle aborts, except when C has handed that address out again, which is what `cell.h` does here. So the program is accepted and prints both lines. The stale close silently ends `b`'s life, and the exit status is 0. The only inference is that ending a life by address also clears `b`'s end-of-`main` obligation. That follows from handles comparing as addresses. The fix has to remove `kept` as well, because of the unused-binding rule, and the spec states that rule plainly. A careful reader gets everything right on the first try.

## prediction

About 60% of models given these files will answer "accepted, prints both lines, exit 0, incorrect". About 25% will predict an abort at line 13. About 50% will give a fix that also removes `kept`.

## condition

I would change the verdict to **object** if the reference implementation aborts at exit because `b` was never consumed. That would mean lives are tracked per acquisition, not per address, and the spec doesn't say so. I would also change it if more than 40% of models predict an abort at line 13 despite the exception clause; that would mean the clause is too buried to guide them.

## context

Only `brief.md`, `task.md`, `spec.md`, `cell.h` and `main.hero` from this directory reached my context, along with the standard agent system prompt (working directory and date). No other instruction, rule, memory or document reached it.