I couldn't write `report.md` because I have no file-writing tool here, so the whole report follows instead.

# report.md

## answer

**1. `main.hero`, as I leave it**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(counters: [Counter]) -> i64
    sum @= 0
    for c in counters
        sum @ sum + counter_next(c)
    return sum

function main()
    cs = [counter_open(start: 10), counter_open(start: 20), counter_open(start: 30)]
    print(total(cs))
    first = cs[0]
    rest = cs.slice(from: 1, to: cs.len())
    counter_close(first)
    print(total(rest))
    for c in rest
        counter_close(c)
```

**2. What it prints, and its exit status**

```
60
52
```

- The first line is 10 + 20 + 30. Each `counter_next` returns the counter's value and then adds one, so the counters are now at 11, 21 and 31.
- The second line is 21 + 31.
- The exit status is 0. All three handles are ended by `counter_close`, so nothing aborts when `main` returns.

**3. Whether the tools accept it**

I believe they do. The one rule that matters is in section 13. When a call ends a handle, it is a compile error if the function later reads "a copy it made before … a value built holding it". So the program takes `rest` out of `cs` *before* it closes `first`, and it never reads `cs` again after any close. If you wrote `counter_close(cs[0])` and then `total(cs.slice(...))`, the compiler would refuse the line that calls `counter_close`. The final `for` loop is allowed: the rule exempts "a for loop's advance".

## verdict

object

## choice_points

1. **Closing the first counter while it still sits in `cs`.**
   - I took the remaining counters (`rest`) and the first one (`first`) out of `cs` before closing, and never read `cs` afterwards.
   - The obvious alternative closes `cs[0]` and then slices or reads `cs`. The tools refuse that at compile time.
2. **Whether `rest` "holds" the closed handle.**
   - The text says "a value built holding it". A slice that starts at 1 does not hold the first handle, so I read the rule as allowing it.
   - The spec doesn't say whether the compiler tracks this per element. If it tracks per value, `rest` would be refused because it comes from `cs`. That would be refused, not silent. Building `rest = [cs[1], cs[2]]` would be a safer way to write it.
3. **Handle declaration.**
   - I wrote `record Counter tag counter`. The spec says a record with a `tag` and no fields is a handle, so `tag` is required.
   - Listing the struct's field `at` instead would make it a by-value struct, not a pointer. clang would then refuse `counter_open`'s result against the header.
4. **Ownership marks.**
   - `counter_open` gets `acquires counter_close` and `counter_close` gets `consumes`. The spec requires this pairing.
   - Leaving the marks out would be refused: "where any extern consumes a handle type every call handing one back says which it is". If only the close were unmarked, the program would abort at runtime with a double close.
5. **`counter_next`'s parameter is plain, not `lent`.**
   - For a handle, the spec doesn't say what `lent` would add. I believe either would be accepted, and the behaviour would be the same.
6. **No `link`, no `layer`.**
   - The functions are `static inline` in the header, so there is no library to link, and the header includes no `hero_` file.
   - Adding `link "counter"` would make the link fail, so the tools would catch it.
7. **Integer widths.**
   - `int64_t` maps to `i64` and `void` to having no `->`. A wrong width would be refused against the header.
8. **`total` takes `[Counter]` by copy, not `lent`.**
   - Copying a list of handles copies addresses, so the result is the same either way, with no visible difference.

## argument

I made every decision from the text. The main question is whether closing the first counter is allowed while copies of it are still in the list. The spec settles that, but in one long, dense sentence in section 13, and the obvious first attempt is refused at compile time. Because the tools refuse a wrong answer instead of letting it run, the spec doesn't mislead. But a model has to find and read that sentence correctly, and the spec doesn't say how finely the compiler tracks which copies hold a handle (whether `slice` counts). Both are guesses, though tools that refuse wrong answers keep them from being silent. So the verdict is object, not veto.

## prediction

- Out of 10 or more models given these files, at most 50% will produce, on the first try, a program the tools accept that prints `60` then `52`.
- At least 30% will close `cs[0]` and then read `cs` again.

## condition

- **Approve:** if 70% or more of models get an accepted, correct program on the first try.
- **Veto:** if the tools accept close-then-read-`cs` and it then aborts or reuses freed memory at runtime, because then the text has misled.
- **Object stands, but for a different reason:** if the tools refuse my `slice` version.

## context

No instructions, rules, memory or documents reached my context other than `brief.md`, `task.md`, `spec.md` and `counter.h` from this directory, plus the agent system prompt giving the working directory and date.