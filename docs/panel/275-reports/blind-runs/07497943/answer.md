I could only read files in this session, not write them, so I couldn't create `report.md`. As the brief allows, the whole report is below.

# report.md

## answer

1. **The tools refuse `main.hero` at line 13, `cell_close(c: kept)`.**
   - Line 9 makes `kept` a second name for the same handle as `a`.
   - Line 10, `cell_close(c: a)`, ends that handle on every path, because `cell_close` is declared `consumes`.
   - Section 13 says: "reading it, or another name, field or element the function bound to the same handle, a thread's aside, where every path has ended it is a compile error".
   - `kept` is exactly such "another name", and line 13 reads it after every path has ended the handle. So it is a compile error.
   - Nothing else in the file is refused:
     - `Cell` is a handle: a `tag` with no fields.
     - `cell_open` says `acquires cell_close`.
     - No `link` is needed, because the functions are `static inline` in the header.
     - `cell.h` includes no `hero_` header, so no `layer` is needed.
     - Every binding is used.

2. **It is not accepted, so it prints nothing.** For the record, if line 13 were not refused at compile time, it would run with no warning:
   - The runtime's abort for "handing C a copy made before" has an exception: "unless C has since handed its address out again".
   - `cell.h` makes `cell_open` hand back the same address every time. So by line 13, C has already handed that address out again, as `b`.
   - The program would print `the new cell reads 2`, then `done`, and exit with status 0.
   - At exit, `b`'s life would count as ended through `kept`, so no leaked handle would be reported.

3. **The program is not correct.** It closes the first cell twice (through `a`, then through its copy `kept`) and never closes `b`. The smallest fix is to close `b` instead of `kept` and drop `kept`, which would otherwise be an unused binding and a compile error:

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

   This prints `the new cell reads 2`, then `done`, and exits with status 0.

## verdict

**object**

## choice_points

1. **How far the compile-time rule reaches (section 13).** The key sentence can be read two ways:
   - **Narrow reading:** the clause after the colon only explains what a function with an `@ … consumes` parameter must do, so the compile error applies only inside such functions.
   - **General reading (the one I chose):** reading an ended handle, or another name the function bound to it, is a compile error in any function.
   - I chose the general reading because the "elsewhere … aborts" clause right after it contrasts with that error in general terms.
   - Under the narrow reading, the program is accepted and runs cleanly, because C reused the address. A model that picks that reading wrongly predicts a clean run, and nothing in the tools would correct it. The double close would go unnoticed at run time.
2. **Is `kept` a "copy made before" (runtime check, with the address-reuse exception) or "another name the function bound" (compile-time check)?** I chose "another name the function bound", since it is a plain `=` binding in the same function. The other choice gives the run described in answer 2, with no error at all.
3. **The fix:** close `b` instead of `kept`, or keep `kept` and close it in place of `a`. Both are minimal. If `kept` is kept but left unused, the tools refuse it as an unused binding.
4. **Named argument `c:` on single-parameter calls.** The `Arg` rule allows a name but doesn't require one here. It has no effect on the result.

## argument

The specification decides the answer, but only through one dense sentence that is easy to misread. Section 13 has two rules on the same paragraph:
- reading a handle, or a name bound to it, after every path has ended it is a compile error;
- handing C an old copy aborts at run time, unless C has since handed the address out again.

This task's header reuses the address on purpose. So a model that applies the runtime rule instead of the compile-time one predicts a clean run that prints two lines and exits with 0. Because the colon in that sentence can be read as limiting the rule to functions with an `@ … consumes` parameter, a careful reader is still left guessing. That makes this an object, not an approve.

## prediction

About 55% (±15%) of models given these files will say line 13 is refused by the compile-time rule. About 35% will predict output `the new cell reads 2` / `done` with exit 0. The rest will predict a runtime abort at line 13. More than 80% will give the fix of closing `b`.

## condition

- **Toward veto:** if the reference toolchain accepts line 13, the narrow reading was intended and I was misled. I would change to veto.
- **Toward approve:** if most models given these files, about 80% or more, pick out line 13 and the compile-time rule on their first try, I would change to approve.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `cell.h`), only the agent's system prompt reached me: it named me a Claude agent built on the Claude Agent SDK and gave the working directory and the date. No other rule, contract, memory or document reached my context.