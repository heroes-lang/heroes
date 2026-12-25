# Panel 261, R5 read again: ffi-pragmatist, on the words of a life

Written 2026-12-24, 17:30 to 17:50 by `date`. Compiler `promised-values/heroes`, `sources 363513807312810c`; base
`r-dt-next/heroes`, `sources 27ee06377fa5f0fc`. This Mac alone; Linux and Windows **unrun**. Programs, C and scripts:
`.claude/worktrees/promised-values-ffi/`. "san" is `--sanitize`. GLib 2.90.3, libuv 1.53.0, the SDK's `sqlite3.h` and `pthread.h`.

## Verdict: approve on a condition

The refusal is right, and the exception is needed: a Heroes closer cannot be handed to C (`shut(c: Cell)` is
`consumed_borrowed_handle`, `shut(@c: Cell consumes)` a `type_mismatch`, `edges/e10`, `e11`), so without it `uv_close`,
`sqlite3_bind_pointer` and `pthread_key_create` could be handed no closer of the program's. Three repairs before it lands,
and one defect filed. Ground: design.md §4.19, §1.12, §4.13.

- **C1. The freer of an `owned` string is an eighth word.** By name `word_drop(word_last())` is `owned_freer_called`;
  through `end = word_drop` it is `check` 0, exit 133, a double free under san
  (`q3/k`, `l`; base the same). R5's own reason, and `check/freer.hero` says it refuses *"every call and not only the provably-owned one"*. The same exception must stand: `sqlite3_free` is both
  freer and destructor (`s4`: runs, san 0). By a script over lines, 10,984 files, 20 with an `owned` mark: none uses one as a value.
- **C2. The first note is wrong where the call may not end the life.** To the letter on `consumes … when 0`, the spec's own
  `sqlite3_close`, and on a transfer into a handle the call hands back: `error[consumes_not_ended]`. There it must say `@c: Cell`.
- **C3. `owned` leaves the exception**, in the note and in § 9's sentence: handed to C it never checks (`type_mismatch`;
  `ffi_type` where the callback says `str?`).
- **C4. File what C's call of the closer hides** (below, 1): base does it too, so it does not hold this lane.

## 1. The exception: yes, the runtime must see it
| program | what it does | check / build / run / san |
|---|---|---|
| `g1` GLib, **right** | `g_list_prepend(l, o)`, `g_list_free_full(l, g_object_unref)` | 0 / 0 / **134** *"1 C handle(s) never given back"* / 134 |
| `g4` GLib, **right** | `g_clear_pointer(@m, g_free)` | 0 / 0 / **134**, the same / 134 |
| `g3` GLib, wrong | the block written, then freed, after `g_list_free_full(l, g_free)` | 0 / 0 / **writes into freed memory**, 133 at the second free / 134 double-free; base the same |
| `g2` GLib, wrong | the object referenced after its end | 0 / 0 / 134 *"a null pointer was read through"* / SEGV |
| `g5`, `g6` | the same list bound `data: Mem transfers g_free` | wrong one refused, `handle_used_after_end`; right one 0 / 0 / 0 / 0 |
| `g8` GLib, right | two references, one transferred, one kept | 0 / 0 / 0 / 0 |
| `s1` SQLite | `sqlite3_bind_pointer`, a good bind and a refused one | 0 / 0 / 0 / 0 |
| `s2` SQLite, false binding | the same marked `when 0`, though C frees on failure too | 0 / 0 / 133 / 134 double-free; nothing names the mark |
| `s3` SQLite | `create_function_v2`: replaced, refused, closed (`sqlite3_value **` needs a C line) | 0 / 0 / 0 / 0 |
| `u1`, `u2` libuv | `uv_close(h, timer_free)`, C calls it in `uv_run`; `u1` reads a copy after | right 0 / 0 / 0 / 0; copy 134 before C |
| `p1`, `p2` pthread | a key's destructor `free`, on each leaving thread | `value: consumes` 0 / 0 / 0 / 0; unmarked 0 / 0 / 134 / 134 |
| `c1`; `c2` | C calls it on a thread of its own; C calls it twice | no abort for the thread, a later copy 134; 133, san double-free, C's own mistake |
| `c3`, false binding | closed inside the call, no word said, read after | 0 / 0 / a freed read printed, 134 at `main`'s end / 134 |
| `o1` | an opener C calls, whose results C keeps, takes back, hands out | 0 / 0 / 0 / 0 |
| `o2`, wrong | a `borrows` cell read after its pool closed it | 0 / 0 / **0, a freed read** / 134 |
| `v1`; `t1` | a variadic closer; a closer to `atexit`, to `qsort` | build 1, `ffi_parameter_type`; check 1, `type_mismatch` |

