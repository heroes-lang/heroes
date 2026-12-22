I couldn't save `report.md` because I have no tool that writes files, so the full report is below, as the brief allows. I wrote the program but couldn't compile or run it, so the output and whether the tools accept it are my reading of the spec, not test results.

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
    counters = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(counters))
    still_open = counters.slice(from: 1, to: counters.len())
    counter_close(counters[0])
    print(total(still_open))
    for c in still_open
        counter_close(c)
```

**2. What it prints, and its exit status:**

```
60
52
```

The first `total` returns 10 + 20 + 30 = 60, and the counters move on to 11, 21 and 31. After the first counter is closed, the second `total` returns 21 + 31 = 52. The exit status is 0. Each of the three handles is ended exactly once: the first through `counters[0]`, the other two in the last loop. So the check when `main` returns finds no handle still open.

**3. Will the tools accept it?** I believe they will, and that no line is refused. The risky step is building `still_open` before closing `counters[0]`, and never reading `counters` after that call. Section 13 makes it a compile error to read, after the call that ends a handle, "a copy it made before: … a value built holding it". The obvious version, `total(counters.slice(from: 1, to: 3))` written after the close, reads `counters`, which still holds the closed handle. I expect the tools to refuse that version, pointing at the `counter_close(counters[0])` line. The final `for` loop is safe because the spec exempts "a for loop's advance".

## verdict

object

## choice_points

1. **When to take the still-open counters.** I sliced before the close; the other order slices after it. Section 13 implies the other order is refused at compile time, so a wrong choice is caught, not missed. But the rule is buried in one long sentence, so a model has to find it.
2. **Whether to mark the handle parameter of `counter_next` (and `total`'s list) `lent`.** I left both unmarked. The spec defines `lent` without `@` only for "a group's record that is no handle". A plain handle is described as "a copied ADDRESS", so I think either choice behaves the same. I'm not sure the tools would accept `lent` on a handle; if not, they would refuse it rather than miss it.
3. **The return of `counter_close`.** C's `void` is written as no `->`. I added no `when` because there is no result to test. Writing `-> i64 when 0` would be refused, since the C result type is checked against the header.
4. **`link`.** I left it out because the functions are `static inline` in the header, and the spec says `link` is needed "when the symbols need one". Naming a library that doesn't exist would fail at link time, so it would be noticed.
5. **`layer`.** I left it out because `counter.h` includes no `hero_` header. Adding it wrongly is refused ("no other group may").
6. **The handle record.** I wrote `record Counter tag counter` with no fields, which makes it a handle (`counter *`). Copying the struct's `at` field instead would declare the struct by value, and returning that would not match the header's `counter *`, which clang's check would refuse.
7. **`acquires counter_close` on `counter_open`.** I included it. Without it, closing a handle would be refused, because a call that hands back a consumed handle type must say which kind of call it is.
8. **How the remaining counters are closed.** I used a `for` loop over `still_open`. Indexing `still_open[0]` and then `still_open[1]` would read the list after ending a handle it holds, and I expect the tools to refuse that.

## argument

The spec settles nearly everything: how to bind the header, `tag`, `acquires`/`consumes`, `void` written as no `->`, and the exemption for the `for` loop. The task is built around one trap: closing the first counter while it still sits in a list that is read afterwards. Section 13 does decide that case ("a value built holding it", read after the call that ends the handle, is a compile error), but only inside one very dense sentence. A first-try model will likely write the natural slice after the close, and the tools will then refuse it. The tools catch the mistake, so the spec does not mislead, but on the first try the model is guessing. Whether `lent` is allowed on a handle is also left open.

## prediction

About 40% (±15) of models given these files will write the slice before the close, or use some other ordering that avoids reading the list after it, and so pass the compile on the first try. About 85% will predict the output `60` / `52` with exit status 0.

## condition

I would change the verdict to approve if at least 70% of models avoid reading the list after the close on their first try. I would change it to veto if the compiler accepts reading `counters` after `counter_close(counters[0])` and the program then aborts, or behaves wrongly, at run time. In that case the spec's wording would have misled.

## context

Only `brief.md`, `task.md`, `spec.md` and `counter.h` from this directory reached my context, plus the system and harness instructions, which name the working directory and the date. No other rule, memory or document reached it.