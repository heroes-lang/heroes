I couldn't write `report.md` because my only tool here reads files. As the brief allows, the whole report is below.

# report.md

## answer

**1. The whole of `main.hero`:**

```
# Three C counters, summed while all are open and again once the first is closed.

extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(cs: [Counter]) -> i64
    acc @= 0
    for c in cs
        acc @ acc + counter_next(c)
    return acc

function main()
    counters = [counter_open(start: 10), counter_open(start: 20), counter_open(start: 30)]
    print(total(counters))
    rest: [Counter] @= []
    is_first @= true
    for c in counters
        if is_first
            counter_close(c)
            is_first @ false
        else
            rest @ rest.push(c)
    print(total(rest))
    for c in rest
        counter_close(c)
```

**2. Output and exit status:**

```
60
52
```

Exit status is 0. `counter_next` returns the current value and then adds one. The first `total` is 10 + 20 + 30 = 60, and it leaves the counters at 11, 21 and 31. Counter 0 is then closed, so the second `total` is 21 + 31 = 52. Every handle is consumed exactly once, so nothing aborts when `main` returns.

**3. Do the tools accept it?** I believe they do. The line I'm least sure of is `for c in cs` inside `total`. Section 3 says a `for` variable *moves* a handle, but it also says that what a function binds from a value it was lent "is lent too". I read that second rule as making `c` a lent handle, which can be passed on to `counter_next`. If the compiler reads it the other way and treats this as a move out of a lent array, it will refuse that line, and it will do so at compile time. My second risk is the `counter_next(c: Counter)` parameter with no mark. If the compiler wants `lent` there (section 13: "a lend reaches only one so declared"), it refuses the call `counter_next(c)`, again at compile time.

## verdict

**object**

## choice_points

1. **How to declare the handle.** I used `record Counter tag counter`. The spec decided this: a handle is "one with a tag and no fields". Without the tag, `record counter` with no fields would be checked against the C struct and refused because it's missing `at`. The record's name (`Counter` or `counter`) was my choice, and either is accepted.
2. **The non-consuming parameter of `counter_next`.** I left it unmarked (`c: Counter`). The other option is `c: Counter lent`. Section 3 makes an unmarked handle argument a lend. Section 13's "a parameter … is taken to keep what it is handed unless declared lent" could be read as requiring `lent`. If one form is wrong the tools refuse it, so a wrong choice would not pass silently. The run-time behaviour is the same either way.
3. **`counter_close`'s return.** I wrote no `->` for C's `void`. The grammar decided this.
4. **`link`.** I left it out, because the header defines the functions `static inline`. If a library were actually needed, the link would fail loudly.
5. **Removing the first counter from the list.** I moved every element out with a `for` loop, closing the first and pushing the rest onto a new list. The alternative is `counter_close(counters[0])` followed by `counters.slice(from: 1, to: 3)`. That probably gets refused, because it reads a place after one of its elements has ended, or because `slice` moves handles. I chose the loop to avoid that question; the spec doesn't settle it. Either way, a wrong choice is a compile error.
6. **Iterating in `total`.** I used `for c in cs` over the lent array. The alternative is indexing with `range` and `cs[i]`, which avoids the move-versus-lend question. If the `for` form is wrong, the tools refuse it.
7. **How `total` takes its list.** I left `cs` unmarked, which lends it, so `counters` can still be used afterwards. Writing `lent` should be equivalent. Writing `@` would mean writing `@counters` at the call site and would give the same output.
8. **Named argument `start:`.** I wrote it even though it's optional, since there's only one parameter.
9. **The first-element flag.** I used a `bool` cell. An `i64` index works the same way.

## argument

The spec settled the output exactly: it documents `counter_next`'s post-increment and requires every handle to be closed, so 60 and 52 follow. It also settled how to declare a handle (`tag`, `consumes`, `acquires`). What it left open is how a handle behaves under lending. Section 3's "a for loop's variable moves it" sits uneasily with "what it binds from it is lent too". Section 13's "a lend reaches only one so declared" leaves it unclear whether an unmarked extern handle parameter accepts a lent handle. Removing one handle from a list has no idiom in the spec, so I had to build a whole loop to get around it. All of these guesses fail loudly at compile time, never silently, so the problem is guessing, not being misled.

## prediction

About 85% of models given these files will report output `60` / `52` with exit status 0. About 45% will write a program that the tools accept as written. The most common failures will be `slice` or indexing after consuming `counters[0]`, and a `for` loop over a lent list being refused.

## condition

I would change my verdict to **approve** if the reference compiler accepts this program as written and also accepts the `lent`-marked and index-based variants, and if most fresh models' first attempts compile. I would change it to **veto** if the compiler accepted a version that double-closes or leaks a handle without telling anyone, or if the real output differed from 60/52.

## context

Nothing reached my context except the files in this directory (`brief.md`, `task.md`, `spec.md`, `counter.h`) and the system's agent framing, which gave the working directory and the date. No other instruction, rule, contract, memory or document reached it.