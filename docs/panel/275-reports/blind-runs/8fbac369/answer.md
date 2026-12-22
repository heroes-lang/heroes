I can't write `report.md`: the only tool I have here is Read, which can't create files. As the brief allows, the whole report follows as my answer.

# report.md

## answer

1. **No, the tools refuse `main.hero` as written.** They refuse **line 10, `cell_close(c: a)`**.
   - Line 2 declares `record Cell tag cell` with a tag and no fields. Section 13 says such a record is a **handle**, and that "it is never copied (section 3)".
   - Section 3 says: "What would copy it MOVES it instead (binding it, …), and reading the place it left afterwards, on any path, is a compile error."
   - So line 9, `kept = a`, moves the handle out of `a`. Line 10 then reads `a` after the move, which is a compile error.
   - Lines 1–9 and 11–14 break no rule. Line 13, `cell_close(c: kept)`, would be valid on its own terms, because `kept` holds the live handle.

2. **Not applicable, because the program does not compile.** No binary is produced, so nothing prints and there is no exit status.

3. **The program is not correct.** The smallest fix changes two lines, line 10 and line 13. Each change replaces one name:
   ```
   extern "cell.h"
       record Cell tag cell
       function cell_open() -> Cell acquires cell_close
       function cell_close(c: Cell consumes)
       function cell_value(c: Cell) -> i64

   function main()
       a = cell_open()
       kept = a
       cell_close(c: kept)
       b = cell_open()
       print("the new cell reads ", cell_value(c: b))
       cell_close(c: b)
       print("done")
   ```
   - Line 10 now closes the handle where it lives now (`kept`).
   - Line 13 now closes `b`, which the original never closed. Section 13 makes an unclosed handle abort when `main` returns, so `b` has to be closed.
   - An equally small and cleaner version deletes `kept = a` and writes `cell_close(c: a)` … `cell_close(c: b)`.
   - Either fixed version prints `the new cell reads 2`, then `done`, and exits with status 0. In `cell.h`, `cells_made` reaches 2 on the second open, and the same static address is handed out again.

## verdict

**approve**

## choice_points

- **Does `kept = a` copy the address, as a `ptr` would, or move the handle?**
  - The text decided this, not me: sections 3 and 13 say a group's handle is never copied, and that binding it moves it.
  - Reading it as an address copy would lead to a different answer. The program would be accepted, print `the new cell reads 2`, and then close a handle that had already ended. That would be a runtime abort, or a silent double close on the reused address.
  - A wrong choice here would be refused by the compiler, so it could not go unnoticed in practice. It would only make the report wrong.
- **May `cell_value(c: Cell)` take a handle with no mark (`lent`, `borrows`)?**
  - I chose to accept it. Section 3 says an argument to a parameter with neither mark is lent for the call. Section 13's "taken to keep what it is handed unless declared `lent`" talks about lends of `str` and field bytes.
  - The other reading would make line 12 refuse as well, or make the call keep `b`. Either way it would not change item 1, because line 10 fails first.
  - This is partly my own decision; the text leaves a slight tension here.
- **Is the named argument `c:` allowed when there is only one parameter?** Yes. The `Arg` production makes the name optional. The text decided this.
- **Does the group need `link`?** No. The functions are `static inline` in the header, and section 13 says `link` is only needed when the symbols need a library. The text mostly decided this.
- **Which fix to give (rename vs delete)?** This was my choice. Both are refused by nothing, and both print the same output.

## argument

Section 13 says plainly that a tagged record with no fields is a handle, and that it is "never copied (section 3)". Section 3 says plainly that binding a handle moves it, and that reading the place it left is a compile error. The program's trap only works if you think of a handle as a C pointer that is copied: close it, the address is reused, then close the stale copy. The specification shuts that door before runtime, so the line is easy to find: line 10. The only real tension is whether an extern handle parameter with no mark is allowed, and that does not affect the answer. A careful model gets this right first time.

## prediction

About 75% of models given these files will say the program is refused at line 10 under the section 3 move rule. About 20% will treat the handle as an address copy and predict output or a runtime abort. About 60% of all models will also close `b` in their fix.

## condition

I would change my verdict to object if fewer than half of the sampled models named line 10 and the move rule. I would also change it if the real compiler accepted `kept = a` as a copy, or refused line 12 for the unmarked handle parameter.

## context

Nothing reached my context beyond `brief.md`, `task.md`, `spec.md`, `main.hero` and `cell.h`, apart from the standard agent system prompt and tool descriptions.