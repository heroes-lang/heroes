# Panel 275, ffi-pragmatist

Written as the seat went, in two sittings on 2026-12-21. The first ran from 09:34 to 09:58 (`date` read
`Mon Dec 21 09:34:57 CET 2026` at its start and `Mon Dec 21 09:55:34 CET 2026` before its last writing)
and was stopped there by an API usage limit; the second began at 10:37, the coordinator's reading, and
`date` read `Mon Dec 21 10:52:46 CET 2026` before this file's last writing. Both in the detached
worktree `.claude/worktrees/275-ffi-pragmatist` at `be08d4de6` (`git log --oneline -1`). Every program and
header named below is under that worktree's `p275/`: the C in `p275/c/`, the Heroes in `p275/h/`, each
run's output in `p275/h/out/`. A sentence that was not run says *unrun*. **What a route does to a program
is `by reading, unrun` everywhere in this file**: no prototype of any route exists in this copy, and each
such sentence reads the route's text in `00-shared.md` section 1 and section 4 against a program that was
compiled and run under today's compiler.

**The second sitting** read, beside 00-shared's draft, the spec-warden's three whole diffs as they stood
at 10:45 (`ls -la docs/panel/275-reports/`: `spec-warden-A.diff` written 10:38, `-E.diff` and `-K.diff`
09:54), and a sentence that reads one of them says so. What it added is marked *(second sitting)*; where
it corrects a sentence of the first, the first stands and the correction is beside it.

**The compiler behind every Heroes run**: three stages in the seat's own copy, each its own background
command with its log (`p275/stage1.log`, `stage2.log`, `stage3.log`): clang on the seed `real 17.80`,
stage 2 `real 255.00`, stage 3 `real 321.67` (durations beside other seats' builds, the cost of the build
and nothing else), and `./heroes-3 --version` printed `heroes 0.7.0`, `sources 7054be7c6f54261f`. Load
read 11.65 before the first stage (`uptime`, 09:34) and swap `used = 567.94M` before each
(`sysctl -n vm.swapusage`). Each Heroes program was judged by `p275/h/run.sh`: `heroes-3 check`, then
`heroes-3 build -o bin/<name>`, then the binary under `timeout 20`, its output through `head -c 2000`.
*(second sitting)* The 33 programs then standing were run again in one pass, 10:41:49 to 10:43:02 by the
log's two `date` lines (`p275/h/out/all.log`), and each exit code is the one written below; three more
were written after it.

## 1. Sentences of the briefs found wrong or incomplete

