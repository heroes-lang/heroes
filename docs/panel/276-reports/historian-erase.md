# Panel 276, second reading: historian, on route E

Advisory, no veto. No shell: no hour is written, nothing was run. Every page below was opened on 2026-12-23 unless it says *first report* (`historian.md`,
opened 2026-12-22), and is `verified` unless marked. Quotes are as the fetching tool returned them, often in fragments, not compared with the pages' bytes;
LCLint and Cogent were read as page images. **[PA]** marks a line that could become a `## Prior art` entry.

## verdict
**Approve E for an element that reaches a handle**, as a rule with old and good parents and **no parent that is a container**: I found nobody who erases one
element of a list or map under this precondition. Conditions, each from a precedent below:
1. an index or key whose sameness `check` cannot establish is refused, never accepted (Rust, Rue, Linear Dafny);
2. every way out counts as a use of the emptied place, `?` and `fail` included (Swift);
3. the sitting says that E guards the place and not the local the element went to, and does not call T refuted: T's parents hand the element back **and**
   refuse to lose it. T without that second half has the ancestry of question 2, not of Cadence.

## 1. The rule: a removal that hands nothing back, refused while something is still owned
Each of these is a *free*, a *close* or an *overwrite*; none erases one element of a list or map.
- **[PA] LCLint, 1996** (a static checker for C), footnote 5: *"To check that allocated objects are completely destroyed (e.g., all unshared objects inside a
  structure are deallocated before the structure is deallocated), LCLint checks that any parameter passed as an `out only void *` does not contain references to
  live, unshared objects."* <https://www.cs.virginia.edu/~evans/pubs/pldi96.pdf>. Splint, its heir, tests it on an **array** freed with its elements alive:
  `free (x->ips); /* 1. Only storage *(x->ips) (type oip) derived from released */`. <https://sources.debian.org/src/splint/3.1.2.dfsg1-1/test/compdestroy.c>
- **[PA] SPARK**: *"On each call to an instance of `Ada.Unchecked_Deallocation`, GNATprove checks that the underlying memory"* *"is not itself owning memory."*;
  its example marks the bad call `-- memory leak on deallocation`. <https://docs.adacore.com/spark2014-docs/html/ug/en/source/access.html>
- **[PA] Linear Dafny**, the nearest to E: a sequence of linear elements whose slots are emptied one by one, `lseq_take` handing the element back and leaving
  `lseq_has(s1)[i as nat := false]`, and which is freed only when all are empty, `lseq_free` having `requires forall i:nat | i < |s| :: i !in s`. No operation
  on it there shortens it. <https://raw.githubusercontent.com/vmware-labs/verified-betrfs/master/lib/Lang/LinearSequence.i.dfy>
- **[PA] Verus**, `PPtr::free`: *"Requires the memory to be uninitialized."*; `take` *"leaves it uninitialized"*. A second form, `into_inner`, frees and hands
  the value back. <https://raw.githubusercontent.com/verus-lang/verus/main/source/vstd/simple_pptr.rs>
- **[PA] Cogent**, an overwrite (`put`, § 3.3.3): unless the field's type may be discarded, the field *"must already be taken, to avoid accidentally destroying
  our only reference to a linear resource."* <https://arxiv.org/pdf/1601.05520>
- **ATS**: `arrayptr_free` is for an array *"that contains only non-linear elements"*; `arrayptr_freelin` *"first uninitializes"* it, then frees.
  <https://ats-lang.sourceforge.net/LIBRARY/prelude/SATS/DOCUGEN/HTML/arrayptr.html>
- **Move, at run time**: `destroy_none` *"Aborts if `t` holds a value"*, `extract` being what empties it
  (<https://raw.githubusercontent.com/MystenLabs/sui/main/crates/sui-framework/packages/move-stdlib/sources/option.move>); a table's `destroy_empty` *"Aborts with
  `ETableNotEmpty` if the table still contains values"* (`table.move`, address in the first report).

**(a) An emptied place must be filled before its owner is read**: common, no regret found.
- **[PA] Swift, SE-0366**: an `inout` consumed from *"must be reassigned by the callee before it returns"*; *"all exits from the function"* *"(whether by `return`
  or by `throw`) are considered to be uses of the parameter."* <https://raw.githubusercontent.com/swiftlang/swift-evolution/main/proposals/0366-move-function.md>
- **[PA] Hylo**: a callee may do anything with an `inout`'s value, *"including destroying them"*, *"as long as it puts a value back before returning"*.
  <https://docs.hylo-lang.org/language-tour/functions-and-methods>
- **SPARK** § 3.10, rule 10: at a return or raise, *"no paths marked as Moved"* rooted at the callee's inputs or outputs.
  <https://docs.adacore.com/spark2014-docs/html/lrm/declarations-and-types.html>
