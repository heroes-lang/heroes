I can only read files here, not write them, so I could not create `report.md`. The brief says to give the whole report as the final answer in that case, so here it is.

# report.md

## answer

1. **No, the tools refuse `main.hero`. The refused line is line 10, `cell_close(c: a)`.**
   - `record Cell tag cell` has a tag and no fields, so it is a handle: C's `cell *`.
   - `cell_open` starts a handle's life (`acquires cell_close`), and `cell_close(c: Cell consumes)` ends it.
   - Line 9, `kept = a`, makes a copy of that handle. Section 13 says such copies reach the same C object.
   - The governing rule is in section 13, in the `consumes` paragraph. Reading a handle on a path where it has already ended is a compile error, "and so is the call that ends it, a thread's `wait` aside, where the function reads after that call, on any path but a `for` loop's advance, a copy it made before: another name bound to that handle …".
   - Line 10 ends the handle's life, and `main` reads `kept` afterwards, at line 13. `kept` is another name bound to that handle, made before the call. So the call that ends it, line 10, is the compile error.
   - The runtime check would not save this program. The runtime aborts when C is handed a copy made before, "unless C has since handed its address out again". `cell.h` does exactly that: line 11's `cell_open` returns the same static address. So only the compile-time rule catches the stale `kept`.

2. **Not applicable, because the tools refuse the program.**
   - If line 10 were accepted, the program would print `the new cell reads 2` and then `done`, and exit with status 0.
   - But line 13 would quietly close `b`'s cell through the stale `kept`.

3. **No, the program is not correct.** It closes the second cell through a stale copy of the first. The smallest fix is to delete line 9 (`kept = a`) and close `b` at line 13. Only changing line 13 is not enough: `kept` would then be unused, which section 5 makes a compile error. `main` becomes:
   ```
   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   It prints `the new cell reads 2` and then `done`, and exits with status 0. Each life is ended exactly once, and no copy is read after its handle ends.

## verdict

**object**

## choice_points

- **What the colon clause in section 13 covers.** The sentence says a program function's `@ … consumes` parameter "writes exactly where it ends that parameter on every path: reading it … is a compile error, and so is the call that ends it …".
  - My choice: the clause after the colon applies to every call that ends a handle's life, including an extern `consumes` (the "a thread's `wait` aside" exception only makes sense if it is general). So line 10 is refused at compile time.
  - The other reading: the clause covers only `@ consumes` parameters of the program's own functions. Then the program compiles, and the runtime does not abort either, because the address was handed out again. It would print the two lines, exit 0, and close `b` through `kept`.
  - If you choose wrong, nothing tells you: you predict a clean run.
- **Which line is refused.**
  - My choice: line 10, the ending call, as the text says.
  - The other choice: line 13 (`cell_close(c: kept)`), read as "reading it where every path has ended it". That clause is about the ended name itself, not a copy.
  - A wrong choice here only misplaces the error; both readings still refuse the program.
- **`cell_value(c: Cell)` without `lent`.**
  - My choice: accepted. The "taken to keep what it is handed" rule matters for lends (`cstr` and `ptr`), not for passing a handle.
  - The other choice: treating it as an error would wrongly refuse the program.
  - The tools would not object to my reading either way.
- **Fix shape.**
  - My choice: delete `kept` and close `b`.
  - The other choice: close `kept` at line 10 instead of `a`, and close `b` at line 13. That is the same size but keeps a pointless alias.
  - Changing only line 13 is refused by the tools, because `kept` becomes an unused binding.

## argument

The spec does decide this case: the call that ends a handle is a compile error when a copy made earlier is read afterwards. The header is built so the runtime fallback ("unless C has since handed its address out again") would not fire, so only that compile-time rule catches the bug. But the rule sits inside one very long sentence, after a colon that seems attached to `@ consumes` parameters of program functions. A model that reads the clause as limited to those parameters predicts a clean run that prints `the new cell reads 2` and `done`. The text lets you reach the right answer, but you have to guess at the grammar to get there.

## prediction

Of models given these same files, about 45% (±15%) will say the program is refused at line 10 under this rule. About 35% will predict that it runs and prints `the new cell reads 2` and `done`. The rest will put the refusal or the abort elsewhere, for example at line 13 or at run time. Among models that do say it is refused, about 70% will give a fix that also removes `kept`.

## condition

Two results would change my verdict:
- If at least 80% of fresh models name line 10 and this rule on their first try, I would move to approve.
- If the real compiler accepts the program, the spec misled me, and I would move to veto.

## context

Only `brief.md`, `task.md`, `spec.md`, `cell.h` and `main.hero` from this directory reached my context, along with the standard agent system prompt and tool descriptions. No other project file, rule, contract or memory did.