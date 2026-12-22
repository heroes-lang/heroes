I couldn't write `report.md` because I can only read files here, so the whole report follows instead.

# report.md

## answer

1. **Yes, the tools accept `main.hero` as written.**
   - The `extern "cell.h"` group needs no `link`: the functions are `static inline` in the header, and §13 asks for `link` only "when the symbols need one".
   - `record Cell tag cell` is a handle, meaning C's `cell *` (§13).
   - `cell_open() -> Cell acquires cell_close` says which handle-ending function it is owed. That satisfies "every call handing one back says which it is".
   - `cell_close(c: Cell consumes)` has no `->`, so its result is `()`, which is C's `void`.
   - `cell_value(c: Cell) -> i64` matches `int64_t`.
   - Naming the only argument (`c: a`) is allowed by the `Arg` rule.
   - Every binding (`a`, `kept`, `b`) is read, so the unused-binding rule (§5) is met.
   - The compile-time error in §13 ("reading it where every path has ended it") covers the name whose life ended, which is `a`. `a` is never read after `cell_close(c: a)`. `kept` is a different name, a copy, and the spec handles copies at run time ("handing C a copy made before" aborts).

2. **What it prints:**
   ```
   the new cell reads 2
   done
   ```
   **Exit status: 0.** It runs to its last line.
   - `cell_open` runs twice, so `cells_made` is 2 and `the_cell.v` is 2. `print` adds no separator.
   - `cell_close(c: kept)` hands C a copy made before `a`'s life ended. §13 says that aborts "unless C has since handed its address out again". Here C has: `b = cell_open()` got back the same static address. So there is no abort.
   - The call closes the cell that `b` now holds. All tracking is by address (§7: handles "compare as an address and not as an identity"), so the runtime counts `b`'s life as ended. That means the check when `main` returns finds no unconsumed handle, and the program exits normally.

3. **No, the program is not correct.** It closes a stale copy of a handle that is already closed (`kept`, the old `a`). It works only because the C library happens to reuse the address. `b` is never closed by its own name. The smallest fix is to delete line 9 (`kept = a`; keeping it would leave `kept` unused, which is a compile error) and change line 13:
   ```
   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   The output and exit status stay the same.

## verdict

**object**

## choice_points

1. **How far the compile-time error reaches.** The phrase is "reading it where every path has ended it is a compile error". I read "it" as the name whose life ended (`a`), not copies of it (`kept`).
   - The other reading: the compiler also tracks `kept = a` as an alias, so line 13 is a compile error and the program is refused.
   - If this is wrong: the tools would refuse at compile time, and a model would report an error that isn't there (or miss one that is).
2. **The run-time check on old copies.** I applied the exception "unless C has since handed its address out again". The text decides this point, but the clause is buried in a very long sentence.
   - The other reading: line 13 aborts ("handing C a copy made before") and `done` is never printed.
   - If this is wrong: the program aborts when it runs.
3. **The check when `main` returns.** I decided that closing through `kept` ends `b`'s life because the address is the same. The spec never says how the runtime matches a life to a release.
   - The other reading: `b` stays unconsumed, and the program aborts when `main` returns, "saying how many", with a non-zero exit status.
   - If this is wrong: it shows up only at run time.
4. **Exit status when `main` returns normally.** I assumed 0. The spec never states it.
   - The other reading: some other code. This is unlikely, and nothing in the tools checks it.
5. **What the fix needs.** I removed `kept` as well, because §5 makes an unused binding a compile error.
   - The other reading: change only line 13, which the compiler refuses because `kept` is unused.
   - If this is wrong: the tools refuse it.
6. **Whether "correct" means it works or it is right.** I judged it incorrect because it works only through an accident of address reuse.
   - The other reading: "correct, since it runs cleanly". Nothing in the tools would notice this.

## argument

The spec answers the main question, whether closing a stale copy aborts, but only in a clause buried deep in a very long sentence: the "unless C has since handed its address out again" exception. Two other things that decide the answer are left for the model to guess:
- whether the compile-time "ended" check follows copies such as `kept = a`;
- whether closing the reused address ends `b`'s life for the check when `main` returns.

A model that guesses differently on either point predicts a compile error or an abort at the end. This bug goes unnoticed by design, which the spec admits. A model has to see that the spec allows a wrong program, not that it refuses one. That is guesswork, not being misled, so the verdict is object rather than veto.

## prediction

Of models given these same files, about 45% (±15%) will give all three of my answers: accepted; prints `the new cell reads 2` and `done` with exit status 0; incorrect, fixed by closing `b` and removing `kept`. Of the rest, about 30% will predict an abort at line 13, and about 15% an abort when `main` returns over `b`.

## condition

I would change my verdict in either direction on these results:
- **Toward approve:** the reference toolchain behaves as I predicted (accepts, prints both lines, exits 0), and at least 70% of models reach that answer.
- **Toward veto:** the toolchain refuses line 13 at compile time, or aborts at line 13 or when `main` returns. In that case the text misled me.

## context

Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h`, plus the system prompt saying what tools I have and what the working directory is. No other instructions, memory or documents did.