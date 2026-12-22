I couldn't write `report.md`: I have no file-writing tool here. As the brief allows, the whole report is below.

# report.md

## answer

**1. `main.hero`**

```
# Binds counter.h: a counter C allocates, reads and frees.
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_close(c: Counter consumes)
    function counter_next(c: Counter lent) -> i64

# Adds up the next value of each counter, advancing each by one.
#
# - `cs`: the counters to read.
function total(cs: [Counter] lent) -> i64
    sum @= 0
    for c in cs
        sum @ sum + counter_next(c)
    return sum

function main()
    counters = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(counters))
    rest = counters.slice(from: 1, to: counters.len())
    counter_close(counters[0])
    print(total(rest))
    for c in rest
        counter_close(c)
```

**2. Output and exit status**

```
60
52
```

The first line is 10 + 20 + 30. Each counter then moves up by one, so the two still open give 21 + 31 = 52. The exit status is 0.

**3. Do the tools accept it?** I believe they do. The part I'm least sure of is `rest = counters.slice(...)` followed by `counter_close(counters[0])`. This relies on two things the spec doesn't spell out:
- `slice` moves only the handles it hands on, here `counters[1]` and `counters[2]`.
- After that, `counters[0]` is still a place that can be read and then moved.

If the compiler treats the whole array as moved once `slice` takes elements from it, it would refuse `counter_close(counters[0])` with "read after move" (§3).

## verdict

**object**

## choice_points

1. **`counter_next(c: Counter lent)` or no mark.** I chose `lent`, because §13 says a parameter "is taken to keep what it is handed unless declared `lent`". Without the mark, passing the lent `c` from `total` would probably be refused, since a lend is "never kept past the call". If the compiler did let it through, nothing would show at run time.
2. **`counter_close(c: Counter consumes)` or `@c: Counter consumes`.** I chose no `@`, following the `sqlite3_close` example. With `@`, the parameter would be an out-parameter (`counter **`), which clang would refuse against the header.
3. **`acquires counter_close` on `counter_open`.** Leaving it out is refused: "where any extern consumes a handle type every call handing one back says which it is".
4. **`tag counter` and no `link`.** The functions are `static inline` in the header, so no library is needed. Without the tag the record isn't a handle, and clang's field check would refuse it.
5. **`total(cs: [Counter] lent)` or no mark.** §3 and §9 make these the same for an array that holds handles. Either works, so this choice can't go wrong.
6. **How to close the first counter and keep the rest.** No built-in removes an element, so this is the real guess. I took a slice first and then closed `counters[0]`. The other order, closing first and then slicing, reads `counters` after one of its places has moved out. That may be refused as a compile error, or it may be allowed; the spec doesn't decide which. Another option is to rebuild the list by hand. A wrong choice here is most likely refused at compile time. Closing `counters[0]` while it stays in the list and is passed to `total` again would be refused, or would abort at run time when C is handed an ended handle.
7. **`for c in cs` over a lent array, or indexing with `range`.** I chose `for`: §3 says what a function binds from a lent value is lent too. Both forms are acceptable.

## argument

The spec covers the binding of `counter.h` precisely. Handle records, `acquires`, `consumes` and `lent` each have a rule, and the sqlite example is close enough to copy. Rules for moves and lends cover passing the list to `total` and looping over it. Item 4 is where the spec stops: it has no way to remove one handle from a list, and it never says how `slice` moves the elements of a list of handles. It also never says whether moving out one element leaves the rest of the array usable. I had to put the slice before the close by inference, not because the spec says so. A model could easily write the other order or another workaround and get it refused, so this is a guess rather than being misled: object.

## prediction

- About 80% of models will bind the header correctly (`tag`, `acquires`, `consumes`, `lent`).
- About 45% will write item 4 in a form the tools accept on the first try.
- About 90% of those whose program runs will print `60` then `52` with exit status 0.

## condition

- I would move to **approve** if the compiler accepts both orders of slice and close, or if the spec defines removing an element (for example, slicing to a new list ends the source cleanly). Item 4 would then have one obvious answer.
- I would move to **veto** if the compiler refuses my order because reading any element after a `slice` counts as reading a moved array. In that case the spec's wording ("a built-in that hands an element on" moves the element) would have misled me.

## context

Only `brief.md`, `task.md`, `spec.md` and `counter.h` from this directory reached my context, plus the system's statement of the working directory and date. No other instruction, rule, contract, memory or document reached it.