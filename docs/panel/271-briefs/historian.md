# Panel 271, historian (read `00-shared.md` first; written 2026-12-11 between 00:56 and 01:00:34 CET (`date`, `stat`); repaired from 01:20 on the critic's first pass)

**Your folder**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/271-historian/`, if you keep anything beside
your report (you build nothing, and the shared brief's rules on copies, compilers, `uptime`, timing and containers
do not bind you: you have no shell). **Never print a credential.** **No paid run.** **Write your report as you go** to
`.claude/worktrees/panel-271/docs/panel/271-reports/historian.md`, and nothing else in that tree. You are advisory, no
veto. **Every precedent you state is verified by web search and a page you read, with its URL and the words it says**;
mark each `verified` (you read the page and it says it), `secondary` (a page about it says it) or `unverified`. A claim
of a date, a version or a line count is the page's or it is not made. A sentence of yours may become a `## Prior art`
line of the sitting's decision (`.claude/rules/records.md` § And the record says whose idea it was), where a line says
what the page states and nothing of what Heroes did; write yours so.

The leads below are **the coordinator's vocabulary, unverified, to confirm or refute**; a precedent nobody listed is
worth more than a lead confirmed.

1. **Question 1: a callee ending its caller's value, inferred or declared.** Who declares it in the signature (leads:
   Swift's `consuming` parameter modifier, SE-0377; Rust's by-value parameter and its borrow checker kept to one
   function by design; Mojo's `owned` and `^`; Clang's handle attributes `acquire_handle`, `release_handle` and
   `use_handle`, and its `-Wconsumed` typestate attributes; Microsoft's SAL `_Post_invalid_`; Austral's and Vale's
   linear types), and who infers it from the body across functions (leads: Facebook Infer's per-procedure
   summaries; the Clang static analyzer's inlining; Rust's refusal of inferred lifetimes across function boundaries,
   if a page states it). Where each draws the line between a verdict a reader can make from the signature and one that
   moves with a callee's body: panel 177 refused the second on locality (the shared brief, question 1(b)).
2. **Question 2: telling a leak at the place the resource was taken, and its cost.** Leads: LeakSanitizer's and
   Valgrind's allocation stacks (`malloc_context_size`, `--num-callers`) and what their documentation says each costs;
   Python's `tracemalloc` (frames kept per allocation, its stated overhead); Rust's `#[track_caller]` (RFC 2091, which
   panel 253 cited as declined for binary size: verify what the RFC and its tracking issue say); Swift's `#fileID` and
   `#line` as default arguments; C++20's `std::source_location::current()` as a default argument; Go's and the JVM's
   resource-leak reporting where a page states it. Route (T), a thread-local place of the program's last call into a
   package, is panel 253's conservative route (B) for aborts (the shared brief's question 2): a precedent that names
   the caller's last call into a library, rather than the allocation's own stack, is worth a line.
3. **Question 3: a binding generator valuing a C header's constants without running the header's code.** Leads: cgo
   (how `cmd/cgo` learns a constant's value, reportedly by compiling a C file and reading the object's debug
   information or data; read `cmd/cgo/gcc.go` or its documentation, and say what it does for a float and an
   enumerator); Rust's `bindgen` (libclang's evaluation of a cursor, its `cexpr` crate for macros); Zig's `translate-c`
   and `@cImport`; Swift's ClangImporter and which macros it imports as constants; Python cffi's API mode against its
   ABI mode. For each: does any of it run code of the header, and what does it refuse (a float, a struct literal, a
   value C leaves undefined)? **And a route the question's frame left out** (the shared brief's question 3(f)):
   **values written at publication**, a binding that carries its constants' values for each platform, generated
   once and shipped (leads, the critic's, unverified: Go's generated `zerrors_<os>_<arch>.go` files in
   `golang.org/x/sys/unix` and the script that writes them; Rust's `libc` crate, which writes constants by target):
   how each is generated, on which machine, and how a value is kept true when the header changes.
4. **Question 4: a runtime saying how large the stack is on which C calls back into it.** Leads: Go's cgo callbacks
   (which stack a Go function called from C runs on, and whether the documentation gives a size); OCaml 5's effects
   and C stubs (the fibre against the system stack); GHC's `foreign export`; the JVM's JNI `AttachCurrentThread` and
   `-Xss`; .NET's reverse P/Invoke. Which of them states the size in its specification or manual, and in what words.

For each question: what was taken, what was refused, and the one precedent you would hold the sitting to. End with a
verdict per question (approve / object, advisory), and one falsifiable prediction with the milestone at which it
becomes checkable.