1. **`ffi-pragmatist.md`, item 4**, *"`examples/ledger/db/sqlite.hero` is the one file of `examples/` with
   the word"*: true of the word and false of the thing. `git grep -n -w borrows -- 'examples/*.hero'`
   prints one line, `examples/ledger/db/sqlite.hero:76`, a comment (*"the day one of them is bound it says
   `borrows` rather than nothing"*). **No program of `examples/` declares a `borrows` result.** Of the six
   files of `rebel/library/0.1.0/files/`, five declare one, seven declarations (`git grep -n -w borrows
   -- 'rebel/library/0.1.0/files/*.hero'`), and the sixth, `os.hero:595`, is prose.
2. **`00-shared.md` section 1, route A's text is refuted by a third place of the spec** beside the two the
   brief names (section 3 lines 114 and 117, section 11 line 393): section 9, lines 316 to 317
   (`sed -n 315,318p spec/heroes-spec.md`), *"a read-only one is marked `lent`, in the signature alone,
   where one with neither mark would be a copy"*. Route A's *"handing it to a parameter lends it for the
   call"* says the opposite of a parameter with neither mark. The whole diff owes that line.
3. **Route A's clause *"a lent one is not stored, returned or ended"* refuses every close helper of every
   binding in `examples/`.** Section 3.1 below: 6 of the 8 call sites of a consuming `extern` in
   `examples/` end a handle reached through an `@` parameter. As drafted the text is underivable; the
   one that is not: *"...; a lent one is not stored or returned, and is ended only through an `@`
   parameter"*, which is today's `consumed_borrowed_handle` kept.
4. **`00-shared.md` section 4, *"decided inside the function and from the signatures of what it calls"***
   (E-scope, E-live, K) leaves a consequence unsaid: a function that ends a handle held in a FIELD of its
   `@` parameter cannot write `consumes` (`error[consumes_not_ended]`, *"parts ended one by one are not a
   value ended: take the mark away"*, run: the first build of `p275/h/counted_status.hero`), so no
   signature says that such a call ends a life, and a wrapper record's close is invisible to all three
   routes. Section 3.1 counts it; `p275/h/wrapped_limit.hero` is its witness.
5. **Route E's clause *"or a value a call it was handed to gave back"*** refuses correct programs on a fact
   no header carries (section 4, idiom 3), beyond the two counted goldens Q3 already names.
6. **The run's own words are false of an alias C made.** `p275/h/alias_borrows.hero` and
   `p275/h/struct_from_c.hero` abort with *"a copy made before the ending call"* where the program wrote
   no copy; in `struct_from_c.hero` and `alias_borrows_reused.hero` the name the message blames is the
   program's ORIGINAL. Under a route that refuses the program's copies those words are false of every
   program they are printed for. A finding for Q6, not a wrong sentence of a brief.
7. *(second sitting)* **The spec-warden's diff of route A (`275-reports/spec-warden-A.diff`, written 10:38)
   repairs items 2 and 3 above, as this seat reads it, and leaves three words owed.** Its sentence: *"An
   argument to a parameter with neither mark (section 9) is LENT for the call instead, a value built as
   one lending what it holds; what a function was lent, and what it binds or builds from it, is lent too:
   handed on, never returned, kept past the call or ended."* An `@` parameter is not *a parameter with
   neither mark*, so the six closes of section 3.1 stand; and a struct built from a lent handle *is lent
   too*, so `sdl_mesh.hero`'s `draw` stands (section 3.3). Owed: (a) whether *handed on* reaches an `@`
   argument, which an ARRAY of structs holding handles must be to cross (`sdl_mesh_array_inline.hero`,
   `lent_shape` and `ffi_type`; `sdl_mesh_array_inline_at.hero`, `not_a_place`; both run); (b) *neither
   mark* leaves out the parameter marked `lent`, so a struct built as the argument of C's `const T *`
   parameter (`bindings: BufferBinding lent`, `sdl_mesh_inline.hero`, run) is, by the letter, a move
   that eats its owner's handle; (c) the build-affine detector reads a lend as *a parameter written
   without `@`* and calls what is built from one a copy (`275-reports/build-affine.md`, its point on *a
   lent one is not stored*), where this text calls it a lend: the census and the text count two rules.
8. *(second sitting)* **The same diff deletes section 13's limit whole** and leaves *"elsewhere handing
   it to C again or `==` on it aborts"* as the run's only sentence. That is false of an alias C made
   (`alias_borrows_reused0.hero`, `check` 0, run 0) and of an ended element reached at an index only the
   run knows (`list_inplace_stale_pool.hero`, `check` 0, run 0, section 3.5; the spec-warden's own `d1c`,
   its report's section 3, and its item 6 says so of the element). *"Unless C has since handed its
   address out again"* stays owed under A, said of what C aliases and of an element.
9. *(second sitting)* **The spec-warden's table says its narrowing of E's clause, *"what a function of
   the program handed it gave back"*, meets this seat's veto** (`275-reports/spec-warden.md`, section 6's
   table, the `retains` row). It meets it where the program calls the `extern` itself, and for both
   counted goldens. It does not meet it for a binding kept in a module, which is every package: *"an
   extern is never reachable across a module boundary"* (`compiler/module/diagnostics.hero:226`, the
   message of `extern_across_modules`; the spec was searched for the rule with `grep -n -i -E 'module
   boundary|private to|only inside|same module|declaring module'` and `'extern.{0,80}(module|file)'`
   and printed no line that states it, so whether the spec says it is a question). A getter therefore
   reaches its caller only as a function of the program, Rebel's `owner(compiled: Compiled) ->
   Connection` among them (`rebel/library/0.1.0/files/sql/sqlite/hero_sqlite3.hero:339`).
   `sdl_parent.hero` and `sqlite_owner_wrapped.hero` are that shape, correct, exit 0 today, and refused
   by those words (section 3.4).

## 2. The C idioms that need two names for one object, compiled against the real headers

Machine: Apple clang 21.0.0 (`clang --version`), Darwin arm64. Libraries, each by `pkg-config
--modversion`: SDL3 3.4.22, json-c 0.19, OpenSSL 4.1.1, SQLite 3.54.0, libuv 1.53.0, libcurl 8.7.1,
cairo 1.18.6, glib 2.90.3. Every file is `p275/c/<name>.c`, compiled by `p275/c/cc.sh <name> <pkg>`,
which is `clang -std=c11 -Wall -Wextra -Werror` with the package's own flags, then run. **clang accepted
all nine files** of the first sitting **and the tenth**, `sdl_parent.c`, of the second.

| # | idiom | header | file | run |
|---|---|---|---|---|
| 1a | a retain that answers a STATUS: the second name is a copy the program writes | `openssl/x509.h:1173`, `int X509_up_ref(X509 *x)` | `ossl_two_holders.c` | `same object: 1`, exit 0 |
| 1b | a retain that answers the POINTER: the second name is the result | `json-c/json_object.h:160`, `json_object_get` | `jsonc_two_holders.c` | `same object: 1`, exit 0 |
| 1c | the same in two more headers | `cairo.h` `cairo_surface_reference`, `gobject/gobject.h:513` `g_object_ref` | `cairo_glib_ref.c` | `cairo same: 1 refs: 2`, `glib same: 1`, exit 0 |
| 2 | a handle inside a C struct handed to C, released later by its own name | `SDL3/SDL_gpu.h:2138` `SDL_GPUBufferBinding`, `:3367` `SDL_BindGPUVertexBuffers`, `:3091` `SDL_ReleaseGPUBuffer` | `sdl_binding.c` (two `_Static_assert`s on the field hold), `sdl_gpu_run.c` | `sdl_gpu_run`: `submitted: 1`, `the binding struct still holds the address it was built with: 1`, exit 0 (Metal; the dummy video driver has no GPU backend, tried, exit 3) |
| 3 | a handle a call gives back that the program did not make, in BOTH directions in one library | `SDL3/SDL_render.h:447` `SDL_GetRenderWindow`, `SDL3/SDL_video.h:2443` `SDL_GetWindowSurface` | `sdl_direction.c` | `GetRenderWindow hands back the program's own window: 1`, `after DestroyRenderer the alias still names a window`, exit 0 |
| 3b | *(second sitting)* the same getter where the result has its argument's own TYPE and outlives it | `SDL3/SDL_video.h:1507` `SDL_GetWindowParent` | `sdl_parent.c` | `GetWindowParent hands back the program's own window: 1`, `after the child ended its parent still names a window, id 2`, exit 0, on hidden real windows (`SDL_HINT_MAC_BACKGROUND_APP`); under the dummy video driver the popup is *That operation is not supported*, tried, exit 3 |
| 4 | a handle C passes to a callback, in which the life ends | `uv.h:504` `uv_close`, `:333` `uv_close_cb`, `:487` `uv_handle_get_loop` | `uv_close.c` | `close_cb was handed the program's own handle: 1`, `get_loop hands back the program's own loop: 1`, exit 0 |
| 5 | a handle inside a struct C hands BACK, through which the documented loop ends the life | `curl/multi.h:103` `CURLMsg.easy_handle`, `:264` `curl_multi_info_read` | `curl_multi.c` | `CURLMsg.easy_handle is the program's own handle: 1`, exit 0 |

Counts from the headers:

- **OpenSSL 4.1.1 declares 24 `int <T>_up_ref(<T> *)` and no `_up_ref` that answers a pointer**: `grep
  -rhoE '^(__owur )?int [A-Za-z0-9_]+_up_ref\([^)]*\)' /opt/homebrew/Cellar/openssl@4/4.1.1/include/openssl
  | sort -u | wc -l` printed 24; `grep -rhE '^[A-Za-z0-9_]+ \*[A-Za-z0-9_]+_up_ref\('` on that folder
  printed nothing. In OpenSSL the second name of a counted object is always a copy the program writes.
- **SDL3 3.4.22's `SDL_gpu.h` holds 17 struct fields that are a pointer to an opaque GPU object, in 14
  structs** (`awk '/^typedef struct SDL_GPU/{s=$3} /^    SDL_GPU[A-Za-z]+ \*[a-z_]+;/{print s}'
  /opt/homebrew/include/SDL3/SDL_gpu.h | wc -l` printed 17, `| sort -u | wc -l` printed 14; 17 is the
  count panel 177's seat read in 3.4.16).
- *(second sitting)* **22 parameters of `SDL_gpu.h` are a `const` pointer to one of those 14 structs, 7 of
  them an array with its count, and 7 more parameters are a bare array of handles.** With `S` the 14
  names joined by `|` (the `awk` above, then `sort -u | paste -sd'|' -`): `grep -oE "const ($S)
  \*[a-z_]+" SDL_gpu.h | wc -l` printed 22; `grep -A1 -E "const ($S) \*[a-z_]+," SDL_gpu.h | grep -cE
  'Uint32 (num_[a-z_]+|[a-z_]*count)'` printed 7; `grep -cE 'SDL_GPU[A-Za-z]+ \*const \*[a-z_]+'
  SDL_gpu.h` printed 7 (`SDL_GPUTexture *const *storage_textures`, line 3441, the first). So a binding
  of SDL3's GPU API hands C a handle inside a struct or an array at 29 parameters, 14 of them arrays.
- **Idiom 3 has no header-derivable direction.** `SDL_Window *SDL_GetRenderWindow(SDL_Renderer *)` hands
  back an object that outlives its argument; `SDL_Surface *SDL_GetWindowSurface(SDL_Window *)` one that
  dies with it; the two prototypes have one shape. Rebel's own library holds both directions under one
  word: `sqlite3_db_handle(statement: Compiled) -> Connection borrows`
  (`rebel/library/0.1.0/files/sql/sqlite/hero_sqlite3.hero:148`, the connection outlives the statement)
  and `hero_audio_bell_stream(s: Stream) -> hero_stream.Stream borrows`
  (`rebel/library/0.1.0/files/audio/hero_audio.hero:64`, *"closed with it"*, line 198).

## 3. The Heroes programs, run today

All in `p275/h/`. `check` and `run` are exit codes; 134 is the runtime's abort.

| program | header | check | run today |
|---|---|---|---|
| `counted_status.hero` | own `counted.h` (heap objects) | 0 | 0: `up_ref: 1 refs: 2`, `the cache still reads 3`, `each part released it once` |
| `counted_pointer.hero` | the same | 0 | 0 |
| `counted_door.hero` | own `counted_door.h`, a door over the status retain | 0 | 0 |
| `ossl_two_holders.hero` | `openssl/x509.h`, pkgconfig `openssl` | 0 | 0: `up_ref: 1 same object: true`, `the cache still reads version 0` |
| `jsonc_two_holders.hero` | `json-c/json.h`, pkgconfig `json-c` | 0 | 0: `same object: true`, `the log still reads 7` |
| `sdl_binding.hero` | SDL3's own `SDL_GPUBufferBinding`, `SDL_BindGPUVertexBuffers`, `SDL_ReleaseGPUBuffer`, the frame's setup behind doors (`sdl_door.h`) | 0 | 0: `submitted: true`, `released by its own name, the binding struct still in scope` |
| `sdl_mesh.hero` | the same | 0 | 0: two frames, each with a binding struct built in a helper that was handed the owner record by value |
| `sdl_binding_a.hero` | the same | 0 | 0: `released through the binding struct's field` |
| `list_today.hero` | own `socks.h` (heap objects) | 0 | 0: `ids served: 6, open: 4`, `ids served: 5, open: 3`, `open: 0` |
| `list_inplace.hero` | the same | 0 | 0, the same three lines |
| `jsonc_read.hero` | `json-c/json.h` | 0 | 0: `name: heroes` |
| `sqlite_borrowed.hero` | `sqlite3.h` | 0 | 0: `the statement's connection is the program's own: true`, `after the finalize the connection says: not an error` |
| `ossl_cert.hero`, `ossl_store.hero`, `ossl_pump.hero` | `openssl/x509.h`, `openssl/ssl.h` | 0 | 0, 0, 0 |
| `fill_reused.hero` | own `fill.h` | 0 | 0: a handle C writes into a struct lent with `@`, at an address given back before, is read and given back |
| `alias_borrows.hero` | own `alias.h` | 0 | **134**, the dead set's abort at `cell_value(c: kept)` |
| `alias_borrows_reused0.hero` | the same | 0 | **0**: `read through the alias C made: 2`, `and the new cell's life ended through it` |
| `alias_borrows_reused.hero` | the same | 0 | prints `read through the alias C made: 2`, then **134** at the read of `b`, the program's own live name |
| `alias_borrows_ends.hero` | the same | 0 | **134** at the read of `a` after the life ended through C's alias |
| `struct_from_c.hero` | own `msg.h` (curl's `CURLMsg` shape) | 0 | `ended through the field C wrote`, then **134** at the read of the program's own name |
| `limit-a-handle-c-kept-and-hands-a-callback-after-the-release-is-not-caught.hero` (the tracked golden, copied) | its own | 0 | **0**: `the callback read after the release: -1` |
| `wrapped_limit.hero` | own `alias.h` | 0 | **0**: `the new cell reads 2`, `the stale copy was given back, and the new cell's life ended with it` |
| `alias_callback_ends.hero` | own `alias.h` | **1**, `consumed_borrowed_handle` | not built |
| `alias_callback_ends_at.hero` | the same | **1**, `type_mismatch` | not built |
| `alias_callback.hero` | the same | 0 | prints `the callback read 1`, then **134** at `cell_visit(c: kept, f: seen)`: the program's own copy handed to a callback after the end |
| *(second sitting)* `sdl_mesh_inline.hero` | SDL3, as `sdl_mesh.hero` | 0 | 0: two frames, the binding struct built as the argument of the `lent` parameter, no name holding it |
| `sdl_mesh_array.hero` | SDL3, `@bindings: [BufferBinding] counted_by num_bindings lent borrows` | 0 | 0: `two frames, each with an array of two binding structs, then two releases` |
| `sdl_mesh_array_inline.hero` | the same, the parameter declared without `@` | **1**, `lent_shape` and `ffi_type` | not built |
| `sdl_mesh_array_inline_at.hero` | the same, the array literal as the `@` argument | **1**, `not_a_place` | not built |
| `sdl_parent.hero` | `SDL3/SDL_video.h`, `SDL_GetWindowParent ... borrows` behind `parent_of(w: Window) -> Window` | 0 | 0: `the parent is the program's own window: true`, `after the child ended its parent still names a window: true` |
| `sqlite_owner_wrapped.hero` | `sqlite3.h`, `sqlite3_db_handle` behind `owner(statement: Stmt) -> Db` | 0 | 0: `after the finalize the connection says: not an error` |
| `list_bare_today.hero`, `list_bare_inplace.hero` | own `socks.h`, the handles bare in the list | 0, 0 | 0, 0: the three lines of `list_today.hero` |
| `list_inplace_stale.hero` | own `socks.h` | 0 | `ids served: 6, open: 4`, then **134** inside `served`, at `sock_send(s: socks[i], n: 1)` |
| `list_inplace_stale_pool.hero` | own `socks_pool.h`: a closed socket's address is the next one handed out | 0 | **0**: `ids served: 6, open: 4`, **`ids served: 105, open: 4`**, `open: 0` |

Three programs needed one correction each before they ran, and each correction is a fact: the helpers'
`consumes` taken away (`consumes_not_ended`, section 1 item 4); `-> Msg` given `borrows`
(`unmarked_handle_producer`); and OpenSSL 4.1.1's `const X509_NAME *X509_get_subject_name` and `const
SSL_METHOD *TLS_method` bound as `ptr`, since no handle holds a pointer to const (`ffi_return_type`, run,
`x509.h:1166`, `ssl.h:2178`), so those borrowed children carry no mark and stand outside every route and
outside the dead set.

*(second sitting)* **36 programs in all** (`ls p275/h/*.hero | wc -l`): 32 at `check` 0 and built, of
which 26 run at exit 0 and 6 at 134, and 4 refused at `check` on purpose.

### 3.1 Item 1: SQLite, where a handle sits in two places

`examples/ledger/main.hero`, `examples/sqlite/main.hero` and `examples/curl/main.hero`: `heroes-3 check
<file> --brief` exit 0 each. Read, the places where one handle has two names:

| where | the two places | is either wrong |
|---|---|---|
| `db/sqlite.hero:261`, `opened`'s failure path | `db`, the cell `sqlite3_open` wrote, and `handed.handle` | no: a wrap for `why(handed)` and `closed(@handed)`; `db` is never read again |
| `db/sqlite.hero:265` and `:320` | the cell and the record returned | no: a hand-over at `return` |
| `main.hero:35` and `:40` | `opened`, the `Db?`, and `db` | no: `opened` is never read after `.must()`; this is the pair panel 177's seat counted alive at 3 release sites |
| every by-value call, `build(db)`, `why(db)`, `stepped(statement)` | the caller's name and the callee's parameter | no: a copy by spec section 9 for the call, which the callee may not end (`consumed_borrowed_handle`) |

Every one is a hand-over or a call-long lend. Under **route A** each is a move or a lend, and the two
programs stand unchanged, **on one condition the draft refuses**: the ends. `git grep -n -w consumes --
'examples/*.hero'` names five consuming `extern`s in four files (seven declarations), and their call
sites are 8:

| call site | what it ends | visible in the caller's signature view |
|---|---|---|
| `examples/curl/main.hero:97`, `curl_easy_cleanup(handle)` | a bare name of the body | yes |
| `examples/sqlite/main.hero:109`, `sqlite3_finalize(statement)` | a bare name of the body | yes |
| `examples/sqlite/main.hero:140`, `sqlite3_close(db)` in `given_back(@db: Db)` | its `@` parameter, under `when 0` | no mark: the end is conditional |
| `examples/ledger/db/sqlite.hero:276`, `sqlite3_close(db.handle)` in `closed(@db: Db)` | a FIELD of its `@` parameter, under `when 0` | no mark |
| `examples/ledger/db/sqlite.hero:323`, `sqlite3_finalize(statement.handle)` | a field of its `@` parameter | no mark, and none can be written (`consumes_not_ended`) |
| `examples/server/net.hero:122`, `:126`, `:132` | a field of an `@` parameter, three times | no mark, the same |

**6 of 8.** So (a) route A's *"a lent one is not ... ended"* refuses six of eight, every wrapper's close;
(b) routes E-scope, E-live and K, which see an end only in a consuming `extern` call or a marked helper,
see 2 of 8, and both are in a body that holds the bare handle and no copy. `git grep -h -E '^function
.*@[a-z_]+: [A-Za-z_.]+ consumes'` counts the helpers that do carry the mark: `examples/` 0,
`rebel/examples/` 0, `rebel/library/0.1.0/files/` 21.

*(second sitting)* (a) is true of 00-shared's draft. The spec-warden's diff lends only *an argument to a
parameter with neither mark*, and each of the six closes reaches its handle through an `@` parameter, so
by that text all six stand and the three programs of this section are unchanged under A. (b) is unmoved.

`wrapped_limit.hero` is the first case of 00-shared section 2's table written as these bindings write a
handle, inside a wrapper record and ended by a helper: `check` 0, `run` 0, the stale line printed.
E-scope, E-live and K accept it, by reading, unrun: `main` calls nothing whose signature ends a life.
Route A refuses it at `kept: Box @= a`, by reading, unrun.

### 3.2 Item 2: the counted object

The two goldens (`handle-reference-joins-the-life-it-finds`, `handle-two-references-at-two-consuming-
positions`) hold one name released twice and a `retains` RESULT. The program the brief asks for, two
parts each holding the object and each releasing it once, is `ossl_two_holders.hero` and
`jsonc_two_holders.hero` on the real headers and `counted_status.hero` and `counted_pointer.hero` on a
heap model; all four run at exit 0 today.

**A copy is legal exactly where a `retains` pays for it only in the pointer-returning shape.** With
`json_object_get` the second name IS the call's result, and the mark on the result pays for it. With
`X509_up_ref` the retain answers `int`, the payment is a statement, and the second name is a separate copy
the program writes on another line (`c: Cache @= Cache(last: cert)`), which no rule can tie to the payment
without counting what `moved.hero`'s header says only the run knows (*"the count is above one and only
the run knows by how much"*).

| route | `jsonc_two_holders`, `counted_pointer` | `ossl_two_holders`, `counted_status` | the two goldens |
|---|---|---|---|
| A | unchanged | **refused**: `cert` is read after `Session(peer: cert)` moved it. Writable only through a door, one C line per counted type, `static inline ob *ob_ref(ob *o) { return ob_up_ref(o) == 1 ? o : 0; }` bound `-> Ob retains ob_put`: `counted_door.hero`, run, exit 0. OpenSSL: 24 such types | unchanged |
| E-scope, draft text | accepted, blind (the ends are in unmarked helpers) | accepted, blind | **both refused**: `b` is *"a value a call it was handed to gave back"* and is in scope at `ob_put(o: a)` and at `both_put` |
| E-live, draft text | accepted, blind | accepted, blind | accepted in the goldens' order; `ob_put(o: a)` before `ob_put(o: b)`, which C accepts, is refused |
| K | accepted | accepted, if a `retains` keeps every sharer of the place alive | accepted |

### 3.3 Item 3: a handle inside a C struct handed to C

Compiled and run with SDL3's own declarations (section 3's table). Panel 177's objection, *"two uses"*,
is real and has a spelling: under route A the construction moves the buffer into the struct and the
release is written through the struct's field, `sdl_binding_a.hero`, which builds and runs today. That is
the one-function frame. The frame a program keeps is `sdl_mesh.hero`: an owner record holds the buffer
across frames and a helper handed the owner builds the binding struct for one call.

| route | `sdl_binding.hero`, one function | `sdl_mesh.hero`, owner and helper |
|---|---|---|
| A | refused at the release by name; `sdl_binding_a.hero` is the repair, the same length; in a loop the buffer is moved back out of the struct each turn | **`draw` stores a lent handle in the struct C reads: refused by *"a lent one is not stored"*.** The draft gives no spelling: moving a field out of an `@` parameter and back each frame, if A allows it, or nothing |
| E-scope | **refused**: `binding` is still bound at `SDL_ReleaseGPUBuffer`, though never read again; and releasing `binding.buffer` instead leaves `buffer` bound, refused the same. One function cannot hold both; the helper form is the only one | accepted |
| E-live, K | accepted | accepted |

*(second sitting)* **By the spec-warden's A diff the owner-and-helper frame has a spelling, and it is the
program as it stands.** *"What a function was lent, and what it binds or builds from it, is lent too"*:
`draw` is lent `mesh`, the struct it builds is lent, and it hands it on to C. `sdl_mesh.hero` is
unchanged, and so is `sdl_mesh_inline.hero`, where the struct is built as the argument. The A cell above
is true of 00-shared's draft alone. The shape SDL3 asks for as often is the ARRAY (7 of the 22 struct
parameters and 7 bare arrays of handles, section 2), and an array of group records crosses only as a
named `@` place: `sdl_mesh_array.hero` runs at exit 0 and both inline forms are refused today
(`lent_shape` and `ffi_type`; `not_a_place`). So under A the array is a local built from lent handles
and handed on through `@`, and the text must say that *handed on* includes that; if it does not, 14
parameters of one header have no spelling in a function that was lent its buffers. In the OWNER's own
function the text has the opposite gap: a struct built as the argument of a parameter marked `lent` is
not *an argument to a parameter with neither mark*, so by the letter it moves the owner's buffer into a
temporary, and the release by name after it is refused.

Panel 177's eight programs: its scratch folder is gone (`ls` of the path its report names: *No such file
or directory*). Five were written again from its table and run today at exit 0 (section 3): `jsonc_read`,
`sqlite_borrowed`, `ossl_cert`, `ossl_store`, `ossl_pump`. Not in reach: `ossl_verify_cb` (a handshake),
and the two `sqlite_borrowed_*` variants, which differed by a declaration that mattered to route R alone.
By reading, unrun:

| route | refuses, of the five |
|---|---|
| A | none: no program writes a copy |
| E-scope, draft text | **3**: `jsonc_read` (the child is bound at the parent's put), `sqlite_borrowed` (`owner` is bound at the finalize), `ossl_pump` (`out` is bound at `SSL_free`); `ossl_cert` and `ossl_store` escape because their borrowed results are `ptr` |
| E-live, draft text | **1**: `sqlite_borrowed`, where the connection `sqlite3_db_handle` handed back is read after the statement's finalize, which is correct |
| E without the call-result clause, K | none |

### 3.4 Item 4: an alias C makes

The smallest program is `alias_borrows.hero`: `kept = cell_same(c: a)`, a `borrows` result, then
`cell_close(c: a)`, then `cell_value(c: kept)`. Today: `check` 0, **134** from the dead set. With the
address handed out again before the read, `alias_borrows_reused0.hero`: **`check` 0, `run` 0**, the alias
reads the new cell's `2` and ends the new cell's life, and nothing is said. The callback form is the
tracked golden (exit 0, reads `-1`), and the struct form `struct_from_c.hero`.

| route | what it sees of an alias C made |
|---|---|
| A | nothing: the program wrote no copy. `alias_borrows_reused0.hero` checks and runs at 0 |
| E, draft text | `kept` only because `a` was the argument of the call that gave it back; an alias reached from another argument (`sqlite3_db_handle(statement)` naming `db`), a struct field C wrote, a callback's parameter and a handle C keeps: nothing |
| K | nothing |
| C | nothing: C made the alias, the count is of the program's copies |
| W | the unreused alias past 2^20 later ends, which the window lets through today; not the reused one |

*(second sitting)* **The getter behind a function of the program.** A binding kept in a module hands
its getters out as functions of the program (section 1 item 9). `sdl_parent.hero` wraps
`SDL_GetWindowParent`, whose result has its argument's type and outlives it; `sqlite_owner_wrapped.hero`
wraps `sqlite3_db_handle`, Rebel's `owner`. Both read the result after the argument's life ended, both
are correct, both run at exit 0. By the spec-warden's E text, *"where the function reads after that
call ... what a function of the program handed it gave back"*, both are refused at the ending call, and
no rewrite keeps the getter in its module. E has no good side here: without the clause a function of the
program launders a copy (`function same(d: Db) -> Db`), with it the check guesses a direction no header
states (section 2). Under A there is nothing to guess: a function that returns what it was lent is
refused in its own body, and a `borrows` result is a value C made. Rebel's two call sites of `owner`
(`sql/sqlite/internal/connections.hero:65`, `hero_sqlite3.hero:607`, `git grep -n 'owner('`) read the
result at once, so neither is refused as read; the shape is what a package's user writes next.

`alias_callback.hero` is the callback case with a copy the PROGRAM wrote (`kept = a`, the close, then
`cell_visit(c: kept, f: seen)`): 134 today, and seen by every route at check, A at the copy, E and K at
the end, since the end is a consuming `extern` called in `main` itself.

**What section 13 may truthfully say once a route at check lands**: the copies the program writes are
refused (A) or their end is (E), and what stays the run's is every alias C makes, stopped *unless C has
since handed its address out again*. That clause stays under every route here, and
`alias_borrows_reused0.hero` is its witness. *"Or a million other lives have ended"* can go only with W.
**Q8**: `alias_borrows.hero`, `alias_borrows_ends.hero` and `struct_from_c.hero` abort at 134 through the
dead set with no copy of the program's in them, so they compile under every route at check and keep T
tested in the strict build, with no control arm.

Found beside, and no route's doing: **a Heroes callback cannot end the life of the handle C hands it**
(`uv_close_cb`, GLib's `GDestroyNotify`, SQLite's `xDestroy`). `alias_callback_ends.hero` is
`consumed_borrowed_handle`, whose note says to write the parameter `@c ... consumes`, and
`alias_callback_ends_at.hero`, which does, is `type_mismatch` against the callback's type: the note's
advice has no spelling for a callback. Whether that is a ruling is a question: `grep -rln -i
'GDestroyNotify\|destroy.notify\|xDestroy\|close_cb' docs/panel/` names work files and one historian's
report, no synthesis, and one `gh issue list --search` found nothing on it.

### 3.5 Item 5: a list of handles

`list_today.hero` is the shape Rebel writes: `rebel/library/0.1.0/files/mdns/internal/transport.hero:239`,
`closed_all`, *"Closes every socket of `sockets`, each through a copy of its place"*, and
`rebel/examples/notes/ops/listener.hero:131`, `served`, which copies a connection out of a map
(`conn = conns[e.key].must()`) and rebuilds the map without it (`maps.remove`). The language has no
built-in that takes an element out of a list or a map (spec section 10 and 11, read: `push`, `slice`,
`m[k]`, `m[k] @ v`, `keys`), so every removal is a rebuild from copies.

| route | `list_today.hero` | what the program becomes |
|---|---|---|
| A | refused at four shapes: `for c in conns`, `rest.push(conns[i])`, `early @= conns[1]`, `c @= conns[i]` | `list_inplace.hero`, run, exit 0: the list lent (`conns: [Conn] lent`), every end made in place, `close(@conns[i])`, and **the list never shrinks**: a parallel `open: [bool]` remembers the closed places. A list or a map of handles that shrinks is unwritable until a form takes an element out |
| E-scope | accepted, blind: `close` cannot be marked. With bare handles in the list, `c @= socks[i]`, `sock_close(s: c)` is refused and the end goes in place | the same in-place ends |
| E-live, K | accepted | unchanged |

*(second sitting)* **With the handles bare in the list**, `list_bare_today.hero` (exit 0), the ends are
consuming `extern` calls in `main`, so E and K have something to see. `early = socks[1]`,
`sock_close(s: early)`, then `socks @ without(socks, at: 1)`: the read after the end is of the WHOLE
list, which the spec-warden's report puts outside E's and K's words (its section 6, *"`w1`'s shape, a
whole read of a value holding an ended element"*). By that reading both accept the program, and a
prototype that follows the element refuses it: two readings, unrun, of the correct program Rebel writes
(`listener.hero:131`). The closing loop, `for s in socks`, `sock_close(s: s)`, is accepted by E's *"any
path but a `for` loop's advance"*.

**And the form A bends the list to is one the run does not always stop.** `list_bare_inplace.hero` is
A's rewrite: no copy, every end made on the element, a parallel `open: [bool]`.
`list_inplace_stale_pool.hero` is that program with its one bookkeeping line forgotten and a socket
opened after the close, on a header whose allocator hands a closed address out again, as SQLite's does
(section 3.8): **`check` 0, run 0, `ids served: 105`**, the ended element read as the new socket,
inside a helper, at an index only the run knows. On `socks.h`, whose `malloc` did not hand the address
out again, the same program aborts at 134 (`list_inplace_stale.hero`). Neither writes a copy of a
handle, so no route here sees either at check; it is the spec-warden's `d1c` (its report, section 3) in
a server's shape. Read in `main` at the same constant index, today's check already refuses it
(`handle_used_after_end` on `socks[1] == fresh`, met while writing the program). So condition (4) of
route A, a form that takes an element OUT of a list or a map, is a robustness condition: without it A
moves a list of handles from a shape a route can see to one that none does.

### 3.6 Item 6: route C, the copies counted

By reading, unrun. The field of a group record is one word of C's own struct (`sdl_binding.c`'s two
`_Static_assert`s), so the count cannot live in it, which is what vetoed S; route C's count would live in
the runtime's table by address, and **no C byte changes**. The count can be raised where the program
stores a handle into a group record. It cannot be kept true: C overwrites a field through an `@` lend
(`fill_reused.hero`, run), C hands back a struct holding a handle the program never stored
(`struct_from_c.hero`, run), and C copies the struct it was lent. So either the field's copy is counted,
and **an end with that copy outstanding aborts three correct programs that run at exit 0 today**:
`sdl_binding.hero` (the struct is in scope at the release), `list_today.hero` (the list's element is
outstanding when its copy is closed) and `examples/ledger/main.hero` (`opened` is outstanding when `db`
is closed); or it is not counted, and the count says nothing at the one shape S was vetoed on, where the
dead set already stands. An abort at run of a program E-scope would refuse at check is the same false
positive, later.

### 3.7 Item 7: panel 215's lock

A handle does not fit that rule as it stands, and the reason is on the C side: **a lock is the pointee and
a handle is the pointer.** C takes a lock by address (`pthread_mutex_lock(pthread_mutex_t *)`), so the
rule allows the `@` lend and refuses the value; C takes a handle BY VALUE in every header:
`examples/ledger/db/sqlite.hero` declares 16 handle parameters by value and 2 through `@`,
`examples/server/net.hero` 7 and 0, Rebel's `hero_sqlite3.hero` 37 and 2 (`grep -oE` over the `function`
lines of each). The lock's refusal of *"an argument handed on by value"* is pinned by
`tests/golden/unsupported/ffi-lock-copied-a-c-parameter-by-value-is-told-at-the-argument.hero`. Of the
six shapes `lock_copies.hero`'s header calls a copy, a binding needs five to be something else for a
handle: the by-value argument and parameter a lend, the result and the binding from a place a move, the
comparison a read (`s == nullptr` after every acquiring call, three times in `net.hero`), and the element
some form that is not a copy. The lock's checker gives route A its list of sites and none of its
verdicts. And the lock is judged at `build`, once clang has said which records hold one; a handle is
known at `check`.

### 3.8 Route W, priced on a real library

`p275/c/w_price.c` (clang accepted; `-lsqlite3`) emulates W's set exactly on real SQLite: an address
enters at `sqlite3_finalize` and leaves when `sqlite3_prepare_v2` hands it out again. `./w_price 2097152
64`: **after 2,097,152 statement lives, 64 open at a time, the set held 95 addresses and peaked at 96**
(1,536 bytes at 16 bytes an entry), flat from the 2,048th life on; `./w_price 2097152 1024` peaked at
248. Today's ring holds one slot per END, not per address, so by the same run it stands at its 16 MiB
(`runtime/parts/alloc.c`, the comment above `HERO_DEAD_WINDOW`, read). One library, one periodic workload:
a price to plan by, and W's worst case, a library that never reuses an address, is unbounded and unrun.

### 3.9 Each change: a repair, or a correct program made to bend

*(second sitting)* The brief asks it of every change. By reading, unrun, but the first column, which
ran.

| the program today | route | what it becomes | which |
|---|---|---|---|
| `wrapped_limit.hero`, exit 0 with the stale line | A | refused at `kept: Box @= a` | **a repair** |
| `alias_callback.hero`, 134; the four `limit-a-copy-*` goldens | A, E, K | refused at the copy (A: the build-affine detector's table, its report's section 3) or at the end (E, K, by reading) | **a repair** |
| `examples/ledger/main.hero`, `examples/sqlite/main.hero`, `examples/curl/main.hero` | A by the spec-warden's text, E, K | unchanged | neither |
| `ossl_two_holders.hero`, `counted_status.hero`, exit 0 | A | `counted_door.hero`: one line of C per counted type | **bent** |
| `sdl_binding.hero`, exit 0 | A | `sdl_binding_a.hero`, the release through the struct's field | **bent**, the same length |
| `sdl_binding.hero` | E-scope | the helper form alone | **bent** |
| `sdl_mesh.hero`, `sdl_mesh_array.hero`, exit 0 | A | by 00-shared's draft, nothing; by the spec-warden's text, unchanged | **bent to nothing**, or neither |
| `list_today.hero`, `list_bare_today.hero`, exit 0 | A | `list_inplace.hero`, `list_bare_inplace.hero`: a list that never shrinks | **bent**, and toward `list_inplace_stale_pool.hero`'s exposure |
| `jsonc_read.hero`, `sqlite_borrowed.hero`, `ossl_pump.hero`, the two counted goldens, exit 0 | E, 00-shared's call-result clause | refused | **bent**; accepted by the spec-warden's narrowed clause |
| `sdl_parent.hero`, `sqlite_owner_wrapped.hero`, exit 0 | E, the spec-warden's clause | refused | **bent to nothing** |
| `sdl_binding.hero`, `list_today.hero`, `examples/ledger/main.hero`, exit 0 | C | an abort at run | **a correct program stopped** |

## 4. Each idiom under each route

By reading, unrun; *unwritable*, *longer* or *better* is said of the program a binding's user writes, the
`extern` lines themselves moving under no route.

| idiom, header | A | E-scope | E-live | K | C | W |
|---|---|---|---|---|---|---|
| 1a status retain, `openssl/x509.h` `X509_up_ref` and 23 more | **longer**: a door per type, or unwritable without one | blind (wrapped ends) | blind | accepted | aborts a correct program unless it learns the count | no effect |
| 1b pointer retain, `json-c/json_object.h` `json_object_get`, `cairo.h`, `gobject.h` | unchanged | **refuses the two goldens** by the call-result clause | refuses one release order | accepted | the same | no effect |
| 2 struct of handles, `SDL3/SDL_gpu.h`, 17 fields | one function: **longer**, release through the field; owner and helper: **unwritable as drafted** in 00-shared, *(second sitting)* **unchanged** by the spec-warden's diff if *handed on* includes an `@` argument | one function: **unwritable**, helper form only | accepted | accepted | **aborts** `sdl_binding.hero` | no effect |
| 3 a getter's alias, `SDL_render.h` `SDL_GetRenderWindow`, `sqlite3.h:7052` `sqlite3_db_handle`, `uv.h:487` | unchanged, unseen | **refuses** the direction that outlives its argument, on a guess | **refuses** it when read after | unchanged, unseen | unseen | **better**: stopped past the window |
| 3b *(second sitting)* the same getter behind a module's function, `SDL_video.h:1507` `SDL_GetWindowParent`, Rebel's `owner` | unchanged, unseen | **unwritable** where the result is read after its argument's end (the spec-warden's clause) | **unwritable**, the same | unchanged, unseen | unseen | better |
| 4 callback alias, `uv.h` `uv_close` | unchanged; ending inside the callback is unwritable today under every route | the same | the same | the same | unseen | better |
| 5 struct handed back, `curl/multi.h` `CURLMsg.easy_handle` | **better**, slightly longer: the end goes through the program's own name, found by `==` | unseen | unseen | unseen | unseen | better |
| a list or map of handles, Rebel's `transport.hero`, `listener.hero` | **longer**, and a shrinking one unwritable until a form takes an element out; *(second sitting)* the in-place form, when stale, is seen by no route (`list_inplace_stale_pool.hero`) | in place | unchanged | unchanged | **aborts** `list_today.hero` | no effect |

## 5. Q0, Q1, Q6 from this seat

- **Q0.** A `(thread T)` or a `(mailbox T)` in an `extern` signature, a callback's parameter or a group's
  record is a compile error today (spec section 11, line 393), so neither crosses to C and the boundary
  has no claim on the answer. Two kinds of C handle stand outside every route whatever it is: an integer
  (12 files of `examples/` keep `hero_thread_spawn`'s `i64` in a list and join each through a `for`
  copy, `git grep -l hero_thread_join -- 'examples/*.hero'`), and a `ptr`, which a `const T *` result
  must be (section 3). Section 13 may claim the refusal only for a handle a group declares.
- **Q1.** The amendment names Principle 0, section 1.6 and the spec-warden's vetoes. It does not name
  this seat's, and it does not need to: the vetoes on R, S and the refcounted box were themselves
  robustness (a correct program aborted, the wrong callback called at exit 0, an ABI break), which rank 3
  cannot override. This seat's objection to A at panel 177 was a cost, argued and not compiled; compiled,
  the shape has a spelling that runs (`sdl_binding_a.hero`), so that objection is withdrawn as a ground
  of refusal and stands as a price and a condition.
- **Q6.** For a binding's user the fix is at the COPY, the line that makes the second name, and it is a
  `guess` in each of the three idioms: bind a door that answers the pointer; release through the
  struct's field; end the element in place. And the run's message must stop saying *"a copy made
  before"* of an alias C made (section 1 item 6).

## 6. Verdict

In the seat's shape, then per route. *(second sitting)* The verdicts are the first sitting's but for two
things: route A's two vetoed clauses are met by the spec-warden's diff of 10:38, so that veto now stands
on 00-shared's draft alone; and the veto on route E's call-result clause is held against the
spec-warden's narrowed wording too.

- `verdict`: **A: approve on five conditions, with a veto on two clauses of 00-shared's draft, which the
  spec-warden's diff no longer holds. E-scope: object. E-live: object. K: approve, as the conservative
  route and not as the answer. C: object. W: approve. D: object if alone.** A veto on the call-result
  clause of route E, as drafted and as narrowed to *a function of the program*.
- `section`: design.md section 1.12 (*"A Heroes program must not segfault and must not corrupt memory"*,
  and *"any C library must be bindable"*, lines 671 to 682), section 1.11 (line 484), section 4.19 (line
  2723; its ladder's *"SQLite needs no shim"*, line 3366), Part 6's borrow-checker row (line 3822:
  *"ownership facts no C header carries"*) and Part 8 wart 20 (line 4857). **design.md has no sentence
  on a handle C hands back whose life is longer or shorter than its argument's, nor on a handle inside a
  struct C hands back**: section 4.19 was searched for both and holds neither. The fact the veto on E
  rests on, that an `extern` is reached from another module only through a function of the program, is
  the compiler's (`compiler/module/diagnostics.hero:226`); the spec was searched for it and the search
  printed nothing (section 1 item 9).
- `experiment`: ten C files against eight real libraries' headers, clang `-std=c11 -Wall -Wextra -Werror`
  accepted all ten and all ran (section 2); 36 Heroes programs under `heroes 0.7.0`, `sources
  7054be7c6f54261f`, 32 at `check` 0 and built, four refused at `check` on purpose (section 3). No route
  was compiled: none exists in this copy.
- `argument`: No route changes a byte of C: the handle stays one word and the headers still verify. The
  routes differ in which bindings they reach. Real bindings wrap the handle in a record and end it in a
  helper that cannot be marked: 6 of the 8 consuming call sites of `examples/`. E and K see an end, so
  they are blind there, and `wrapped_limit.hero` stays at exit 0; A refuses the copy, so it reaches it.
  A's price is three idioms bent, each compiled in its bent form, and the list's bent form is one no
  route sees when stale. E's call-result clause refuses a correct getter behind any module's wrapper. No
  route at check sees an alias C makes; W does, cheaply.
- `prediction`: (1) the compiler-engineer's E and K prototypes accept `p275/h/wrapped_limit.hero` at
  `check`, and its binary prints the stale line at exit 0. (2) E with 00-shared's call-result clause
  refuses `jsonc_read.hero`, `sqlite_borrowed.hero`, `ossl_pump.hero` and both counted goldens under
  E-scope, and `sqlite_borrowed.hero` under E-live; with the spec-warden's clause it accepts those and
  refuses `sdl_parent.hero` and `sqlite_owner_wrapped.hero` at the ending call, under E-scope and E-live
  alike. (3) The build-affine detector reports a `handle_copy_move` in `counted_status.hero`,
  `ossl_two_holders.hero`, `sdl_binding.hero`, `list_today.hero`, `list_bare_today.hero`,
  `wrapped_limit.hero` and `alias_callback.hero`, and none in `counted_pointer.hero`, `counted_door.hero`,
  `jsonc_two_holders.hero`, `sdl_binding_a.hero`, `jsonc_read.hero`, `sqlite_borrowed.hero`,
  `ossl_pump.hero`, `sdl_parent.hero` and `sqlite_owner_wrapped.hero`; it also reports one in
  `sdl_mesh.hero` and `sdl_mesh_array.hero`, at the struct built from the parameter `mesh`, which the
  spec-warden's text calls a lend, so the census counts as refused every such helper that the text
  accepts; and in `list_inplace.hero` and `list_bare_inplace.hero` it reports nothing, or the receiver
  of `x @ x.push(...)` alone, in which case the text owes a word that filling a list is no copy. (4)
  Under every route, `alias_borrows_reused0.hero` checks and runs at exit 0. (5) Under route A landed
  with no change of lowering, `list_inplace_stale_pool.hero` checks at 0 and prints `ids served: 105` at
  exit 0. (6) An OpenSSL binding under A needs one door per counted type it shares. **Where each is
  checked**: (1) to (3) in this sitting, by the seats that hold the prototypes, the files standing in
  `.claude/worktrees/275-ffi-pragmatist/p275/h/`; (4) and (5) at the route's landing in
  M-promised-surface; (6) when a package binds `X509_up_ref`.
- `condition`: below, per route.

| route | verdict | cost or delta at the boundary | what would change it |
|---|---|---|---|
| **A** | **approve on five conditions** | C bytes: none, by reading. By the spec-warden's text the SQLite, curl and socket examples and SDL3's owner-and-helper frame are unchanged. Bent: 24 doors for OpenSSL's retains, SDL3's one-function frame released through the struct's field, a list that cannot shrink | The conditions: (1) the lend stays *an argument to a parameter with neither mark*, so a handle reached through `@` may be ended, as today; (2) what is built from a lent handle stays lent, *handed on* says it includes an `@` argument that C only reads (14 array parameters of `SDL_gpu.h`), and a parameter marked `lent` lends as one with neither mark does; (3) the text says what a status-returning retain owes, a door or a copy a rule allows; (4) a list and a map get a form that takes an element out, with the landing and not after it, since the in-place form is `list_inplace_stale_pool.hero`; (5) section 13 keeps *"unless C has since handed its address out again"*, said of what C aliases and of an element. **Veto, on section 1.12, if the text that lands is 00-shared's *"a lent one is not stored, returned or ended"***: 6 of 8 closes in `examples/` and the struct C reads have then no spelling. Object if the census shows a fourth idiom with no rewrite |
| **E-scope** | **object** | refuses `sdl_binding.hero` for a name never read again; blind at 6 of 8 ends | approve only if a helper can say it ends a part of its parameter AND the refusal is by read, which is E-live |
| **E-live** | **object** | no false refusal in this set without the call-result clause; blind at 6 of 8 ends | approve if a helper can say it ends a part, so that `wrapped_limit.hero` is refused, and the call-result clause is as the next row asks |
| **E's call-result clause** | **veto**, as drafted and as narrowed | drafted: refuses `sqlite_borrowed.hero` and both counted goldens. Narrowed to *a function of the program*: refuses `sdl_parent.hero` and `sqlite_owner_wrapped.hero`, the shape every module's getter has, on a direction no header states, and leaves no rewrite | withdrawn when the clause follows a function of the program only where that function's own body returns what it was handed, which its own check can know, and never a result an `extern` marked `acquires`, `retains` or `borrows`; or when the clause goes, and the laundering it closed is left to A |
| **K** | **approve**, as what conservative would be | none found: no C byte, no false refusal in this set; blind at 6 of 8 ends, as E | object if it refuses a counted program: a `retains` must keep every sharer of the place alive |
| **C** | **object** | aborts `sdl_binding.hero`, `list_today.hero` and `examples/ledger/main.hero` at run, or leaves the struct field uncounted | approve only with a count C's own writes to a struct cannot falsify; none is known to this seat |
| **W** | **approve**, beside any route at check | 96 addresses for 2,097,152 SQLite statement lives, against the ring's 2^20 slots. The one route that reaches an alias C made, and only the one whose address was not handed out again | object if a correct program is found whose handle arrives from C without clearing its mark, a false abort W would make permanent; `fill_reused.hero` probed one such arrival and ran at 0 |
| **D** | **object if alone** | `wrapped_limit.hero`, `alias_borrows_reused0.hero` and `list_inplace_stale_pool.hero` run at exit 0 | nothing: section 1.12 |

## 7. Unrun

- Every route, as a compiler. Every *by reading* above.
- Linux and Windows, everything: all runs are Darwin arm64.
- `ossl_verify_cb`, a handshake; libuv and libcurl from Heroes (compiled and run in C only).
- W's worst case, and W on any library but SQLite.
- Whether route A allows moving a field out of an `@` parameter and back: its text is silent.
- *(second sitting)* The build-affine detector and any prototype of E or K on this seat's programs: they
  stand in other seats' copies, where this seat does not run. Predictions (1) to (3) are theirs to run.
- Whether `x @ x.push(...)` on a list of handles is a copy under A: the spec-warden's text names *a
  built-in that hands an element on* and does not name the receiver.
- Whether the two readings of E and K on `list_bare_today.hero` agree in a prototype.
- The two findings beside the item (a callback that ends the handle it is handed; a `const T *` result
  that no handle holds) were not searched in the issues past one query each.
