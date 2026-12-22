I can't write `report.md`: my only tool reads files. As the brief allows, here is the whole report.

# report.md

## answer

**1. `main.hero`, the whole file as I leave it:**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(counters: [Counter]) -> i64
    t @= 0
    for c in counters
        t @ t + counter_next(c)
    return t

function main()
    counters = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(counters))
    counter_close(counters[0])
    still_open = counters.slice(from: 1, to: counters.len())
    print(total(still_open))
    for c in still_open
        counter_close(c)
```

**2. Output and exit status:**

```
60
52
```

- **First line, 60:** 10 + 20 + 30. `counter_next` returns the current value and then adds one, so the counters are left at 11, 21 and 31.
- **Second line, 52:** 21 + 31.
- **Exit status:** 0. Every handle that `acquires` began is given to `counter_close` exactly once, so `main` returns with no handle left unconsumed.

**3. Do the tools accept it?** I believe they do. Here is why:
- **Types:** every type matches the header at its own width (`int64_t` is `i64`).
- **Handle:** `record Counter tag counter` is a handle, because it has a tag and no fields. That makes it `counter *`.
- **No `link`:** the functions are `static inline`, so there is no library to link.
- **`counter_close` needs no `when`:** it returns `void`.
- **Closing the first counter:** `counter_close(counters[0])` closes a list element. The spec checks that kind of use at run time. The spec's compile-time "every path ended" rule covers only a function's own `@ … consumes` parameters, and this program has none.
- **Not touched again:** the closed handle is never used after it is closed, because `still_open` is a slice that leaves it out.
- **Names:** no name shadows a built-in, and every binding is used.

## verdict

**object**

## choice_points

1. **Name and form of the handle record.** I chose `record Counter tag counter`.
   - Leaving out `tag` would give a record with no fields that is not a handle. It would probably be refused, either for a missing field list or as a struct/name mismatch.
   - The header writes `counter` both as the typedef and as the struct tag, and the spec's "same name unless the header writes it after the word struct" doesn't say which one `tag` refers to here. Either reading gives the same result.
2. **`counter_next(c: Counter)` with no mark vs. `lent`.** The spec says a parameter "is taken to keep what it is handed unless declared `lent`". That clearly applies to lends (`cstr`, `.ptr()`). Whether it applies to a handle is unclear.
   - I believe both forms are accepted and behave the same at run time. If I'm wrong, the tools would refuse it, so the mistake wouldn't go unnoticed.
   - `borrows` is for results, so it doesn't apply here.
3. **`counter_open`'s result mark.** I wrote `acquires counter_close`.
   - Without it, "where any extern consumes a handle type every call handing one back says which it is" would refuse the program, so that mistake is caught.
4. **`counter_close`:** I wrote `consumes` with no `->` and no `when`.
   - Leaving out `consumes` would leave every handle unconsumed, and `main` would abort on return. That is caught at run time, not at compile time.
5. **How to close the first counter and total the rest.** I took a `slice` that leaves out index 0.
   - The alternative is to keep summing over the whole list. That would pass a closed handle to C, which the spec says aborts at run time ("handing C a copy made before"). It is caught at run time, not at compile time.
   - Rebuilding the list by hand works the same as the slice.
6. **`total` takes `[Counter]` by copy vs. `lent`.** A copy of a handle is the same address, so the output is the same either way. Neither choice is refused.
7. **Positional vs. named `start:`.** Both are allowed, because the function has only one parameter.
8. **No `layer`, no `link`:** `counter.h` includes only standard headers. Adding `layer` would be refused.

## argument

The spec settles the main points: a handle is a tag with no fields, `acquires` and `consumes` mark the start and end of its life, copies share one address, and handing over a closed copy aborts. Taking the open counters as a slice and closing each one once follows directly from that. Two points are left to guesswork. One is whether "kept unless `lent`" applies to a handle parameter like `counter_next`'s. The other is which name `tag` takes when the typedef and the struct share one. The spec also gives no compile-time check for a list element being used after it is closed. A model that keeps summing the full list after closing the first counter is caught only at run time, by an abort. These are gaps, not misleading text, so my verdict is object rather than veto.

## prediction

- At least 80% of models given these files will produce a program that prints `60` then `52` and exits 0.
- At least 70% will write `tag counter`, `acquires counter_close` and `consumes`.
- At most 15% will pass the closed handle to `counter_next` again.
- At least 50% will differ from me on `lent` for `counter_next`.

## condition

I would change to **approve** if the tools accept both the plain and the `lent` handle parameter with identical behaviour, and models reliably exclude the closed counter.

I would change to **veto** if any of these turns out true:
- the tools refuse `counter_close(counters[0])` on a list element;
- the tools require `lent` on `counter_next`;
- more than 30% of models pass the closed handle back to C.

## context

Only `brief.md`, `task.md`, `spec.md` and `counter.h` from this directory reached my context, plus the standard system and agent instructions. No other project file, rule or memory did.