- **The other school allows no hole.** Rust, moving out of a borrow: *"It is fine only if you put something back"*, in one call, `mem::replace`
  (<https://doc.rust-lang.org/error_codes/E0507.html>). Pony, on consuming a field: *"Definitely not!"*
  (<https://www.ponylang.io/learn/tutorial/reference-capabilities/consume-and-destructive-read/>).

**(b) Emptied, then erased, as two steps.**
- **[PA] C++, the only wide use found, and its users complain.** `pop` returns nothing, so one moves from `top()` and then pops: *"idiomatic C++ requires three
  statements to accomplish what could be done with one"*, *"a source of widespread annoyance"*; about 220,000 files on GitHub do it for `std::stack`, by the
  author's estimate. The paper proposes `pop_value` **beside** `pop`; adoption not checked. <https://open-std.org/JTC1/SC22/WG21/docs/papers/2024/p3182r1.html>
- Rust's `Vec::remove` is a read and then a shift, sealed in one unsafe body that returns the element. <https://doc.rust-lang.org/nomicon/vec/vec-insert-remove.html>

**Against E.**
- **The two I found meeting the question chose to hand back.** Rask, issue 1688, 2026-10-30, closed as completed the next day: on a container of linear values
  *"`clear`, `truncate`, `remove` without returning, and overwriting by index are refused"*; a later comment allows `pop` and `remove` *"because they hand the element
  back"* (<https://github.com/rask-lang/rask/issues/1688>). *The Pain of Real Linear Types in Rust*: *"insert, remove, and retain would need replacement APIs that
  return all the values that might be replaced"* (<https://faultlore.com/blah/linear-rust/>). Neither discusses an erase after a move.
- **Emptiness by index is where others stopped.** **[PA]** Rust withdrew the move out of an array's element (RFC 533, 2014-12-19, for the sake of dynamic drop,
  <https://rust-lang.github.io/rfcs/0533-no-array-elem-moves.html>); of telling places apart in general containers, the Rustonomicon says *"it's pretty clearly hopeless"*
  (<https://doc.rust-lang.org/nomicon/borrow-splitting.html>). Rue empties an element at a **constant** index only, and then refuses every run-time index and every
  write into the array (<https://rue-lang.dev/spec/03-types/08-move-semantics/>). Linear Dafny and Verus carry it with a prover.
- **Two leak checkers leave containers out.** SPARK's *"formal containers do not comply with the ownership policy"* *"if element or key types are ownership types"*
  (<https://docs.adacore.com/spark2014-docs/html/ug/en/source/spark_libraries.html>); Java's Resource Leak Checker *"cannot verify code that stores a collection of
  resources in a generic collection"* (<https://checkerframework.org/manual/>, § 8.11).

## 2. What the missing rule cost
- **[PA] MFC**: *"when its elements are removed, only the `CObject` pointers are removed, not the objects they reference."*
  <https://learn.microsoft.com/en-us/cpp/mfc/reference/cobarray-class?view=msvc-170>
- **[PA] GLib**: without destroy functions *"you have to make sure that any dynamically allocated values are freed yourself."*
  <https://docs.gtk.org/glib/type_func.HashTable.remove.html>. Linux's `idr_destroy`: *"This will not free the objects pointed to from the IDR"*. <https://docs.kernel.org/core-api/idr.html>
- **Zig**, a tutorial: `remove` *"leaks both the name/key and the heap-allocated user"*; its cure is a hand-back, *"We need to use `fetchRemove` instead of `remove`"*.
  <https://openmymind.net/Zigs-HashMap-Part-2>
- **Go**: the wiki's `Cut` and `Delete` recipes *"have a potential memory leak problem"*. <https://go.dev/wiki/SliceTricks>
- **Handing back does not cure it alone.** CVE-2026-43451, Linux netfilter: an entry is removed, *"taking ownership of the entry"*, and an error path leaves *"without
  freeing the dequeued entry"*: a taken element lost at an exit, in C. <https://cve.circl.lu/vuln/cve-2026-43451> (read in part)

## 3. The word, and the key that is not there
| Word | Hands nothing back | Answers something |
|---|---|---|
| `erase` | C++98's `map::erase` of an iterator, `void` until LWG 130 | C++: the next iterator, or a count (<https://en.cppreference.com/w/cpp/container/map/erase>); Erlang's `erase(Key)`: the value (<https://www.erlang.org/doc/apps/erts/erlang.html>); Linux's `xa_erase`: *"The entry which used to be at this index."* (<https://docs.kernel.org/core-api/xarray.html>) |
| `delete` | Go, Ada | Pony: the element; JavaScript's `Map`: a bool (<https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/Map/delete>) |
| `del` | Python, Nim's tables (<https://nim-lang.org/docs/tables.html>) | none found |
| `remove` | Python's `set` | D (<https://dlang.org/spec/hash-map.html>), GLib, Zig: a bool; Rust, Swift, Inko: the element; Java's `List`: **either**, by overload (<https://docs.oracle.com/en/java/javase/21/docs/api/java.base/java/util/List.html>) |

**No language opened today uses `erase` for a removal that answers nothing.** Pairs, one form that hands back and one that does not: Zig, Qt (`takeAt`, `removeAt`,
<https://doc.qt.io/qt-6/qlist.html>), Erlang (`take`, `remove`, <https://www.erlang.org/doc/apps/stdlib/maps.html>); Go added the hand-back later (first report).

**A missing key.** Nothing happens: Go, Nim, Erlang's `maps:remove`. A bool or a count: D, Zig, GLib, JavaScript, C++. It fails: Python's `del` (`KeyError`), Sui's
table, Pony's map (first report). **Two words for the two answers**: Ada, `Exclude` silent and `Delete` *"otherwise, Constraint_Error is propagated"*
(<https://www.adaic.org/resources/add_content/standards/12rm/html/RM-A-18-4.html>); Python's sets, `discard` and `remove` (<https://docs.python.org/3/library/stdtypes.html>).
No regret found over either answer; `missing_key` agrees with Ada's `Delete`, Python's `del`, and `m[k]` here. **Said to be wrong, of the form or the word**: C++'s `void`,
*"not consistent"* (LWG 130); D's `delete aa[key]`, *"confusing and conflicts with the normal delete syntax"* (<https://dlang.org/deprecate.html>); Zig 0.8.0 renamed the
hand-back `fetchRemove` and gave `remove` a bool (<https://github.com/ziglang/zig/commit/fc9430f56798a53f9393a697f4ccd6bf9981b970>, the tool's paraphrase).

## argument
Refusing to discard what still owns something is thirty years old: LCLint, then SPARK, Linear Dafny, Verus, Cogent. Each asks the place to be emptied first, which is E. What is
new is asking it of one list element or map entry; there the neighbours hand back, and their linear locals carry the debt. Heroes' locals carry none (the critic's § 4), so T
copied alone copies Zig's and Linux's half. E keeps the check where Heroes has it. Its weak point is the sameness of an index, where Rust stepped back and provers took over: E
must refuse what it cannot name. Its price is two statements for one, which C++ users call an annoyance.

## condition
**To object**: a program `check` accepts in which E erases an entry other than the one emptied, a handle still in it; or a language that shipped erase-after-move on containers and
withdrew it. **To prefer T**: `check` comes to refuse a taken handle lost on some path out of its scope (the critic's § 4); then T has its parents' other half.

## Falsifiable prediction, unrun
Of the critic's 32 places that remove or drain, rewritten with E and their index or key kept in its original words, **the commonest refusal of a right program will be an index or
key written as an expression** (`xs.len() - 1`, a call), not a path that forgot to empty. Score: `check` each, sort the refusals by cause; another cause equal or ahead falsifies
it. The warning is Rust's `vec.push(vec.len())` (RFC 2025, first report). As `erase.md` reads, `erase(@xs, at: xs.len() - 1)` after `c = xs[xs.len() - 1]` is refused twice over, a
call having no name and `xs` being unreadable: an inference.

## search
- **Swept**: the pages above and, unused, cppreference's `map::extract`, clang-tidy's use-after-move, SE-0429, Hylo's specification, the kernel's debug-objects, Chromium's C++ memory
  page, Boost's pointer containers, Cogent's surface guide, Rust's E0508, Mojo's page on destruction, Bierhoff's 2006 typestates for Java's iterators. Long pages were read in part.
- **Queries, by subject**: Resource Leak Checker `@OwningCollection` (twice); Splint `compdestroy`; P3182 `pop_value`; ATS `ptr_free` with `a?`; Mojo field transfer; Zig `fetchRemove` 0.8.0; Hylo
  `inout` reinitialized; linear types in Rust; CERT, MISRA, Core Guidelines with a container's erase; `lseq_free`; Cogent `take` `put`; SPARK `Needs_Reclamation`; Pony consume field; Cyclone
  `ufree`; `IndexMove`; kernel leaks after `idr_remove`, after `list_del`; Zig leaks after `remove`; SGI's `void pop`; and E itself, *remove from collection requires element closed first ... hole*.
- **Not found**: E on a container; a CERT, MISRA or Core Guidelines rule that names a container's erase; what cppreference says of a container of raw pointers. Austral was not reopened.
- **Not read**: the sources of ATS's `arrayptr.sats` and `pointer.sats` (its documentation page was read), NVD's page for the CVE (empty), whether P3182 was adopted. *Heroes of code* was not used.
