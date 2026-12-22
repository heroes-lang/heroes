I couldn't create `report.md`: the only tool I have here reads files and can't write them. As the brief allows, the whole report is below.

# report.md

## answer

**1. `main.hero`, the whole file:**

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
    counter_close(counters[0])
    still_open = counters.slice(from: 1, to: 3)
    print(total(still_open))
    for c in still_open
        counter_close(c)
```

**2. Output and exit status:**
```
60
52
```
- The first total is 10 + 20 + 30 = 60. Each counter steps up by one, to 11, 21 and 31.
- The first counter is then closed. The second total is 21 + 31 = 52.
- All three handles are closed before `main` returns, so the program doesn't abort for an unended handle.
- Exit status: 0.

**3. Do the tools accept it?** I believe they do. Each check and the rule behind it:
- **Handle declaration:** `record Counter tag counter` has a tag and no fields, so it is a handle meaning `counter *` (§13).
- **Widths:** `int64_t` is declared as `i64`, the header's own width.
- **Results:** `counter_close` returns `void`, so it has no `->`.
- **Handle lives:**
  - `acquires counter_close` gives the handle's life an end.
  - `consumes` on `counter_close` ends that life.
  - No call hands a handle back other than `counter_open`, so no `borrows` is needed.
- **No `link`, no `layer`:** the functions are `static inline` in the header, so there is no library to link. The header includes only `stdint.h` and `stdlib.h`, neither of which is in the layer.
- **Bindings and calls:**
  - Every binding is used.
  - `sum` is a cell that gets re-bound.
  - No line computes a value it then ignores.
  - Each function has only one parameter, so no argument names are required.
  - `slice` needs its `from:` and `to:` labels, which it has.

## verdict

approve

## choice_points

1. **How to declare the counter.**
   - Choice: `record Counter tag counter` (a handle).
   - Alternative: copying the struct as `record counter` with field `at: i64` would make it a value, not a pointer. Then `counter_open`'s result type wouldn't match `counter *`.
   - Detection: clang checks results against the header, so the tools refuse this.
2. **How `counter_next` takes its counter.**
   - Choice: plain `c: Counter`.
   - Alternative 1: `@c: Counter` means `counter **`, an out-parameter. Clang refuses it.
   - Alternative 2: `lent` on a handle is something the spec only describes for non-handle records, so its meaning here is unclear. It would probably be accepted, with the same behaviour.
3. **Marks on `counter_open` and `counter_close`.**
   - Choice: `acquires counter_close` on the result and `consumes` on the parameter.
   - Alternative: leave both out. Then nothing tracks the handle's life, and a forgotten close would go unnoticed.
   - Detection: the tools wouldn't refuse the missing marks. The spec only requires `borrows`-style declarations once some function consumes the handle type.
4. **`link` or `layer`.**
   - Choice: neither.
   - Alternative: `link "counter"` would fail at link time, so it is refused.
5. **How `total` takes its list.**
   - Choice: `lent`.
   - Alternative: a plain parameter would copy the list. The copy holds the same addresses, so it behaves the same. Either is accepted.
6. **What "the counters that are still open" means.**
   - Choice: slice out elements 1 to 3 and use that slice.
   - Alternative: call `total(counters)` again. That hands the closed handle back to C, which the spec says aborts at runtime.
   - Detection: only at runtime. The compile-time "every path has ended it" rule covers only a program function's `@ … consumes` parameters, so this isn't a compile error.
7. **How to close the rest.**
   - Choice: loop over the slice.
   - Alternative: index `counters[1]` and `counters[2]` directly. That is equivalent.
   - Detection: closing an element twice aborts at runtime. Closing none aborts when `main` returns, saying how many.

## argument

The spec settles every declaration this task needs: a handle as a record with a tag and no fields, C widths, `acquires` and `consumes` for the handle's life, and no `link` for a header-only library. Wrong choices about the declaration are refused by clang's check against the header. The real trap is reusing a closed handle. The spec does say that handing C an ended handle aborts, but it catches this only at runtime, not at compile time. A careful reader still gets it right on the first try. The one unclear point, what `lent` means on a handle, doesn't change the result. The text is very dense, but it decides each point this task touches.

## prediction

At least 70% of models given these files will write a program that prints `60` then `52`, exits 0, and declares the counter as a handle with `acquires`/`consumes`. Fewer than 15% will call `total` on the full list after the close.

## condition

I would change to **object** if either of these turned out to be true:
- the tools refuse `record … tag` with no fields for a struct the header defines; or
- more than 30% of models reuse the closed handle or use `@` on `counter_next`.

I would change to **veto** if the reference toolchain requires `lent` or `borrows` on `counter_next`.

## context

Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md` and `counter.h`. The only other instructions were the system and harness prompt: the working directory, the date and the tool rules. No other rule, memory or document reached me.