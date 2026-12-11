# Panel 271, historian (advisory, no veto)

Written 2026-12-11 by the historian seat, which has no shell: no time of day is written below, since none was read
from a clock (CLAUDE.md § RUN IT, CL-084). **Every page cited below was read on 2026-12-11.** Marks: `verified` (I
read the page and it says it), `secondary` (a page about it, or a mirror of it, says it), `unverified`. The brief's
leads are the coordinator's vocabulary. Each one is confirmed, refuted or left unverified below, and precedents nobody
listed are marked **(unlisted)**. Quotations are the page's own words. Where a fetch tool returned a paraphrase, I quote
only the words it returned inside quotation marks. Each precedent line states what its page says. My reading is kept
apart, under **Reading** and **Taken, refused, held to**, so a line can become a `## Prior art` line without carrying
anything Heroes did.

## verdict (advisory, per question)

| question | verdict | in one line |
|---|---|---|
| 1, 2298 compile-time | **approve (M) with route (e); object to (S)** | every compiler I found that refuses or warns at a use after the call reads a declaration; none reads a callee's body |
| 2, 2298 leak | **approve, with a condition on cost** | naming where a resource was taken is old and is paid for at acquisition; Python leaves it off by default for its cost, Android disables it at startup, and Netty's default is a sampled level |
| 3, 2358 | **approve** the static-initializer route | cgo values integer and float constants by compiling a static initializer and reading the object, and it runs nothing |
| 4, 3006 | **approve** a sentence that states the size | GHC states the stack, its sizes and its overflow in its manual; sizing from the C caller's remaining room has no precedent I found |

## precedents

### Question 1: a callee ending its caller's value, declared or inferred

**Declared in the signature**

1. **Swift `consuming`, SE-0377, verified.**
   https://github.com/swiftlang/swift-evolution/blob/main/proposals/0377-parameter-ownership-modifiers.md. Status
   *"Implemented (Swift 5.9)"*; authors Michael Gottesman and Joe Groff. The proposal's own example is a file handle,
   `func close(file: consuming FileHandle)`; at the caller, `close(fd)` is followed by
   `let moreContents = try read(from: fd) // compiler error: use after consume`. The convention *"becomes part of the
   ABI for public API"*. It may be written in function types, `let f: (consuming Foo) -> Void = { a in a.foo() }`, and
   *"Function values can also be implicitly converted to function types that change the convention"*. Those
   conversions *"are not available for parameter types that are noncopyable, in which case the convention must match
   exactly"*.
2. **Swift `inout` on a noncopyable value, SE-0390, verified (unlisted).**
   https://github.com/swiftlang/swift-evolution/blob/main/proposals/0390-noncopyable-structs-and-enums.md, *"Implemented
   (Swift 5.9)"*: *"A mutating operation therefore may consume the current value of its operand,"* but *"it must
   replace it with a new value before completing."*
3. **Rust's by-value parameter, and `&mut`, verified.** The Book, ch. 4.1,
   https://doc.rust-lang.org/book/ch04-01-what-is-ownership.html: *"Passing a variable to a function will move or
   copy, just as assignment does."* Its listing comments `takes_ownership(s);` with *"s's value moves into the
   function..."* and *"... and so is no longer valid here"*. Error E0507, https://doc.rust-lang.org/error_codes/E0507.html:
   *"A borrowed value was moved out."*, *"Moving a member out of a mutably borrowed struct will also cause E0507
   error"*, *"It is fine only if you put something back."*
4. **Rust: the signature as the contract, and the reason it gives, verified.** The Book, ch. 10.3,
   https://doc.rust-lang.org/book/ch10-03-lifetime-syntax.html: *"The lifetime annotations become part of the contract
   of the function, much like the types in the signature."* and *"If, instead, the Rust compiler made more inferences
   about what we intended the relationships of the lifetimes to be, the compiler might only be able to point to a use
   of our code many steps away from the cause of the problem."* **Secondary**: Steve Klabnik, *Rust's Golden Rule*,
   2023-03-27, https://steveklabnik.com/writing/rusts-golden-rule: *"Rust does not infer function signatures."*, *"If
   it did, changing the body of the function would change its signature."*, *"Each function can be checked in
   isolation, and then assembled together."* **The lead *"kept to one function by design"* is confirmed only in those
   words.** The rustc dev guide, https://rustc-dev-guide.rust-lang.org/borrow-check.html, says *"The borrow checker
   operates on the MIR"* and names the `mir_borrowck` query, and it says nothing about one function at a time.
5. **Mojo's `var` and the `^` sigil, verified; the lead's `owned` is refuted as today's name.**
   https://mojolang.org/docs/manual/values/ownership (docs.modular.com redirects there). The convention that takes
   ownership is `var`: *"The function takes **ownership** of a value."* Also: *"transferring a value leaves the
   original variable uninitialized"*, and a later use is the compile error *"use of uninitialized value 'message'"*.
   The page never names `owned`. When `owned` became `var` is **unverified**; I did not read the changelog.
