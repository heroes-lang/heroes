I couldn't write `report.md` because I have no file-writing tool here, so the whole report follows as my answer, as the brief allows.

---

# report.md

## answer

1. **Yes, the tools accept `main.hero` as written.** No rule refuses any line:
   - `record Cell tag cell` has a `tag` and no fields, so it is a handle, C's `cell *`.
   - `cell_open() -> Cell acquires cell_close` names how each handle's life ends. That satisfies "every call handing one back says which it is".
   - `cell_close` has no `->`, so it returns `()`, which is C's `void`. Its `consumes` needs no `when`.
   - `cell_value -> i64` matches `int64_t`.
   - No `link` is needed, because the functions are `static inline` in the header ("`link` a library when the symbols need one").
   - `kept = a` is allowed. A handle "is a copied ADDRESS", and copies of it are allowed.
   - Every name is used. The `()` calls stand alone. `print` takes a `str` and an `i64`.
   - The compile-time "ended on every path" rule (§13) covers a function's `@ … consumes` *parameter*. It does not cover a local in `main`. For locals, the spec says the error is caught at run time ("elsewhere … aborts").

2. **What it prints, and its exit status:**
   ```
   the new cell reads 2
   done
   ```
   Exit status **0**, and it runs to its last line.
   - Line 10 ends `a`'s life.
   - Line 11 gets the same static address back from C. `cells_made` is now 2, so `cell_value` reads 2.
   - Line 13 hands C `kept`, a copy made before `a` was ended. That would normally abort: "handing C a copy made before" aborts, "unless C has since handed its address out again". C has done exactly that at line 11, so there is no abort. `cell_close` runs and sets `v = -1`.
   - Handles compare "as an address and not as an identity", so this call ends the life that now sits at that address, which is `b`'s.
   - When `main` returns, no handle's life is still open, so the "handle nobody consumes" abort does not fire.

3. **The program is not correct.** Line 13 closes a stale copy of a handle that was already closed. `b` is never closed by its own name. The program finishes cleanly only because C happens to reuse the address, and the runtime's check is blind to that case by design. The smallest fix is to delete line 9 (`kept = a`), because once line 13 no longer uses it, `kept` would be an unused binding, which is a compile error. Then close `b` instead:
   ```
   function main()
       a = cell_open()
       cell_close(c: a)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   It prints the same two lines, exits 0, and every handle's life is ended by its own name.

## verdict

**approve**

## choice_points

1. **Is a consumed local refused at compile time?** I read the §13 compile-time rule as covering only a function's `@ … consumes` parameter, so the line is accepted. The other reading would refuse line 13 when compiling. A tester would notice a wrong choice here, because the tools would accept something the model said they refuse, or the reverse.
2. **Does line 13 abort?** The spec decided this: there is no abort, because C handed the address out again. Assuming an abort would predict one printed line and a non-zero exit. The run would contradict that.
3. **Which life does line 13 end?** I chose `b`'s, on the grounds that handles are compared "as an address and not as an identity". The other reading is that the runtime tracks identity, so `b` stays open and the program aborts when `main` returns ("saying how many": 1). The spec implies my reading but never says it outright. Running the program would expose a wrong choice.
4. **Is a handle that is never consumed by name a static error?** I read it as run-time only ("aborts when `main` returns"). The other reading would refuse the program when compiling.
5. **Is a missing `link` an error?** I read it as fine, because the symbols are header-inline. A wrong choice would show up as a link failure.
6. **Smallest fix.** I removed `kept` as well as changing line 13, because the unused-binding rule forces it. Changing only line 13 would be refused by the tools.

## argument

The spec settles the key point word for word: handing C a copy made before aborts, "unless C has since handed its address out again". `cell.h` exists to trigger exactly that exception. Add address-based comparison, and the run is two lines with exit 0 and a silent bug. That matches the spec's own warning that such misuse can go undetected. The spec only implies, without stating, that the life ended at line 13 is `b`'s. Still, "address, not identity" is enough to reach it. A careful model gets this right on its first try, and the deciding sentences are explicit. The program is wrong: it double-closes `a` and never closes `b` by name. The fix has to drop `kept` too.

## prediction

About 65% of models given these files will give all three of these answers: accepted, the two lines with exit 0, and the fix of closing `b` and removing `kept`. The usual misses would be predicting an abort at line 13 or at the end of `main` (about 25%), or leaving `kept` in the fix (about 10%).

## condition

Two results would change the verdict to object or veto. First, if the real tools abort at line 13, or when `main` returns because `b` is still open, then the spec misled me. Second, if fewer than about 40% of models reach "no abort, exit 0", the implied part is too hidden.

## context

Nothing reached my context except `brief.md`, `task.md`, `spec.md`, `cell.h` and `main.hero` in this directory, apart from the agent's standard system instructions. No other rules, memories or documents.