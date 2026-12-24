# Panel 278, the completeness critic, second pass: over the four seats' reports and the blind scores

Written 2026-12-24 from 18:11 (`date`). No verdict. Everything here ran on one Mac (arm64) at a load between 27 and 34 (`uptime`),
under `noexc`, small programs only. Two compilers, neither rebuilt here: **base**, `sources 3a9484ce711b0721`, and **route**, the
compiler-engineer's (b) for 3345, `sources 740b27ac15c8befe`. The programs stand in `.claude/worktrees/278-critic/r2/`, outside the
history, so what matters is printed. **Linux and Windows: nothing built or run**; "type-check" is `clang -target <t>
-ffreestanding -fsyntax-only`. The scores (`blind-scores.md`) were read after they were closed; `key.txt` was not opened.

## 1. Contradictions between seats, and which side a run supports

**C1. Does route (b) for 3345 close the swap the ffi seat objected to? No: it narrows it to pointees C may write.** The ffi seat's own two
examples have a `const` side, and the route refuses the first (run; `nftw`'s not run again). Take the `const` away and it is open:

```
extern "two.h"   # int (*f)(struct small *, struct big *): 4 bytes and 32, both in C's live frame
    function each(f: (function(left: ptr, right: ptr) -> i32)) -> i64
function step(left: ptr, right: ptr) -> i32
    big_set(p: left, v: small_n(right).to_i64().must() + 1)      # swapped
```

| program | base | route |
|---|---|---|
| the swap above, `ptr` | refused, `ffi_callback_type` | **builds, exit 0, prints 101 for 605**; `--sanitize`: stack-buffer-overflow, a write in C's frame |
| the defect's own shape, `(unsigned char *key, unsigned long, void *ctx)`: the state copied over the key | refused | **builds, exit 0, prints 7 for 107**: the key is overwritten |
| a callback's **result**: C asks for a `struct big *` to write, the program answers a small one | refused | **builds**, exit 134; `--sanitize`: global-buffer-overflow |
| the first two with handles, body swapped | `type_mismatch`, at `check` | the same, at `build` |
| the first with handles, **declaration** swapped | refused, `ffi_callback_type` | the same |

So (b) turns three programs that are compile errors today into memory corruption, two of them at exit 0. The compiler-engineer's report
does not name the swap. How wide: of the callback types in its own census (`canon.txt`, 76 distinct lines read), 25 hold a typed pointer C
may write, and in **17 of the 25** two or more such pointers of different pointees, `void *ctx` counted, become the one word `ptr`.

**And the route's message leads there.** On the swapped *declaration* over handles it prints one fix: *declare `f` as
`(function(left: ptr, right: ptr) -> i32)`*. The reader who had the handles is told to drop them.

**C2. What (b) buys.** Spec-warden: *"no program the handle does not bind"*. Compiler-engineer: under (0), 22 of 77 callback types need a header of
the program's own, under (b) 15. Both hold: (b) saves **7 headers of 77** and enables no binding. Its strongest argument is
elsewhere: all 8 readers of X wrote `block: ptr` unprompted. The 8 readers of Y, shown the handle, wrote it 0 times.

**C3. "`hash-sigs` binds with no shim" is true here and false on Linux, with (b) or without it.** The compiler-engineer's run and the briefs' declare
`@lm: u32`; the ffi seat ran the same file on glibc: refused, `param_set_t` being `uint_fast32_t`, 64 bits there. So (b) does not remove the
defect's own shim. **The tree's signer has the same declaration**: `rebel/generators/package_index/signer/lms.hero`, lines 46, 47, 48 and 55
(read), so it would not build on Linux (an inference from the ffi seat's run). The compiler-engineer's prediction for 3344, *no `.hero` under `rebel/`
declares a C `long` at an `@` parameter*, passes over it, since the word there is not `long`.

**C4. 3344's repaired note does not reach 3344's own program.** Run on the route, `un(@n: u32)` against `uLongf *` still prints *"`uLongf` has no name in
this language yet"* and *"declare the parameter at its width and sign"*, word for word the base's. The ffi seat's amendment 3, ask the
type under the typedef, is unbuilt. Beside it, on a value parameter the new note says *"`u32` builds on every platform"* and the fix under it says
*declare it `u64`*.

**C5. 3347: "the narrowest platform's width, the widest for a result" is false for a type that differs by sign.** `wchar_t` is `i32` on macOS and Linux
x86-64, `u32` on Linux arm64, 16 bits unsigned on Windows. The widest width is 32, and `i32` does not hold the arm64 one, `u32` not the
macOS one; `i64` holds all four, `u16` fits all four as a parameter (type-check; `u16` in and `i64` out built and run here). The true rule asks
for values and not widths: *a parameter takes a type every platform's holds, a result or a constant one that holds every platform's*. It
costs +77 vendored where the width form costs +78.

**C6. The narrow parameter and a mask of ones.** `mask_all(unsigned long)` asking `mask == ~0UL`, bound `mask: u32` and given 4294967295, answers 0 here at
exit 0, and 1 on Windows by the widths (unrun). Taken from the header's own constant it aborts, `does_not_fit`. So *"nothing is truncated"* holds,
and *one meaning on every platform* does not: such a value, like a size past 4 GiB, wants the header of the program's own.

**C7. 3346.** The compiler-engineer refuses *never at `heroes check`*, the ffi seat and the spec-warden wrote it. P13 decides by its own registered rule: 8 of 8
listed `heroes check`, so the words come out. **But the leaning drops something else**: the sentence *`heroes build f.hero` writes its binary, and `heroes run f.hero`
builds and runs it* (pair 1). P11, 8 against 0, rests on that pair and not on § 13's. Without it half of 3346 stays open.

**C8. "`heroes test` does not check a counted array nobody calls"** (compiler-engineer, premise 4) is true and nearly harmless: an `extern` is reachable only
inside its module, and as soon as any function there calls it `heroes test` refuses, with no test written (run). What escapes is a dead binding.

**C9. A message that refuses nothing.** Compiler-engineer: no place for it (design.md line 2834, *no warning level*). Ffi seat: the build already *tells* a
`#warning` (`.claude/rules/c-boundary.md`, line 123). Both are there. What is told today is the header's own words, never the compiler's: a question for
the sitting, not a fact either seat can rest on.

**C10. How to stop `tag uint8_t` colliding.** Compiler-engineer: the key is the package and the tag. Ffi seat: exempt a tag that names a number. The first
repairs two packages. Neither repairs a callback that hands **two** byte buffers, which one group must call by one handle today:

| two buffers, 4 and 16 bytes, both `unsigned char *` (base) | |
|---|---|
| one handle `tag uint8_t` for both, body swapped | builds, exit 0, 9000: 16 bytes written into 4 |
| two handles, both `tag uint8_t` | `duplicate_tag` |
| two handles over two `typedef uint8_t` of one's own header, body swapped | **`type_mismatch`** |
| the same, declaration swapped | builds, exit 0, 9000: clang sees one type |

So what is worth teaching is **a typedef for each role**, which needs neither rule relaxed. The last row also shows that the one-tag rule compares
words and not C types: a typedef walks past it today, whatever its message says.

## 2. Asserted, and not measured

1. **3434 is not built at all**: no line, by its seat's own words. `.claude/skills/panel/SKILL.md` step 3c wants the adopted route built and run first.
2. **3345's route (0'), the message that names the handle, is not built either.** What is built offers `ptr` first and the handle second. Taking the
   message alone still needs `split`, which reads the header's type: its price without the thunk is unasked.
3. **Every Windows row.** The spec-warden says its C `long` sentence should not land before a Windows build has run it. The ffi seat's kit waits on the box.
4. **The route's patch**: `layout` is red (`callback_variant.hero`, 329 lines); `fixedbugs`, `emission`, `fmt`, the fixpoint and its compile time unrun.
5. **The words that would land were not read by the readers.** Y's pairs 5 and 6 teach the handle and say `ptr` is `void *` alone: under (b) both are
   false. The spec-warden's corrected pair 5 and any *every platform's* sentence are unread too.
6. **Real prices.** Vendored `maximum`, measured here from 11,454: 3346's sentence with *of the modules compiled* +17; 3347 +77; 3434 (*in one
   package two handles may not name one tag but `void`, nor two records with fields*) +9; 3345 for the handle +27, for (b) +34. The real count is owed.

