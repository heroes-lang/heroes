I couldn't create `report.md` because I have no tool that writes files, so the full report follows here.

# report.md

## answer

1. **No, the tools refuse `main.hero`. They refuse line 10, `cell_close(c: a)`.**
   - `record Cell tag cell` is a record with a `tag` and no fields, so it is a **handle** (§13: "One with a `tag` and no fields is a **handle**"). §13 adds that a handle "is never copied (section 3)".
   - §3: a handle "is never copied. What would copy it MOVES it instead (binding it, …), and reading the place it left afterwards, on any path, is a compile error."
   - Line 9, `kept = a`, binds the handle, so it moves it from `a` into `kept`. Line 10 then reads `a` after the move, which is a compile error under §3.
   - Lines 1–9 are fine:
     - The extern group's grammar allows a function with no `->`.
     - `acquires`/`consumes` are on a value that reaches a handle.
     - A named argument `c:` is allowed by `Arg = [ ident ":" ] …`.
     - The unmarked handle parameter of `cell_value` is lent for the call (§3).

2. **Nothing is printed, because no binary is built.** The program never runs, so there is no exit status. If the move were somehow missed, `kept` and `b` would hold the same address: `cell.h` reuses its one static cell. Line 13 would then close the live cell `b` through a stale name, and `b` would never be closed. The move rule exists to catch exactly this.

3. **The program is not correct.** The intent is: open a cell, close it, open a new one, print its value, close it. The smallest correct change deletes line 9 and closes `b` instead of `kept`:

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

   - **Output:** `the new cell reads 2`, then `done`, exit status 0.
   - **Why 2:** `cells_made` goes 1 then 2, and `cell_open` sets `v = 2`.
   - **Why it ends cleanly:** every handle is consumed exactly once, so nothing aborts when `main` returns.

## verdict

approve

## choice_points

1. **Does `kept = a` copy or move?**
   - *Decided by the spec*, in §3 and §13: it moves.
   - The other reading treats a handle like a `ptr`, which §3 calls a "copied ADDRESS". The program would then be accepted and run into the address-reuse bug.
   - A wrong choice is refused by the compiler, which would contradict a model that wrongly predicted acceptance.

2. **Which line is refused: 10 (reading a moved place) or 13 (consuming an alias)?**
   - *Decided by the spec*: line 10, the first read after the move.
   - Reporting line 13 would be a wrong diagnosis. The tool shows the real line.

3. **Is `cell_value(c: Cell)` correct unmarked, or does it need `lent`?**
   - *My choice*, based on §3: an unmarked parameter lends a handle for the call, and §9 confirms that.
   - §13's "a parameter … is taken to keep what it is handed unless declared `lent`" could suggest the opposite. I read it as being about `cstr`/`ptr` lends. Adding `lent` would change nothing here.
   - If the strict reading were right, the compiler or clang check would be the place to refuse it. The spec doesn't say clearly.

4. **What is the minimal fix?**
   - *My choice*: delete `kept = a` and close `b`.
   - The other fix closes `kept` on line 10 and `b` on line 13. It behaves the same, also changes two lines, and leaves a pointless alias.
   - A fix that forgets to close `b` compiles. It aborts only when `main` returns ("a handle nobody consumes aborts when `main` returns"), so the compiler does not catch it; it shows up at runtime.

5. **How does `print` format the output?**
   - *Decided by the spec*: no separator, so the space comes from the literal, giving `the new cell reads 2`.
   - Assuming a separator would give a double space. Nothing checks that, so it would go unnoticed.

6. **What does the value print as?**
   - *Decided by `cell.h`*: 2, not 1, because `cells_made` keeps counting across opens.
   - Predicting 1 or -1 would go unnoticed by the tools.

## argument

The spec says outright that a tagged, fieldless extern record is a handle and that a handle is never copied. Binding it moves it, and reading the old place is a compile error. That pins the refusal to line 10 and names the rule. The header's address reuse is a lure: a model that treats handles like `ptr` (§3 says a `ptr` copies its address) would accept the program and trace a stale-alias bug. But §13 links handles to §3's move rule. The only real ambiguity is §13's "taken to keep" sentence about unmarked parameters, and it doesn't affect this task. The fix and its output follow from `cell.h`.

## prediction

At least 80% of models given these files will say the program is refused at line 10 under the §3 move rule. At least 70% will give the fix with output `the new cell reads 2` / `done` and exit 0. At most 15% will say the program is accepted.

## condition

I would change my verdict to object if more than 30% of models said `main.hero` is accepted, treating the handle as a copied address. I would also change it if the reference compiler accepted line 9–10, or refused the unmarked handle parameter of `cell_value`.

## context

Only the system and user instructions plus `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` from this directory reached my context. No other rules, memory or documents did.