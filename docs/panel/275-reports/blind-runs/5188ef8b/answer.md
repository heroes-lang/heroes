I only have a file-reading tool here, so I could not create `report.md`. As the brief allows, the whole report follows as my answer.

# report.md

## answer

**1. The whole of `main.hero`:**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(counters: [Counter]) -> i64
    acc @= 0
    for c in counters
        acc @ acc + counter_next(c)
    return acc

function main()
    cs = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(cs))
    still_open = cs.slice(from: 1, to: 3)
    counter_close(cs[0])
    print(total(still_open))
    for c in still_open
        counter_close(c)
```

**2. Output and exit status:**

```
60
52
```

- The first line is 10 + 20 + 30. `counter_next` returns a counter's current value and then adds one to it.
- After the first call the counters hold 11, 21 and 31. The first is closed, so the second line is 21 + 31.
- Exit status is 0. Three lives were acquired and three were consumed, so nothing aborts when `main` returns.

**3. Do the tools accept it?** I believe they do:
- **Header and types:** the header is named, and no `link` is needed because the functions are `static inline`. `int64_t` is `i64`, and `counter *` is a handle declared with `tag counter`.
- **Lifetimes:** `counter_open` begins a life with `acquires counter_close`, and `counter_close` ends one with `consumes`. Each handle is consumed exactly once. The last loop consumes its loop variable, which the spec covers when it exempts "a `for` loop's advance".
- **Order of reads:** `still_open` is built before `cs[0]` is closed, and it does not hold that handle. Nothing reads `cs` after the close.
- **Residual risk:** a conservative checker might treat `still_open` as "a value built holding" the ended handle, because it was sliced from `cs`. If so, it would refuse the line `counter_close(cs[0])`.

## verdict

**object**

## choice_points

1. **How to name "the counters still open".**
   - *My choice:* slice `cs` before the close, then close `cs[0]`, then read only the slice.
   - *Alternative A:* close first, then use `cs.slice(...)`. This reads the place that holds the ended handle. The spec does not say whether reading the whole list counts as "reading it where every path has ended it", so this might be a compile error or might pass.
   - *Alternative B:* call `total(cs)` again. That would pass the closed handle to C. The spec says this is refused at compile time where it can be seen, and otherwise aborts at run time. It is refused one way or the other, not left unnoticed.
2. **Whether a slice taken before the close counts as "a copy it made before".** I judged that it does not, because it holds no copy of the first handle. The spec does not say whether the checker reasons per element or per value. If it reasons per value, the tools refuse the close line, which is noisy rather than silent.
3. **Whether `counter_next`'s parameter is `lent`.** I left it unmarked, so C is taken to keep it. That is harmless for a handle, which is only an address. Marking it `lent` would probably also be accepted. The spec says what `lent` means for a non-handle record, but not for a handle. Either choice prints the same.
4. **How to close the remaining counters.** I closed them with a `for` loop over the slice. Using names (`b`, `c`) is the other way. Both work, and the spec's "for loop's advance" exemption covers the loop.
5. **Record name and tag.** I wrote `Counter tag counter`. Leaving out the tag would give a record with fields, the struct itself rather than a pointer. clang would then refuse the parameter types or the missing field `at`, so this mistake is refused.
6. **`total` as a loop or as `fold`.** I used a loop. `fold` with a helper `(acc: i64, item: Counter)` gives the same result.
7. **`counter_close` without `->`.** C's `void` is `()`. If `when 0` were added, the tools would refuse it because the function has no result.

## argument

The spec answers the FFI side clearly: a handle is a tag with no fields, and the `acquires` and `consumes` marks are spelled out. Section 13 even anticipates closing in a `for` loop. What it leaves to guessing is the task's central step: closing one element of a list of handles and then using "the rest". The rule about "a copy it made before … a value built holding it" does not say whether a list or slice counts per element. It also does not say whether reading a list that holds an ended handle is a read of that handle. A model has to guess the order: slice before or after the close. A wrong guess is caught, either by the compiler or by an abort, but whether the first try compiles depends on how the checker reads that rule.

## prediction

- About 70% of models given these files will produce output `60` then `52` with exit status 0.
- About 50% will produce a program that I believe compiles as written, with the slice taken before the close and every handle closed exactly once.
- About 20% will reuse `cs` after the close, either by calling `total(cs)` or by slicing after the close.

## condition

I would change the verdict to **approve** if the reference tools accept slicing after the close and running repeated trials gives over 80% correct first-try programs. I would change it to **veto** if the tools accept `total(cs)` after the close and run it without a refusal or an abort, because the spec says that is caught.

## context

No other instruction, rule, contract, memory or document reached my context. I read only `brief.md`, `task.md`, `spec.md` and `counter.h` in this directory, plus the system's tool and working-directory preamble. I ran no tools other than reading files, so the program was not compiled or run, and the output above is derived by hand.