# Panel 276, historian

Advisory: this seat has no veto. Every page below was opened on 2026-12-22, the session's stated day.
This seat has no shell, so `date` was not run, no hour is written, and nothing here was run. The quotes are as the fetching tool returned them, often in fragments; they were not compared
with the pages' bytes. A paraphrase is said to be one.

## verdict

**approve** a taking form on a place (T), for lists and for maps. **Object** to N, to W for a handle, and
to X as the only form.

| Route | Lists | Maps |
|---|---|---|
| **T** take on a place | **approve**, order kept, an index out of bounds aborts | **approve**, a `V?` with `missing_key`, order of the rest kept |
| **N** nothing | object: of the ten languages with moving or linear elements opened, none leaves its lists without a form | object, same reason |
| **X** exchange | approve beside T, object as the only form | same |
| **W** a value without it | object for a handle; harmless for elements that copy, and then not condition (4) | same |
| **S** split | object as condition (4)'s form; a possible later addition | no precedent opened |
| **L** lent in place | approve as a separate question; it removes nothing | same, and most needed here |
| **D** drain | already writable (move the list out, write `[]`); no new form needed | defer; if adopted, an early exit must not lose the rest |
| **P** last, or fill the gap | the last alone: approve as an addition; filling the gap: only under a name of its own | the last entry: approve as an addition |

## precedents

All `verified 2026-12-22` unless marked.

### A. Languages whose elements move or are linear

1. **Cadence** (resources cannot be copied or lost). <https://cadence-lang.org/docs/language/resources>
   - A read never removes in silence: *"It's not obvious that an access like this would have to remove"*
     *"the key from the dictionary."* and *"Instead, make the removal explicit by using the `remove`
     function:"*, `let firstResource <- resources.remove(key: "r1")`.
   - The result cannot be ignored: *"the result of the `remove` functions must be used:"*, the ignored call
     being labelled *"Invalid: The statement ignores the result of the call to `remove`,"* *"which would
     result in a loss."* The page does not say whether that is a compile-time error.
   - It has X beside T: a swap statement, and a shift, `let oldRes <- resources["r2"] <- create R()`,
     with *"The old object still needs to be handled"*.
   - Missing key: *"Returns the value of type `V` as an optional if the dictionary contained the key;
     otherwise, returns `nil`."* Order: *"The ordering of the keys is undefined."*
     <https://cadence-lang.org/docs/language/values-and-types/dictionaries>
2. **Mojo 1.0.0**, 2026-08-11 (linear values, there "non-`Deinitable`").
   <https://mojolang.org/releases/v1.0.0/>
   - A drain that can stop early is refused to them: *"Consuming iteration always requires `Deinitable`,
     since it drops the elements it does not yield."*
   - Emptying goes through a closure per element: such a collection *"must be drained with the new
     `deinit_with()` method, which calls a closure on each element"*; `Dict` has `clear_with()`.
   - An overwrite hands back: *"Unlike `dict[key] = value`, `insert()` doesn't destroy a displaced entry"*.
   - The page contradicts itself on whether a linear `Dict` can be populated: one bullet says `insert` was
     added for that, another *"can be constructed and torn down but not populated"*. Not settled here.
   - `List.pop(i)`: *"Pops a value from the list at the given index."* The page gives no bounds note.
     <https://mojolang.org/nightly/docs/std/collections/list/List/>. `Dict.pop(key)` raises `DictKeyError`;
     `popitem` is *"in LIFO order."* <https://mojolang.org/nightly/docs/std/collections/dict/Dict/>
