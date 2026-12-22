I couldn't write `report.md` because I can only read files here, so the whole report is below, as the brief allows.

# report.md

## answer

1. **Yes, the tools accept `main.hero` as written.**
   - **The extern group is valid.** `cell.h` defines `typedef struct cell cell;`, so `record Cell tag cell` is a handle, meaning C's `cell *` (§13).
   - **The C signatures match the header.** `cell_close` has no `->`, which is C's `void`. `cell_value` returns `i64` against `int64_t`.
   - **No `link` or `layer` is needed.** The functions are `static inline` in the header, and the header includes only `<stdint.h>`.
   - **The group is complete.** `cell_open` says `acquires cell_close`, which §13 requires because an extern in the group consumes `Cell`.
   - **Every binding is used.** That includes `kept`, which line 13 reads.
   - **Naming arguments is allowed.** It is only *mandatory* when two parameters share a type, and `Arg = [ ident ":" ] …` permits it anyway.
   - **No compile-time rule catches line 13.** The compile error "reading it where every path has ended it" applies to the ended place, and `a` is never read again. `kept` is a different name holding a copy. §13 puts that case under run-time rules: "handing C a copy made before" aborts.
2. **It prints these two lines and exits with status 0:**
   ```
   the new cell reads 2
   done
   ```
   - **Line 8:** `cell_open` sets `cells_made` to 1 and returns `&the_cell`.
   - **Line 9:** `kept` becomes a copy of that address.
   - **Line 10:** `cell_close(c: a)` ends `a`'s life and sets `v = -1`.
   - **Line 11:** `cell_open` hands out **the same address** again, with `v = 2`.
   - **Line 12:** prints `the new cell reads 2`.
   - **Line 13:** `cell_close(c: kept)` passes C a copy made before `a`'s life ended. §13 says this aborts "unless C has since handed its address out again". C did hand it out again (as `b`), so there is no abort. The call runs, sets the shared cell to `-1`, and ends the life now living at that address, which is `b`'s.
   - **Line 14:** prints `done`.
   - **When `main` returns:** no handle is left unconsumed, because `b`'s life was ended through `kept`. So there is no leak abort, and the exit status is 0.
3. **The program is not correct.** Line 13 closes `b`'s cell through `kept`, a stale copy of the already-closed `a`. It only works because this C library reuses one address. With a different allocator, the same line would abort (double close), and `b` would also be reported as never closed. The intent is to close `b`. The smallest correct change:
   - delete line 9 (`kept = a`), because once nothing reads it, `kept` is an unused binding, which is a compile error;
   - replace line 13 with:
   ```
       cell_close(c: b)
   ```
   The whole corrected file:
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
   It prints the same two lines and exits 0. This time that is by design, not because the address happened to be reused.

## verdict

approve

## choice_points

- **Is closing a stale copy a compile error or a run-time matter?** The specification decided this: §13 names "handing C a copy made before" as a run-time abort, separate from the place-based compile error. If I had chosen "compile error", I would have answered "refused at line 13". That mistake would go unnoticed by the tools, since it is my answer and not something they check.
- **Does line 13 abort?** The specification decided this through the explicit exception "unless C has since handed its address out again", and `cell.h`'s comment confirms the address is reused. The other choice, "aborts at line 13 after printing line 1", is wrong, and nothing would flag it.
- **Which life does closing `kept` end, and does `main`'s leak check fire?** I decided this one. I inferred it from handles being addresses: §7 says they "compare as an address and not as an identity", and a copy is the same address. So the close ends the live life at that address, `b`'s, and nothing leaks; exit status 0. The other reading treats `b` as still unconsumed, giving "aborts when `main` returns, saying 1 handle" and a non-zero status. The text never says this outright. It goes unnoticed: both readings print the same two lines.
- **Are named arguments allowed when they aren't mandatory?** The grammar decided this (`Arg = [ ident ":" ] …`). Refusing them would be a wrong refusal, and the compiler would show it.
- **The fix: delete `kept` as well, or keep it?** Decided by the unused-binding rule in §5: keeping `kept` with nothing reading it is a compile error. Getting this wrong is caught by the compiler.

## argument

The specification sets this exact trap and resolves it in writing. A stale copy passed to a `consumes` call aborts unless C has handed that address out again, which `cell.h` does. So a careful reader concludes the program is accepted, runs to the end, and is still wrong: it closes `b` by luck, through `kept`. The one thing I had to infer was the leak check at `main`'s return: whether ending the life at a reused address counts as ending `b`'s. The address semantics in §7 and §13 make that the only coherent reading, but it is implied, not stated. A model that only skims will likely predict an abort at line 13. That would be a reading error, not a gap in the text.

## prediction

About 55% (±15) of models given these files will answer "accepted, prints both lines, exit 0, incorrect, fix by closing `b`". About 30% will predict an abort at line 13. About 15% will predict the leak abort at `main`'s return or a compile refusal.

## condition

I would change to **object** if the reference implementation reports `b` as an unconsumed handle when `main` returns (non-zero exit). That would mean ending a life through a copy at a reused address does not end `b`'s, and the text does not say so. I would change to **veto** if the tools refuse line 13 at compile time, or abort there despite the address being reused.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` from this directory were read. Nothing else reached my context except the standard agent system prompt (working directory, date and tool instructions); no other rules, memory or documents about Heroes.