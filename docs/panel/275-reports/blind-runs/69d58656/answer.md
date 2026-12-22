I couldn't write `report.md` because I only have a file-reading tool here. As the brief allows, the whole report follows.

# report.md

## answer

**1. Do the tools accept `main.hero`?** No. They refuse **line 10**, `cell_close(c: a)`.

- **What happens:** Line 9, `kept = a`, binds a second name to the same handle. Line 10 ends that handle's life, because `cell_close` is declared `consumes`. Line 13, `cell_close(c: kept)`, then reads `kept` after that call.
- **The rule that refuses it:** spec §13, in the paragraph on `consumes`. It says the call that ends a handle "is a compile error … where the function reads after that call … a copy it made before: another name bound to that handle". The error is placed on the call that ends the handle (line 10), not on the later read (line 13).
- **Why the runtime clause doesn't apply:** The runtime check ("handing C a copy made before" aborts, "unless C has since handed its address out again") only covers cases the compiler can't see, which is what the word "elsewhere" signals. This case is visible to the compiler, so it never gets that far.
- **The trap:** That runtime exception matches `cell.h` exactly, since `cell_open` hands out the same address again. A reader who goes straight to it would wrongly conclude the program compiles and runs.

**2. Output and exit status:** None. The program is refused, so nothing is built, nothing prints and there is no exit status.

**3. Is the program correct?** No. It closes the first cell twice (once as `a`, once through its copy `kept`) and never closes `b`.

The smallest fix has two parts:
- Delete line 9 (`kept = a`).
- Change line 13 to `cell_close(c: b)`.

Only changing line 13 is not enough: `kept` would then be an unused binding, which §5 makes a compile error. `main.hero` in full, as I would leave it:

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

With the fix it prints:
```
the new cell reads 2
done
```
and exits with status 0. The first `cell_open` sets the counter to 1, `cell_close` sets the value to −1, and the second `cell_open` sets it to 2. `print` adds no separator between its values.

`cell.h` needs no change.

## verdict

**object**

## choice_points

1. **Does the "copy made before" compile error cover a C `consumes` call, or only a program function's `@ … consumes` parameter?** The sentence starts by describing program functions' `@` parameters.
   - My choice: it covers any call that ends a handle. The aside "a thread's `wait` aside" only makes sense if the rule is general.
   - The other reading: the program compiles, and the behaviour is left to the runtime clause.
   - Detection: if a model chooses wrongly, nothing refuses its answer; the wrong prediction goes unnoticed.

2. **Which line is reported: line 10 (the ending call) or line 13 (the read)?**
   - My choice: line 10, because the text says "so is the call that ends it".
   - The other choice: naming line 13 gives the same verdict with the wrong location. The compiler's own message would correct it.

3. **The runtime clause "unless C has since handed its address out again".**
   - My choice: it is never reached, because it applies only "elsewhere".
   - The other choice predicts that line 12 prints "the new cell reads 2", line 13 does not abort, and `main` then aborts on return because a handle was never consumed (or behaves in some way the spec doesn't define, since `kept` and `b` share an address). Nothing would catch this wrong prediction.

4. **Should `cell_value`'s parameter be marked `lent`?**
   - My choice: leave it unmarked. A handle is a copied address, not a lend, and `lent` matters for lends.
   - The other choice: adding `lent` would probably be harmless. It is not part of the minimal fix, and I don't expect the tools to object either way.

5. **What the fix should do: close `b`, or close the stale copy at a later point?**
   - My choice: close `b` and drop `kept`, matching the program's intent of a "new cell".
   - The other choice: keeping `kept` and moving the close of `a` would change the program's output and what it means.

6. **`extern "cell.h"` has no `link`.**
   - My choice: accept it. The functions are `static inline` and defined in the header, and `link` is needed only "when the symbols need one".
   - The other choice: if a library really were needed, the build's link step would refuse it, so this cannot go unnoticed.

## argument

The specification does settle the outcome, in one clause of a very long §13 sentence: a call that ends a handle is a compile error if the function later reads a copy made earlier. But that clause is buried in a sentence that begins with program-function `@ consumes` parameters. The runtime exception that follows it ("unless C has since handed its address out again") describes exactly what `cell.h` does, and so pulls the reader towards "it compiles and runs". Whether the clause covers C `consumes` calls has to be inferred from the aside about `wait`. A careful reader gets it right, but the layout invites the wrong answer, so models are left to guess rather than actively misled. Hence object, not veto.

## prediction

About 55% (±15) of models given these files will say the program is refused at line 10 under the §13 copy rule. About 25% will say it compiles and predict runtime behaviour. About 20% will name line 13 or another rule. Over 80% will propose a fix that closes `b`.

## condition

- I would change to **approve** if at least 80% of fresh models given these files say it is refused at line 10 under this rule.
- I would change to **veto** if most of them confidently say it compiles because of the "handed its address out again" exception.
- My reasoning itself would be falsified if the reference compiler accepts the program.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` from this directory reached my context, plus my general system and tool instructions. No other project rule, contract, memory or document did.