3. **Inko** (unique ownership, an insertion-ordered map): the closest map to ours that was opened.
   <https://raw.githubusercontent.com/inko-lang/inko/main/std/src/std/map.inko>
   - `fn pub mut remove(key: ref K) -> Result[V, MissingKey[K]]`; *"A `Map` preserves the order in which
     values are inserted, even when entries are removed."*
   - No tombstones, and the price is written down: the layout *"removes the need for using tombstones and
     extra indirection"* and *"makes removals more expensive compared to traditional maps (`O(n)` in the
     worst case"*; *"We have to iterate over _all_ the slots because any slot can point to an"* *"entry
     after the one that was removed."*
   - Lists: `remove_at(index: Int) -> Result[T, OutOfBounds]`, `pop -> Option[T]`, and an exchange,
     `swap(index: Int, with: T) -> T`, *"returning the old value."*
     <https://raw.githubusercontent.com/inko-lang/inko/main/std/src/std/array.inko>
   - An entry API came and went: 0.18.0 (2025-02-11) *"Add Map.entry"*, 0.19.0 (2025-11-13) *"Remove Entry
     from the public Map API"*. The reason was searched for and not found.
     <https://raw.githubusercontent.com/inko-lang/inko/main/CHANGELOG.md>
4. **Rust**.
   - `Vec::remove(index) -> T`: *"shifting all elements after it to the left"*, *"worst-case performance of
     O(n)"*, *"Panics if `index` is out of bounds."*; `swap_remove`: *"The removed element is replaced by the
     last element of the vector."*, *"does not preserve ordering of the remaining elements, but is O(1)"*;
     `pop -> Option<T>`. <https://doc.rust-lang.org/std/vec/struct.Vec.html>
   - **The out-of-bounds answer went back and forth.** February 2014: `swap_remove` moved from `T` to
     `Option<T>` (<https://github.com/rust-lang/rust/pull/12481>). 0.12.0: `remove(&mut self, index: uint) ->
     Option<T>`, *"Returns `None` if `i` is out of bounds."*
     (<https://doc.rust-lang.org/0.12.0/collections/vec/struct.Vec.html>). 1.0.0: `-> T`, *"Panics if `index`
     is out of bounds."* (<https://doc.rust-lang.org/1.0.0/std/vec/struct.Vec.html>). In 2026 a second form,
     `try_remove -> Option<T>`: its comment period to merge *"complete"* on 2026-07-24
     (<https://github.com/rust-lang/rust/issues/146954>), and the main branch marks it
     `stable(feature = "vec_try_remove", since = "1.101.0")`
     (<https://raw.githubusercontent.com/rust-lang/rust/master/library/alloc/src/vec/mod.rs>); the release
     was not opened, and the documentation page still says nightly-only. The reason for the turn back to a
     panic was searched for twice and not found.
   - The same file marks `remove` with `rustc_confusables("delete", "take")`: words the compiler expects
     people to write for it.
   - `HashMap::remove -> Option<V>`, *"returning the value at the key if the key was previously in the
     map"*; `get_mut`, `entry`, `retain`, `drain`: *"If the returned iterator is dropped before being fully
     consumed, it drops the remaining key-value pairs."*
     <https://doc.rust-lang.org/std/collections/struct.HashMap.html>
   - `mem::replace`: *"Moves `src` into the referenced `dest`, returning the previous `dest` value."*
     <https://doc.rust-lang.org/std/mem/fn.replace.html>. `mem::take` leaves the default value.
     <https://doc.rust-lang.org/std/mem/fn.take.html>
   - **A list of threads, the Rust Book.** At 1.40.0 each worker's thread sat in an `Option`, taken out with
     `take`, leaving `None`
     (<https://doc.rust-lang.org/1.40.0/book/ch20-03-graceful-shutdown-and-cleanup.html>). Today's chapter
     calls that *"a workaround"*, advises *"alternative approaches to make your code cleaner and less
     error-prone"*, and says *"a better alternative exists: the `Vec::drain` method."*
     (<https://doc.rust-lang.org/book/ch21-03-graceful-shutdown-and-cleanup.html>). Against that reading: the
     chapter's last listing still declares `thread: Option<thread::JoinHandle<()>>`
     (<https://raw.githubusercontent.com/rust-lang/book/main/listings/ch21-web-server/no-listing-07-final-code/src/lib.rs>).
   - `xs.len() - 1` inside the call: RFC 2025 made `vec.push(vec.len())` legal, its refusal being *"a common
     limitation that beginners stumble over and find confusing."*
     <https://raw.githubusercontent.com/rust-lang/rfcs/master/text/2025-nested-method-calls.md>
5. **Swift**.
   - `Array` holds no noncopyable element: *"Unfortunately, the classic `Array` does not support noncopyable
     values."* SE-0527, *Implemented (Swift 6.4)*, adds `UniqueArray`, with `remove(at:) -> Element`, *"All
     the elements following the specified position are moved to close the gap."*, `removeLast` and
     `popLast() -> Element?`.
     <https://raw.githubusercontent.com/swiftlang/swift-evolution/main/proposals/0527-rigidarray-uniquearray.md>
   - Its removal may be ignored: `@discardableResult mutating func remove(at index: Int) -> Element`.
     <https://developer.apple.com/documentation/swift/uniquearray/remove(at:).md>
   - Why an index read cannot consume, SE-0437: *"Consuming an item of an array at a particular index would
     require either removing the item from the array"* (the sentence goes on). The same proposal adds
     `exchange(_:with:)` and `Optional.take()`.
     <https://raw.githubusercontent.com/swiftlang/swift-evolution/main/proposals/0437-noncopyable-stdlib-primitives.md>
   - A mutating operation that consumes its place *"must replace it with a new value before completing."*
     <https://raw.githubusercontent.com/swiftlang/swift-evolution/main/proposals/0390-noncopyable-structs-and-enums.md>
   - The package has a second `remove(at index: inout Int)`: *"On return, `index` is updated to address the
     position following the"* *"removed element."*
     <https://raw.githubusercontent.com/apple/swift-collections/main/Sources/BasicContainers/UniqueArray/UniqueArray+Removals.swift>
   - The noncopyable dictionary is *"kept unstable for now"*
     (<https://raw.githubusercontent.com/apple/swift-collections/main/README.md>); it has
     `removeValue(forKey:) -> Value?`
     (<https://raw.githubusercontent.com/apple/swift-collections/main/Sources/BasicContainers/UniqueDictionary/UniqueDictionary+Removals.swift>)
     and an entry lent to a closure as `inout Value?`
     (<https://raw.githubusercontent.com/apple/swift-collections/main/Sources/BasicContainers/UniqueDictionary/UniqueDictionary+Insertions.swift>).
6. **Move** (values without the `drop` ability cannot be discarded).
   <https://move-language.github.io/move/vector.html>: `remove`, *"This is O(n) and preserves ordering of
   elements in the vector"*, and `swap_remove`, *"This is O(1), but does not preserve ordering"*, both
   aborting *"If `i` is out of bounds"*; *"vectors containing elements that do not have `drop` cannot be
   implicitly discarded"*, and a generic body over any `T` must call `destroy_empty`. Sui's `Table.remove`
   aborts on a missing key.
   <https://raw.githubusercontent.com/MystenLabs/sui/main/crates/sui-framework/packages/sui-framework/sources/table.move>
7. **Austral** (linear types), one module holding T and X:
   `remove(buf, pos): T`, *"Remove the element from the given position in the buffer, and return it."*;
   `swapNth(buf, pos, element): T`; and a lend, `swapTransform`, *"Take the element at `pos`, transform it
   through `fn`, and store the result in place."* No note on bounds.
   <https://raw.githubusercontent.com/austral/austral/master/standard/src/Buffer.aui>
8. **Hylo**: `remove(at index: Int) inout -> Element`, *"Requires: `index` is in the range `0 ..< count()`."*,
   O(n); `pop_last`.
   <https://raw.githubusercontent.com/hylo-lang/hylo/main/StandardLibrary/Sources/Array.hylo>
9. **Pony**: `delete(i): A^ ?`, *"compacting the array"*; `update` hands back the old element; `chop` splits an
   isolated array in two (route S). <https://stdlib.ponylang.io/builtin-Array/>. Map `remove: (K^, V^) ?`,
   *"Raises an error if there was no value for the given key."*
   <https://stdlib.ponylang.io/collections-HashMap/>
10. **Cyclone** (this project's own ancestry), X alone: *"Careful use of the swap operator allows us to store
    unique pointers in objects that are not themselves uniquely pointed to."*, *"we will often swap in
    `NULL`"*. What is forgotten is silent, behind a collector: *"if you fail to free a unique pointer, it
    will eventually be garbage collected."*
    <https://cyclone.thelanguage.org/wiki/Pointers%20with%20Restricted%20Aliasing>

### B. Regrets and later changes

- **One name, two orders.** Rust's `indexmap`: 1.2.0 (2019-09-08) deprecated plain `.remove()`, 1.3.0 took
  the message back, 2.2.0 (2024-01-28) deprecated it again for the `shift_` and `swap_` names, *"which are
  more explicit about their effect on the index and order of remaining items."*
  <https://raw.githubusercontent.com/indexmap-rs/indexmap/main/RELEASES.md>. Zig names both:
  `orderedRemove`, O(N), and `swapRemove`, O(1), on its lists
  (<https://codeberg.org/ziglang/zig/raw/branch/master/lib/std/array_list.zig>) and its insertion-ordered map
  (<https://codeberg.org/ziglang/zig/raw/branch/master/lib/std/array_hash_map.zig>).
- **A quiet out-of-bounds.** Nim 1.6.0: `system.delete` *"had surprising behavior when the index passed to it
  was out of"* *"bounds (it would delete the last entry then)."*
  <https://raw.githubusercontent.com/nim-lang/Nim/devel/changelogs/changelog_1_6_0.md>. Today's source raises an
  `IndexDefect`. <https://raw.githubusercontent.com/nim-lang/Nim/devel/lib/system.nim>
- **Out of bounds as an `Option`, argued down.** Linux's Rust `Vec::remove`, 2025-05-01, Danilo Krummrich: a
  bad index *"is never correct behavior for the caller of the API"*; the author of the patch answered that *"a
  dedicated error type is probably reasonable here."*
  <https://lkml.iu.edu/hypermail/linux/kernel/2505.0/00410.html>
- **Removal written as an assignment.** Go 1 dropped `m[k] = value, false`, *"odd and a point of
  contention"*, for `delete(m, k)`: *"There is no return value. Deleting a non-existent entry is a no-op."*
  <https://go.dev/doc/go1>
- **Removal that hands nothing back, joined later by one that does.** Go 1.15 added `sync.Map.LoadAndDelete`,
  which *"deletes a key and returns the previous value if present"* (<https://go.dev/doc/go1.15>). C#'s
  `Dictionary.Remove(key)` answers a `bool`; `Remove(key, out value)` is listed from .NET Core 2.0 and for no
  .NET Framework.
  <https://learn.microsoft.com/en-us/dotnet/api/system.collections.generic.dictionary-2.remove?view=net-9.0>
- **What a removed element leaves behind.** Go 1.22 made `slices.Delete` zero the freed tail: before, *"This
  resulted in a memory leak"*. <https://go.dev/blog/generic-slice-functions>
- **Tombstones.** Zig 17851, open, *"removals cause HashMaps to become slow"*; Andrew Kelley, 2024-08-08: *"My
  currently favored solution to this problem is to delete the non-array hash map implementation from the
  standard library."* <https://github.com/ziglang/zig/issues/17851>. Crystal's hash, 2024: a delete followed by
  an insert ran up to 166.40 times slower at capacity 1024, by a poster's benchmark, and after the repair
  *"deletion used to be O(1) even in case of hash collisions, but now it is O(n)."*
  <https://forum.crystal-lang.org/t/hash-delete-followed-by-insert-performance-issues/6784>. Go 20135, open:
  *"maps do not shrink after elements removal"*. <https://github.com/golang/go/issues/20135>
- **In-place use missing.** Swift, before SE-0154: mutating a dictionary's value through its optional made
  *"an unnecessary copy of the array's contents"* and *"a serious performance penalty"*.
  <https://raw.githubusercontent.com/swiftlang/swift-evolution/main/proposals/0154-dictionary-key-and-value-collections.md>

### C. Loops and order

- **The skipped element.** CodeQL for JavaScript, *"Loop iteration skipped due to shifting"*, severity warning,
  precision high; it advises a `break` after the removal, or stepping the counter back.
  <https://codeql.github.com/codeql-query-help/javascript/js-loop-iteration-skipped-due-to-shifting>. IntelliJ:
  *"Reports `list.remove(index)` calls inside an ascending counted loop."*, its example being
  `for (int i = 0; i < list.size(); i++)`.
  <https://jetbrains.com/help/inspectopedia/SuspiciousListRemoveInLoop.html>. Sonar's S5413 was not read: its
  page redirects to a catalogue.
- **Removal under an iterator.** Java throws, but only *"on a best-effort basis"*
  (<https://docs.oracle.com/en/java/javase/21/docs/api/java.base/java/util/ArrayList.html>); Python *"may raise a
  RuntimeError or fail to iterate over all entries"* (<https://docs.python.org/3/library/stdtypes.html>); Go defines
  it for maps: an entry *"not yet been reached"* and removed is not produced (<https://go.dev/ref/spec>).
- **Order.** Python: *"Keys added after deletion are inserted at the end."*, and `popitem()`, last in first out,
  *"is useful to destructively iterate over a dictionary"* (same page).
- **The pure tradition, route W.** q's drop *"returns `y` without the entries for `x`"*
  (<https://code.kx.com/q/ref/drop/>). Erlang has both: `maps:remove` gives the map alone; `maps:take` gives *"a
  tuple with the removed value"* *"and the new map"*. <https://www.erlang.org/doc/apps/stdlib/maps.html>
- **Many at once.** Go: *"if many items must be deleted, it is better to make a single call deleting them all
  together"*. <https://pkg.go.dev/slices>

## argument

Nine of the ten languages with moving elements opened give lists a by-index removal that closes the gap and
hands the element back; the tenth, Cyclone, exchanges. Order-breaking removal carries its own name, and
`indexmap` paid twice for hiding it. A bad index mostly aborts; a missing key is mostly a value or an error.
Cadence refuses an ignored removal; Move and Mojo refuse to drop a list of undroppable values. Swift's silence
rests on a destructor Heroes' handles lack. For an insertion-ordered map, Inko removes without tombstones, at
O(n), and says so. Exchange lives beside removal: the Rust Book now calls the placeholder a workaround. An
entry used in place is a different need.

## The seven questions

1. **Route.** T for both. W loses because the element goes nowhere, the loss Cadence refuses. X loses alone
   because it needs a value to leave behind. S and D take many where one is asked. N has no precedent among
   the ten.
2. **Nobody takes it.** Refused, for a value holding a live handle: Cadence's rule. That Swift can stay silent
   because its destructor ends the value is an inference, and that no such destructor exists here is the
   brief's *a live handle dropped without its ending call*, read, not tested.
3. **Bounds and loops.** Index out of bounds: abort, as `xs[i]` does here. Missing key, or a key taken twice:
   `missing_key`. `xs.len() - 1` in the call: accept (RFC 2025). An early return between a take and its
   put-back: Swift makes the function restore the place first. The index loop: § What I found in the briefs.
4. **Places, generics, threads.** Move judges a generic body by the element's ability to be dropped; Mojo
   gives each method its own condition. For threads, the Rust Book's chapter is the case. Whether the form can
   be written in Heroes is not a historian's question.
5. **Order.** The rest keeps its order, list and map. A key taken and inserted again goes last (Python).
   Spec § 10's *in the order they were first inserted* would need that sentence.
6. **Cost.** One take: O(n) for a list, and for an ordered map without tombstones as Inko builds it. All `n`
   one by one from the front is quadratic; from the back, or by a drain, linear. Arithmetic, not a measurement.
7. **All element types.** No language opened keeps its removal for the types it forbids to copy.

## My conditions

1. One form for every element type, order kept; a take that fills the gap, if ever, under a name of its own.
2. A taken value that holds a live handle cannot be ignored, and the refusal names the ending call.
3. Out of bounds aborts; a missing key is a `V?` with `missing_key`.
4. The map leaves no tombstone that is never compacted, and the spec says what one take costs.
5. The synthesis says that T does not answer the entries that are read and written back (8 of the critic's
   34), and queues L as its own question.
6. The name is weighed against `remove`, the word of Rust, Swift, Hylo, Austral, Cadence, Move, Inko's map and
   Java. `take` means *leave a default* in Rust's `mem::take` and *the first n* in Rebel. The dotted spelling
   of `m.send(@v)` would leave either name free.

## condition

What would change this reading: a language with moving elements that shipped a by-index take handing the
element back and withdrew it; one that ran for years on exchange alone with its users content; a
measured insertion-ordered map with O(1) removal, no tombstones and no slowdown under churn; or a measurement
that a refused, ignored take costs more wrong programs than a told one.

## Falsifiable predictions, both unrun

1. **Map cost.** If T lands on maps with order kept and no tombstones, taking every entry in `keys(m)` order at
   80,000 entries costs at least three times the `user` time it costs at 40,000. Score: a program built at
   `-O2` for each size, under `/usr/bin/time -p`, best of five, the first discarded. A ratio under 3
   falsifies it.
2. **The skipping loop.** Over `[1, 1, 2]`, removing each `1`: `for i in range(from: 0, to: xs.len())` reading
   `xs[i]` and taking at `i` ends by an abort, exit 134; the same with `while i < xs.len()` and
   `i @ i + 1` ends at exit 0 with `[1, 2]`. Score: `heroes build` of both, then the binaries.

## What I found in the briefs

- **`00-shared.md`, question 3, looks false as written**: that an index loop over `range(...)` with a take at `i`
  *skips the next element in silence*. Spec § 11 has `range` return a `[i64]`, so its end is fixed before the
  loop, and § 10 has an out-of-bounds index abort. The element is skipped, but a loop that reads `xs[i]` on
  every turn then runs past the shortened list and aborts, unless it leaves early or the only take was on its
  last turn. The silent one is `while i < xs.len()`, the shape of IntelliJ's example, whose bound is read again
  each turn. An inference from the spec, unrun; prediction 2 scores it. A diagnostic aimed only at `for` over
  `range` would miss the silent one.
- **`00-shared.md` quotes half of panel 006's row.** Line 18 also gives the compiler-engineer's flip condition:
  *"self-hosting turns out to need map deletion (runtime >~400 lines)"*. The row describes a *"dense entries
  array"*; `runtime/parts/map.c` lines 65 to 71 hold a region of bucket indexes, resting on *"A bucket never moves
  inside one table"*. A removal ends that premise, or leaves holes.
- **`historian.md` lists Go under value semantics or insertion-ordered maps.** Go's map is not
  insertion-ordered: *"The iteration order over maps is not specified"* (<https://go.dev/ref/spec>).
- The critic's names from memory are right: `indexmap`'s swap and shift removals and Zig's `orderedRemove` exist.
- A question for the engineers: panel 026's R6 says a loop iterates a copy-on-write snapshot. What does a take
  inside `for` over the same list of handles do to that snapshot, when a handle may not be copied?

## search

Web search and page fetches only, plus four files of the lane: `runtime/parts/map.c`, panels 006 and 026, and
spec lines 175 to 409.

- **Swept**: the standard library page or source of Rust, Swift and swift-collections, Mojo, Hylo, Austral, Move
  and Sui, Cadence, Inko, Pony, Zig, Nim, Go, Python, Java, C#, JavaScript (MDN), Erlang, q, Cyclone's wiki and
  Weide and Pike's *Why Swapping?*; Rust RFCs 235, 509, 574 and 2025; Swift proposals 0154, 0390, 0427, 0437
  and 0527; clippy, CodeQL and IntelliJ. Long pages were read in part.
- **Search queries**, by subject: SE-0527 and noncopyable removal (twice); Rust `Vec::remove` returning `Option`
  or panicking, 2014 (twice), and `try_remove`; Mojo linear collections; Austral `Buffer`; Cyclone's swap; Baker's
  linear objects; Harms and Weide's swapping; Sonar S5413; Zig tombstones; C# `Remove` with `out`; Inko's `Entry`
  and its indexing change.
- **Not read**: Sonar S5413 (redirect), C++ P1209 (404), Hylo's `Dictionary` (404), Inko's 0.19.0 announcement
  (404), Apple's page for `Dictionary.removeValue` (title only; the Swift source was read instead), ECMA-262's
  Map section (page too long), Harms and Weide's 1991 paper and Baker's papers (not opened), Rust 1.101's release
  notes, Austral's map.
- **Not found**: why Rust went from `Option` back to a panic; why Inko withdrew `Entry`; a language with moving
  elements that withdrew a taking form. The last rests on the pages above and on no wider search.
- *Heroes of code* was not used, as a route or otherwise.
