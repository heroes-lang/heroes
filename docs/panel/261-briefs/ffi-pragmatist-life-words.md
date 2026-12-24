# Panel 261, R5 read again: ffi-pragmatist, on the words of a life

Opened 2026-12-23 (defect 3421). You judge one refusal and its one exception; you judge nothing else.

**What R5 ruled** (`docs/panel/261-…md`, lines 238 to 251): a function of an `extern` group with an `@` parameter, or a
group record `lent`, is no value; its reason names seven words more, *"`counted_by`, `owned`, `acquires`, `consumes`,
`transfers`, `retains` or `borrows` …, none of which a function type carries, so a call through such a value would skip
what the call by name does"*. What had landed asks `@` and `lent` alone.

**What this lane builds** (`.claude/worktrees/promised-values`, over `37f4f5afd`): such a function used as a value is
`error[life_word_as_value]` where a parameter says `consumes`, `transfers` or `retains`, or the result `owned`, `acquires`,
`retains` or `borrows`; `counted_by` alone is no refusal. **The exception**: the name written directly as an argument of a
call of a C function stands. `compiler/check/markers.hero` (`life_word`, `stands_for_c`), `compiler/data_errors.hero`
(`life_word_as_value`), `spec/heroes-spec.md` § 9, the two cases `tests/golden/{check,run}/fixedbugs-3421-*`.

**Read by a script on 2026-12-23** over `git ls-files '*.hero'`: 10,984 files, 7,750 `extern` functions, 1,072 with one of
the six words, none written as a value. It read lines and not trees, so a name on a broken line may have escaped it.

## The questions

1. **The exception.** Is a call by C of the program's own `consumes` or `acquires` function, handed to it by name, ever
   something the runtime must see? Attack it with real headers (`sqlite3_bind_text`'s destructor, `sqlite3_create_function_v2`,
   GLib's `g_object_unref` where it is installed, libuv's `uv_close`, `pthread_key_create`, `qsort`, `atexit`): a closer C
   calls while the program still holds the handle, one C calls twice, one C calls on another thread, an opener C calls and
   whose result C keeps, a variadic C function. Say of each what the program is told, by `check`, by the build, at the run
   and under `--sanitize`.
2. **Its edges**: the name inside a list, a record of a group, an `if`'s branch or a labelled argument handed to C; the
   name dotted through a module; a name bound to a cell of the same type; two C calls nested.
3. **`counted_by` stands.** Find a program where a value of a function that says `counted_by`, or whose `cstr` is `lent`,
   or whose `ptr` is C's to keep, runs wrong for the word it lost.
4. **The advice in the two notes** and in the spec's sentence: does following it to the letter give a program that checks,
   builds, runs and gives everything back, for each of the six words, `owned` with a releaser among them?
5. **Right programs refused**: what a binding you have written or read would want and cannot write now, and the shortest
   program of ours that writes it.

## How

Your folder is `.claude/worktrees/promised-values-ffi/` (make it); write C and Heroes there and nowhere else. The compiler
is `.claude/worktrees/promised-values/heroes`, already wrapped; never build another. `check` is free; a build or a run goes
through `../promised-handle-scratch/noexc`, at `nice -n 15`, a built binary under `timeout 20` with its output through
`head -c 20000`. Print no credential. Start no paid run, push nothing, write nothing on GitHub, commit nothing. Read `date`
before you write a time. Every claim is run, or says *unrun*.

Write `docs/panel/261-reports/ffi-pragmatist-life-words.md` in this lane, as you go, at most 90 lines: the verdict (approve,
approve on a condition, veto), one row per attack with its command's answer, the prediction you register, the condition. Then
answer in ten lines.
