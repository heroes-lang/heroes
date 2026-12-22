I couldn't write `report.md` because I only have a file-reading tool here, so the whole report follows as my answer. I also couldn't run the language's tools: the output and the tools' verdict below are what I worked out from `spec.md`, not observed results.

# report.md

## answer

**1. `main.hero`**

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
    counters = [counter_open(start: 10), counter_open(start: 20), counter_open(start: 30)]
    print(total(counters))
    counter_close(counters[0])
    still_open = counters.slice(from: 1, to: counters.len())
    print(total(still_open))
    for c in still_open
        counter_close(c)
```

**2. Output and exit status**

```
60
52
```

- **Line 1:** the first `total` adds 10 + 20 + 30, which is 60. Each counter then moves up by one, to 11, 21 and 31.
- **Line 2:** after the first counter is closed, `total` adds 21 + 31, which is 52.
- **Exit status:** 0. All three handles are ended before `main` returns, so the program does not abort with "a handle nobody consumes".

**3. Do the tools accept it?** I believe they do, with no line refused, for these reasons:
- **Declarations:**
  - The handle record and the C types match the header: `int64_t` is `i64`, a `void` return has no `->`, and `counter *` is the tagged handle.
  - The only call that returns a handle says `acquires`, which the rule requires once some extern declares `consumes`.
- **Statements:** the `()` call of `counter_close` stands alone on its line. Every binding is used, and the cell `sum` is re-bound.
- **Where I am least sure:**
  - The spec has no example of passing an indexed list element, `counters[0]`, to a `consumes` parameter.
  - The ended handle stays inside `counters`. The spec only says that handing it to C again would abort at run time, and the program never does that.

## verdict

**approve**

## choice_points

1. **Name of the handle record.**
   - **I chose:** `record Counter tag counter`.
   - **Other option:** `record counter tag counter` behaves the same.
   - **If wrong:** leaving out `tag` would make it the struct, a non-handle record that needs the field `at`. That changes the C type from `counter *` to `counter`, and clang's check would refuse it.
2. **`acquires counter_close` on `counter_open`.**
   - **I chose:** to write it, which the spec requires once `consumes` appears.
   - **Other option:** leaving it out is refused, because "every call handing one back says which it is".
3. **`consumes` on `counter_close`'s parameter.**
   - **I chose:** to write it.
   - **Other option:** without it, nothing ends the handles. The program would abort when `main` returns, saying three handles were never consumed. That is a run-time abort, not unnoticed.
4. **`lent` or a plain parameter on `counter_next`.**
   - **I chose:** plain.
   - **Other option:** the spec does say a handle can be declared `lent`, since a `lent` record in an extern group stops a function from being a value. But it ties `lent` mainly to lends (`cstr()`, `ptr()`), not to handles. I expect both forms to compile and behave the same.
   - **If wrong:** it would go unnoticed.
5. **`link` clause.**
   - **I chose:** none, because the functions are `static inline` in the header.
   - **Other option:** adding a `link` clause would name a library that doesn't exist, and the linker would refuse it.
6. **`layer`.**
   - **I chose:** none, because the header includes no `hero_` file.
   - **Other option:** writing `layer` is refused, since "no other group may".
7. **How to drop the first counter.**
   - **I chose:** close `counters[0]` and then slice off the rest.
   - **Other option:** binding `first = counters[0]` first would be equivalent.
   - **If wrong:** passing the full `counters` list to `total` again would hand C an ended handle. That aborts at run time ("handing C a copy made before"), and the compiler would probably not catch it.
8. **Type of `total`'s parameter.**
   - **I chose:** a copy, `[Counter]`.
   - **Other option:** `cs: [Counter] lent` avoids copying the list. The output is the same either way, because copied handles reach the same C counter.
   - **If wrong:** it would go unnoticed.
9. **Labelled argument on `counter_open`.**
   - **I chose:** to write `start:`.
   - **Other option:** labels are optional when parameters don't share a type, so leaving it out is also accepted.

## argument

The spec's sqlite example lays out the whole pattern this task needs:
- a handle declared with `tag`;
- `acquires` on the call that hands a handle out;
- `consumes` on the call that frees it;
- a plain parameter for a call that only uses the handle.

The type and copy sections say that copying a handle copies its address. So a list of counters, and `total` taking that list, mutate the same C counters, which fixes the output at 60 and 52. Most of the choices the spec leaves open (`lent`, labels, a copy or a lent list) don't change the result. The real risks, a forgotten `consumes` or reusing a closed handle, are caught at least at run time. The gap is that the spec never shows consuming a handle taken from a list element.

## prediction

I expect at least 75% of models given these files to write a program that prints `60` then `52` and exits 0. Of those, I expect at least 90% to declare `acquires`/`consumes` as I did.

## condition

These results would change my verdict:
- **To object:** the compiler refuses `counter_close(counters[0])`, or refuses a plain (non-`lent`) handle parameter on `counter_next`.
- **To veto:** more than a quarter of models reuse the closed handle or leave out `acquires`, because the spec led them there.

## context

Nothing reached my context beyond the system prompt and the files in this directory: `brief.md`, `task.md`, `spec.md` and `counter.h`.