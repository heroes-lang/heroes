I can't write files with the tools I have (I can only read), so the whole report follows as my final answer, as the brief allows.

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
    acc @= 0
    for c in cs
        acc @ acc + counter_next(c)
    return acc

function main()
    counters = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(counters))
    rest = counters.slice(from: 1, to: counters.len())
    counter_close(counters[0])
    print(total(rest))
    for c in rest
        counter_close(c)
```

**2. Output and exit status:**
```
60
52
```
- The first `total` reads 10 + 20 + 30 = 60. Each counter then moves on by one, to 11, 21 and 31.
- The second `total` reads only the two counters still open: 21 + 31 = 52.
- Exit status is 0. Every handle's life is ended exactly once (the first by `counter_close(counters[0])`, the other two in the loop), so nothing aborts when `main` returns.

**3. Do the tools accept it?** I believe they do. The program avoids the trap in §13: reading a value built holding a handle after the call that ends that handle is a compile error. So `rest` is sliced out of `counters` *before* `counters[0]` is closed, and `counters` is never read after that. The final `for` loop is covered by the explicit exception "on any path but a `for` loop's advance". I have not run the tools, so this is my reading of the spec, not a tested result.

## verdict

**object**

## choice_points

1. **Order of slicing and closing.** I sliced first, then closed. The natural reading of the task ("close the first, then total the rest") gives `counter_close(counters[0])` followed by `counters.slice(...)`. Under the sentence in §13 about "a value built holding it", that version is refused at compile time, on the slice line. The spec decides this, but only in one very dense sentence, and it is unclear whether that sentence covers an extern `consumes` or only `@ … consumes` functions of the program. If it covers only the latter, the other order would compile, and a second close would abort at run time instead.
2. **`counter_next(c: Counter)` without `lent`.** The spec does not say whether `lent` applies to a handle parameter. "Taken to keep what it is handed" seems to concern lends, not handles. Writing `lent` would probably also be accepted, and the output would be the same. Either way a wrong choice would likely go unnoticed.
3. **Handle declaration.** `record Counter tag counter` makes a handle, because §13 says a tag with no fields is one. Writing `record counter` without a tag would not be a handle, and would probably be refused by clang's struct check or by the type rules. The tools would catch this.
4. **No `link` and no `layer`.** The functions are `static inline` in the header, and the header is not part of the language's platform layer, so neither word is needed. The spec decides this. Adding a `link` to a library that doesn't exist would fail when linking.
5. **`total(cs: [Counter])` as a copy rather than `lent`.** A list of handles copies only addresses, so the result is the same either way. It goes unnoticed.
6. **`acquires counter_close` on the result.** Leaving it out would leave the `consumes` with no life to end. The rule that every call handing back a handle must say which it is would probably refuse that. The tools would catch this.
7. **Positional `counter_open(10)`.** It has only one parameter, so named arguments are not required (§9). The spec decides this.

## argument

The spec has every rule needed: tagged handles, `acquires`/`consumes`, the `for`-advance exemption, and the ban on reading a value holding a handle after ending it. But the rule that decides this task sits in one run-on sentence in §13, and whether it covers C's `consumes` is ambiguous. The literal order of the task's steps (close, then take the rest) runs straight into it. A model must spot that it needs to slice before closing, and the spec gives no example of it. Handle parameters marked `lent` are also left open. A careful reader gets it right; a typical first try likely does not. So I object rather than veto: the text is not misleading, but it leaves the decisive point to inference.

## prediction

About 40% of models given these files will produce a program that slices or copies the remaining counters before closing the first one, the way I did. About 60% will close first and then slice, the line I expect the tools to refuse. Over 85% will get the extern block right: a tagged handle, `acquires`, and `consumes`.

## condition

I would move to **approve** if a run of models given these files shows 70% or more ordering the slice before the close. I would also approve if the tools accept close-then-slice, which would mean the §13 rule covers only the program's own `@ consumes` functions. I would move to **veto** if the tools refuse my program, for example by treating `rest` or the `for` loop as reading `counters` after the close.

## context

No instruction, rule, contract, memory or document other than `brief.md`, `task.md`, `spec.md` and `counter.h` in this directory reached my context, apart from the standard agent system prompt.