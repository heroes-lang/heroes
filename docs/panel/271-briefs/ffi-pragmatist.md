# Panel 271, ffi-pragmatist (read `00-shared.md` first; written 2026-12-11 between 00:56 and 01:00:34 CET (`date`, `stat`); repaired from 01:20 on the critic's first pass)

**Your copy**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/271-ffi-pragmatist/`, a detached worktree of
`792b884f2` (the shared brief's rules say how it is made and checked); take its compiler there by stage 3 or as a
byte copy of `.claude/worktrees/round-274/heroes` (the shared brief's rules), `./heroes --version` reading `sources
0d8e35f037428249` before any run (the seed's compiler alone is `6a6f271f7d98b0d9`, not the tree's), and keep every
scratch file under it. **Never print a credential** (`gh auth status`, never `gh auth token`). **No paid run.**
**Write your report as you go** to `.claude/worktrees/panel-271/docs/panel/271-reports/ffi-pragmatist.md`, and nothing
else in that tree.

Your ceiling is the C boundary (design.md §1.11, §1.12, §4.19; grep them): any C library must be bindable, and a
binding must not corrupt memory. You veto on ABI breakage. Your task is **the C each route implies, written and
compiled**, on this Mac and in a container (the shared brief lists the images; one of yours at a time, removed when
done). You judge questions 2, 3 and 4, and question 1 where a route changes what a binding over C may write.

1. **Question 2, the leak's place, in C.** Write and run, against the runtime of your copy, the C of each route at
   the acquisition `hero_handle_acquired_at` (`runtime/parts/alloc.c:1400`): (W) a walk of N frames taken there,
   kept per live handle and resolved at exit as panel 253's R5 resolves an abort's (`runtime/parts/calls.c`); (P)
   a caller's place handed into each package function, as `hero_caller` is for the library
   (`compiler/emit/stop_place.hero:50-80`), and what that does to a package function's C signature and to a
   function value of one; (T) a thread-local place of the program's last call into a package (panel 253's
   conservative route (B) in its leak-time form; the shared brief's question 2). **Count, do not time** (the shared
   brief's rule): for each route against today's, run over a loop of `slot.open` and `slot.close` through
   `docs/panel/271-briefs/reproducer/2298/` (copied), on this Mac and on Linux arm64 in `heroes-linux-arm64:latest`,
   report what it adds per acquisition (calls, frames walked, instructions read in the emitted C or `clang -S`) and
   the memory per live handle; the coordinator times the route the sitting adopts, once, with the machine still. Say
   what Windows can do: the walk there is the system's today, `RtlCaptureStackBackTrace`, frames named from the PDB
   (`runtime/parts/calls.c:68-80`), and it crosses the callback stacks with `RtlVirtualUnwind` (`:528-585`), so (W)
   has a Windows arm to read, not the absence panel 253's R5 found (code reading of `calls.c` and
   `runtime/parts/stack.c`; the box is the coordinator's to start, ask in your report if a run there would change your
   verdict).
2. **Question 3, the constants of a fetched header, in C.** Panel 244's route (its report § 1.5, carried: the
   enumerator's initialiser spliced onto the probe's line, a C11 static initialiser of the declared type for a float or
   a record, `-fsyntax-only` under `-Werror=shift-sign-overflow,integer-overflow,gnu-folding-constant`, the header
   under `-isystem`). **The floor is clang 18** (`compiler/cli/clang_floor.hero:25`, whose lines 28-29 name 18.1.3 as
   the CI's Ubuntu leg), and **no clang 18 was found on this Mac or in its images** (the shared brief's § Rules, the
   search named there): the nearest here is `heroes-linux-gtk:arm64`'s Debian clang **19.1.7**. Clang 18 itself needs
   the network (`apt-get install clang` in `ubuntu:24.04`, whose version is unrun; name yours by `clang --version`) or
   the CI's Ubuntu leg after a push, which is the coordinator's; say which you ran. Run it there, on 19.1.7, on this
   Mac's Apple clang 21.0.0 and Homebrew clang 22.1.8, and on `heroes-linux-arm64:latest`'s 22.1.8: over `reproducer/2358/fetched/`'s `keys.h` (two enumerators, a float, a struct
   by compound literal), defect 2351's `pk.h` (`PK_MINDIV`, `PK_OBJECT` must stay refused), defect 2109's shapes
   (`tests/golden/unsupported/fixedbugs-2109-*`, `-folded.h`, refused today, and `tests/golden/run/fixedbugs-2109-*`,
   `-defined.h`, built today), and the shapes nobody ran: `1.0 / 0.0`, a NaN, a float out of an integer's
   range in a cast, a struct with padding, a struct with a bit-field, a nested struct, an enumerator whose
   initialiser reads another enumerator C leaves undefined, `-pedantic` and the unit's own `-std=` word on a compound
   literal in a static initialiser. **Witness that nothing runs**: a header whose `__attribute__((constructor))`
   writes a file, put through the route, the file absent after. Say whether the value is needed at all or the
   emitted C names the constant (read what the build emits for a fetched constant that is accepted today, the
   `#define` integer `KEY_MAX_HELD`).
3. **Question 4, the callback's stack, on Linux arm64.** Build and run `reproducer/3006/` (`c1`, `c2`, `c3`,
   `c3big2`) in `heroes-linux-arm64:latest` with your copy's compiler built there to stage 3 (`--version`'s `sources
   0d8e35f037428249` read before any run); report each abort's words and the bytes a held stack counts there against
   this Mac's 4,210,688 and 81,920. The code states the 16 KiB above the room as the stack's record's page
   (`runtime/parts/cbstack.c:74-76`, `hero_cb_map` at `:1484-1498`, `counted = size + page`), so on a 4 KiB-page
   system it predicts 4,198,400 and 69,632 (unrun): your run confirms or refutes it. Whether a callback C calls on a thread's own stack (not a coroutine) gets the room
   left on that stack: write one program that shows it, both platforms. Then say whether the candidate sentence
   (`blind/variants/spec-2B.diff`) is true on both, and what Windows' arm of `cbstack.c` says (code reading: it
   reserves `HERO_CB_WIN_LOW + size + page + guard`, `:1503`, `HERO_CB_WIN_LOW` 256 KiB at `:1065`), in particular what
   *"the room left on the stack C called it on"* is for a Windows thread whose stack grows by guard pages (the shared
   brief's question 4(b)).
4. **Question 1, as the C side sees it**: under (M), a package author writing `consumes` on a Heroes `@` parameter
   over a C function that releases only on success (`when 0`, spec § 13:509) or through `transfers`: what the
   mark must say there, with a binding you write over a real header of this Mac (SQLite's `sqlite3_close`, whose
   `SQLITE_BUSY` leaves the connection open, is panel 177's case).

End with a verdict per question you judge (adopt / adopt with conditions / refuse; your veto only on ABI breakage),
your conditions, and one falsifiable prediction with the milestone at which it becomes checkable.
