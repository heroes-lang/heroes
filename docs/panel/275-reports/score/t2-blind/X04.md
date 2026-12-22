I couldn't write `report.md` because I have no tool that creates files. As the brief allows, here is the whole report as my answer.

# report.md

## answer

1. **No, the tools refuse `main.hero`.** They refuse line 10, `cell_close(c: a)`. `Cell` is declared `record Cell tag cell` with no fields, so it is a handle (section 13: "One with a `tag` and no fields is a **handle**"). Section 13 says a handle "is never copied (section 3)". Section 3 says: "What would copy it MOVES it instead (binding it, …), and reading the place it left afterwards, on any path, is a compile error." So line 9, `kept = a`, moves the handle out of `a`, and line 10 reads `a` after that move. Line 10 is the first refusal.

2. **It prints nothing, because it does not compile.** There is no binary, so nothing is printed and there is no exit status from the program. The compiler exits with a failure status.
   - Even if line 10 were accepted, the program would still be wrong in two ways. Line 13 would end the same life a second time. Section 13 says that "reading it where every path has ended it is a compile error", and that elsewhere "handing it to C again … aborts".
   - Also, `b` is never consumed, and "a handle nobody consumes … aborts when `main` returns".

3. **It is not correct.** The program keeps a stale copy of a handle after its life has ended and closes it again. Because `cell.h` hands out the same address every time, that second close would really close `b`'s cell. The smallest fix is two edits:
   - delete line 9 (`kept = a`);
   - change line 13 so that it closes `b` instead of `kept`.

   The fixed program:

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

   This version prints `the new cell reads 2` and then `done`, and exits with status 0. The value is 2 because `cells_made` is 2 at the second open.

## verdict

**approve**

## choice_points

- **Is `kept = a` a copy or a move?** The spec decides this: a handle is never copied, and binding it moves it (sections 3 and 13). If you read it as a copy instead, you would predict that the program runs and prints "reads 2", or "-1" after a double close. That wrong choice would not go unnoticed: the compiler refuses line 10.
- **Is a handle passed to `cell_value(c: Cell)`, a parameter with no mark, a move or a lend?** Section 3 decides it is a lend ("An argument to a parameter with neither mark … is LENT"). If it were a move, `b` would be gone at line 13 and the compiler would refuse that line too. Either way the call does compile, so this choice does not change the answer.
- **Which line is "the" refused line?** I chose the first one, line 10. A compiler that keeps going after that error might also report line 13 if `kept` and `a` were confused. Neither choice goes unnoticed, because both are compile errors.
- **How to fix it?** I chose: delete `kept = a` and close `b`. The other option is to keep `kept`, delete line 10, and add `cell_close(c: b)`. That leaves two live handles at the same C address at once. The spec does not say what the runtime makes of that, so that fix's behaviour is left open, though C itself would not complain. Fixing only the compile error, without closing `b`, would compile but abort at `main`'s return because `b` was never consumed. The runtime would catch that, but the compiler would not.
- **Naming the argument `c:` with only one parameter:** this is allowed, because the `Arg` grammar makes the label optional. That one was not my choice to make.

## argument

The spec explicitly states that a fieldless tagged record is a handle, that a handle is never copied, and that binding one moves it, after which reading the source is a compile error. Applying those three rules in order points to line 10 with no guessing. The header's reused address is bait for a reader who thinks of handles as C pointers. The spec heads that off: a stale copy of a handle cannot exist. The fix is the plain owned pattern: close each handle once, and consume `b` before `main` returns. I had no rule left to make up. The only judgement call was choosing a minimal fix, and the spec's abort-on-unconsumed rule narrows that.

## prediction

I expect at least 80% of models given these files to refuse line 10 under the move rule. I expect at most 15% to predict output such as "the new cell reads 2" or "-1".

## condition

I would change my verdict to object if more than 30% of models treated `kept = a` as a copy and predicted the program runs. I would also change it if the real tools accepted line 10, for example by treating the extern handle as a copied address like `ptr`.

## context

Nothing else reached my context: no instruction, rule, contract, memory or document other than `brief.md`, `task.md`, `spec.md`, `cell.h` and `main.hero`, plus the standard system prompt for the agent environment.