I couldn't save `report.md` because I have no tool that writes files, so the whole report is below as the brief allows.

# report.md

## answer

1. **No, the tools refuse `main.hero`, at line 10: `cell_close(c: a)`.** `Cell` is declared with a `tag` and no fields, so it is a handle (§13: "One with a `tag` and no fields is a **handle**… it is never copied (section 3)"). §3 says: "A handle… is never copied. What would copy it MOVES it instead (binding it, …), and reading the place it left afterwards, on any path, is a compile error." Line 9, `kept = a`, moves the handle from `a` to `kept`. Line 10 then reads `a` after the move, which is a compile error. No other line is refused: line 13's `cell_close(c: kept)` reads `kept`, which is still live.

2. **Does not apply, because the tools refuse the program and no binary is built.** For the record, if the program were run as written, `a` and `kept` would close the same handle twice. `b` would never be closed. Because `cell.h` hands out the same static address every time, nothing would catch this by comparing addresses. That is why the compiler's move rule is what stops it.

3. **No, the program is not correct.** It closes the first cell twice (once through `a`, once through `kept`) and never closes `b`. The smallest fix has two parts: delete line 9 (`kept = a`), and close `b` instead of `kept` at the end. The whole file as I would leave it:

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

   It prints `the new cell reads 2`, then `done`, and exits with status 0. The second `cell_open` sets `cells_made` to 2.

   Another fix that changes two lines: keep line 9 and write `cell_close(c: kept)` at line 10 and `cell_close(c: b)` at line 13. Changing only one line is not enough. For example, closing `kept` at line 10 still closes it again at line 13 and never closes `b`. The tools would then refuse it, or the program would abort when `main` returns.

## verdict

approve

## choice_points

- **Does `kept = a` copy or move the handle?** The spec decides this: §3 and §13 say a handle is never copied, so binding it moves it. If a model chose "copy", as it would for a `ptr`, it would say the program is accepted and predict output. The tools refuse that wrong choice: the compiler rejects line 10.
- **Which line is refused, 10 or 13?** The spec decides this: line 10 reads the place `a` left. `kept` is live at line 13. Naming line 13 instead would be a wrong answer that a person reading the compiler output would notice.
- **May the unmarked `cell_value(c: Cell)` take a handle without `lent`?** I chose yes. §3 says an argument to a parameter with neither mark is lent for the call. §13's "taken to keep what it is handed unless declared `lent`" could be read the other way, but I read it as about lends such as `cstr` and `ptr`. If it does apply to handles, the parameter would need `lent` and `cell_value` would be refused. Either way the tools would report it rather than let it pass silently, and it would not change answer 1.
- **May an argument be named when there is only one parameter (`c: a`)?** I chose yes. The `Arg` grammar allows an optional name anywhere, and the spec only *requires* names when two parameters share a type. The other reading would refuse every call in the file; that would be caught by the tools.
- **Does the `extern` group need a `link`?** I chose no. The functions are `static inline` in the header, and §13 says `link` is needed "when the symbols need one". If a library were required, the link step would fail, so this would be noticed.
- **Which fix to choose (delete the move, or close `kept` then `b`)?** This was my choice; both are correct and both print the same output. A wrong fix, such as one that leaves `b` unclosed, aborts when `main` returns (§13) or is refused at compile time, so it would be noticed.

## argument

`Cell` is a handle (a tag with no fields). §3 says a handle is never copied: binding it moves it, and reading the place it left is a compile error. So `kept = a` empties `a`, and line 10 is refused. §13 repeats "never copied (section 3)" in the handle paragraph, so a model reading either section reaches the same answer. The trap is that a model may carry over intuition from `ptr`/`cstr` ("a copied ADDRESS") and predict a run, a double close, or output that depends on the reused address. The spec contradicts that directly. The fix follows from the rule that `main` must consume every acquired handle. The only real ambiguity is §13's "taken to keep" sentence, and it doesn't affect the answer.

## prediction

About 75% of models given these files will say the program is refused at line 10 because the handle moved. About 20% will treat `kept = a` as a copy and predict a run or an abort. At least 85% of those who say it is refused will give a fix that closes `b`.

## condition

I would change my verdict to "object" if, in a sample of at least 20 runs, fewer than 50% of models named line 10 and the move rule. I would change it to "veto" if the real compiler accepts line 10 (that is, binding copies a handle) or refuses some other line first.

## context

Only `brief.md`, `task.md`, `spec.md`, `cell.h` and `main.hero` from this directory reached my context. Apart from the general tool-use setup, no other instruction, memory or document did.