## 3. What nobody listed

**N1. The array C only reads.** 14 of 16 wrote `source: [u8] counted_by n lent`; panel 274 counted 12 of 12 and did not write that it is refused. Run: `lent_shape` and
`ffi_type`; without `lent`, `ffi_type`; with `@` and a cell holding a copy it builds. A **record** lent the same way, `p: Pt lent`, is C's pointer to `const`
and builds. Twenty-four searches of the issues, open and closed, found none on it, a statement about my words. It is three things:
- *The message*, a defect of its own, no sitting needed: `ffi_type` lists what a C header can declare and leaves out the `@` array, and neither message
  writes the repair. CLAUDE.md § 8 asks it.
- *The text*, this sitting's: the paragraph is the one being edited, and all 8 of Y fail on it, so without it the new sentences lead to a module that
  does not build. *Where C writes several, or only reads them, `@md: ...`* is true today and costs +5 vendored.
- *The form*, `[T] counted_by n lent` as a pointer to `const`: a new form, a feature for a later sitting. Today every read costs a copy of the caller's bytes.

**N2. `contract_differs` is 3434 again.** `strlen(s: cstr lent)` in one package and `strlen(s: cstr)` in another: each builds alone, the program with both is refused in a
file nobody may edit (run; the compiler-engineer found it and left it a question). By the reason 3434 is `blocking`, so is this. Run beside it and
fine: one C function at two widths, one constant at two widths, `div_t` with no `tag`, `FILE` as a handle in one and `ptr` in the other.