6. **Cyclone: a parameter attribute, with its default stated both ways, verified (unlisted).** The *Cyclone User's
   Manual, Version 0.7*, dated *February 3, 2004* (https://www.cs.cornell.edu/projects/cyclone/online-manual/), § 8.4.1
   (https://www.cs.cornell.edu/projects/cyclone/online-manual/main-screen008.html), says: *"by default, when a unique
   pointer is passed to a function, we assume that the function will free the pointer, store it in a data
   structure"*. The attribute `noconsume` *"indicates that a particular argument should be available to the caller
   after the call"*, and *"the flow analysis verifies that this is indeed the case."* The Cyclone wiki,
   https://cyclone.thelanguage.org/wiki/Pointers%20with%20Restricted%20Aliasing, states the opposite default: *"By
   default, when a unique pointer is passed to a function, we expect that the function will not free the pointer"*.
   For a function that breaks that expectation, *"its type must be augmented with the attribute consume"*. Its example
   declares `void foo(int *@aqual(UNIQUE) x) __attribute__((consume(1)))` and then has `foo(x);` followed by
   `*x;//<--- this dereference is not allowed`. **I could read no date or version on the wiki page**, so which
   default came later is unverified. The front page says *"Cyclone is no longer supported"*
   (https://cyclone.thelanguage.org/).
7. **Clang `-Wconsumed`: a mark on the parameter, checked against the body, verified.**
   https://clang.llvm.org/docs/AttributeReference.html, § Consumed Annotation Checking: *"the implementation for these
   annotations is currently in development and are subject to change."* `param_typestate`: *"This attribute specifies
   expectations about function parameters."*; *"Calls to an function with annotated parameters will issue a
   warning"*; and the attribute *"is also used to set the initial state of the parameter when analyzing the
   function's body."* `return_typestate` on a parameter: *"When applied to a function parameter it modifies the state
   of an argument after a call to the function returns."* and *"The function's body is checked to ensure that the
   parameter is in the expected state before returning."* The page gives no date for *in development*.
8. **Clang's handle attributes: a mark read by an analyzer, assumed rather than checked, verified.** Same page.
   `acquire_handle`: *"If this annotation is on a function or a function type it is assumed to return a new handle."*
   `release_handle`: *"If a function parameter is annotated with `release_handle(tag)` it is assumed to close the
   handle."* `use_handle`: *"it is assumed to not to change the state of the handle."* The examples use `zx_handle_t`
   and a `"Zircon"` tag. The checker that reads them, `fuchsia.HandleChecker`
   (https://clang.llvm.org/docs/analyzer/checkers.html): *"Handles identify resources. Similar to pointers they can be
   leaked, double freed, or use after freed. This check attempts to find such problems."* The malloc attributes have
   the same shape: *"Use `ownership_takes` to mark a function as a deallocating function."* and *"using taken memory
   is a use-after-free error."*
9. **Microsoft SAL, secondary.** I found no Microsoft page that defines `_Post_invalid_`: the reference
   https://learn.microsoft.com/en-us/cpp/code-quality/annotating-function-parameters-and-return-values does not list
   it. A ReactOS mirror of `ms_sal.h`, https://doxygen.reactos.org/de/d8c/ms__sal_8h_source.html, defines
   `_Post_invalid_` and `_Post_ptr_invalid_`, the second under the comment
   *"// e.g. void free( _Post_ptr_invalid_ void* pv );"*. What Microsoft's analyzer does with them is **unverified**.
10. **Austral: the type carries the mark, verified.** https://austral-lang.org/spec/spec.html: *"a value of a linear
    type must be used once and only once."* A value passed to a function *"is said to be _consumed_."* *"If a variable
    is never consumed, or is consumed more than once, the compiler signals an error."* **Vale**, a lead, was not read,
    and nothing is said of it here.

**Inferred from the callee's body**

11. **Facebook Infer: a specification deduced per procedure, verified.** Distefano, Fähndrich, Logozzo and O'Hearn,
    *Scaling static analyses at Facebook*, CACM 62(8), August 2019, read in the PDF at
    https://6826.csail.mit.edu/2020/papers/facebook-infer-cacm.pdf, pp. 66-67: *"Infer finds this bug by performing
    compositional reasoning"*; *"It deduces a precondition/postcondition specification approximating the behavior of
    X509_gmtime_adj, and then uses that specification when reasoning about its calls."*; the trace *"has 61 steps,
    and the source of null, the call to X509_gmtime_adj() goes five procedures deep"*; *"In 2017, we looked at bug
    fixes in several categories and found that for some (null dereferences, data races, and security issues) over 50%
    of the fixes were for bugs with traces that were interprocedural. The interprocedural bugs would be missed bugs if
    we only deployed procedure-local analyses."* It is deployed as a reviewer: *"In the default mode used most often
    it reports only regressions: new issues introduced by a diff."* (p. 66). Its Pulse checker,
    https://fbinfer.com/docs/checker-pulse: *"Pulse is an interprocedural memory safety analysis."* It reports
    `USE_AFTER_FREE` and `PULSE_RESOURCE_LEAK`, and *"When an error can occur only on some values of the parameters of
    the current function, Pulse does not report an issue."*
12. **The Clang static analyzer: inlining, verified.** https://clang.llvm.org/docs/analyzer/developer-docs/IPA.html.
    A call is not inlined *"If there is no definition available for the called function or method."*, nor *"If the
    StackFrame chain for a given ExplodedNode reaches a maximum cutoff depth."* The default: *"`-analyzer-config
    ipa=dynamic-bifurcate` is the default mode."*

**Route (e): computed from the body once, asked for in the declaration (unlisted)**

13. **GCC and Clang attribute suggestions, verified.** GCC, https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html,
    `-Wsuggest-attribute=`: *"Warn about functions that might be candidates for attributes `pure`, `const`,
    `noreturn`, `malloc` or `returns_nonnull`."* and *"The compiler only warns for functions visible in other
    compilation units"*. Clang, https://clang.llvm.org/docs/DiagnosticsReference.html, `-Wmissing-noreturn`:
    *"function / method _B_ could be declared with attribute 'noreturn'"*.
14. **The cost of a required signature mark, verified (unlisted).** Anders Hejlsberg on Java's checked exceptions,
    interviewed by Bill Venners and Bruce Eckel, published 2003-08-18,
    https://www.artima.com/articles/the-trouble-with-checked-exceptions: *"Adding a new exception to a throws clause in a
    new version breaks client code."* and *"In the large, checked exceptions become such an irritation that people
    completely circumvent the feature."*

**Reading.** Every compiler I found that flags a use after the call reads a **declaration**: items 1, 3, 5, 6 and 10
refuse it, and item 7 warns. The two tools that read callee bodies, items 11 and 12, are bug-finders that report; they
refuse no program. Infer's own paper prices the locality they give up: over half of the fixes in three bug classes had
interprocedural traces. (M)'s nearest ancestors are Cyclone's `noconsume`, which *"the flow analysis verifies"*, and
Clang's `return_typestate`, which is checked against the body. For (S) I found no ancestor among compilers, and Rust's
Book states panel 177's locality ground in its own words. Route (e) is the pattern GCC and Clang already use for
attributes, and it leaves the caller's verdict local.

Two departures should be made deliberately, if at all. First, Swift (2) and Rust (3) never let an `inout` or `&mut`
parameter end its caller's value; Heroes' `@` does, by § 13's sentence at lines 489-492, and a reader trained on
those languages will take *"mark the parameter `@` and the value does not survive the call"* as a rule about the
signature. That is my reading, unmeasured, and it is the llm-ergonomist's to measure. Second, Swift's `consuming`
enters function types (1), which (M) as drafted does not (question 1(g)). Java (14) warns that a required mark spreads
through wrappers. Under (M) it spreads only to a wrapper that ends the value on every path, and such a wrapper is
exactly where the mark is meant to stand.

**Taken, refused, held to.** Taken by the precedents: a declared mark that the body is checked against (Cyclone 0.7,
Clang `-Wconsumed`). Refused by them: a verdict at the caller computed from the callee's body (no compiler I found
does it; the Rust Book says why). **The precedent I would hold the sitting to: Swift SE-0377.** It is a `close` of a
file handle, declared at the parameter, carried into function types, and part of the public ABI.

### Question 2: naming the place a leaked resource was taken, and its cost

1. **LeakSanitizer and AddressSanitizer, verified.** https://github.com/google/sanitizers/wiki/SanitizerCommonFlags:
   `malloc_context_size`, default `30`, *"Max number of stack frames kept for each allocation/deallocation."*;
   `fast_unwind_on_malloc`, default `true`, *"If available, use the fast frame-pointer-based unwinder on
   malloc/free."* https://github.com/google/sanitizers/wiki/AddressSanitizerLeakSanitizer: *"LSan lies dormant until
   the very end of the process, at which point there is an extra leak detection phase."* Neither page states the cost
   per allocation.
2. **Valgrind, verified.** https://valgrind.org/docs/manual/manual-core.html, `--num-callers` *"[default: 12]"*,
   *"The maximum value for this is 500."*, *"Note that higher settings will make Valgrind run a bit more slowly and take
   a bit more memory"*.
3. **Python `tracemalloc` and `ResourceWarning`, verified.** https://docs.python.org/3/library/tracemalloc.html: *"By
   default, a trace of an allocated memory block only stores the most recent frame (1 frame)."* and *"Storing more
   frames increases the memory and CPU overhead of the `tracemalloc` module."*
   https://docs.python.org/3/library/devmode.html: without `tracemalloc` the warning reads *"script.py:10:
   ResourceWarning: unclosed file ..."* followed by *"ResourceWarning: Enable tracemalloc to get the object allocation
   traceback"*. With `-X tracemalloc=5` it adds *"Object allocated at (most recent call last):"*, down to
   `fp = open(sys.argv[1])`. The reason given: *"The Python Development Mode does not enable the `tracemalloc` module
   by default, because the overhead cost (to performance and memory) would be too large."*
4. **Android CloseGuard: a walk at open, or a call site handed in, verified (unlisted).** The reference page,
   https://developer.android.com/reference/android/util/CloseGuard: *"CloseGuard is a mechanism for flagging implicit
   finalizer cleanup of resources that should have been cleaned up by explicit close methods"*. The source,
   https://android.googlesource.com/platform/libcore/+/refs/heads/main/dalvik/src/main/java/dalvik/system/CloseGuard.java:
   - *"A call stack is captured during open(), and open/close events are reported to the Tracker, only if enabled is
     true."*;
   - *"True if collection of call-site information (the expensive operation here) and tracking via a Tracker (see
     below) are enabled."*;
   - *"Enabled by default so we can diagnose issues early in VM startup."*, *"Note, however, that Android disables
     this early in its startup,"* and *"but enables it with DropBoxing for system apps on debug builds."* No sentence
     of the file gives a reason for the disabling (read a third time, on 2026-12-11, for that alone);
   - when it is not enabled, *"it just directly logs a brief message."*;
   - `openWithCallSite`: *"Like {@link #open(String)}, but with explicit callsite string being passed in for better"*
     *"performance."*, and the code *"skip expensive"* *"stack trace creation when explicit callsite is passed in for
     better performance."*
5. **Netty's leak detector, verified (unlisted).**
   https://netty.io/4.1/api/io/netty/util/ResourceLeakDetector.Level.html. `SIMPLE`: *"Enables simplistic sampling
   resource leak detection which reports there is a leak or not, at the cost of small overhead"*, which is the
   default. `ADVANCED`: *"reports where the leaked object was accessed recently"* *"at the cost of high overhead."*
   `PARANOID`: *"at the cost of the highest possible overhead (for testing purposes only)."*
   https://netty.io/wiki/reference-counted-objects.html: *"Netty will by default sample about 1% of buffer
   allocations"*. Its report has a *"Recent access records"* list and a *"Created at:"* section.
6. **Rust `#[track_caller]`, RFC 2091, verified; the lead *"declined for binary size"* is refuted for the RFC
   itself.** https://rust-lang.github.io/rfcs/2091-inline-semantic.html: *"Start Date: 2017-07-31"*; the function
   *"accepts the caller's location as an additional argument."*; drawbacks: *"the number of instructions per
   `unwrap()`/`expect()` will increase."* The tracking issue, https://github.com/rust-lang/rust/issues/47809,
   *"Tracking issue for RFC 2091: Implicit caller location"*, was closed as completed on Jul 29, 2020. The Rust 1.46.0
   post, https://blog.rust-lang.org/2020/08/27/Rust-1.46.0/: *"Rust 1.46 stabilizes this feature."* The size cost and
   its remedy are in the unstable book,
   https://doc.rust-lang.org/beta/unstable-book/compiler-flags/location-detail.html: *"This option is intended to
   provide users with a way to mitigate the size impact of `#[track_caller]`."* What the tracking issue records as
   turned down is narrower, and secondhand. On 2022-03-31 one commenter asked for the function name to be added to
   `Location`, and another recalled an earlier answer *"unlikely to happen for perf or code size reasons"*, without
   saying who gave it.
7. **Swift and C++ caller-location defaults, verified.** Swift: the book's source,
   https://github.com/swiftlang/swift-book/blob/main/TSPL.docc/ReferenceManual/Expressions.md, says that as a default
   value such *"macros are evaluated using the source code location of the call site"* (docs.swift.org did not render
   for the fetch). C++: https://en.cppreference.com/w/cpp/utility/source_location/current, *"(since C++20)"*: *"If
   `current()` is used in a default argument, the return value corresponds to the location of the call to `current()`
   at the call site."*
8. **Naming the first frame outside a package, verified (unlisted).** Python,
   https://docs.python.org/3/library/warnings.html: `skip_file_prefixes` *"can be useful when you want the warning to
   always appear at call sites outside of a package when a constant _stacklevel_ does not fit all call paths or is
   otherwise challenging to maintain."*, with *"Changed in version 3.12: Added _skip_file_prefixes_."* Go,
   https://pkg.go.dev/testing#T.Helper, *"added in go1.9"*: *"Helper marks the calling function as a test helper
   function."* and *"When printing file and line information, that function will be skipped."*
9. **Go: a leak-reporting proposal, declined, verified.** https://github.com/golang/go/issues/37681, opened
   2020-03-05, *"proposal: runtime: add "strict mode" run-time checks to -race"*, closed and moved to Declined on
   2022-08-10. In it, a proposed criterion for a check was that a leak *"can be attributed to an unambiguous point of
   creation."* I found no released Go feature that reports an unclosed resource; `GODEBUG=detectcleanupleaks` and
   `checkfinalizers` appeared in search results but were not read, so they are **unverified**. The JVM: no leak
   reporter was read.

**Reading.** Naming where a resource was taken is old, and the precedents agree on how it is paid for: at acquisition.
Python leaves the walk off by default and says why: its cost *"would be too large"*. Android's source calls collecting
the call site *"the expensive operation here"* and disables it early in startup, but for system apps on debug builds,
without saying why. Netty's default is a sampled level priced *"small overhead"*, and its level that reports where the
object *"was accessed recently"* is priced *"high overhead"*. The form that avoids the walk is **a call site handed
in**. That is CloseGuard's `openWithCallSite`, and it is the shape of Rust's `#[track_caller]`, Swift's default
arguments and C++'s `source_location`: route (P). Rust took that per-call cost for `unwrap`, by its RFC's drawbacks,
and offers an unstable flag to mitigate its size. For **route (T)**, a thread-local place of the last call into a
package, I found **no ancestor**. Python's `skip_file_prefixes` and Go's `Helper` supply its *naming* rule, the first
frame outside the package, but they compute it by walking the stack when the report is made. At exit that walk cannot
reach the acquisition.

**Taken, refused, held to.** Taken: allocation-site naming at a cost stated per allocation. Refused: making that
walk the default (Python, for its cost; Android, but for system apps on debug builds; Netty, whose default samples).
**Held to: Android's CloseGuard**, which has all three forms (off, a walk at open, a call site handed in) and states
in its own source why the call site handed in exists: to *"skip expensive"* *"stack trace creation"*.

### Question 3: valuing a C header's constants without running the header's code

1. **cgo: a static initializer compiled, and the object's data read, verified.** https://go.dev/src/cmd/cgo/gcc.go.
   `guessKinds` sorts names by compiler errors: *"Instead, arrange that we can infer what we need from only the
   presence or absence of an error on a specific line."* (the probes `not-int-const`, `not-num-const`, `not-str-lit`).
   `loadDWARF` gets the values from a data block: *"// We create a data block initialized with the values,"*, *"// so
   we can read them out of the object file."*, which writes `long long __cgodebug_ints[] = {` and, under *"// do the
   same work for floats."*, `double __cgodebug_floats[] = {`. `gccDebug` *"runs gcc -gdwarf-2 over the C program
   stdin and"* *"returns the corresponding DWARF data and, if present, debug data block."* The compile is `-c` and
   nothing is linked or run (the fetch's reading of the source, the flag quoted as `"-c", // do not link`).
   Enumerators have no separate path in the part read; that they take the integer path is the fetch tool's inference,
   **unverified**. Since when cgo has done this is **unverified**; this is today's source.
2. **Rust bindgen: libclang's evaluator, `cexpr`, and an opt-in clang fallback, verified.** `bindgen/ir/var.rs`,
   https://github.com/rust-lang/rust-bindgen/blob/main/bindgen/ir/var.rs: macros go first to `cexpr`
   (`parser.macro_definition(&cexpr_tokens)`), and their results are `MacroEvalResult::Int`, `::Float`, `::Str` and
   `::Char`. A `VarDecl` is valued by `cursor.evaluate()` (`as_int`, `as_double`, `as_literal_string`). Function-like
   macros and unparsable ones are skipped (`ParseError::Continue`). Enumerators, in
   https://github.com/rust-lang/rust-bindgen/blob/main/bindgen/ir/enum_ty.rs, use `cursor.enum_val_signed()` and
   `enum_val_unsigned()`. The cexpr crate, https://docs.rs/cexpr/latest/cexpr/ (0.6.0): *"A C expression parser and
   evaluator."* The fallback, https://docs.rs/bindgen/latest/bindgen/struct.Builder.html (0.73.2),
   `clang_macro_fallback`: *"Use Clang as a fallback for macros that fail to parse using `CExpr`."*, *"This uses a
   workaround to evaluate each macro in a temporary file."*, *"Because this results in slower compilation, this option
   is opt-in."*
3. **Zig translate-c, verified.** https://ziglang.org/documentation/master/, § Translation failures: *"Some C constructs
   cannot be translated to Zig - for example, goto, structs with bitfields, and token-pasting macros."*;
   *"@compileError is used when top-level definitions (global variables, function prototypes, macros) cannot be
   translated"*.
4. **Swift's ClangImporter, verified.**
   https://developer.apple.com/tutorials/data/documentation/swift/using-imported-c-macros-in-swift.json (the JSON
   behind *Using Imported C Macros in Swift*): *"Macros are imported when they use literals for string,
   floating-point, or integer values, or use operators like +, -, >, and == between literals or previously defined
   macros."* and *"C macros that are more complex than simple constant definitions have no counterpart in Swift."*
5. **Python cffi, API mode against ABI mode, verified in part.** https://cffi.readthedocs.io/en/latest/cdef.html: in
   API mode, *"For integer constants and macros you can write a line in the cdef with any macro name FOO but with ...
   as a value."*, and *"The same effect can be achieved by writing a declaration static const int FOO;"*, which *"is
   more general because it supports other types than integer types"*. In ABI mode: *"No checking is done. Mismatches
   can cause random crashes."* The generator, https://raw.githubusercontent.com/python-cffi/cffi/main/src/cffi/recompiler.py,
   `_generate_cpy_const`, writes a C function per constant (`static int {funcname}(unsigned long long *o)`,
   `*o = (unsigned long long)(({name}) | 0);`) into a compiled module. That it is **called when the module runs** is
   my inference; the caller is outside the file read.
6. **Values written at publication, Go `x/sys/unix`, verified (the critic's lead, confirmed).**
   https://github.com/golang/sys/blob/master/unix/README.md: *"All of these constants are written to
   `zerrors_${GOOS}_${GOARCH}.go`"* *"via a C program, `_errors.c`, which prints out all the constants"*. Under the old
   system, *"files for a given GOOS/GOARCH pair must be generated on a system with that OS and architecture."* The new
   system *"uses a Docker container to generate the go files directly from source checkouts"*, *"you must be on an
   amd64/Linux system"*, and *"When the kernel or system library updates, modify the Dockerfile"*. The script,
   https://github.com/golang/sys/blob/master/unix/mkerrors.sh: *"# Generate Go code listing errors and other #defined
   constant"* and *"$CC $ccflags -o _errors _errors.c && $GORUN ./_errors"*. The output is committed:
   https://github.com/golang/sys/blob/master/unix/zerrors_linux_amd64.go opens
   *"// mkerrors.sh -Wall -Werror -static -I/tmp/amd64/include -m64"*, *"// Code generated by the command above; see
   README.md. DO NOT EDIT."*, *"//go:build amd64 && linux"*.
7. **Values written at publication, Rust `libc`, verified (the critic's lead, confirmed).** Literal values in the
   source under a per-platform path, for example in
   https://raw.githubusercontent.com/rust-lang/libc/main/src/unix/linux_like/linux/mod.rs:
   `pub const SEEK_DATA: c_int = 3;`. CONTRIBUTING.md, https://github.com/rust-lang/libc/blob/main/CONTRIBUTING.md:
   *"a single path from root to a leaf node represents a single platform"*. The constants are held to the headers by
   `ctest`, a build-dependency of `libc-test`
   (https://github.com/rust-lang/libc/blob/main/libc-test/Cargo.toml: `ctest = { path = "../ctest" }`). ctest is
   described at https://docs.rs/ctest/latest/ctest/ (0.5.2) as: *"It generate tests which can validate FFI bindings in
   Rust against the headers from which they are derived."*
8. **Cargo's build script, verified.** https://doc.rust-lang.org/cargo/reference/build-scripts.html: *"Placing a file
   named `build.rs` in the root of a package will cause Cargo to compile that script and execute it just before
   building the package."* The page has no sentence on sandboxing.

**Reading.** **cgo is the ancestor of panel 244's route**: a C static initializer of a declared type, `long long` or
`double`, judged by the C compiler and never run. 244 reads the verdict with `-fsyntax-only`; cgo compiles to an
object and reads the bytes. On what is accepted, Swift imports floating-point literals, and bindgen takes floats from
both cexpr and libclang. Whether each of the four binding generators read runs anything: cgo compiles with `-c` and
links nothing; bindgen values through cexpr and libclang's evaluator, its clang fallback opt-in; the Zig and Swift
pages read say what is translated but not how, so for those two it is **unverified**. cffi's API mode compiles a C
function per constant into its module, called, by my inference, when the module runs. The **publication route** does
not remove the running of C. It moves it to the publisher's machine: Go runs `_errors` on the target system or in a
Docker container, and Rust's `libc` keeps its hand-written literals true by tests that ctest generates against the
headers. Both are precedent for (f)'s route, and both say what it costs: a machine per platform, and regeneration
when the headers move. On (a)'s values C leaves undefined, such as `INT64_MIN / -1` or `1.0 / 0.0`, no page read
states what cgo does; that is a question to run, not a precedent.

**Taken, refused, held to.** Taken: integer and float constants valued with nothing run (cgo, bindgen), and literal
macros, floating-point among them, imported (Swift, by a route its page does not state). Refused by bindgen, Zig and
Swift: macros beyond a constant (function-like in bindgen, token-pasting in Zig, *"more complex than simple constant
definitions"* in Swift). **Held to: cgo's `loadDWARF`**, which handles a float as it handles an integer, through a
static initializer of the declared type.

### Question 4: a runtime stating the size of the stack a C callback runs on

1. **Go, verified.** The runtime source, https://go.dev/src/runtime/cgocall.go: `cgocallback` *"switches from m.g0's
   stack to the original g (m.curg)'s stack."*; *"runtime.cgocallbackg (below) is now running on a real goroutine
   stack (not an m.g0 stack)."* Where the C thread's bounds are unknown: *"we assume there's at least 32 kB."*, and
   *"If we can get a more accurate stack bound from pthread, use that, provided it actually contains SP."* The
   goroutine stack's size is in a release note, https://go.dev/doc/go1.4: *"the default starting size for a
   goroutine's stack in 1.4 has been reduced from 8192 bytes to 2048 bytes."*, and *"When a stack limit is reached, a
   new, larger stack is allocated"*. The cgo documentation, https://pkg.go.dev/cmd/cgo, says nothing about a stack: no
   sentence of its text uses the word.
2. **OCaml 5, verified.** https://ocaml.org/manual/5.4/runtime.html: *"OCaml always uses its own stack and not the
   operating system's stack."*; `l`: *"The limit (in words) of the stack size."* (no default on the page).
   https://ocaml.org/manual/5.4/effects.html, § 24.5: *"It is not possible for an effect to cross a call to
   caml_callback"*, which results in an `Effect.Unhandled` exception; fibers are *"runtime-managed, dynamically growing
   segments of stack"*. The runtime source, https://sources.debian.org/src/ocaml/5.4.0-2/runtime/callback.c: *"we
   clear the stack parent for a callback to force an Effect.Unhandled exception"*.
3. **GHC, verified.** https://downloads.haskell.org/ghc/latest/docs/users_guide/exts/ffi.html, § 6.17.3.4.5, Waking
   up Haskell threads from C: *"Calling a foreign export has a lot of overhead: it creates a complete new Haskell
   thread, for example."* https://downloads.haskell.org/ghc/latest/docs/users_guide/runtime_control.html: `-ki`,
   default *"1k"*, *"Set the initial stack size for new threads."*; `-kc`, default *"32k"*, and *"When a thread's
   current stack overflows, a new stack chunk is created and added to the thread's stack"*; `-K`, default *"80% of
   physical memory"*, and *"If the thread attempts to exceed this limit, it will be sent the `StackOverflow`
   exception."*
4. **The JVM, verified.** The JNI Invocation API, https://docs.oracle.com/en/java/javase/21/docs/specs/jni/invocation.html,
   § Attaching to the VM: *"The attached thread should have enough stack space to perform a reasonable amount of work.
   The allocation of stack space per thread is operating system-specific. For example, using pthreads, the stack size
   can be specified in the `pthread_attr_t` argument to `pthread_create`."* `-Xss`,
   https://docs.oracle.com/en/java/javase/21/docs/specs/man/java.html: *"Sets the thread stack size (in bytes)."*, with
   defaults *"Linux/x64: 1024 KB"*, *"Linux/Aarch64: 2048 KB"*, *"macOS/Aarch64: 2048 KB"* and *"Windows: The default
   value depends on virtual memory"*.
5. **.NET reverse P/Invoke: no statement found.** No Microsoft page read states the stack that managed code gets when
   native code calls it; see § search.
6. **Lua, verified (unlisted).** https://www.lua.org/manual/5.4/manual.html, § 4.1.1: *"Whenever Lua calls C, it
   ensures that the stack has space for at least `LUA_MINSTACK` extra elements;"* and *"`LUA_MINSTACK` is defined as
   20"*. These are elements of Lua's value stack, not bytes of the machine's stack.
7. **Windows, for 4(b), verified.** https://learn.microsoft.com/en-us/windows/win32/procthread/thread-stack-size: *"The
   system commits additional pages from the reserved stack memory as they are needed, until either the stack reaches
   the reserved size minus one page (which is used as a guard page to prevent stack overflow)"*; *"The default stack
   reservation size used by the linker is 1 MB."* GetCurrentThreadStackLimits,
   https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getcurrentthreadstacklimits,
   *"Retrieves the boundaries of the stack that was allocated by the system for the current thread."*, minimum client
   *"Windows 8"*, with the remark *"It is possible for user-mode code to execute in stack memory that is outside the
   region allocated by the system when the thread was created."*

**Reading.** Three runtimes run a callback's frames on a stack of their own: Go's goroutine stack, OCaml's *"own
stack"* and GHC's new Haskell thread. The JVM runs them on the attaching thread's own stack and leaves its size to the
operating system. **Only GHC states in its manual the sizes of the stack those frames run on**, together with what
happens when it runs out. Go states the starting size in a release note, and its C-side floor of *"at least 32 kB"*
only in a source comment. OCaml states that the stack is its own and gives the limit's unit but no default. The
JVM's *"a reasonable amount of work"* is the silence that route (a), no sentence at all, would copy. **I found no
runtime that sizes the stack it gives a callback from the room left on C's stack**. In the Go source read, pthread's
bounds bound the C thread's stack, and no line read sizes the goroutine stack from them. Unless such a runtime is
found, the candidate's rule is a departure, and should be written as one. On 4(b), Windows does give the
system-allocated range (`GetCurrentThreadStackLimits`, Windows 8 and later), and its own remark says that code may
run on stack memory outside that range. That is the case of a stack that C made itself, so *"the room left"* on such
a stack is unknown on Windows as it is on POSIX. The candidate's *"8 MiB where that room is not known"* covers it, if
the Windows arm takes that branch, which is the ffi-pragmatist's to read.

**Taken, refused, held to.** Taken: frames on the runtime's own stack (Go, OCaml, GHC), and effects or suspension
across C refused (OCaml's `Effect.Unhandled`, close to R16's abort). Refused: stating nothing (JVM). **Held to: GHC's
`runtime_control` entries**, which give the initial size, the growth, the maximum and the overflow in one place.

## argument (≤120 words; 118, counted by hand, this seat having no shell)

Q1: every compiler I found that flags a use after the call reads a declaration: Swift, Rust, Mojo, Cyclone and
Austral refuse; Clang warns. Infer and Clang's analyzer, reading callee bodies, refuse nothing. (M) with (e) inherits
Cyclone's and Clang's checked mark and GCC's attribute suggestions; (S) inherits nothing. Q2: naming where a resource
was taken is paid at acquisition: Python leaves it off by default for its cost, and Android at startup. A call site
handed in is the precedented cheap form; (T) has no ancestor I found. Q3: cgo values floats through a static
initializer, running nothing. Q4: GHC's manual states its stack sizes; no runtime I found sizes a callback's stack
from C's remaining room.

## condition

Any of these, found and read, would change my reading:

- **Question 1:** a compiler that **refuses** a caller's use from a summary inferred out of a callee's body in another
  module, and kept the rule. That would answer panel 177's locality ground with a working example, and I would stop
  objecting to (S).
- **Question 2:** a leak reporter that keeps a **thread-local place of the last call into a library** and names it at
  exit. That would give (T) an ancestor. Wasmtime's resource-sanitizer discussion (PR 11776, a *"last used"*
  backtrace, seen in a search result and not read) is the lead to read first.
- **Question 3:** a cgo, bindgen or Swift report of a float or enumerator **valued wrongly by the static-initializer
  route** on some target, such as a cross-compile whose host evaluates differently from the target. That would make
  the route a premise about the world rather than about C.
- **Question 4:** a runtime that **sizes the stack it gives a callback from C's remaining room**. That would make the
  candidate sentence a borrowing rather than a departure.

## prediction (falsifiable)

If the sitting adopts (M) with route (e), **at M-homed-issues' close the `check` census over the tracked `.hero` files
(trunk against the landing) will show no program newly refused by the `consumes` rule that ran to exit 0 under `heroes
run` before it.** Under (M) as drafted the mark stands only where a function ends the parameter on every path (the
shared brief's spec diff), so a read the rule refuses is one that aborts today whenever it runs, as `u1` does (exit
134, carried from the shared brief, unrun by this seat). Any newly refused program that ran green falsifies this:
either the read was never reached, or the rule refuses more than the drafted sentence says.

## search

How the search was done: WebSearch (standard mode) to find pages, and WebFetch to read each one. A large page was read
in 100,000-character chunks by offset, and one PDF was read as page images (CACM, pp. 65-67). The brief's leads were
taken as queries, and the precedents nobody listed came from those pages and from the queries below. *Heroes of code*
was not used as a route for this sitting; the precedents below came from the leads and from the pages themselves.
Every page was read on 2026-12-11.

- **Question 1.** Queries: *Rust borrow checker intraprocedural function signature is the contract does not look at
  callee body*; *Mojo changelog "owned" argument convention renamed to "var"* (the rename's version was not found);
  *SAL annotation _Post_invalid_ Microsoft Learn* and *"_Post_ptr_invalid_" OR "_Post_invalid_" sal.h* (no Microsoft
  page defining it was found; the ReactOS mirror was); *Cyclone language unique pointers "consume" attribute*; *"Scaling
  static analyses at Facebook" Communications of the ACM 2019*. Pages read: SE-0377 (three passes), SE-0390; the Rust
  Book ch. 4.1 and 10.3, E0507, the rustc dev guide's borrow-check chapter (which has no *one function* sentence),
  Klabnik's essay; Mojo's ownership manual; the Cyclone 0.7 manual (index and § 8), the Cyclone wiki and front page;
  Clang AttributeReference (four chunks), the analyzer's checkers page (two chunks), IPA.html; the Microsoft Learn
  parameter-annotation reference; Austral's spec (two chunks); Infer's Pulse page and its about page (which has no
  sentence on compositionality); the CACM PDF; GCC Warning-Options; Clang DiagnosticsReference (three chunks); the
  artima interview. **Not read: Vale.** I found no compiler that refuses from an inferred cross-module summary.
  What was looked for: inferred consumption or signature inference in Rust, Swift, Mojo, Cyclone, Austral and Clang,
  and interprocedural summaries in Infer and the Clang analyzer.
- **Question 2.** Queries: *Go runtime report unclosed os.File leak finalizer allocation site GODEBUG cleanup check*
  (no released Go feature found; issue 37681 read); *leak report names "last call" into library thread-local record of
  caller location* (no thread-local last-call record found; the results were LSan's source, a US patent 7,774,741,
  Netty, Oracle dbx and Wasmtime's resource-sanitizer thread, none read beyond its search snippet). Pages read: the
  sanitizers wiki (two pages), Valgrind's core manual (first 100,000 characters), Python's tracemalloc, devmode and
  warnings pages, RFC 2091, rust-lang/rust#47809 (two passes), the Rust 1.46.0 post, the unstable book's
  location-detail, the swift-book source (docs.swift.org returned no text), cppreference, Android's CloseGuard
  reference and AOSP source (three passes, the third for a stated reason Android disables it: none was found in the
  file), Netty's Level javadoc and wiki, Go's `testing` package. **The JVM's own leak reporting was not searched
  beyond the brief's mention.** Route (T) was looked for under the words of the second query and in the leak
  reporters read; it was not found there.
- **Question 3.** No query was needed beyond the leads' names. Pages read: cmd/cgo `gcc.go` (two passes, first
  100,000 characters), bindgen's `var.rs` and `enum_ty.rs`, docs.rs for cexpr and bindgen's Builder, Zig's language
  reference (two chunks, its C section found at offset 380,000), Apple's JSON for the macro page (the HTML page
  returned no text), cffi's cdef page and `recompiler.py` (raw), golang/sys's unix README, mkerrors.sh and
  zerrors_linux_amd64.go, rust-lang/libc's CONTRIBUTING.md, `libc-test/Cargo.toml` and `linux/mod.rs` (raw), docs.rs
  for ctest, Cargo's build-scripts page. **Not found on the pages read: what cgo does with a constant C leaves
  undefined, and whether Zig's translate-c or Swift's importer runs anything to value a constant.**
- **Question 4.** Queries: *OCaml 5 manual effects "callback" C stack fiber ...*; *.NET reverse P/Invoke
  UnmanagedCallersOnly native thread stack ...* (no page stating a size was found; Microsoft's UnmanagedCallersOnly
  reference, the calling-conventions page and a 2007 Joe Duffy post appeared, the last about CLR-created threads;
  none was read). Pages read: Go's `cgocall.go`, Go 1.4 notes, the cgo documentation (no sentence uses *stack*);
  OCaml 5.4's runtime, intfc (first 100,000 characters, no stack sentence about C) and effects chapters, and Debian's
  copy of `callback.c`; GHC's FFI (two passes) and runtime-control pages; JNI invocation and the `java` manual; Lua
  5.4 § 4.1.1; Microsoft's thread-stack-size and GetCurrentThreadStackLimits pages. **What was looked for and not
  found: a runtime that sizes its callback stack from C's remaining room**, in Go, OCaml, GHC, the JVM, .NET and Lua.
