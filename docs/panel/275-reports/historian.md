# Panel 275, historian seat (advisory, no veto)

Written on 2026-12-21, as the work went; rewritten whole at each checkpoint, the seat having a write tool
and no edit tool. **This is the last checkpoint and the report.**

## 0. What this seat is and is not

- Tools: Read, Write, WebSearch, WebFetch. **No shell.** So no `date` was read and **no hour is written
  anywhere in this report**, only the day the coordinator's message gives, 2026-12-21. No `grep`, no
  build, no census, no Heroes program run: every sentence about the tree is *read, not run*, and names
  the file and lines read. Every number about Heroes is `00-shared.md`'s.
- **Every web source below was read on 2026-12-21** at the URL beside it. `verified` means the page was
  fetched in this sitting and the words are the page's. `unverified` means it was not confirmed, and says
  why. A line marked *reading:* is this seat's inference from a source and not the source's sentence.
- WebFetch answers through a small model that reads the page. Every quotation was asked for as exact
  words; one returned in pieces is given in pieces. Five papers were read by this seat directly, as page
  images of their PDF: Cyclone (pages 3 to 6), P1179 R1 (pages 1 to 4 and 6 to 9), Vault (pages 1 to 4),
  FFmalloc (pages 1 and 2), MineSweeper (page 1). One mechanical change in every quotation: typographic
  quotes, arrows and accented letters are written in ASCII, and a backslash the page-to-text conversion
  put before `=copy` is left out.
