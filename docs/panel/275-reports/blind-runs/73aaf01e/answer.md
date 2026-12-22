I couldn't create `report.md` because I have no tool that writes files, only one that reads them. As the brief allows, here is the whole report.

---

# report.md

## answer

**1. `main.hero`, as I leave it:**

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
    still_open = counters.slice(from: 1, to: 3)
    counter_close(counters[0])
    print(total(still_open))
    counter_close(still_open[0])
    counter_close(still_open[1])
```

**2. Output and exit status:**

```
60
52
```

- The first `total` adds 10 + 20 + 30 = 60. Each `counter_next` hands back the current value and then adds one, so the counters are left at 11, 21 and 31.
- The first counter is closed. The second `total` adds 21 + 31 = 52.
- All three handles are closed before `main` returns, so the end-of-`main` check for unconsumed handles has nothing to report. Exit status 0.

**3. Do the tools accept it?** I believe they do. Each binding is used once, and the parameter widths match the header (`int64_t` is `i64`). `counter_open` names the function that ends its handle (`acquires counter_close`), and `counter_close` marks its parameter `consumes`. No group uses the platform layer, so none needs `layer`. The header's functions are `static inline`, so no `link` is needed. Every handle is consumed exactly once, and no handle is used after it is consumed. I built `still_open` before closing `counters[0]` on purpose: after the close, nothing reads `counters` again.

## verdict

approve

## choice_points

1. **How to declare the C type.** I wrote `record Counter tag counter`, with a tag and no fields, which the spec defines as a handle (C's `counter *`).
   - Alternative: `record counter` with the field `at: i64`. That would be a by-value struct, but C returns a pointer.
   - If wrong: clang's check of result types against the header refuses it.
2. **What `counter_open` returns.** I wrote `-> Counter acquires counter_close`.
   - Alternative: leave out the mark. The rule that every call handing back a handle must say which kind it is (because an extern consumes this type) would then be broken.
   - If wrong: the tools refuse it.
3. **How `counter_close` takes its handle.** I wrote `c: Counter consumes`.
   - Alternative: a plain parameter. Then the handle's life never ends, and the program aborts when `main` returns, saying how many handles were not consumed.
   - If wrong: the program aborts at run time. It is not silent.
4. **How `counter_next` takes its handle.** I wrote a plain `c: Counter`.
   - Alternative: `c: Counter lent`. The spec says a parameter without `lent` "is taken to keep what it is handed", but it describes `lent` on a group's record only for records that are not handles. It is unclear whether `lent` on a handle is allowed or changes anything.
   - If wrong: I expect neither form is refused and both behave the same, so a wrong choice would go unnoticed. **The text did not decide this; I did.**
5. **Which counters the second `total` receives.** I passed a slice that leaves out the closed handle.
   - Alternative: passing `counters` again. `counter_next` would then get a handle whose life has ended, which the runtime aborts on ("handing it to C again … aborts"). It might be a compile error instead; I can't tell whether reading the whole list counts as "reading it where every path has ended it".
   - If wrong: it aborts at run time, or is refused at compile time. Either way it is not silent.
6. **Where to close the handles.** I closed them in `main`, by index, from places `main` owns.
   - Alternative: a helper such as `close_all(cs: [Counter])`. That passes a borrowed handle to a `consumes` call, which the spec makes an error, so the helper would need `@cs … consumes`.
   - If wrong: the tools refuse it.
7. **Slicing before or after the close.** I took the slice before closing, so nothing reads `counters` after `counters[0]` ends.
   - Alternative: slicing after the close is probably also accepted, but the spec doesn't say for sure. **I decided this to avoid the risk.**
8. **Smaller choices.** I passed `counter_open(10)` without the argument name, which the spec allows because only one parameter has that type. I used no `link`, since the functions are header-only. I named the parameters `c`.
   - If wrong: either form is accepted, so nothing is lost.

## argument

The spec's sqlite example closely matches this task: a tagged handle record, a result marked `acquires`, and a parameter marked `consumes`. It also states the life rules a model needs: one life shared by all copies, an abort when a closed handle is used again or an open one is left at the end of `main`, and an error when a borrowed handle is consumed. The main trap is passing the original list, still holding the closed counter, to `total` again. The spec makes that an abort, not a silent bug. The only choice the text leaves open is whether `counter_next`'s parameter should be marked `lent`, and both forms seem to work.

## prediction

At least 70% of models given these files will write a program whose output is `60` then `52` with exit status 0. At least 85% will declare the handle as `record … tag counter` with `acquires` and `consumes`. Under 20% will pass the list still holding the closed counter to the second `total`.

## condition

I would change the verdict to object if the reference tools did any of these:

- refused `lent` on a handle parameter while requiring it here;
- refused a handle parameter without `lent`;
- rejected a slice of a list in which one element's handle has ended;
- gave a different output from the one above.

## context

Nothing but `brief.md`, `task.md`, `spec.md` and `counter.h` from this directory reached my context. The only other instructions were the system and agent framing: the working directory, the date, and the tool-use rules.