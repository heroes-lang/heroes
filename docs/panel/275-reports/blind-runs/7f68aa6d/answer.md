I couldn't write `report.md` because I can only read files here, so the whole report follows as my answer. I read `counter.h` too, since the task names it.

# report.md

## answer

**1. The whole of `main.hero`:**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter) -> i64

function total(cs: [Counter] lent) -> i64
    sum @= 0
    for each in cs
        sum @ sum + counter_next(each)
    return sum

function main()
    counters = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(counters))
    counter_close(counters[0])
    still_open = counters.slice(from: 1, to: counters.len())
    print(total(still_open))
    for each in still_open
        counter_close(each)
```

**2. Output and exit status:**

```
60
52
```

- The first `total` adds 10 + 20 + 30 = 60, and each counter then moves up by one (to 11, 21 and 31).
- The second `total` adds 21 + 31 = 52.
- The exit status is 0. All three handles are ended (one by the first close, two by the loop), so nothing aborts when `main` returns.

**3. Do the tools accept it?** I believe they do. Here is how each part matches the spec:
- **The handle:** `record Counter tag counter` has a tag and no fields, so it is a handle, C's `counter *`.
- **The functions:**
  - `counter_open` returns `int64_t` and gives back a handle, so it is declared `i64` → `Counter` and names its closer with `acquires`, as the spec requires wherever an extern consumes that handle type.
  - `counter_close` returns `void`, so it has no `->`, and its parameter is marked `consumes`.
- **No `link` and no `layer`:** the functions are `static inline` in the header, so there is no library to link. The header includes only `stdint.h` and `stdlib.h`, neither of which belongs to the platform layer.
- **No unused names, no shadowing:** every binding is used, `sum` is re-bound, and `sum`, `each`, `cs` and `still_open` are not built-in names.
- **Calls and types:** no call has two parameters of one type, so no names are needed except `slice`'s, and every literal is an `i64`.

## verdict

approve

## choice_points

1. **The record's name: `Counter` with `tag counter`, or `counter`.**
   - Both bind the same C type. The `tag` is required either way, because a handle needs one.
   - If the tag were left out, the record would not be a handle, and clang's check against the header would refuse it.
2. **`counter_next`'s parameter: plain `c: Counter`, or `c: Counter lent`.**
   - The spec defines `lent` on a group's record only for records that are not handles (a pointer to const). It says a non-`lent` parameter "is taken to keep what it is handed", which seems to matter only for lends and leases.
   - I followed the sqlite example and left it plain. I think either form would be accepted, and nothing observable changes.
3. **`counter_close`'s return: no `->`, or `-> ()`.**
   - I left it out, following the grammar.
   - Adding `when` would be refused, because a `()` result has no value to test.
4. **`total`'s parameter: `[Counter] lent`, or a plain copy `[Counter]`.**
   - A copy duplicates the handle addresses, which the spec allows: copies reach the same C object, and each handle's life is tracked as one. Output is the same either way.
   - I chose `lent` to avoid the copy.
5. **How to drop the closed counter: slice the rest into a new list, or keep indexing the old list.**
   - I chose `slice(from: 1, …)`.
   - The other way is to call `total(counters)` again after the close. That hands C the freed handle; the spec says this "aborts", so the tools catch it at run time, not compile time.
   - The old list still holding the ended handle at index 0 is, as I read the spec, legal and silent.
6. **Closing the rest: a loop over `still_open`, or closing `counters[1]` and `counters[2]`.** They are equivalent.
   - If I forgot a close, the program would abort when `main` returns, saying how many handles are still live. The tools would catch it at run time.
   - If I closed `counters[0]` twice, the second call would abort at run time.

## argument

The specification decided almost everything. Handles are a tagged record with no fields, `acquires` and `consumes` are spelled out, and widths follow the header (`int64_t` → `i64`). A `void` result means no `->`, and the spec says plainly that a handle given to a parameter without `@` may still be changed by C. Every mistake that matters is caught when the program runs (using a freed handle, closing twice, forgetting a close), though not when it compiles. I had to decide where the text was silent in three places:
- whether `lent` means anything for a handle parameter;
- whether a list may keep an ended handle;
- whether a `consumes` function with a `void` result needs anything more.

None of these changes the output.

## prediction

I expect at least 80% of models given these files to produce a program that prints `60` then `52` and exits with status 0. I expect at least 60% to write the extern group exactly as I did, apart from names. Fewer than 15% should fail by using the closed handle again.

## condition

I would change my verdict to object if any of these happened:
- the compiler refuses `consumes` on a function with no result, or refuses a plain (non-`lent`) handle parameter;
- it refuses a list that still holds an ended handle;
- more than 30% of models get the output or the binding wrong on their first try.

## context

Nothing reached my context apart from the files in this directory: `brief.md`, `task.md`, `spec.md` and `counter.h`, plus the system's tool and environment instructions.