- Read first, whole: `275-briefs/00-shared.md`, `275-briefs/historian.md`, then
  `docs/panel/147-reports/historian.md`, `docs/panel/177-reports/historian.md` and
  `docs/panel/215-reports/historian.md`. Then `docs/design.md` lines 3822 (Part 6's borrow-checker row)
  and 4857 to 4889 (Part 8's wart 20), in the worktree.
- *Heroes of code* was used neither as a route nor as evidence in this sitting.

## 1. Findings on the briefs

**No wrong sentence found, in what a seat with no shell can check.** What was checked, by reading:

- `historian.md` says panel 177's historian approved A *"as the complete answer"* at its line 32 and
  named Cyclone, Hylo, Swift `~Copyable`, SPARK and Rust's `OwnedFd`: read at
  `docs/panel/177-reports/historian.md:32` to `:34`, as said.
- It says the same report holds that `SafeHandle` *"fails at a handle inside a C struct"* at its lines 243
  to 247: read at `:245`, as said. **One thing the brief does not carry over**: line 238 of that report
  marks the source of that claim *"Verified from a practitioner's post, not from Microsoft"*. The claim is
  the 177 historian's reading of one blog post; it was not re-read today.
- `00-shared.md` § 3 quotes design.md's Part 6 row and wart 20: read at `docs/design.md:3822` and `:4873`
  to `:4875`, the quoted words stand there.

**The list is a measurement too: three shapes the routes of § 4 do not name**, each from a precedent of
§ 3 below, each a question for the seats that build and none a premise:

1. **A local lend, beside the parameter's.** Route A's draft lends a handle *"to a parameter ... for the
   call"* and nowhere else. Cyclone, Austral and SPARK each added a lend that is a statement or a
   declaration inside one function (§ 3.1): Cyclone's `alias` block, Austral's `borrow` statement, SPARK's
   local borrower and observer. For it not to be needed, the census must show no correct program that
   binds a second local name to a handle and reads both before the end.
2. **A second owner made by a call, never by a copy.** Every precedent read today that refuses the copy
   and still holds a counted object from two owners does it with one explicit call that returns a new
   owned value (§ 3.5). That is Q3's `retains` result, and it is a clause route A's text needs and route
   E's draft contradicts.
3. **An owner tag at run time** (call it O): the live set records which place owns each live handle, and
   an end that arrives from another place aborts. Android's fdsan ships it for file descriptors (§ 3.4).
   For it to exist here the runtime must be told every time a handle changes place, which is route A's
   information spent at run time; whether P's knowledge of *"the place an ending call read its argument
   from"* (00-shared § 2) is enough of it is unrun.

## 2. What earlier sittings verified, cited and not re-read today

| what | where it was verified | day |
|---|---|---|
| Cyclone: a copy of a unique pointer consumes it; intraprocedural, flow-sensitive, path-insensitive; the join rule; the leak *warning* kept because an error *"generated too many false alarms"*; *"Cyclone is no longer supported"* | `147-reports/historian.md:99` to `:107`, `177-reports/historian.md:120` to `:125` | 2026-09-14, 2026-09-24 |
| Swift `consume` (SE-0366): *"consume operates on bindings, not values ... we can still use `other` after we consume the value from `x`"* | `177-reports/historian.md:110` to `:113` | 2026-09-24 |
| Swift `~Copyable` (SE-0390), its C file-descriptor example | `177-reports/historian.md:115` to `:118` | 2026-09-24 |
| SPARK: a move on assignment for a type *"containing subcomponents of a named access-to-variable type"*; SPARK 20 | `177-reports/historian.md:137` to `:141` | 2026-09-24 |
| Rust `OwnedFd`, RFC 3128 | `177-reports/historian.md:91` to `:98` | 2026-09-24 |
| clang-tidy `bugprone-use-after-move`, silent on a copy made before the move | `177-reports/historian.md:100` to `:103` | 2026-09-24 |
| Vale's generational references, 10.84% and 25.29%; *"Vale is archived"* | `177-reports/historian.md:157` to `:161` | 2026-09-24 |
| .NET `SafeHandle`, counted around each P/Invoke; a struct holding one | `177-reports/historian.md:235` to `:238` | 2026-09-24 |
| Go `runtime/cgo.Handle`, numbers never reused; Vulkan's object tracker; Zig's DebugAllocator *"Never reuses memory addresses"* | `177-reports/historian.md:178` to `:189`, `:224` | 2026-09-24 |
| Ada 83 `limited`; GNAT's `limited private` `pthread_mutex_t`; D's transitive non-copy; Nim's `=copy` `{.error.}`; Go's `copyChecker` and `copylocks` by method set | `215-reports/historian.md:169` to `:197`, `:243` to `:251` | 2026-10-14 |
| Zig closing *pinned structs* on 2026-04-21 *"in favor of userland safety alternatives which keep the language simpler"* | `215-reports/historian.md:253` to `:261` | 2026-10-14 |
| Austral: no destructors, *"must be used once and only once"*, a checker of *"less than 600 lines"*; Vale's *"Linear types + whitelisted destroyers"* | `147-reports/historian.md:111`, `:115` | 2026-09-14 |
| Vault at PLDI 2001, *"did not ship as a product language"* (marked secondary there) | `147-reports/historian.md:97` | 2026-09-14 |

## 3. Precedents, by the brief's six items

All read 2026-12-21. `verified` unless a line says otherwise.

### 3.1 A marked kind whose values are not copied, with no borrow checker behind it (item 1)

**Ada, `limited` types.** No copy and no move: note 9/3 below says a limited object *"must be built
directly in the target object"*.
- RM 2012 §7.5 (https://www.adaic.org/resources/add_content/standards/12rm/html/RM-7-5.html): 7.5(1/2)
  a limited type is one *"for which copying (such as for an assignment_statement) is not allowed."*;
  7.5(4/2) *"a type with the reserved word limited, synchronized, task, or protected in its
  definition;"*; 7.5(6/2) *"a composite type with a limited component;"*; 7.5(2.1/3) *"an expression of a
  limited type is not permitted unless it is an aggregate, a function_call,"* (the list goes on); note
  9/3 *"such initializations never copy a limited object."*
- **What happened, 22 years on.** Ada 2005 Rationale §4.5
  (https://www.adaic.org/resources/add_content/standards/05rat/html/Rat-4-5.html), of Ada 95: *"We cannot
  declare constants because they have to be initialized and yet initialization is forbidden."*; of Ada
  2005: *"Ada 2005 overcomes the difficulty by stating that initialization by an aggregate is not
  actually assignment"*, *"No copying is therefore ever performed."*, *"Ada 2005 is able to dispense with
  the notion of returning by reference."* and *"This is perhaps the most serious incompatibility between
  Ada 95 and Ada 2005."* The rule was kept and its edges were rebuilt at the price of an incompatibility.
- **Containers.** `Ada.Containers.Vectors` declares *"type Element_Type is private;"*
  (https://www.adaic.org/resources/add_content/standards/12rm/html/RM-A-18-2.html). *Reading:* a formal
  that is `private` and not `limited private` does not take a limited actual; the RM paragraph that says
  so was not read, so that step is `unverified`.
- Arrays of a limited type and a `for` loop over one: not read, `unverified`.
- `ada-auth.org`'s copies of both pages did not answer; the 2012 text at `adaic.org` is what was read.

**SPARK.** (https://docs.adacore.com/spark2014-docs/html/ug/en/source/access.html)
- *"the ownership of the pointer is transferred (moved) to the left hand side of the assignment"* and
  *"the right hand side loses the ownership of the object"*.
- The lend is **scoped**: *"When the borrower disappears (goes out of scope), the borrowed variable
  regains the ownership and is accessible again."*; *"During this period, the part of the variable that
  was borrowed can only be accessed through the borrower."*
- Loops: local observers and borrowers are *"especially useful to traverse recursive data structures
  using loops."* Sharing: *"The ownership policy of SPARK allows sharing a single reference between
  several readers."* Leaks: *"GNATprove generates verification conditions to ensure that no memory can be
  leaked."*
- Arrays of pointers, and a counted object: *not on this page* by the fetch, `unverified`.

**Austral.** (https://austral-lang.org/spec/spec.html, both halves of the page)
- *"A variable `x` of a linear type must be used once and exactly once in the scope in which it is
  defined"*; *"If a variable is never consumed, or is consumed more than once, the compiler signals an
  error."*
- Branches: *"the variable must be used once in every branch or it must not appear in the statement."*
- **Loops**: *"the variable may not appear in the loop body or the loop start/end/conditions"*, and
  *"Linear variables can be _defined_ inside loop bodies, however."*
- **A value holding one**: *"If a type contains a value of a linear type, it automatically becomes
  linear."*; *"A type that is structurally linear _cannot_ be declared as belonging to the `Free`
  universe."*
- **Generic argument**: a parameter of kind `Type` takes both, and *"Values with this type are treated as
  though they were `Linear`"*.
- **Arrays**: the specification declares `type FixedArray[T: Free]: Free;`. *Reading:* its fixed array
  takes free elements only. A dynamic array of linear values: not found on the page.
- **The lend is a statement with a body**: *"The variable `X'` is usable only in `B`, dually, the variable
  `X` cannot be used in `B`, i.e. while it is borrowed."*; *"A borrowed variable cannot appear in the body
  of the statement that borrows it."* The reference type is free, `type Reference[T: Linear, R: Region]:
  Free;`. Of its second form, the borrow expression: *"Borrow expressions cannot escape the statement
  where they appear."*
- How a C handle is wrapped: not found on the page today; panel 147 read it (§ 2's row).

**Swift, noncopyable types.** The one precedent with a dated record of what the rule did to containers,
generics and loops, release by release.
- SE-0390, *"Implemented (Swift 5.9)"*
  (https://github.com/swiftlang/swift-evolution/blob/main/proposals/0390-noncopyable-structs-and-enums.md):
  binding consumes, *"assigning a value to a new `let` or `var` binding, or setting an existing variable
  or property to the binding"*; a parameter *"**must** declare whether the parameter uses the
  `borrowing`, `consuming`, or `inout` convention:"*; and at that release *"noncopyable types themselves
  are not allowed to be used as a generic type argument."*, with the example comments *"Cannot use
  noncopyable type FileDescriptor in generic type Optional"* and *"Cannot use noncopyable type
  FileDescriptor in generic type Array"*. Its authors' own forecast: *"We expect the lack of `Optional`
  support in particular to be extremely limiting"*. A loop: the comment *"xs consumed by `for` loop"*.
  Of classes: *"all class types remain copyable by retaining and releasing references to the object."*
- SE-0427, status line *Implemented (Swift 6.0)*
  (https://github.com/swiftlang/swift-evolution/blob/main/proposals/0427-noncopyable-generics.md):
  *"Support for noncopyable generic types was omitted from SE-0390."*; *"`Optional` could not be
  instantiated with a noncopyable type"*; and its price, *"Adding `~Copyable` to an existing generic
  parameter is generally an ABI-breaking change, even when source-compatible."*
- SE-0437, *"Implemented (Swift 6.0)"*
  (https://github.com/swiftlang/swift-evolution/blob/main/proposals/0437-noncopyable-stdlib-primitives.md):
  *"all our current container protocols require a copyable `Element`."*; *"For-in loops currently require
  a `Sequence` conformance"*; *"Fully rethinking the Standard Library to facilitate working with
  noncopyable types is not going to happen overnight"*; *"much more work remains to be done"*.
- SE-0453, *"Implemented (Swift 6.2)"*
  (https://github.com/swiftlang/swift-evolution/blob/main/proposals/0453-vector.md): `InlineArray` *"will
  be a simple noncopyable struct capable of storing other potentially noncopyable elements."*; it does
  not conform to `Sequence`, *"Conforming to these protocols would potentially open doors to lots of
  implicit copies."*; and *"one can still iterate a `InlineArray` instance with the usual `indices`
  property."*
- *Reading:* from Swift 5.9 to 6.2 a value of the kind came to sit in a fixed array and to be a generic
  argument, and the pages read still do not show it as the variable of a `for` loop over a standard
  collection.
- SE-0377, the `borrowing` and `consuming` words: not read today, `unverified` beyond SE-0390's sentence.

**Hylo.** (https://docs.hylo-lang.org/language-tour/bindings)
- *"assigning into a `var` binding consumes the source of the assignment."*, with the error *"error:
  `weight` used after being consumed here"* and the advice that *"The Hylo compiler will suggest that you
  change the code to consume *copies*"*.
- A `let` binding: *"It is not possible to modify the bound object during the lifetime of the binding."*
  and *"The lifetime always ends after the last expression in which the binding occurs."*
- Arrays, generics, loops of a non-copyable value: not read, `unverified`.

**Nim.** (https://nim-lang.org/docs/destructors.html)
- *"The =copy proc can be marked with the {.error.} pragma."* and *"Then any assignment that otherwise
  would lead to a copy is prevented at compile-time."*
- `sink`: *"A location that is passed to a sink parameter should not be used afterward."*; *"If it cannot
  be proven to be the last usage of the location, a copy is done instead."*
- A non-copyable value in a `seq` or a loop: *not on this page*, `unverified`. No date on the page.

**Cyclone**, the ISMM 2004 paper, read as page images
(https://homes.cs.washington.edu/~djg/papers/cyc_mm_experience.pdf).
- §3, page 3: *"a copy of a unique pointer (e.g., in an assignment or function call) is treated as
  consuming the pointer. This ensures that there is at most one usable alias of a unique pointer at any
  program point."*
- **A value holding one**, page 4: *"We allow unique pointers to be placed in non-unique objects"*, read
  through an explicit swap, *"we provide an explicit swap operation (":=:")"*, and its hazard: *"placing
  unique pointers in non-unique objects can lead to subtle "leaks.""*
- **The lend is a block and is inferred at calls**, §3.1, page 4: *"A borrowed pointer is a second-class
  copy of a unique pointer that cannot be deallocated and cannot "escape"."*; *"Within the scope of the
  alias declaration, we may freely copy a and pass it to functions"*; *"throughout the scope of the
  alias, the variable x is considered to be consumed. This prevents the unique pointer from being
  deallocated."*; *"no usable aliases can survive the exit from the block"*; and *"whenever a
  region-polymorphic function (like inc) is called with a unique pointer as an argument, the compiler
  will attempt to wrap an alias declaration around the call. This fails to type-check only when the
  function's return type mentions the"* fresh region name (pages 4 and 5).
- **Generics**, page 5: *"the interaction of unique pointers with subtyping and region polymorphism
  requires some care"*.
- **The cost its authors reported**, page 4: *"Unique pointers make it easy to support explicit
  deallocation, but they often force awkward coding idioms just to maintain uniqueness."* Table 1, page
  6, non-comment lines changed for the manual mechanisms after the port: Boa 5217 lines, 91 (1%);
  BetaFTPD 1146, 225 (21%); Epic 2123, 114 (5%); Kiss-FFT 453, 20 (4%). And a shape it could not hold,
  page 6: *"Because these form a doubly-linked list, we cannot use unique pointers."*

**Clean, uniqueness types.**
(https://clean.cs.ru.nl/download/html_report/CleanRep.2.2_11.htm, chapter 9 of the language report)
- A unique object is one where *"there are no other references to it"*, so *"a destructive update of
  such a 'unique object' can be performed safely"*.
- **A value holding one**: *"If a unique object is stored in a data structure, the data structure itself
  becomes unique as well."*
- *"Arrays and files are intended to be updated destructively"*. Loops: not on the page.

**C++, the move-only type, and the copy that moved.**
- `std::unique_ptr` (https://en.cppreference.com/w/cpp/memory/unique_ptr): *"The class satisfies the
  requirements of MoveConstructible and MoveAssignable, but of neither CopyConstructible nor
  CopyAssignable."*; in containers, *"as the element type in move-aware containers, such as
  std::vector"*. The lint that reads a use after the move is § 2's row; whether the compiler itself
  refuses one was not read today.
- **`std::auto_ptr`, the cautionary one** (https://en.cppreference.com/w/cpp/memory/auto_ptr): *"Copying
  an `auto_ptr` copies the pointer and transfers ownership to the destination: both copy construction
  and copy assignment of `auto_ptr` modify their right-hand arguments, and the "copy" is not equal to the
  original. Because of these unusual copy semantics, `auto_ptr` may not be placed in standard
  containers."*, marked *"(deprecated in C++11)"* and *"(removed in C++17)"*. N4190, Stephan T. Lavavej,
  2014-10-09 (https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2014/n4190.htm): *"auto_ptr has been
  superseded by unique_ptr."*; *"Any code using auto_ptr can be mechanically converted to using
  unique_ptr,"* *"with move() inserted whenever auto_ptr was being "copied""*.
- *Reading:* `auto_ptr` is route A's sentence, *binding it MOVES it*, in the copy's spelling. The pages
  read show Cyclone and Hylo refusing the old name afterwards (*"illegal--p & q consumed"*, *"used after
  being consumed here"*); they show no such refusal for `auto_ptr`, and its type was withdrawn.

**Vale**: § 2's rows. Not re-read; its containers and loops `unverified`.

**What the rule did, in one table.** A cell holds only what a page read today says; *not read* is not a no.

| language | array or container | generic argument | loop |
|---|---|---|---|
| Ada | standard vector's element is `private` (*reading* above) | not read | not read |
| SPARK | not on the page | not read | traversed through local borrowers and observers |
| Austral | `FixedArray[T: Free]` | kind `Type`, treated as linear | an outer linear variable *"may not appear in the loop body"* |
| Swift 5.9 | *"Cannot use noncopyable type FileDescriptor in generic type Array"* | *"not allowed to be used as a generic type argument."* | *"xs consumed by `for` loop"* |
| Swift 6.0 to 6.2 | `InlineArray` (6.2) | yes (6.0), *"ABI-breaking"* on an existing parameter | by `indices`; *"For-in loops currently require a `Sequence` conformance"* |
| Cyclone | through the swap `:=:` | *"requires some care"* | the join rule: consumed on any incoming path |
| Clean | the holder *"becomes unique as well"* | not read | not on the page |
| C++11 | `std::vector` of `unique_ptr` | not read | not read |

### 3.2 The end refused, or the copy followed (item 2)

**Refusing the END while an alias is live: Rust, twice, and the second replaced the first.**
- E0505 (https://doc.rust-lang.org/error_codes/E0505.html): *"A value was moved out while it was still
  borrowed."* Its example binds `let _ref_to_val: &Value = &x;`, calls `eat(x);`, then
  `borrow(_ref_to_val);`, and explains: *"Here, the function `eat` takes ownership of `x`. However, `x`
  cannot be moved because the borrow to `_ref_to_val` needs to last till the function `borrow`."* Its
  three repairs: *"Try to avoid moving the variable."*, *"Release borrow before move."*, *"Implement the
  `Copy` trait on the type."*
- **E-scope was Rust's first rule and was replaced by E-live.** RFC 2094, start date 2017-08-02
  (https://rust-lang.github.io/rfcs/2094-nll.html), of the lexical rule: *"assigning a reference into a
  variable means that its lifetime must be as large as the entire scope of that variable."*; of the
  repair users wrote, *"Introducing a block like this is kind of artificial and also not an entirely
  obvious solution."*; of the new rule, *"the lifetime of a reference lasts only for those portions of
  the function in which the reference may later be used"* and *"this permits us to accept a larger number
  of programs"*.
- *Non-lexical lifetimes (NLL) fully stable*, 2022-08-05
  (https://blog.rust-lang.org/2022/08/05/nll-by-default/): *"As of Rust 1.63 (releasing next week), the
  "non-lexical lifetimes" (NLL) work will be enabled by default."*; in between, *"NLL was only enabled for
  Rust 2018 code, while Rust 2015 code ran in "migration mode"."* The page gives no count of programs or
  crates the first rule refused: **no measured rate was found**.
- *Reading:* in Rust the alias is a reference, a kind of its own whose type carries where it may live.
  It is not a second copy of the handle's own type.

**Refusing the end while an alias is in scope, the alias being a second-class kind**: Cyclone's `alias`
block (*"This prevents the unique pointer from being deallocated."*, of a copy that *"cannot
"escape""*), Austral's `borrow` statement (*"the variable `X` cannot be used in `B`, i.e. while it is
borrowed."*) and SPARK's borrower (*"can only be accessed through the borrower."*), all quoted in § 3.1.

**Refusing the end while a FIRST-CLASS copy of the same type is live or in scope: none found.** What was
searched for is in § 5: a checker that leaves copies of the handle's own type legal, storable and
returnable, and rejects the release. Every precedent read today makes the alias a different kind first.

**Following the copy (route K).**
- **Vault, as a type rule** (DeLine and Fahndrich, *Enforcing High-Level Protocols in Low-Level
  Software*, *"PLDI 2001 Snowbird, Utah"*, read as page images,
  https://www.microsoft.com/en-us/research/wp-content/uploads/2001/05/pldi01.pdf). Page 2: *"Keys can be
  neither duplicated nor lost"*; *"within the scope of the key R, all program names of type tracked(R) T
  refer to the same object O, and no other program names refer to the object O."*; the end, *"At
  compile-time, after the operation, key K is no longer in the held-key set."*; and a callee's end is in
  its signature, *"The effect clause [-K@a] states that the key must be held before in state a but won't
  be held when the function returns."*, as in `void fclose(tracked(F) FILE f) [-F];`. Page 4, the refusal
  at the later use: `pt.x++; // error: key R not in held-key set`. **What its authors say it costs**,
  page 2: *"the cost is that there are limitations on how program names may alias that object."*; and
  page 3, why a value that may or may not hold the life must itself be tracked: *"If we allowed the flag
  variable to be copied without tracking aliases, then key F might be extracted multiple times from
  flag, or worse, it might never be extracted and thus lost."* What happened to Vault after the paper:
  not read today (§ 2's row has it as secondary), `unverified`.
- **The C++ Lifetime profile, as a local analysis.** P1179 R1, Herb Sutter, 2019-11-22, read as page
  images (https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p1179r1.pdf). Abstract: it diagnoses
  *"many common cases of dangling (use-after-free) in C++ code, using only local analysis to report them
  as deterministic readable errors at compile time."* §1.1.1: *"For each local pointer variable, track
  the set of things it could point to"*; when `x` ends, *"we replace "x" with "invalid" in every
  points-to set that contains x, which means for any pointer that at that point in the function could
  have been pointing to x"*; the message, at the later use: *"error: '*p' is illegal, p was invalidated
  when 'x' went out of scope on line C (path: A->C->D)"*. §1.1.4, calls: *"since every function is
  analyzed in isolation"*, and *"by default we assume that a function returns values that are derived
  from its arguments."* §2.1: *"Pointers follow copy semantics"*. **What its authors say it misses**,
  page 6: *"We do not currently attempt to check of the internals of Owner types"*; §1.5: *"Both are
  partial in-progress implementations that implement many of the core examples, but parts of this paper
  are not yet implemented in both or either."* The audience line reads *Informational*.
- **Clang's lifetime safety analysis** (https://clang.llvm.org/docs/LifetimeSafety.html): *"It tracks
  pointer validity through intra-procedural data-flow analysis."*; *"The lifetime analysis is
  intra-procedural. It analyzes one function or method at a time."*; a check that *"warns when a pointer
  or reference is used after the object it refers to has been freed."*; enabled by
  `-Wlifetime-safety-permissive`. **What its authors say it misses**: *"This analysis is designed for bug
  finding, not verification."*; *"It may miss some lifetime issues and can produce false positives."*;
  *"The analysis does not currently track ownership transfers through move operations."*; calls are read
  *"optimistically, assuming no lifetime effects"*. Its RFC, Utkarsh Saxena, 2025-05-12
  (https://discourse.llvm.org/t/rfc-intra-procedural-lifetime-analysis-in-clang/86291): *"a new
  intra-procedural, flow-sensitive lifetime analysis for Clang."*, *"inspired by Rust's Polonius"*, with
  *"no enforced exclusivity"*. Whether any of its warnings is on with no flag: the page does not say,
  `unverified`. Its relation to P1179's Clang implementation: the RFC does not mention it, `unverified`.
- **GCC, a warning a compiler ships inside `-Wall`**
  (https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html): `-Wuse-after-free` warns about *"uses of
  pointers to dynamically allocated objects that have been rendered indeterminate by a call to a
  deallocation function."*; level 1 diagnoses *"only unconditional uses"*; *"-Wuse-after-free=2 is
  included in -Wall."*; and, the critic's `==` shape having a precedent of its own, *"Although undefined,
  uses of indeterminate pointers in equality (or inequality) expressions are not diagnosed at this
  level."*, only at level 3. The manual's entry says nothing of a copy made before the call. A miss its
  users reported: *Missed warning (-Wuse-after-free)*, Alejandro Colomar, 2023-02-16
  (https://gcc.gnu.org/pipermail/gcc/2023-February/240692.html): `q` taken from `p` before `p =
  realloc(p, UINT16_MAX);`, then `if (p == q) {  // Use after realloc.  I'd expect a warning here.`,
  compiled with `cc -Wall -Wextra realloc.c -O3 -fanalyzer`, and the one warning printed stands at the
  later `printf`: *"warning: pointer 'p' may be used after 'realloc' [-Wuse-after-free]"*. The replies of
  David Malcolm and Siddhesh Poyarekar could not be read (`inbox.sourceware.org` refused the fetch), so
  what GCC's maintainers answered is `unverified`. The GCC release that introduced the warning:
  `unverified` (the GCC 12 notes page, as fetched, did not show the entry).
- **Clang's static analyzer, a separate run**
  (https://clang.llvm.org/docs/analyzer/checkers.html): `unix.Malloc`, *"Check for memory leaks, double
  free, and use-after-free problems. Traces memory managed by malloc()/free()."*; `cplusplus.NewDelete`,
  *"Check for double-free and use-after-free problems. Traces memory managed by new/delete."*; both under
  the heading *Default Checkers*. The page's one command line is `clang --analyze`.
- **And the one that does not follow the copy on purpose**: Swift's `consume`, § 2's table.

### 3.3 A refusal of copies by a lint (item 3)

**Go's `copylocks`.**
- What it is (https://pkg.go.dev/golang.org/x/tools/go/analysis/passes/copylock): *"Package copylock
  defines an Analyzer that checks for locks erroneously passed by value."*; *"Inadvertently copying a
  value containing a lock, such as sync.Mutex or sync.WaitGroup, may cause both copies to malfunction."*
  **What it misses, by its own documentation: the page says nothing**, and that silence is the finding.
- What it reads, from its source
  (https://raw.githubusercontent.com/golang/tools/master/go/analysis/passes/copylock/copylock.go): nine
  node kinds, `AssignStmt`, `CallExpr`, `CompositeLit`, `File`, `FuncDecl`, `FuncLit`, `GenDecl`,
  `RangeStmt`, `ReturnStmt`. The kind is found by method set and through fields: *"We're looking for cases
  in which a pointer to this type"* *"is a sync.Locker, but a value is not."*; *"(Interfaces and pointers
  are safe to copy.)"* Two stated exemptions: *"A call may return a zero value."* and *"A call may return
  a pointer to a zero value."* **It reads no callee's body**: the analyzer declares no fact types and
  requires the syntax inspector alone.
- Where it runs (https://pkg.go.dev/cmd/go): `go test` runs *"Only a high-confidence subset of the
  default go vet checks"*, *"That subset is: atomic, bools, buildtag, directive, errorsas, ifaceassert,
  nilfunc, printf,"* *"stdversion, stringintconv, and tests."* `copylocks` is not in it.
- The marker and the run-time half (https://raw.githubusercontent.com/golang/go/master/src/sync/cond.go):
  *"noCopy may be added to structs which must not be copied after the first use."*; *"Lock is a no-op
  used by -copylocks checker from `go vet`."*; and `copyChecker`, which *"holds back pointer to itself to
  detect object copying."* and panics *"sync.Cond is copied"*.
- *Reading:* Go kept the copy legal, added a marker type, a lint outside the default test run, and for
  one type a run-time panic. It is panel 215's lock rule as a warning.

### 3.4 A count or a generation at run time, and a quarantine (item 4)

**Copies counted, an end with one outstanding aborts (route C): two languages built it, and neither is
found keeping it.**
- **Nim's owned refs**, dated 2019-03-26 (https://nim-lang.org/araq/ownedrefs.html): *"Owned pointers
  cannot be duplicated, they can only be moved"*; *"Unowned refs are reference counted."*; *"When the
  owned ref disappears it is checked that no dangling ref exists; the reference count must be zero."*,
  the example's comment *"But x has dangling refs --> abort."* Its stated downsides: *"Dangling unowned
  refs cause a program abort and are not detected statically."*; *"You need to port your code and add
  owned annotations."* And the count was a debug instrument in its author's words: *"In a release build
  the RC operations can be left out"*. The paper it credits, *Ownership You Can Count On*, was not read:
  `unverified`.
- **What happened to it.** Nim's ARC introduction, Danil Yarantsev, 2020-10-15
  (https://nim-lang.org/blog/2020/10/15/introduction-to-arc-orc-in-nim.html): *"But over the last few
  years there were new ideas for Nim, related to destructors, owned refs (newruntime), and similar:"*,
  *"Some of these different ideas have emerged into ARC."* The reason for leaving it, from its author:
  `unverified`. The one statement found is a forum member's paraphrase, GordonBGood, 2019-10-21
  (https://www.mail-archive.com/nim-general@thregr.org/msg17575.html): *"you have pulled back a little
  from the "newruntime" implementation in favor of this new GC implementation due to the changes required
  to existing libraries to support the "newruntime""*.
- **Vale's constraint references**, Evan Ovadia, 2020-07-15 (https://verdagon.dev/blog/raii-next-steps):
  Assist Mode is *"where we halt the program when we accidentally free an object that a constraint
  reference is pointing at."*; *"Fast Mode is used for release, and compiles the references down to raw
  pointers."* The fetch reports a note on that page that it predates Vale's move to generational
  references; its words were not returned, so the move is `unverified` as a quotation. The successor
  (https://verdagon.dev/blog/generational-references, updated 2023-07-09): *"always call __check before
  dereferencing a generational reference"*; *"a check failure brings down the entire program."*
- **Swift's `unowned`, for objects Swift allocates**
  (https://raw.githubusercontent.com/swiftlang/swift-book/main/TSPL.docc/LanguageGuide/AutomaticReferenceCounting.md):
  *"If you try to access the value of an unowned reference after that instance has been deallocated,
  you'll get a runtime error."*; and its escape, *"Swift also provides unsafe unowned references for cases
  where you need to disable runtime safety checks"*. How it is implemented: not on the page.
- **What each says of a value that crosses into C.** Vale, *Fearless FFI*, 2022-06-21
  (https://verdagon.dev/blog/fearless-ffi): *"Vale doesn't give C a pointer that it can use to
  dereference our Vale objects."*; *"It instead gives a **wide generational reference,**"*; *"The C code
  will need to hand it back to a Vale function"*; and the two rules *"Not allowing safe objects to contain
  unsafe objects."*, *"Not allowing unsafe objects to contain safe objects."* That is Vale's own objects
  handed to C, the opposite direction from a handle C made. Nim's page says nothing of C. .NET's count
  around a C call is § 2's row.

**An owner tag kept for each handle, checked at the end, always on: Android's fdsan.**
(https://android.googlesource.com/platform/bionic/+/master/docs/fdsan.md)
- The class: *"These errors are direct analogues of the memory allocation use-after-free and double-free
  bugs"*; reuse is the rule, descriptors *"are mandated by the POSIX standard to be allocated with the
  lowest available number"*.
- The mechanism: functions to *"set a 64-bit closure tag on a file descriptor."*, the tag holding *"an
  8-bit type byte that identifies the type of the owner"*; on a close with the wrong tag *"we know
  something has gone wrong, and can generate diagnostics or abort."* Where the tag is stored: the page
  does not say.
- It shipped as a warning and became an abort: *"In API level 29, fdsan had a global default of
  warn-once."*; *"In API level 30 and higher, fdsan has a global default of fatal."*
- **What its authors say it misses**: *"The likelihood of fdsan catching a file descriptor error is
  proportional to the percentage of file descriptors"* that carry a tag, and a double close can be
  reported against an *"obviously correct bystander"*. The page states no overhead figure.

**A quarantine, bounded and unbounded (routes D and W).**
- **Bounded, with the miss written down, which is § 13's sentence today.** AddressSanitizer
  (https://github.com/google/sanitizers/wiki/AddressSanitizerFlags): `quarantine_size_mb`, default *"256
  (16 on iOS or Android)"*, *"Size (in Mb) of quarantine used to detect use-after-free errors. Lower value
  may reduce memory usage but increase the chance of false negatives."* Valgrind's Memcheck
  (https://valgrind.org/docs/manual/mc-manual.html): `--freelist-vol`, *"The default value is twenty
  million bytes."*, and raising it *"may detect invalid uses of freed blocks which would otherwise go
  undetected"*.
- **Unbounded: never handed out again.** Electric Fence (https://linux.die.net/man/3/efence):
  `EF_PROTECT_FREE` *"will cause Electric Fence to never re-allocate memory once it has been freed,"* and
  *"Some programs will use tremendous amounts of memory when this parameter is set."* FFmalloc, Wickman
  and others, 30th USENIX Security Symposium, 2021, abstract read as a page image
  (https://www.usenix.org/system/files/sec21-wickman.pdf): *"With one-time allocation, the memory manager
  always returns a distinct memory address for each request. Since memory locations are not reused,
  attackers cannot reclaim freed objects"*, with *"efficient execution and moderate memory overhead"*; its
  measured figures are in the body, not read, `unverified`.
- **Unbounded until proven safe.** MineSweeper, Erdos, Ainsworth and Jones, ASPLOS 2022, abstract read as
  a page image (https://www.cl.cam.ac.uk/~tmj32/papers/docs/erdos22-asplos.pdf): *"retaining freed
  allocations in a quarantine, until no pointers to them remain in program memory, thus preventing their
  reallocation until it is safe."*; *"an acceptable overhead in memory footprint (11.1% on average) and
  an execution-time cost of only 5.4% (geometric mean for SPEC CPU2006), with 9.6% additional threaded
  CPU usage."*
- **None of these is W's exact shape.** Each quarantines the MEMORY, in an allocator it owns. W is a set
  of dead ADDRESSES kept beside an allocator that belongs to C, forgotten when C hands the address out
  again. The nearest read are § 2's rows: Go's handle numbers, never reused, and Vulkan's object tracker.
  **No measured memory cost of an unbounded set of dead addresses was found.**

### 3.5 A shared, counted object, and the thread's own handle (item 5)

**Where a value may not be copied, a second owner is made by a call that returns a new value.**
- Cyclone, §3.2, page 5: *"the flow analysis prevents the user from making implicit aliases. Instead, 'RC
  pointers must be copied explicitly by using the alias_refptr function, which increments the reference
  count and returns a new alias, without consuming the original pointer. In essence, both of the 'RC
  values serve as explicit capabilities for the same object."*; and the end, *"A reference-counted pointer
  is destroyed by the drop_refptr function. This consumes the given pointer"*. Its price: *"treating 'RC
  pointers as if they were unique forces programmers to manipulate reference counts explicitly."*
- CPython, `Py_NewRef` (https://docs.python.org/3/c-api/refcounting.html): *"Create a new strong
  reference to an object: call Py_INCREF() on o and return the object o."*; *"When the strong reference is
  no longer needed, Py_DECREF() should be called on it to release the reference."*; *"Added in version
  3.10."*
- gtk-rs, `Clone` on a GLib object
  (https://gtk-rs.org/gtk-rs-core/stable/latest/docs/glib/object/struct.Object.html): *"Makes a clone of
  this shared reference."*; *"This increments the strong reference count of the object. Dropping the
  object will decrement it again."*
- Vala (https://docs.vala.dev/guides/memory-management.html): *"By default, compact classes do not use
  reference counting: one owning reference frees the object"*, the others *"must be `unowned`"*; and *"You
  can add reference counting to a compact class by implementing it in C"*, named to the compiler as
  `[CCode (ref_function = "foo_up", unref_function = "foo_down")]`.
- Swift keeps it with classes, § 3.1. SPARK and Austral: nothing found on the pages read.
- *Reading:* in Cyclone and in the two C APIs the two names are two lives, each ended once, and the
  second is born from a call. That is the shape of `b = ob_get(o: a)`, then `ob_put(o: b)` and
  `ob_put(o: a)` (00-shared's Q3).

**The thread's join handle.**

| where | may the handle be copied | a second join | source |
|---|---|---|---|
| Rust | no: *"Due to platform restrictions, it is not possible to `Clone` this handle: the ability to join a thread is a uniquely-owned permission."* | the signature takes the handle by value, `pub fn join(self) -> Result<T>` | https://doc.rust-lang.org/std/thread/struct.JoinHandle.html |
| C++ | no: *"std::thread is not CopyConstructible or CopyAssignable, although it is MoveConstructible and MoveAssignable."* | throws at run: after `join`, *"joinable() is `false`."*, and *"invalid_argument if joinable() is false."* | https://en.cppreference.com/w/cpp/thread/thread, https://en.cppreference.com/w/cpp/thread/thread/join |
| Nim | no: ``proc `=copy`*[TArg](x: var Thread[TArg], y: Thread[TArg]) {.error.}`` | not read | https://raw.githubusercontent.com/nim-lang/Nim/devel/lib/std/private/threadtypes.nim |
| Ada | no: a task type is limited, RM 7.5(4/2) above | not read | § 3.1 |
| POSIX | not read on the page | *"Joining with a thread that has previously been joined results in undefined behavior."* | https://man7.org/linux/man-pages/man3/pthread_join.3.html |
| Zig | `pub fn join(self: Thread) void`; copyability not stated on the page | *"Once called, this consumes the Thread object and invoking any other functions on it is considered undefined behavior."* | https://raw.githubusercontent.com/ziglang/zig/master/lib/std/Thread.zig |
| Swift | `struct Task<Success: Sendable, Failure: Error>: Equatable, Hashable, Sendable` | no join: *"Task handles can be used to await the result of the task"*; whether many may await it was not found on the page | https://github.com/swiftlang/swift-evolution/blob/main/proposals/0304-structured-concurrency.md |

*Reading:* the four that own a non-copyable kind made the join handle one. POSIX and Zig, whose join
ends the handle, call a second join undefined. Heroes today is a third thing, copyable with the second
wait an abort (spec § 11, as 00-shared's Q0 quotes it): C++'s run-time answer, on a handle C++ does not
let a program copy.

### 3.6 The cost its authors reported (item 6)

- **A measured rate of correct programs refused: found for none.** What was found is lines changed
  (Cyclone's Table 1, § 3.1) and prose.
- **Kept, and rebuilt at a price**: Ada (*"the most serious incompatibility between Ada 95 and Ada
  2005"*); Swift (*"extremely limiting"* at 5.9, then 6.0 and 6.2, § 3.1).
- **Kept, with the narrow rule replaced by the wider**: Rust's lexical lifetimes, § 3.2.
- **Taken back, or ended**: C++'s `auto_ptr` (removed in C++17); Nim's owned refs with their run-time
  count (into ARC, the reason `unverified`); Vale's constraint references (the move `unverified` as a
  quotation), then Vale itself (archived, § 2); Cyclone (*"no longer supported"*, § 2).
- **Refused before it shipped**: Zig's pinned structs (§ 2).
- **Softened**: the leak check, an error in Vault, a warning in Cyclone (§ 2, and read again today on
  the paper's pages 3 and 4).

## 4. Each route, and the precedent it rests on

| route | rests on | what happened to it |
|---|---|---|
| **A** | Cyclone 2004 (copy consumes, lend block, inferred at calls); SPARK (§ 2); Swift 5.9 `~Copyable`; Austral; Hylo; Nim `=copy` `{.error.}`; Ada `limited`; C++11 move-only; and this tree's panel 215 | standing in Ada, SPARK, Swift, Austral, Hylo and Nim, and in Cyclone until its project ended; withdrawn in the one form read with no refusal of the old name (`auto_ptr`); between them they added a local lend, an explicit second owner, and, in Swift, 5.9 to 6.2 for containers and loops |
| **E-scope** | Rust's lexical lifetimes; Cyclone's `alias` block; Austral's `borrow`; SPARK's borrower. In all four the alias is a second-class kind | Rust replaced it (RFC 2094); with first-class copies, **none found** |
| **E-live** | Rust after RFC 2094, E0505; Hylo's binding lifetime (for modification). The alias is a reference or a binding form | standing; with first-class copies, **none found** |
| **K** | Vault's keys (a type rule, with signatures carrying the end); P1179's points-to sets; Clang's lifetime safety; GCC `-Wuse-after-free`; Clang's analyzer | shipped as warnings, Clang's own page calling its analysis bug finding; as a type rule, a research language whose authors name alias restrictions as the cost |
| **C** | Nim's owned refs; Vale's constraint references; .NET `SafeHandle` (§ 2) | neither language is found keeping it; both left the count out of release builds by design; none read counts a copy inside a C struct |
| **W** | Electric Fence, FFmalloc, MineSweeper (memory, unbounded); Go's handle numbers and Zig's debug allocator (§ 2). The exact shape, a set of addresses beside C's allocator: **none found** | debug tools, or 11.1% of memory where a figure was read |
| **D** | AddressSanitizer's and Memcheck's bounded quarantines, each with its misses in its own manual; POSIX and Zig on a second join | standing, in two debugging tools and in two interfaces that call the second join undefined |

## 5. The search

**Queries made** (WebSearch, 2026-12-21, as typed):

1. `Nim "owned ref" newruntime abandoned ARC why Araq "owned" replaced`
2. `clang "-Wlifetime-safety" OR "lifetime safety analysis" intra-procedural use-after-free alias "experimental" docs LLVM 2025 2026`
3. `Vala compact class "ref_function" "unref_function" CCode reference counted compact classes documentation`
4. `"Ownership You Can Count On" Dingle Bacon Gel "owning pointer" "run-time error" reference count non-owning pointers abstract`
5. `compiler rejects free OR release OR close "while" alias OR copy "still in scope" static check language without borrow checker "use after free" "aliases" refuse deallocation`
6. `"must-alias" intraprocedural use-after-free compiler warning local alias copy of pointer freed "does not track" limitations -Wuse-after-free alias`
7. `MineSweeper "use-after-free" quarantine "until" no dangling pointers sweep memory overhead ASPLOS 2022 abstract MarkUs`
8. `gcc.gnu.org pipermail gcc 2023-February "Missed warning (-Wuse-after-free)" Alejandro Colomar realloc "q" copy`
9. `language "copies" of a resource handle allowed but "cannot be closed" OR "cannot be freed" OR "cannot be released" "while" another reference "is live" compile error liveness not Rust`
10. `typestate alias "shares the state" OR "share the same key" compile-time use after free alias tracked local must-alias Vault keys "held-key set"`

**Pages fetched and read**, by language or system: Ada (RM 2012 §7.5 and A.18.2 at adaic.org; the 2005
Rationale §4.5); SPARK (User's Guide, the access page); Austral (the specification, both halves); Swift
(SE-0390, SE-0427, SE-0437, SE-0453, SE-0304, the book's reference-counting chapter as its source file);
Hylo (the tour's bindings page); Nim (the destructors page, the owned-refs post, the ARC introduction,
`threadtypes.nim`, one forum message); Cyclone (the paper); Clean (the report's chapter 9); C++
(cppreference on `unique_ptr`, `auto_ptr`, `thread`, `thread::join`; N4190; P1179 R1); Rust (E0505, RFC
2094, the NLL post of 2022, `JoinHandle`); Vault (the paper); Clang (the lifetime safety page, its RFC,
the analyzer's checker list); GCC (the warning options, one mailing-list message); Go (the `copylock`
package page and source, `cmd/go`, `sync/cond.go`); Vale (three posts); Android (fdsan); AddressSanitizer
(its flags); Valgrind (Memcheck's manual); Electric Fence (its manual page); FFmalloc and MineSweeper
(their abstracts); POSIX (`pthread_join`); Zig (`Thread.zig`); Vala (the memory guide); CPython
(`Py_NewRef`); gtk-rs (`Object`).

**Pages that could not be read, and so are not cited as evidence**: `ada-auth.org`'s RM pages (no answer
in 30 s, twice); `docs.swift.org`'s chapter (a stub); the sanitizers wiki's use-after-free page (no
quarantine text); `gcc.gnu.org/gcc-12/changes.html` (the fetch showed no entry for the warning); two
messages at `inbox.sourceware.org` (access denied); `repository.cam.ac.uk` (503); one Vala tutorial URL
(404); the body of the FFmalloc paper past its abstract.

**What was looked for and not found, each a question rather than a finding**:

- *A checker that leaves copies of the handle's own type legal and refuses the release while one is in
  scope or read later* (routes E-scope and E-live as 00-shared drafts them). Looked for with queries 5
  and 9, and in every language page above. Found only where the alias is a reference, a region-typed
  pointer or a borrow statement's variable.
- *A measured rate of correct programs refused* by any rule of § 3.1 or § 3.2. Looked for in the Cyclone
  paper, RFC 2094, the NLL post, the four Swift proposals and the Ada Rationale.
- *A run-time count of copies that reaches a copy held inside a C struct*, and one always on in
  production. Looked for in Nim's and Vale's posts and panel 177's `SafeHandle` lines.
- *An unbounded set of dead addresses kept beside an allocator the runtime does not own*, and its memory
  cost (route W's exact shape). Looked for with query 7 and in the five quarantine sources.
- *Why Nim left owned refs*, in its author's words: query 1.

**Not swept**, named so that their absence is not read as a result: Mercury's unique modes, ATS, Idris 2,
Linear Haskell, Pony and Verona, Mezzo, Alms, NIL and Hermes, Carbon, Mojo, Odin, Hare; D's containers of
a non-copyable struct; SE-0377's text; Ada's arrays and loops over a limited type; the paper *Ownership
You Can Count On*; CHERIvoke, MarkUs, Oscar, DangSan, Scudo, OpenBSD's malloc, Application Verifier;
MSVC's lifetime warnings; Java's, Python's and Erlang's thread handles.

## 6. Verdict, in the panel's shape (advisory: this seat holds no veto)

### verdict, per route

- **A: approve.** The one route with standing precedent for the whole claim of the sitting's title, with
  three things its precedents added and its draft lacks or leaves unsaid: a lend that is more than a
  parameter's, where the census asks for one; a second owner made only by a `retains` call; and the read
  of the old name refused at check, which the draft has and `auto_ptr` is not shown to have had.
- **E-scope: object.** Its one large precedent, Rust's lexical rule, was replaced by its authors, who
  wrote that the new rule accepts more programs. With first-class copies, none found.
- **E-live: object as drafted.** Rust and Hylo hold it for an alias that is a kind of its own. For a
  first-class copy, none found. Its draft clause *"a value a call it was handed to gave back"* reads as
  refusing what the precedents of § 3.5 allow.
- **K: approve as a step, object as the answer.** It has the widest shipped precedent, as warnings, and
  Clang's page says of its own *"designed for bug finding, not verification"*. Vault made it a type rule
  and named alias restrictions as the cost, which is route A reached from the other side.
- **C: object.** Built twice, found standing in neither, off in release builds by design in both.
- **W: approve, as the run-time half beside A.** No precedent has its exact shape; the bounded ones
  document their misses as § 13 does today, and the unbounded ones name memory as the price.
- **D: object as the answer on its own, approve as the conservative text on the record.**

### section

design.md Part 6, the borrow-checker row (`docs/design.md:3822`), whose last correction says *"what
remains open here is the PRICE and not the possibility"*, and Part 8, wart 20 (`docs/design.md:4857`),
*"the affine handle is owed a priced count"*. Both reached by Read at the lines 00-shared names, **not by
grep**: this seat has no shell. §1.12 is cited from CLAUDE.md § Precedence and was not read in design.md
today.

### cost or delta

**Unrun by this seat**: no prototype, no census, no code lines, no spec count. Precedent's costs, each
from § 3: Cyclone, 1% to 21% of non-comment lines changed for the manual mechanisms on four ported
programs; Swift, from 5.9 to 6.2 for a generic argument and a fixed array, with the `for` loop over a
standard collection still not there in the pages read; Ada, one named incompatibility after 22 years;
MineSweeper, 11.1% of memory for a quarantine without a fixed bound.

### argument (117 words)

Refusing the copy has forty years of precedent: Ada, SPARK, Swift, Austral, Hylo and Nim hold it, Cyclone
held it until its project ended, and C++ withdrew `auto_ptr`, which moved on copy in the copy's spelling.
Refusing the end was found only where the alias is a second-class kind; Rust shipped the in-scope rule
first and replaced it. Following the copy ships in GCC and Clang as warnings, and was a type rule once,
in Vault, at the stated cost of restricting aliases. Counting copies at run time was built by Nim and
Vale and is found standing in neither. The A precedents added a local lend, an explicit second owner, and
years for containers and loops.

### prediction (falsifiable), and where it becomes checkable

At this sitting's census, M-promised-surface, by the builders' prototypes. **Unrun.**

1. **A.** The correct programs route A's prototype refuses fall in the shapes its precedents paid for: a
   handle bound to a second local name and both read before the end (Cyclone's `alias`), a handle held in
   a list, a map or a record and read in a `for` loop (Swift, Austral), and, if Q0 is answered *yes*, §
   11's copies of a `(thread T)`. **Falsifier**: the census names a refused correct program of another
   shape, or none of these three.
2. **E-scope against E-live.** E-scope's census is a strict superset of E-live's, and each file in the
   surplus is repaired by moving the end or deleting the copy, with no change of meaning (RFC 2094's
   *"artificial"* block). **Falsifier**: the two censuses name the same files.
3. **K.** K's prototype refuses the first two cases of 00-shared § 2's table and accepts a variant in
   which the copy first passes through a by-value call that hands it back, or through a record field,
   and is ended from there. P1179 needed a default for exactly that, *"a function returns values that are
   derived from its arguments"*. **Falsifier**: K refuses that variant from signatures alone.
4. **Q3.** Under any route at check that reads a `retains` result as a copy, the two goldens 00-shared
   names (`handle-reference-joins-the-life-it-finds`,
   `handle-two-references-at-two-consuming-positions`) are refused. **Falsifier**: they compile under
   that route's prototype.

### condition: what precedent would change this reading

1. **A turns to object** on a language that shipped a non-copyable kind for foreign handles, with the
   check on the old name, and withdrew it for the programs it refused. Found today: a withdrawal of the
   form with no such check shown (`auto_ptr`), a whole-language form left behind (Nim's owned refs), and
   a refusal before shipping (Zig); none of that kind.
2. **E-scope or E-live turns to approve** on a shipped checker that keeps copies of the handle's own type
   first-class, refuses the release while one is in scope or read later, and is called a guarantee by its
   authors with no lifetime in the type.
3. **K turns to approve as the answer** on a must-alias rule inside one function that its authors call a
   guarantee and that shipped: Vault kept after 2001, or a successor.
4. **C turns to approve** on a run-time count of copies that is always on in production and reaches a
   copy inside a C struct.
5. **W turns to object** on a measured case of an unbounded set of dead addresses, or of handle numbers
   never reused, exhausting a real program; it loses its *no exact precedent* note on any runtime that
   keeps such a set beside an allocator it does not own.
6. **Q0** changes on a language that owns a non-copyable kind and chose to keep its join handle copyable
   with a join that ends it. None found: Swift's `Task` has no such join on the page read.

## 7. Files and sources

Repository files read: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-275/docs/panel/275-briefs/00-shared.md`,
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-275/docs/panel/275-briefs/historian.md`,
`/Users/joseph/Temp/heroes/heroes-lang/docs/panel/147-reports/historian.md`,
`/Users/joseph/Temp/heroes/heroes-lang/docs/panel/177-reports/historian.md`,
`/Users/joseph/Temp/heroes/heroes-lang/docs/panel/215-reports/historian.md`,
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-275/docs/design.md` (lines 3814 to 3829
and 4850 to 4889).

Sources: every URL stands inline beside the claim it supports.
