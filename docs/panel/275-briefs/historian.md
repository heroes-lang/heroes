# Panel 275, historian (read `00-shared.md` first)

You advise on precedent and hold no veto. Every claim is verified on the web in this sitting, with its URL
and the day you read it; an unsourced precedent is inadmissible, and a page you could not read is not
cited. Mark each `verified` or `unverified`. Your report is
`.claude/worktrees/panel-275/docs/panel/275-reports/historian.md`, written as you go. You build nothing.

Panel 147's historian (`docs/panel/147-reports/historian.md`) and panel 177's
(`docs/panel/177-reports/historian.md`) already sourced part of this ground: read them first, cite what
they verified by its file and line with its date, and spend this sitting on what they did not ask. Panel
177's approved A *"as the complete answer"*, naming Cyclone, Hylo, Swift `~Copyable`, SPARK and Rust's
`OwnedFd` (its line 32 and the lines after), and said of the shared box that .NET's `SafeHandle` *"fails at
a handle inside a C struct"* (its lines 243 to 247, the critic's reading). And this tree holds a precedent
of its own, panel 215's lock, a record refused as a value by type identity with no word
(`docs/panel/215-*.md`, and its historian's report under `215-reports/` if it kept one).

## What to source

1. **A language that refuses to COPY a value of a marked kind, with no borrow checker behind it.** Not
   Rust. Who shipped it, when, what the rule's words are, and what it did to containers, generics and
   loops. The coordinator's list of where to look, each a question and none a premise: Ada's `limited`
   types; SPARK's ownership of pointer-holding types (panel 177 cites it: check what it verified); Austral's
   linear types and its borrowing; Swift's noncopyable types and its `borrowing` and `consuming` parameter
   words; Hylo; Nim's destructors with `=copy` disabled and `sink` parameters; Vale; Clean's uniqueness
   types; Cyclone's unique pointers. For each: the rule, its date, and whether a value of that kind may sit
   in an array, be a generic argument, be the binding of a loop.
2. **A language or tool that refuses the END instead of the copy**: the release is rejected while an alias
   made before it can still be reached, copies staying legal (00-shared's routes E-scope and E-live). The
   coordinator knows of none and searched nothing, so *none exists* is not this brief's claim: it is your
   question. Static analysers count if a compiler ships them on by default. **And one that follows the
   copy instead** (route K): a use of a local alias after the release refused, by must-alias facts inside
   one function and no more, with what its authors say it misses.
3. **A refusal of copies by a lint and not by the type system**, such as Go's `vet` and its `copylocks`
   check: what it catches, what it misses by its own documentation, and whether it reads a callee's body.
4. **A run-time count of copies or a generation carried by the value** (00-shared's routes C and S):
   Vale's generational references and any other shipped one, with what each says of a value that crosses
   into C. **And a quarantine of freed addresses with no bound** (route W): an allocator or a runtime that
   remembers every freed address until it is handed out again, and what its memory cost was.
5. **What each precedent says about a shared, counted object** (00-shared's Q3): where a type may not be
   copied, how does a program hold one refcounted C object from two owners. **And about the language's own
   thread handle** (00-shared's Q0): is a thread's join handle copyable there, and what a second join
   does.
6. **The cost its authors reported**: a measured rate of correct programs refused, a migration, a retreat.
   A language that took the rule back is as much a precedent as one that kept it.

## Your verdict

Per route A, E-scope, E-live, K, C, W and D, in the panel's shape (00-shared § 6's last two bullets): the precedent each route
rests on, `verified`, or *none found* with the words you searched for.
