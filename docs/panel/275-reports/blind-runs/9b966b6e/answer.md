I can only read files here, so I could not write `report.md`. The whole report follows instead.

# report.md

## answer

**1. `main.hero`, as I leave it:**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(cs: [Counter] lent) -> i64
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

**2. Output and exit status:**

```
60
52
```

- The first line is 10 + 20 + 30. Each `counter_next` returns the current value and then adds one, so the counters move to 11, 21 and 31.
- The second line is 21 + 31.
- The exit status is 0.
- Every handle is consumed, so nothing aborts when `main` returns.

**3. Do the tools accept it?** I believe they do. The one point of doubt is the rule in §13: the call that ends a handle is a compile error if the function later reads "a copy it made before … a value built holding it".
- I take `still_open` before the close, and after the close I never read `counters` again.
- The closing loop's reads of `still_open` are covered by the "for loop's advance" exemption.
- If the checker treats a slice of `counters` as "holding" `counters[0]` anyway, it would refuse the line `counter_close(counters[0])`. I think that unlikely, because the slice does not contain that handle.

## verdict

**object**

## choice_points

1. **Handle versus record with fields.** I wrote `record Counter tag counter` with no fields, which makes it a handle (`counter *`). The alternative is `record counter` with the field `at: i64`, which is the struct by value. clang's check would then refuse it, because the functions take and return pointers. A wrong choice here is refused.
2. **Lifecycle marks.** I wrote `acquires counter_close` on `counter_open` and `consumes` on `counter_close`. The spec does not require these for a function with no `when`. If they are left out, I believe the rule "where any extern consumes a handle type…" does not fire. Leaks and double closes would then go unnoticed, or become C's problem as a double `free`.
3. **`counter_next(c: Counter)` without `lent`.** "Taken to keep" is harmless for a handle. Adding `lent` would probably also be accepted. Either way the difference goes unnoticed.
4. **No `link` and no `layer`.** The functions are `static inline` in the header, so no library is needed. Adding `link "counter"` would probably fail at link time, so that error would be refused.
5. **Ordering around the close.** This is the main choice. I take the slice of still-open counters before closing `counters[0]`.
   - The natural alternative is `counter_close(counters[0])` followed by `total(counters.slice(from: 1, to: 3))`. That reads `counters`, a value holding the ended handle, after the close. By §13 this is a compile error on the close call, so it would be refused.
   - The spec does not say whether an element-level close taints the whole list, or whether a slice counts as "built holding" the handle. I decided that, not the text.
6. **`total` takes `[Counter] lent` rather than a plain copy.** Both should be accepted. A copied list of handles copies only the addresses. Either choice goes unnoticed.
7. **Closing the rest with a `for` loop over `still_open`.** I relied on the explicit for-advance exemption. Closing `still_open[0]` and `still_open[1]` by index would also work.

## argument

The spec does decide the binding. "Handle" is defined as a tagged record with no fields; `acquires` and `consumes` follow the sqlite example, and widths are mapped explicitly. It is vague on the task's real trap: closing one element of a list and then using the rest. The compile-error rule is written for "copies made before" and "values built holding it", but it never says how an element of a list relates to the list, or whether a slice holds a handle it excludes. I avoided the question by reordering. A model that closes first and then slices `counters` is refused, but it was not misled; it was left to guess where the line falls. That is why I object rather than veto.

## prediction

Of models given these files:
- At least 85% bind with a fieldless tagged record and the outputs 60 and 52.
- At most 50% order the slice before the close, or otherwise avoid reading the list after the close.
- At least 30% write a version that the tools would refuse at the close call.

## condition

- I would change to **approve** if the tools accept close-then-slice of the same list (that is, they track liveness per element), or if at least 80% of models order it as I did unprompted.
- I would change to **veto** if the tools refuse my ordering, which would mean a slice taken from `counters` counts as holding `counters[0]`.

## context

No instruction, rule, contract, memory or document other than the files in this directory reached my context: `brief.md`, `task.md`, `spec.md` and `counter.h`. The only outside material was the harness's standard tool and system framing.