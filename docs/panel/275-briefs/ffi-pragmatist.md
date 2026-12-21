# Panel 275, ffi-pragmatist (read `00-shared.md` first)

Your ground is design.md §1.11, §1.12 and §4.19, reached by grep; you veto ABI breakage and a rule a real
binding cannot be written under. Your seat vetoed R and S at panel 177 and the refcounted box at panel
145, and objected to A there, argued and not compiled (00-shared § 3): this sitting asks you to compile
it. Your copy is `.claude/worktrees/275-ffi-pragmatist/` and your report
`.claude/worktrees/panel-275/docs/panel/275-reports/ffi-pragmatist.md` (00-shared § 6: the copy, the three
stages, the shared machine, no paid run, no credential).

## What you write and compile

The bindings that exist are the evidence. For each program below, write in your copy what it would have to
become under route A and under routes E-scope, E-live and K of 00-shared § 4, compile what compiles today,
and say for each change whether it is a repair of something wrong or a correct program made to bend.

1. **`examples/ledger/db/sqlite.hero` and `examples/sqlite/main.hero`**: a database and its statements,
   the binding design.md Part 6's row counted (13 of 17, then 2 of 17). Where does a handle sit in two
   places today, and is either place wrong?
2. **A counted object** (00-shared's Q3). Two names for one object are a `retains` result:
   `tests/golden/run/handle-reference-joins-the-life-it-finds.hero` and
   `handle-two-references-at-two-consuming-positions.hero`, pinned at exit 0. Take them and one real API of
   your choosing whose header you can compile here (json-c's `json_object_get`, OpenSSL's `X509_up_ref`,
   or another you name), and write the program in which two parts of a program each hold the object and
   each release it once. Say what each route does to it, and whether a copy is legal exactly where a
   `retains` pays for it.
3. **A handle inside a C struct handed to C**: your predecessor's objection to A, *"A handle placed in a C
   struct view and then released is two uses (SDL3's `SDL_GPUBufferBinding`, then
   `SDL_ReleaseGPUBuffer`)"* (`docs/panel/177-reports/ffi-pragmatist.md`, its routes table). Compile that
   shape, with SDL3's header if it is on this machine or with a header of yours that has the same shape,
   and say under each route whether the program is writable. That report also judged its routes on eight
   correct real-library programs: find them from it, and rerun the ones still in reach under each route by
   reading, or through a prototype once one exists.
4. **An alias C makes.** `borrows` hands back a handle the program already holds
   (`examples/ledger/db/sqlite.hero` is the one file of `examples/` with the word; six of
   `rebel/library/0.1.0/files/` hold it, `git grep -l -w borrows`), and C hands a handle to a callback.
   Neither is a copy the program made. Write the smallest program in which such an alias outlives the end
   of the life, run it today, and say what each route does and does not see. This is 00-shared's Q2 and
   Q8: what § 13 may truthfully say once a route lands, and whether route W, the window removed at run
   time, is the half that reaches these.
5. **A list of handles**, the shape a server keeps: open several, keep them in an array or a map, hand
   each to a helper, close them all, some early. `examples/server/net.hero`,
   `rebel/library/0.1.0/files/poll/hero_poll.hero` and the programs of `rebel/examples/` that keep sockets
   are where to look. Write it under A and under E-scope.
6. **Route C**, the copies counted at run time: a handle stored in a group record's field is C's struct,
   which vetoed S at panel 177. Say whether C counts that copy, and if it cannot, whether the count is
   still sound or aborts a correct program.
7. **Panel 215's lock** (`compiler/check/lock_copies.hero`): a record C forbids to copy is already
   refused as a value, and allowed as an `@` lend. Say whether a handle fits that rule as it stands, from
   the C side: what a binding would have to hand C that the lock's rule refuses.

## Your verdict

Per route A, E-scope, E-live, K, C, W and D, in the panel's shape (00-shared § 6's last two bullets). Name
every C idiom you found that needs two names for one object, with the header it comes from, and say for
each whether the route makes the program unwritable, longer, or better.
