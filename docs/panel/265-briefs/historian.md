# Panel 265, historian

Read `docs/panel/265-briefs/00-shared.md` first. Your seat is precedent, and
unsourced precedent is inadmissible: every claim carries the page it was read
on and the day, marked `verified` only where you opened the page in this
sitting. Your report is `docs/panel/265-reports/historian.md`, written as you
go. You have no veto.

## What you are asked

1. **What QBE is today, read line by line and not from a summary.** design.md
   §3.2 describes QBE as it was read in 2026-08 (`docs/design.md:866-875`;
   open those ten lines and take every statement in them, this brief lists
   them only so that none is skipped): *about 12k lines of C*; *a textual SSA
   IL readable in an evening*; *a fuzz-tested C ABI*; *register allocation*;
   *non-SSA temporaries, you never construct SSA or emit `phi`*; *its
   `arm64_apple` target handles Mach-O symbols and Apple's on-stack
   variadics*; *no headers*; *macros and `inline` functions unreachable*;
   *no DWARF*; and the two reference implementations it names, `cproc` by
   Michael Forney and chapter 63 of DoctorWkt's *A Compiler Writing Journey*.
   Issue 938 of this project, read from QBE's own pages on 2026-09-06, says
   two of those expired: that release 1.2 added `dbgfile` and `dbgloc`
   directives and release 1.3 added Windows ABI support, and that QBE's front
   page and its release notes disagreed about Windows that day. **Open QBE's
   own pages now** (`https://c9x.me/compile/`, its releases page and its IL
   document) and report, statement by statement, which are true today, which
   are false, and which you could not settle. A text that refuses a tool for
   ever should not describe it as it was. Nothing is installed or run for
   this: it is a reading, and the report says so.

2. **Precedent for the refusal itself.** Compilers that emit C and what they
   decided about a second code generator. Report only what a page states:
   - a language whose compiler emits C as its one route to machine code and
     whose project said in writing that it would stay so, or that a second
     backend was refused, with the reason given;
   - a language that emitted C first and later added a second backend, with
     what the project said it cost or bought;
   - a project that claimed its intermediate representation was independent
     of its target and said what tested that claim: a second backend, an
     interpreter of the IR, a verifier, or nothing.
   Candidates to check and never to recall. The first six are the ones
   design.md itself names as its lineage, twice (`docs/design.md:892-893`
   and its historical appendix at `:5085-5087`: cfront, Nim, Vala, Chicken
   Scheme, Cython, early Haskell), so the sitting needs
   each of them or the sentence that its pages do not say: **cfront** and
   what followed it; **Nim**'s backends; **Vala**; **Chicken Scheme**;
   **Cython**; **GHC**, whose C route, native code generator and LLVM route
   are the case of a project that had all three and said in writing what it
   kept; then **Zig**'s C backend and its own backends, and **Go**'s compiler
   before and after its SSA backend. If a candidate's pages do not say what
   is asked, say that and drop it.

3. **A written contract for a second implementation.**
   `docs/roadmap/milestones/M-qbe-backend.md:14-22` quotes Goose's
   implementation notes (github.com/aardappel/goose,
   `goose/docs/implementation.md`, read there on 2026-10-25) on what a second
   implementation must preserve and what it need not. **Open that page now**
   and report whether the sentence still stands as quoted, and whether the
   page says what tests it. Then one or two other projects, if any, that
   wrote down what two backends owe each other: the same output, the same
   observable behaviour, or the same failures.

4. **Q-C, as precedent only.** Where a project that emits C reached the
   browser or wasm, did it do so by a second backend from its IR or by
   compiling its emitted C with a C compiler that targets wasm? One or two
   sourced cases are enough.

## The form

For each precedent: the project, the page's address, the day you read it, the
sentence the page states in its own words, and `verified` or `unverified`.
Say nothing of what Heroes did or should do about it: that is the synthesis's.
End with one falsifiable prediction and when it can be scored.
