# Panel 278, ffi-pragmatist (read `00-shared.md` first)

Your mandate is design.md § 1.11 and § 4.19, reached by grep: compile, do not opine. You veto ABI breakage or
a binding made categorically harder. Your copy is `.claude/worktrees/278-ffi-pragmatist/` and your report
`docs/panel/278-reports/ffi-pragmatist.md` (00-shared § 4: the copy, the compiler whose key is the tree's, the
bans). **A platform fact is run on that platform or it is an inference** (CLAUDE.md § Verification): Linux in
this Mac's containers (`docs/platforms/linux/LINUX-MACHINE.md`), Windows on the box, which you start yourself
(`python3 -I docs/platforms/windows/power-on.py`, again to press Connect). A push to the box is not asked for;
one to GitHub is, and you make none.

## The four defects (00-shared § 3)

1. **3344 on Windows, the run nobody has made.** Bind `uncompress` of upstream zlib, and `w_set` of 00-shared
   § 3, with `@n: u64` and with `@n: u32`, and build both on the box. The type-check says the first is refused
   there and the second builds. The issue names this as what settles it. Do the same for a counted array, a
   record's field and a callback's parameter of `unsigned long`, and for the value parameter and the result
   3347's sentence would promise (`i32` in, `i64` out; `u32` in, `u64` out).
2. **A package that builds on all legs.** Write the binding of `compressBound`, `compress2` and `uncompress` a package
   would ship, first with a header of its own and then with none. `@destLen: ptr` is refused (`ffi_parameter_type`,
   run); `destLen: ptr` is the shimless spelling, and it runs here over eight zeroed bytes the program allocates, read
   back as eight little-endian bytes. Is it right on Windows, where C writes four of them, and what does it lose? Then
   the same under `c_ulong` (3344's route b): which of the three gets shorter, and what does the value become once it
   is in the program?
3. **3345 against real headers.** Three bind on this Mac today (00-shared § 3): `hss_generate_private_key` with
   `record KeyBytes tag uint8_t` and no shim, `qsort` and `sqlite3_exec` with one `typedef` each. Repeat them on Linux
   and on the box, and under `--sanitize`, which nobody ran. Then `bsearch`, `nftw` and curl's write callback
   (`char *`, handed over through a variadic, so behind a door). What the first costs the tree today is
   `rebel/generators/package_index/signer/hss_shim.h`. For each of the six: what routes (0), (a), (b), (d) and (e)
   would have the author write, whether the C compiles under the build's own flags, and whether C still calls a
   function of exactly the type its pointer names.
4. **`const`, the hazard panel 112 named**: a `ptr` in a callback over a `const` pointee lets the body write
   memory C promised was read-only. The shared brief ran that `ptr` already drops `const` as an argument and as
   a result. Produce the program where the callback's case is worse than those two, or say there is none. The handle over a
   `typedef const` is a third door: the body can hand it to a C function that writes. Is that panel 112's hazard, open today?
5. **The unfiled note** (`compiler/emit/c_spellings.hero:144`): the sentence a binder needs at an `@`
   parameter, tried on the program of point 1.
6. **3346's words against the world**: `build --emit-c` refuses too (run). Is *"at `heroes build`, `run` and `test`,
   never at `heroes check`"* true for a group no function of the program reaches, a module `heroes test` compiles
   through another, and `heroes add` or `fetch`? The shared brief ran three shapes.

## What you return

Your seat's structure (`.claude/agents/ffi-pragmatist.md`), one `verdict` for each defect, a table of
each binding by platform with **run**, **type-checked** or **unrun** in every cell, then `## Commands`.
