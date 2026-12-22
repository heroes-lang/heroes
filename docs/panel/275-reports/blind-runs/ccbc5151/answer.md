I couldn't write `report.md` because I only have a file-reading tool here, so the whole report is below.

# report.md

## answer

**1. The whole of `main.hero`:**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(cs: [Counter]) -> i64
    sum @= 0
    for c in cs
        sum @ sum + counter_next(c)
    return sum

function main()
    cs = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(cs))
    counter_close(cs[0])
    still_open = cs.slice(from: 1, to: cs.len())
    print(total(still_open))
    for c in still_open
        counter_close(c)
```

**2. What it prints, and its exit status:**

```
60
52
```

- The first `total` reads 10 + 20 + 30 = 60. Each read adds one, so the counters are then at 11, 21 and 31.
- After the first counter is closed, `total` reads 21 + 31 = 52.
- All three handles have ended by the time `main` returns, so the "handle nobody consumes" abort does not fire. The exit status is 0.

**3. Do the tools accept it?** I believe they do, as written.
- `counter_open`, `counter_close` and `counter_next` are `static inline` in the header, so no `link` is needed.
- The header is not part of the platform layer, so no `layer` is needed.
- Every binding is used, the cell `sum` is re-bound, and every `()` line stands alone.
- `slice` names both its arguments.
- I know of no line the tools would refuse.

## verdict

approve

## choice_points

1. **How to declare the handle.** I wrote `record Counter tag counter` (a tag and no fields, so it is a handle).
   - The other choice copies `struct counter`'s field (`at: i64`). That gives a value record, not a pointer, so `counter_open`'s result type would disagree with `counter *`.
   - clang checks result types, so the tools would refuse that.

2. **Marking the life of the handle.** I wrote `acquires counter_close` on `counter_open` and `consumes` on `counter_close`.
   - Leaving the marks off: if `consumes` is kept, the rule "every call handing one back says which it is" refuses it. If both are dropped, the program compiles but has no leak or double-close checks, and nothing notices.

3. **`lent` on `counter_next`'s parameter.** I left it off.
   - The spec says an unmarked parameter "is taken to keep what it is handed", and it defines `lent` precisely only for records that are not handles. Writing `lent` is arguably more accurate, since C does not keep the pointer.
   - I believe both are accepted and behave the same. If one is wrong, nothing would notice. The text left this choice to me.

4. **What to pass to the second `total`.** I passed `cs.slice(from: 1, to: cs.len())`.
   - Passing `cs` again would hand the ended first handle to C. The spec says that aborts at run time, so the compiler would not refuse it; the program would crash there.
   - The text decided this one.

5. **Closing through a list element and a loop variable** (`counter_close(cs[0])`, `for c in still_open`).
   - The spec treats a copy of a handle as the same foreign thing. Its compile-time "read after end" rule applies only to `@ … consumes` parameters of the program's own functions.
   - So I took it that ending the handle through any copy counts. The other choice is a `@`-parameter close wrapper, which is more ceremony and gives the same output. I inferred this rule; the text does not state it outright.

6. **`total` taking `[Counter]` by copy rather than `lent`.** Copying the list copies only addresses, so the output is the same either way. The tools accept both.

7. **`counter_open(start: 10)` versus `counter_open(10)`.** With a single parameter, labels are optional. This makes no difference.

## argument

The spec settles everything this task needs:
- A tag with no fields makes a handle.
- `acquires` and `consumes` mark the start and end of its life.
- A `()` C result has no `->`.
- A handle copied into a list is still the same handle.
- Handing an ended handle to C aborts.

So the obvious trap, calling `total(cs)` again after the close, is named as an abort. The text sends you to slicing off the open counters. The only real gap is `lent` on a handle parameter of C's. Its meaning for handles is unstated, but either choice seems to give the same program. Everything else is decided, not guessed, so a careful first try is right.

## prediction

About 75% of models given these files will write a program that prints `60` then `52`, exits 0, and is accepted. About 15% will pass the closed counter again, or forget to close the rest, and get an abort at run time. About 10% will get the extern declarations wrong (the handle written as a value record, or missing `consumes`/`acquires`).

## condition

I would move my verdict to object if either of these happened:
- The compiler refuses consuming a handle through a list element or a `for` variable.
- `counter_next` without `lent` is refused or warned about.

In either case the spec would be hiding a required form. I would also object if more than a third of models handed the closed handle to `total` again.

## context

Only `brief.md`, `task.md`, `spec.md` and `counter.h` from this directory reached my context, plus the standard agent system prompt (tool-use instructions, working directory and date). No other project rules, memory or documents reached it.