# Panel 265, ffi-pragmatist

Read `docs/panel/265-briefs/00-shared.md` first. Your seat is the C boundary
(design.md §1.11 and §4.19): the runtime imposes no standard library, and what
a program needs beyond it comes from C through the FFI. Your report is
`docs/panel/265-reports/ffi-pragmatist.md`, written as you go.

## What you are asked

1. **Where the header check lives, shown on one real binding.** design.md's
   reason for refusing QBE as the primary backend was the boundary: *no
   headers, every FFI signature transcribed by hand with nothing verifying it*
   (`docs/design.md:866-872`), and the specification promises the check in
   its own words (spec § 13, `spec/heroes-spec.md:413-414`). Take one program
   of `examples/` that **links an outside library** (the critic counted 5 of
   the 23 that do; say which you took and how you chose it, and do not take a
   group that binds only the language's own `hero_*.h`). Show the check in
   its two places:
   - **in the emitted C**: `heroes build <program> --emit-c` with the
     compiler you build in your own copy, the lines that are the check
     quoted;
   - **in the questions the compiler puts to clang before it emits**: the
     shared brief counts the modules of `compiler/cli/` that name `ast-dump`,
     `-fsyntax-only` and `-fdump-record-layouts`. Say which of those your
     binding passes through, from the code and, where you can, from a run.
   **Compile what you claim compiles, or say why it cannot be compiled.**
   This is the one place this sitting needs a build, in your own copy and
   under the shared lock.

2. **The route the first draft of this brief ruled out by its wording, which
   the critic found.** `docs/roadmap/milestones/M-standalone-compiler.md:72-75`
   reads that TinyCC *could replace clang as the thing that compiles and
   links, and not as the oracle*. The same split, applied here: **clang kept
   as the reader of the headers, and the machine code made by something that
   is not a C compiler.** For your binding, say what of the verification that
   route keeps, what it loses, and what it would have to transcribe that
   clang today derives (a record's layout, a constant's value, an inline
   function's body, a macro). If that route keeps the check whole, a refusal
   whose reason is *a second backend loses the header check* is refuted by
   it, and the sitting needs to know before it writes the reason.

3. **Q-A, the falsifier, from the boundary's side.** Is there a fact about a
   platform, an ABI or a C library that would make the refusal wrong? A
   platform this project names where no C11 compiler can be had and another
   code generator can; a class of binding clang cannot check and another
   route could. Say what you searched for and where, and whether any such
   fact stands today on the three platforms (`.claude/rules/platforms.md`).
   A negative answer is a statement about your search.

4. **Q-C and the wasm sentences.** design.md says three times that wasm
   cannot call native C libraries (`:623`, `:701`, `:888`) and once that a
   wasm backend *breaks the native-FFI premise* (`:4805`). From the boundary's
   side: does a refusal of a second backend change any of those sentences,
   and is a program's emitted C compiled to wasm by a C compiler a second
   backend or the first one aimed elsewhere? Then your verdict among Q-C's
   seven options, the third in particular, the refusal by property resting on
   spec § 13: does that property describe the boundary's protection exactly,
   too widely, or too narrowly?

5. **Q-D, the neighbours**, where the boundary distinguishes them. A C
   compiler inside `heroes` (row 91, cproc on QBE among its candidates), a
   second C compiler for development builds (tcc, which lacks two builtins
   the emitter writes), `zig cc`. For each: does the header check you showed
   in point 1 survive it unchanged?

## Your veto

On ABI breakage, and on a text that claims the boundary's protection where
the compiler does not show it.
