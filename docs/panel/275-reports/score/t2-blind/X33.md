I only have a file-reading tool, so I couldn't write `report.md`. As the brief allows, the whole report is below.

# report.md

## answer

1. **The tools refuse `main.hero` at line 13, `cell_close(c: kept)`.** Lines 1–12 are accepted. The `extern` group needs no `link` because the functions are `static inline` in the header. `record Cell tag cell` is a handle, a `cell *`. `cell_open` says `acquires cell_close`, so the rule that "every call handing one back says which it is" is met. Naming the only argument (`c:`) is allowed, because `Arg = [ ident ":" ] …`.
   - The rule that refuses line 13 is in §13: "Giving one back ends it … reading it, or another name, field or element the function bound to the same handle, a thread's aside, where every path has ended it is a compile error."
   - Line 9 (`kept = a`) makes `kept` a second name for the same handle in `main`.
   - Line 10 hands `a` to `cell_close`, which says `consumes`. That ends the handle's life on every path.
   - Line 13 then reads `kept`, a name bound to that ended handle, so it is a compile error.
   - The runtime exception "unless C has since handed its address out again" covers a copy made before the handle ended that the compiler cannot see. It does not cover a name in the same function that the compiler can see, and it never comes into play here.
2. **Nothing runs.** The tools give no binary, so the program prints nothing and has no exit status. The question of where it stops and why doesn't arise.
3. **The program is not correct.** It closes the first cell twice, once through `a` and once through `kept`, and it never closes `b`. The smallest fix is to delete line 9 (`kept = a`), because once nothing reads `kept` it would be an unused binding, which is a compile error. Then close `b` instead:
   ```
   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   This version prints `the new cell reads 2` and then `done`. The exit status is 0, which I assumed: when `main` returns, every handle has been consumed.

## verdict

object

## choice_points

- **How far the compile-time "bound to the same handle" rule reaches.**
  - *The sentence is ambiguous:* it follows a colon after the clause about `@ … consumes` parameters, so "the function" could mean only such a consuming function.
  - *My choice:* the rule applies to any function, including `main`, where a handle's life has ended. Result: compile error at line 13.
  - *The other reading:* the rule applies only inside consuming functions. Then the runtime rule decides. The copy was made before the close, but C has since handed out the same address again (`the_cell`), so there is no abort. `kept`'s close would end `b`'s life. Output: `the new cell reads 2`, `done`, exit 0. The double close would go unnoticed.
  - *If my choice is wrong,* the tools would not catch it. Under the other reading the program silently "works".
- **Whether a handle parameter without `lent` (`cell_value(c: Cell)`) is legal.**
  - *My choice:* legal. The "kept unless `lent`" rule is about lends, and a handle is a copied address.
  - *The other reading:* the declaration is refused, which would move the error to line 5.
  - *If my choice is wrong,* the tools would refuse the declaration, so the mistake would be caught.
- **Whether a `consumes` result type of `()` with no `when` is fine.**
  - *My choice:* yes. `when` is only needed if it is written, and without it the consume always counts.
- **No `link` for a header-only `static inline` library.**
  - *My choice:* allowed ("when the symbols need one"). If this is wrong, the linker would refuse it.
- **Exit status when `main` returns normally.**
  - *My choice:* 0. The spec never says so. If this is wrong, nothing would refuse it.
- **What the fix should be.** It could close `b` (my choice) or close `kept` and drop `b`'s close. Removing `kept` is forced, otherwise it is an unused binding, which the tools refuse.

## argument

The deciding sentence is in §13, inside a long clause about `@ consumes` parameters. A reader can take its scope as "the function that consumes" or as "any function". The task looks built so that the two readings diverge. Under one, the program is refused at line 13. Under the other, the runtime's address-reuse exception lets it run cleanly: it prints two lines, exits 0, and the double close goes unnoticed. The spec does contain a rule that catches this. But it is buried, its scope depends on how you parse it, and it sits right next to a runtime exception that invites the opposite answer. A careful model can get it right, but it has to guess the scope. That is why I object rather than approve or veto.

## prediction

About 50% (±15) of models given these files will say the program is refused at line 13 under the §13 alias rule. Most of the rest will say it runs, printing `the new cell reads 2` and `done` with exit 0. Over 85% will give the same fix (drop `kept`, close `b`).

## condition

I would change my verdict in either of these cases:

- **To approve:** if the reference compiler refuses line 13 and at least 80% of models reach that answer on their first try.
- **To veto:** if the compiler accepts the program (that is, the rule applies only inside consuming functions), since then my reading was itself misled by the text.

## context

Only `brief.md`, `task.md`, `spec.md`, `cell.h` and `main.hero` from this directory reached my context, plus the standard agent system prompt (the tool definitions and the working directory/date). No other rules, memories or documents reached me.