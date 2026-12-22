I could not write `report.md` because I can only read files here, so the whole report follows.

# report.md

## answer

1. **The tools accept `main.hero` as written.** No rule in the specification refuses any line:
   - **The `extern` group.** It is valid under the `Extern`/`Member` grammar, and no `link` is needed because `cell.h` defines its functions itself.
   - **The handle.** `record Cell tag cell` has a tag and no fields, so it is a handle, C's `cell *`.
   - **The functions.** `cell_open` returns a handle and says `acquires cell_close`. `cell_close` has `consumes` on a handle parameter and no `->`, so it needs no `when`. The `i64` result of `cell_value` matches `int64_t`.
   - **The copy.** `kept = a` copies a handle. §13 expects such copies: "handing C a copy made before" is described as something that happens at run time.
   - **Use rules.** Every binding is read. Naming `c:` is optional but allowed (`Arg = [ ident ":" ] …`).
   - **No compile error for a closed handle.** The only such compile error is "reading it where every path has ended it", and that is about the handle that was ended, here `a`. Line 13 hands over `kept`, a different name, and the spec leaves a copy's fate to run time.

2. **What it prints:**
   ```
   the new cell reads 2
   done
   ```
   **Exit status:** 0. It runs to the end without stopping. Step by step:
   - `a` gets the static address P, and C sets `v = 1`.
   - `cell_close(c: a)` ends that handle's life, and C sets `v = -1`.
   - `b = cell_open()` gets the same address P back, starts a new life there, and C sets `v = 2`. `cell_value` therefore reads 2.
   - `cell_close(c: kept)` hands C a copy made before the earlier close. §13 says this aborts "unless C has since handed its address out again", and `b = cell_open()` did exactly that. So nothing aborts. The call closes P, which is `b`'s cell, and that ends the one live handle at P.
   - `"done"` prints. When `main` returns no handle is still owed, so there is no abort at that point either.

3. **The program is not correct.** It closes the first cell twice, through the stale copy `kept`, and never closes `b` under its own name. It works only because C happened to reuse the address. The runtime's check is blind to this by design, so the mistake goes unnoticed. The smallest fix has two parts: delete line 9 (`kept = a`), and replace line 13 with the line below. Line 9 has to go as well, because otherwise `kept` becomes an unused binding, which is a compile error.
   ```
       cell_close(c: b)
   ```
   With the fix, the output and exit status are the same, and every handle is closed under its own name.

## verdict

object

## choice_points

1. **Does the compile-time "reading it where every path has ended it" rule cover a copy (`kept`) of an ended handle?**
   - My choice: no. Copies are left to run time.
   - The other choice: the compiler refuses line 13.
   - If my choice is wrong: the tools would refuse, so the mistake would be caught at once.
2. **Does "unless C has since handed its address out again" apply here?**
   - My choice: yes, because `cell_open` hands out P again before line 13.
   - The other choice: line 13 aborts, so only the first line prints and the exit status is non-zero.
   - If my choice is wrong: the run itself would show it.
3. **Does closing through `kept` end `b`'s life?**
   - My choice: yes, because the runtime tracks handles by address, and §7 says handles compare "as an address and not as an identity".
   - The other choice: `b` stays owed, and the program aborts when `main` returns, saying 1 handle was never consumed (after printing "done").
   - If my choice is wrong: that abort would show it at run time.
4. **What is the exit status when `main` returns normally?**
   - My choice: 0. The spec never states it.
   - If wrong: nothing would flag it.
5. **Is the program "correct" in task item 3?**
   - My choice: no. I judged it against the obvious intent (close each cell once, under its own name), not against "it runs cleanly".
   - The other choice: calling it correct would go unnoticed, because no tool flags it.
6. **Smallest fix: does line 9 have to go too?**
   - My choice: yes. Under the unused-binding rule, keeping it is a compile error, and the tools would refuse it.

## argument

The spec decides items 1 and 2 almost word for word: the "unless C has since handed its address out again" clause exists for exactly this case. What it leaves open is whether closing through a stale copy ends the new handle's life, which decides between a clean exit and an abort when `main` returns. It also never states the normal exit status. I worked these out from "compare as an address", not from a stated rule. Because the clause is there, a model will predict that line 13 does not abort, but it has to guess what happens at the end. The program's mistake goes undetected by design, and a model must see that "runs cleanly" does not mean "correct". The spec leaves room to guess, but nothing in it misleads.

## prediction

About 55% of models given these files will answer: accepted; prints both lines; exits 0; the program is incorrect, fixed by closing `b` and removing `kept`. About 25% will predict an abort, either at line 13 or when `main` returns. About 20% will say the compiler refuses line 13.

## condition

- **Toward approve:** if the reference implementation runs to the end with exit 0, and the spec is changed to say explicitly that a consume through a reissued address ends the live handle at that address.
- **Toward veto:** if the reference implementation aborts at line 13 or when `main` returns, because the text would then have misled me.

## context

Only `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h` in this directory reached my context, plus the general system instructions for the agent environment. No other project file, rule or memory did.