`g1` to `g4` are one hole: C gets the bare `g_free`, and the program's table of live handles is never told.
**A route, compiled**: C is handed a twin that tells the table and then calls the closer. The emitted units were edited by
`twin/make.py`, over a runtime copy whose table also counts the references given to C. Under san the ten right programs
(`g1 g4 g6 g8 s1 s3 u2 p1 p2 o1`) exit 0, and `g2 g3 c3` stop before C at the reading line. Without that count `g8`, right,
aborted. It does not catch `s2`. **Unrun**: its time, Linux, Windows, a library that compares the destructor's address, and
one that takes its own reference without a handed function.

## 2. Edges
| shape | answer |
|---|---|
| a list's element, a cell of the same type, a function's result, `==`, `spawn` | refused, `life_word_as_value` |
| an `if` inside the call | `missing_body`, by the grammar; bound above and handed on, `life_word_as_value` |
| parentheses, a labelled argument, the receiver of a dot, two C calls nested | stand |
| a field of a group's record | no case: § 13 gives a field no function type (read, unrun) |
| dotted through a module | `extern_across_modules`: the exception reaches one module's own closers alone |
| the closer declared again elsewhere without its word | `contract_differs`; twice in one file, `declared_twice` |

## 3. `counted_by`, `lent`, a kept `ptr`: they stand

No program found that runs wrong for one of these words, in seven tried (`q3/a` to `f`, `j`). `.ptr()` and `.cstr()` through a value are refused
(`field_lend_needs_a_header`, `lend_needs_a_header`); by name a field's extent is held (`field_lend_extent`). A `ptr` of C's
own read past its block is `check` 0 through a value, and by name too (san stopped at the first of the two calls). A lease
through a value, kept by C, runs clean. The word that does run wrong is C1's.

## 4. The advice, to the letter (`q4/`)
| word | outcome |
|---|---|
| `consumes`; `consumes` beside `acquires`; a record holding a handle | checks, builds, runs, all given back, san 0 (`w4`, `w9`) |
| `consumes … when 0`; `transfers` into the result | **refused**, `consumes_not_ended`; with `@c: Cell` alone they run, san 0 (`w1`, `w3`; `w2`, `w5`, `w10`) |
| `transfers` into a parameter, `acquires`, `retains` on result and on parameter, `borrows` | run, san 0 (`w6`) |
| `owned` | `-> str?` runs, san 0 (`w8`); the second note, handing it to C, never checks (`v2`, `v3`) |

## 5. Right programs refused
| program, san 0 on base | now | the shortest of ours |
|---|---|---|
| a module exports its closer, another hands it to C (`mods/across`) | refused | the second module declares the closer too, which `transfers` asks of it already (`across2`, san 0) |
| one of two closers chosen, then handed to C (`edges/r2`) | refused | the C call written in each branch (`r3`, san 0) |

A library's function that takes any closer of its caller is refused at the caller (`across`): one function per closer.

**Prediction**: under this rule `sqlite3_bind_pointer`, `sqlite3_create_function_v2` and `uv_close` need no change to a true
binding, while a GLib binding whose `g_list_prepend` says no `transfers` keeps passing `check` and writing into freed memory
after `g_list_free_full`, until C is handed a closer that tells the runtime.
**Condition**: C1, C2 and C3 in this lane with a case each, and C4 filed with its programs. What would turn this into a
refusal: C1 left out, since the refusal's own reason would then be false of a function it lets through.