**N3. The other doors are open on the base.** `pool_at(0)` declared `-> ptr` and handed to a writer of 32 bytes: exit 0, the third element reads 9 for 5. A
`const unsigned char *` result declared `ptr` and cleared: exit 0, prints 1, the write gone in silence (SIGBUS at `-O0`, the compiler-engineer's run). With
handles, both are `type_mismatch`, the first by C1's kind, the second run. Refusing `const` in a callback and taking it in a result is one rule held at one
door of three. This is a defect to file, not a reason to open the callback.

**N4. A `va_list` in a callback** (a logger's shape) is `char *` on macOS arm64 and Windows, and no `char *` on either Linux (type-check). The route takes
`ptr` for it here, exit 0; on Linux arm64 it is a struct by value, so (b) would refuse it there (an inference): one more *builds here, refused there*.

**N5. A cheap run for the handle's text, no paid session.** P8 is false because the count moved into C, a Heroes callback having nowhere to keep one. (i) *The message* needs no
reader: the scorer's repair (b) is the handle, and with it all 8 answers of X that wrote `ptr` build and print 3. (ii) *The text* needs a task whose answer is the
callback's own result and that allows no C file: *say whether a block starts with `t`*, over the same `blocks.h`. Run here: with `record Block tag uint8_t`
and `memcmp` it builds and prints 1; with `ptr` it is refused, so a compiler scores it. Readers: the llm-ergonomist's seat with a copy of the
specification, three with pairs 5 and 6 and three with pair 5 alone, less blind than a session. Until then P8's own condition holds: **pair 6 comes out**.

**N6. Whose fault is 0 of 16?** From the scorer's table; the first four rows' refusals run again here, on small programs or on r01.

| refusal | answers | whose |
|---|---|---|
| the array C reads, no `@` | 14 | **ours**: § 13's grammar allows it, no sentence refuses it, no message repairs it |
| `block: ptr` | 8, all X | **ours**: by its letter § 13 allows it; 0 of 8 once the text says otherwise |
| `ctx: ptr lent` | r10 | **ours**: § 13 says a parameter keeps what it is handed unless `lent`; the message proposes `counted_by`, which a context has not. Defect 2347 gave a handle the fix that deletes the word, and `ptr` has none |
| `heroes doc`: a comment above a group | r01, r09 | **ours**: the message calls it *"the comment of `memcpy`"* |
| `heroes doc`: a parameter named `_` | r11 | a question: two `_` cannot be named once each |
| an arm with no `=>` | r02, r13 | the program's |

So 14 of 16 have no fault of their own that stops the build here (arithmetic on that table): 7 of X, 7 of Y. On Windows all 8 of X would be refused, by the type-check.

**The question the sitting did not ask**: not *may `ptr` stand here*, but *where the program names a pointee, does anything ever take the name away?* Asked so, 3345,
N3 and the route's own fix are one subject, and the handle is its answer at every door.

## 4. What each resolution must hold to be sound

| defect | what must hold | who measured what | what would still corrupt, or be refused though right |
|---|---|---|---|
| 3344 | five positions, *any type whose width the platform decides*; the note asks under the typedef and names a header of one's own; `destLen: ptr` never taught | ffi seat: positions run on macOS and Linux, `ptr` SIGSEGV at a wrong length. Compiler-engineer: the note, built. Critic: it misses `uLongf` | nothing corrupts, each is a refusal. `uncompress` direct has no one spelling; the signer on glibc (C3) |
| 3345 | the pointee keeps its name: the handle in the message and the text, a typedef for each role; `ptr` stays `void *` | ffi seat: six real callbacks by handle, macOS and Linux. Compiler-engineer: (b) built, `const` refused. Critic: C1 | under (b): C1's three programs. Under the handle: two buffers of one type swapped, unless a typedef each, and then the declaration alone |
| 3346 | pair 1 kept; *of the modules compiled*; no *never* | ffi seat: six commands over five programs. Blind run: P10, P11, P13. Critic: C8 | a wrong binding passes `heroes check` in silence, exit 0; a package's module nobody uses is checked by no command of the program |
| 3347 | values and not widths; `unsigned long` named; positions not listed one by one | spec-warden: 91 programs. Blind run: P1 to P6. Critic: C5, C6 | nothing corrupts. A mask of ones differs by platform at exit 0; a size past 4 GiB aborts |
| 3434 | the key is the package and the tag, records with fields too; the two tables keyed by the word move with it, or a right program is refused; the message says where the first stands | compiler-engineer: 14 shapes on the base, none on a repair. Critic: `tm` in two packages, `strlen` in two, one package shared by two others (`true true`, one declaration) | inside one author's program C10's last row, as today. `contract_differs` still refuses a right program |

## 5. What I did not verify

Linux and Windows, everywhere. The ffi seat's Linux runs and the compiler-engineer's `hss` run, read and not repeated. The census behind 22 and 15. Whether the coordinator
counts a seat's reader as paid. No real token was asked for. My folder is no copy of the tree: it holds programs alone, so no source of mine was compiled.
