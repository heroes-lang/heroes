I couldn't write `report.md` because no file-writing tool was available to me, so the whole report follows here, as the brief allows.

# report.md

## answer

**1. The whole of `main.hero`:**

```
extern "counter.h"
    record Counter tag counter
    function counter_open(start: i64) -> Counter acquires counter_close
    function counter_next(c: Counter lent) -> i64
    function counter_close(c: Counter consumes)

function total(cs: [Counter]) -> i64
    acc @= 0
    for c in cs
        acc @ acc + counter_next(c)
    return acc

function main()
    cs = [counter_open(10), counter_open(20), counter_open(30)]
    print(total(cs))
    counter_close(cs[0])
    rest = [cs[1], cs[2]]
    print(total(rest))
    for c in rest
        counter_close(c)
```

**2. What it prints, and its exit status:**
```
60
52
```
The exit status is 0.
- The first `total` reads 10 + 20 + 30 = 60, which moves the counters on to 11, 21 and 31.
- After the first counter is closed, `total` reads 21 + 31 = 52.
- Every handle is consumed before `main` returns, so the program does not abort at exit for a handle nobody consumed.

**3. Whether the tools accept it:** I believe they do.
- `counter.h` is not part of the platform layer, so the group says no `layer`.
- The functions are `static inline`, so the group needs no `link`.
- `int64_t` matches `i64`, and `counter *` is a handle, written `record Counter tag counter`.
- `counter_open` hands back a handle and says what kind of call it is (`acquires`).
- `counter_close` consumes the handle and returns `void`, so it has no `->`.
- Inside `total`, the list is lent, so `c` is lent too, and it is handed on only to a parameter declared `lent`.
- In `main`:
  - `counter_close(cs[0])` ends the handle at one written index.
  - `[cs[1], cs[2]]` moves the other two out into `rest`.
  - The `for` loop over `rest` moves each one into a consuming call.

  Nothing reads a place after it has been ended or moved. The line most at risk of being refused is `rest = [cs[1], cs[2]]`: a compiler that tracks moves per list rather than per element would refuse it for reading `cs` after `cs[0]` ended.

## verdict

object

## choice_points

1. **Mark on `counter_next`'s parameter.** I chose `lent`. The spec says a parameter without it "is taken to keep what it is handed… a lend reaches only one so declared". If I left it unmarked, the call inside `total`, which passes a lent element, would be refused, I believe. That rule is written mainly about strings and buffers, so how it applies to a handle is something I inferred. A wrong choice would probably be refused by the tools, not go unnoticed.
2. **Type of `counter_next`'s result.** I chose `-> i64`. A narrower type would be refused by clang's check.
3. **Result mark on `counter_open`.** I chose `acquires counter_close`. Without it, the rule that "every call handing one back says which it is" would refuse the line, because `counter_close` consumes this handle type.
4. **`when` on `counter_close`.** I left it out, because the function returns `void`. Adding it would be refused, since there is no result for it to name.
5. **How `total` takes the list.** I gave it no mark, which lends the list for the call. Writing `lent` would mean the same thing. Writing `@` would be refused, because `total` writes nothing through it.
6. **How `total` walks the list.** I used `for c in cs`, which binds a lent element. Indexing as `cs[i]` with `range` would behave the same. The spec only implies, through "what it binds… is lent too", that a `for` over a lent list does not move the elements.
7. **How the first counter is removed.** I closed `cs[0]` directly and then rebuilt the list as `[cs[1], cs[2]]`. The alternative, `cs.slice(from: 1, to: 3)`, is not clearly defined for handles: the spec does not say whether `slice` moves the elements, copies them or is refused. If moves were tracked per list, my version would be refused. If a slice silently copied handles, the result would be a double close at runtime. The spec does not settle either way.
8. **Positional argument.** I wrote `counter_open(10)`, which is allowed because the function has only one parameter. A labelled `start: 10` would also be accepted.
9. **Closing what is left.** I used `for c in rest` and closed each handle, which moves it. If I had left any handle unclosed, nothing would refuse it at compile time; the program would abort when `main` returns, saying how many handles were left.

## argument

The spec has an answer for every part of this task: handle records, `acquires`/`consumes`, lending a list to a function, and moves when an element is bound or built into a value. But two of the answers have to be put together from scattered sentences:
- **Mark on `counter_next`'s parameter:** the rule that requires `lent` is worded for C strings and buffers, not handles.
- **Taking one element out of a list of handles:** the spec says only that moves are tracked at "an element at a written index", and even that is said in the section on threads. It is silent on how `slice` treats handles.

A model will probably get it right, but by inference rather than from a plain statement, so my verdict is object.

## prediction

About 60% of models given these same files will produce a program that prints `60` then `52` and that the tools accept. About 25% will leave `counter_next`'s parameter unmarked. About 20% will use `slice` or a similar way of removing the first element whose acceptance is uncertain. (These groups can overlap.)

## condition

I would change the verdict to approve if the tools accept this program as written and also refuse an unmarked `counter_next` parameter with a clear message. I would change it to veto if they refuse `[cs[1], cs[2]]` after `counter_close(cs[0])`, because the spec's wording on moves would then have misled me.

## context

Nothing beyond the files in this directory reached my context: `brief.md`, `task.md`, `spec.md` and `counter.h`. The only other things present were the system's general instructions about working as an agent and calling tools, which say nothing about this language.