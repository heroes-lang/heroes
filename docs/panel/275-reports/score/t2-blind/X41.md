I couldn't write `report.md` because I can only read files here, so the whole report follows.

# report.md

## answer

1. **No, the tools refuse `main.hero`.** The refused line is **line 10**, `cell_close(c: a)`.
   - `record Cell tag cell` has a `tag` and no fields, so it is a **handle** (§13: "One with a `tag` and no fields is a handle… it is never copied (section 3)").
   - §3: a handle "is never copied. What would copy it MOVES it instead (binding it, …), and reading the place it left afterwards, on any path, is a compile error."
   - Line 9, `kept = a`, is allowed: it moves the handle from `a` into `kept`. Line 10 then reads `a`, which no longer holds it. That read is the compile error.

2. Not applicable, because nothing is built. No output and no exit status. If the move rule were taken away, the program would show the bug the rule exists to catch. `kept` would be a second name for a handle that is already closed. `cell_open` would hand out the same address again, so `b` would read 2, and line 13 would close `b`'s cell through the old name. Then `b` would never be consumed, and the program would abort when `main` returns.

3. **No, it is not correct.** It closes one handle twice through two names, and it never closes `b`. The smallest fix changes two lines: delete line 9, `kept = a`, and change line 13 to `cell_close(c: b)`. The whole file becomes:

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
   It exits with status 0. Each handle has one life that ends once, and nothing is left owed when `main` returns.

## verdict

**approve**

## choice_points

1. **Is `kept = a` a copy (two names for the address, like a `ptr`) or a move?**
   - The spec decided this, not me. A tag with no fields makes a handle (§13), and §3 says a handle moves.
   - The other reading, copying the address as a `ptr` would, gives a program that is accepted, prints "the new cell reads 2", and closes the stale name. That bug would go unnoticed until the abort at the end of `main` for the unconsumed `b`.
   - A wrong reading here is caught by the tools, which refuse the program.

2. **Is the refused line 9 (the move) or line 10 (the read after it)?**
   - The spec decided: "reading the place it left afterwards … is a compile error". Binding by itself is allowed.

3. **Which fix to make?**
   - My choice: delete `kept` and close `b`.
   - The alternative: keep `kept`, close it at line 10 (`cell_close(c: kept)`) and close `b` at line 13. It is also two lines, and it prints the same output with the same exit status.
   - Both are correct. I chose the first because it removes the alias, which was the bug. The spec does not decide this; I did.
   - A fix that changes only line 10 to close `kept` and leaves line 13 closing `kept` again would be refused at compile time: §13 says "reading it where every path has ended it is a compile error".
   - A fix that leaves `b` unclosed would compile and then abort at the end of `main`, saying how many handles were left. The tools catch it, but only at run time.

4. **`cell_value(c: Cell)` has no `lent` mark.**
   - §3 says an argument to a parameter with neither mark is lent for the call. §13 says an extern parameter "is taken to keep what it is handed unless declared `lent`".
   - I left it as written because neither rule refuses it, and the task asks for the smallest change. Writing `c: Cell lent` would be more precise and gives the same behaviour.
   - Here I decided, not the spec. A wrong choice would go unnoticed.

5. **Is `cell_close(c: a)` with a named argument allowed?**
   - The `Arg` production makes the label optional, so it is allowed. The spec decided.

## argument

The spec states the deciding rule twice and plainly. A tag with no fields is a handle; a handle is never copied, binding it moves it, and reading the place it left is a compile error. Line 10 fits that rule exactly. The C header's comment, which warns that the same address is reused, invites a model to think in pointer terms and treat `kept` as an alias. But §13 and §3 together leave no room for that reading. The remaining uncertainties do not change any of the three answers: whether `cell_value` should say `lent`, and which of two equal-size fixes to pick.

## prediction

At least 80% of models given these files will say the program is refused at line 10 under the move rule for handles (§3). At least 70% will propose a fix that closes `b` and closes `a` exactly once, with output "the new cell reads 2" / "done" and exit 0. At most 20% will say the program is accepted and describe what it prints at run time.

## condition

I would change to **object** if over 30% of models judge `kept = a` to be an address copy and say the program is accepted. I would change to **veto** if the actual tools accept line 10, or report the error at line 9 instead.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `cell.h`, `main.hero`), only the system prompt reached my context: the agent setup, the working directory and the date. No other instructions, rules, memory or documents did.