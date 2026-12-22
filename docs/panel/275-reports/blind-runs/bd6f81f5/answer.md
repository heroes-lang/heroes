I can't write `report.md` because I only have a file-reading tool here, so the whole report follows as my final answer, as the brief allows.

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
    cs = [counter_open(start: 10), counter_open(start: 20), counter_open(start: 30)]
    print(total(cs))
    rest = cs.slice(from: 1, to: cs.len())
    counter_close(cs[0])
    print(total(rest))
    for c in rest
        counter_close(c)
```

**2. Output and exit status:**

```
60
52
```

Exit status is 0.
- The first `total` reads 10 + 20 + 30 = 60, and each counter then moves up by one, to 11, 21 and 31.
- The second `total` reads only the two counters still open: 21 + 31 = 52.
- All three handles are closed before `main` returns, so the runtime's "handle nobody consumes" abort does not fire.

**3. Do the tools accept it?**

I believe they accept it as written.
- **Before the close:** `rest` is taken from `cs` before `cs[0]` is closed, and nothing reads `cs` after that call. So the rule against reading, after the ending call, "a copy it made before … a value built holding it" is not triggered. `rest` does not hold the first handle.
- **In the closing loop:** the loop closes the loop variable. The spec explicitly excuses "a for loop's advance", and nothing reads `rest` after the loop.
- **The extern group:** it needs no `link`, because the header's functions are `static inline`. It needs no `layer`, because `counter.h` is not one of the `hero_` headers.

The one line I'm unsure about is `counter_close(cs[0])`. If the compiler treats `rest`, a slice of `cs`, as a value that derives from `cs` and therefore holds the closed handle, it would refuse that line. A plain reading of the spec says it should not.

## verdict

**object**

## choice_points

1. **What to call the handle record.** I wrote `record Counter tag counter` with no fields, which makes it a handle (`counter *`).
   - Alternative: a record with the field `at: i64` would be the struct itself, not a pointer to it. The tools would refuse that through clang's check against `counter *` results.
2. **Integer width.** `int64_t` → `i64`, for both the parameter and the result. If the width were wrong, clang's width check would refuse it.
3. **Lifetime marks.** I put `acquires counter_close` on `counter_open` and `consumes` on `counter_close`.
   - If `consumes` were left out, the spec doesn't clearly say whether `acquires` naming a function that doesn't consume is refused. A double close or use-after-close could then **go unnoticed**.
   - If `acquires` were left out, nothing would be owed, and a leak would go unnoticed.
4. **`counter_next`'s parameter: plain or `lent`.** I left it plain.
   - The spec says a parameter without `lent` "is taken to keep what it is handed". For a handle, that seems harmless.
   - `lent` would probably also be accepted. The text doesn't say whether it matters for handles. Either way it **goes unnoticed**.
5. **Library and header marks.** I used no `link` and no `layer`. Adding `link` with a library that doesn't exist would be refused at link time. Adding `layer` would be refused, because only groups over the `hero_` layer may say it.
6. **Order of slice and close (the main choice).** I take `rest` before `counter_close(cs[0])`.
   - The other order is `counter_close(cs[0])` and then `total(cs.slice(...))`. That reads `cs` after one of its elements has ended.
   - The spec ("reading it where every path has ended it is a compile error") doesn't decide whether reading the whole list counts as reading the handle. It would be either **refused**, or accepted and correct at run time because `slice` drops index 0. The text leaves me to guess.
   - Binding each counter to a name and building the list from those names would make the close of `first` a compile error once the list is read later. The spec says this explicitly ("a value built holding it"), so that one is **refused**.
7. **How to close the rest.** I used a `for` loop, relying on the spec's "but a for loop's advance" exception. Leaving any counter unclosed would make the program abort when `main` returns, so it is **noticed at run time**.
8. **`total`'s parameter.** It takes a plain copy of the list. Handles are addresses, so `counter_next` reaches the same C counters either way, and the printed values don't depend on this. `lent` would behave the same.
9. **Named argument `start:`.** It is optional, because there is a single parameter. Either way is accepted.

## argument

The spec gives everything needed for the extern group: `tag` makes a handle, the integer width matches the header, and `acquires`/`consumes` are spelled out. The trouble is the task's real trap: closing one handle that sits inside a list, then using the rest of that list. The rule on reading copies "made before" the ending call covers names and "a value built holding it". It does not say whether reading the list that holds the ended handle, or a slice of it, counts as reading the handle. I avoided the question by slicing first. A model that closes first and slices afterwards has to guess, and so do I about whether the tools agree with me. The spec decided the FFI part; I decided the ordering.

## prediction

I expect 60–75% of models given these files to produce a program that prints `60` and `52` and exits 0. I expect at most 40% to order the slice before the close, as I did. About 25% will be refused or leak because they get the `consumes`/`acquires` marks wrong.

## condition

Two results would move my verdict to approve:
- the compiler accepts the "close `cs[0]`, then slice `cs`" order (or refuses it with a message pointing to slicing first), and
- my program as written compiles and prints 60 and 52.

If my program is refused at `counter_close(cs[0])` because `rest` came from `cs`, the spec misled me, and the verdict becomes veto.

## context

Only these files reached my context: `brief.md`, `task.md`, `spec.md` and `counter.h`, which `task.md` names. Apart from those, there was only the system framing, which gave the working directory and the date. No other rule, memory or document reached it.