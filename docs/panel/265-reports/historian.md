# Panel 265, historian's report

Seat: historian (advisory, no veto). Written as the sitting went, 2026-12-03,
in the tree at `9f181da26` (lane `lane-chain`). Every page below was opened
by WebFetch in this sitting on 2026-12-03 unless marked otherwise; a page
that would not open is said so and not cited. WebFetch hands back a small
model's reading of the page, so a quotation below is the page's words as that
reading returned them, asked for verbatim; where it summarised instead, the
line says *summarised*. Nothing was installed, built or run but web reads and
reads of this tree: point 1 is a reading, as the brief asks.

**This seat had no shell.** Its tools were a file reader, a file writer, web
search and web fetch. So no `grep`, no `git` and no `gh` ran here: the tree
facts below are the lines read by line range (`docs/design.md:618-647`,
`:855-899`, `:4262-4271`, `:5078-5091`; `docs/roadmap/milestones/M-qbe-backend.md`
whole; `docs/roadmap/milestones/M-standalone-compiler.md:40-69`), and issue 938
was not opened (its content is taken from the shared brief and said so).

**One file was written outside the repository, not by this seat's choice.**
WebFetch, failing to decode the PDF of Terei and Chakravarty's paper, saved a
copy of it as
`/Users/joseph/.claude/projects/-Users-joseph-Temp-heroes-heroes-lang/0a18c451-9705-4be6-800f-f1eafdbfd76c/tool-results/webfetch-1796326626640-af5flt.pdf`,
the tool's own cache. This seat read it (pages 1-3) and could not remove it,
having no shell. It is reported so that the coordinator can.

**The book.** *Heroes of code* was used as an index only, to know which rooms
to look in (cfront at Bell Labs, Wirth's Zurich and Pascal-P); no claim below
rests on it.

## Seat format

- **verdict**: **approve** (advisory). The refusal itself has precedent and
  no counter-precedent was found; the text that carries it should not
  describe QBE as it was in 2026-08 (point 1), and §1.11's *only redeemable
  by actually building a second backend* has precedent against it (2c, 3).
- **precedents**: sections 1 to 4 below, every one marked.
- **argument** (≤120 words; 114): No C emitter read here refused a second
  backend as a project decision; Nelua's FAQ refuses LLVM by property (*a huge
  dependency*, and being *locked to LLVM would remove the option of using
  other great compilers*), and a 2013 Vala list reply argues the same. Those
  that added second generators paid: Mercury deleted IL and removed Erlang
  *as it was unmaintained*; Lobster's maintainer removed a direct wasm backend
  *because it didn't work as well as just going via C++*; Nim's JavaScript
  target drops features. Koka, Cython, Nelua and Lobster reach the browser
  through emscripten on their C or C++. And IR independence has been tested
  without a second backend: Cranelift's interpreter against native code.
- **condition**: § Condition, at the end.
- **search**: § Search, at the end.

## 1. What QBE is today, statement by statement

`docs/design.md:866-875`, read in this tree, against QBE's own pages read
2026-12-03: the front page `https://c9x.me/compile/`, the releases page
`https://c9x.me/compile/releases.html`, the 1.3 release notes
`https://c9x.me/compile/release/qbe-1.3.html`, the IL document
`https://c9x.me/compile/doc/il.html`, the LLVM comparison
`https://c9x.me/compile/doc/llvm.html`, the users page
`https://c9x.me/compile/users.html`, and the source through QBE's cgit,
`https://c9x.me/git/qbe.git/` (`tree/`, `tree/tools`, `log/`, `plain/main.c`,
`plain/emit.c`, `plain/parse.c`, `plain/arm64/abi.c`, `plain/arm64/targ.c`,
`plain/tools/abifuzz.sh`). `https://c9x.me/compile/release/qbe-1.2.html`
returned **404**; the releases page links notes for 1.3 alone.

**Where QBE stands, 2026-12-03.** The releases page lists 1.3 *Date:2026/06/01*,
1.2 *2024/02/16*, 1.1 *2023/02/01*, 1.0 *2022/06/22*. The git log shows the
tag `v1.3` on a commit dated **2026-05-13**, *reduce memory footprint of
strings*, so the release has two dates on QBE's own pages; and the newest
commit is 2026-11-09, *arm64: fix width of stores through V31*. verified.

| design.md says | today | QBE's page, in its words |
|---|---|---|
| *~12k lines of C* | **could not settle** | No page of QBE's gives 12k. The front page: *70% of the performance of industrial optimizing compilers in 10% of the code*, and *intended to remain hobby-scale*. The LLVM comparison: *it is, and will remain, a small project (less than 8 kloc)*, undated. The 1.3 notes: *around 7k new lines of code and 1.5k deleted ones*. The two pages that give a size disagree with each other and with design.md; a count needs the tarball, which this reading did not fetch. |
| *textual SSA IL* | **true** | Front page: *Uniform and simple SSA-based intermediate language (IL)*; the IL document's contents are eight sections, Basic Concepts to Instructions Index. |
| *readable in an evening* | **could not settle** | A judgement; no page states a reading time. |
| *a fuzz-tested C ABI* | **true** | LLVM comparison: *the ABI implementation in QBE has been thoroughly tested by fuzzing and manual tests*. Front page: *Full support for the C ABI*. The tree holds `tools/abifuzz.sh` (1311 bytes) and `tools/callgen.ml`; the script builds a generated caller and callee with QBE and with `c99`, links them and runs the result (summarised; its lines `$QBE -o \$*.s \$<` and `$TMP/test \|\| failure "runtime"` quoted). |
| *register allocation* | **true** | Front page: *Linear register allocator with hinting*; `rega.c` in the tree. |
| *non-SSA temporaries, you never construct SSA or emit `phi`* | **true** | IL document: *phi instructions are NOT necessary when writing a frontend to QBE*; *QBE is able to fixup programs not in SSA form*. LLVM comparison: *QBE provides simple non-SSA temporaries*. |
| *`arm64_apple` handles Mach-O symbols* | **true** | Releases page, 1.1: *support for Apple ARM-based hardware (`arm64_apple` target)*. `arm64/targ.c`: `.name = "arm64_apple"`, `.emitfin = macho_emitfin`, `.assym = "_"`. |
| *and Apple's on-stack variadics* | **true** | `arm64/abi.c`: `va = T.apple != 0;` then `c->class \|= Cstk;`, and `apple_selvastart`, `apple_selvaarg`. |
| *no headers* | **true, and a property of the route rather than of QBE** | The IL document's eight sections hold no import or inclusion of declarations (its table of contents, read). QBE reads IL; a front end that reads C headers is a separate program, cproc being one (below). |
| *macros and `inline` functions unreachable* | **true on the route IR to QBE IL, false on a route through a C front end over QBE** | Same reading. cproc compiles C (*cproc is a C compiler using QBE as a backend*), so through cproc a header's macros and `inline` functions are C like any other; through Heroes' IR straight to QBE IL, nothing in QBE reads them. |
| *no DWARF* | **false in part since 1.2: line tables, through the assembler** | Releases page, 1.2: *new experimental `dbgfile` and `dbgloc` directives*. `main.c` calls `emitdbgfile(fn, outf)`; `emit.c` writes `.file %u %s` and `\t.loc %u %u %u`; `parse.c` parses `Tdbgfile` and `Odbgloc`. GNU `as`'s manual (`https://sourceware.org/binutils/docs/as/Loc.html`): *When emitting DWARF2 line number information, the `.loc` directive will add a row to the `.debug_line` line number matrix*. **Not found**: any QBE page naming DWARF, `.debug_info`, a variable or a type; and the IL document, `latest`, documents neither directive (searched for `dbg`, `debug`, `.loc`, `DWARF`: none). Whether Apple's assembler builds `.debug_line` from QBE's `.loc` on `arm64_apple` is **unrun**. |
| *`cproc` by Michael Forney* | **true** | Users page: *A comprehensive C11 frontend for QBE by Michael Forney*, *known to bootstrap GCC*. cproc's README (`https://github.com/michaelforney/cproc`): *All architectures supported by QBE should work (currently x86_64, aarch64, and riscv64)*, and its CI list, x86_64-linux-musl, x86_64-linux-gnu, x86_64-freebsd, aarch64-linux-musl, aarch64-linux-gnu, riscv64-linux-gnu: **no macOS and no Windows target among those it tests**. *Inline assembly ... requires qbe support* is under its *What's missing*. |
| *chapter 63 of DoctorWkt's* A Compiler Writing Journey | **true** | `https://github.com/DoctorWkt/acwj/tree/master/63_QBE`: *Part 63: A QBE Backend*; the author chose to *discard my existing x86-64 code generator and write a code generator that outputs the QBE intermediate language* (quoted in part). |

**Windows, issue 938's second point.** Releases page, 1.3: *Windows ABI
support*; 1.3 notes: *Compiling for Windows is now as simple as passing `-t
amd64_win` to QBE*; `main.c`'s target list holds `T_amd64_win` between
`T_amd64_apple` and `T_arm64`. The front page still says *The current version
of QBE can target amd64 (linux and osx), arm64, and riscv64*, no Windows. **The
disagreement issue 938 read on 2026-09-06 stands on 2026-12-03.** The log's
subject *amd64_win: die on extern/thread linkage* (2026-05-04) names a limit
of that target; only the subject was read. There is no `arm64_win` in
`main.c`'s list. verified, every page above.

**What this reading hands the synthesis**: three statements of the ten are
not settled by QBE's own pages (the size, *an evening*, and DWARF beyond line
tables), one is false in part since 1.2 (*no DWARF*), two are true of the
route and not of QBE (*no headers*, *macros and `inline`*), and the target
list, which the bullet does not give, gained Windows on amd64 in 1.3.

## 2. Precedent for the refusal itself

Each entry: the project, the page, the day (2026-12-03 throughout), the page's
words, and the mark. Grouped by the three kinds the brief asks for; a
candidate whose pages do not say what is asked is said so.

### 2a. C as the one route, said in writing to stay so, or a second backend refused

**No project's page read here says C will stay its one route for ever.** What
comes nearest, each verified on its page:

- **Nelua refuses an LLVM backend, by property, with its reasons.**
  `https://nelua.io/faq/`, *Why does Nelua not use LLVM?*: *By using LLVM,
  Nelua would have a huge dependency*; *Being locked to LLVM would remove the
  option of using other great compilers*; *LLVM generated code is not
  readable to most users*. And *Why does Nelua compile to C first?*: *Any C
  compiler can be used. Most platforms support C, thus Nelua can run
  anywhere, including the web (with the Emscripten compiler)*; *C is simple to
  use and this makes the Nelua compiler simpler*. The FAQ asks no question
  about other backends (asked; absent). verified.
- **Vala, a mailing-list exchange, not a decision.**
  `https://mail.gnome.org/archives/vala-list/2013-April/msg00082.html`, Luca
  Bruno's reply of 29 April 2013 to *GSOC Idea: LLVM Backend?*. Quoted inside
  it, from the correspondent pancake: *One of the favorable points of Vala is
  that it is suposed to generate readable C code*, *But having the llvm
  backend will duplicate this work*, *And this is the reason why the POSIX
  backend was removed, as well as other attempts to make Vala generate C++ or
  ObjC code (already done in some forks)*. In Luca Bruno's own words: *by
  switching to llvm you're basically dropping the possibility of using
  different compilers (for example I often use tcc on my eeepc), while
  generating the C code means a lot of flexibility in that regard, including
  ccache*. verified. What the POSIX backend was and when it went: not read on
  a Vala page; **unverified**.
- **Vala's own compiler guide** contemplates other outputs rather than
  refusing them. `https://docs.vala.dev/guides/compiler-guide/03-00-the-vala-compiler/03-01-vala-in-a-nutshell`:
  *Conceivably, Vala could produce non-GObject C code*; *More realistically,
  Vala could produce intermediate code as a GCC frontend*. verified.
- **Nim's FAQ: not planned, not refused.** `https://nim-lang.org/faq.html`,
  *What about JVM/CLR backends?*: *JVM/CLR support is not in the nearest
  plans*. It has no question on LLVM, a native backend or WebAssembly (asked;
  absent). verified.
- **CHICKEN Scheme** says why C, and nothing about a second backend.
  `https://wiki.call-cc.org/faq`, under *Why yet another Scheme
  implementation?*: *CHICKEN is portable because it generates C code that runs
  on a large number of platforms*; *CHICKEN is extensible, since its code
  generation scheme and runtime system/garbage collector fits neatly into a C
  environment*. The page addresses no native code generator, other backend,
  WebAssembly or JavaScript (searched for those). verified for what it says;
  dropped for 2a.
- **Cython** names C as its output; a second backend was proposed in 2011.
  `https://mail.python.org/pipermail/cython-devel/2011-April/000426.html`
  (Carl Witty, 7 April 2011, quoting Romain Guillebert's GSoC proposal): *this
  would translate Cython code to Python + FFI code*, *PyPy's ctypes is now
  really fast and this will allow people to port their Cython code to PyPy*.
  verified. What became of it: not found on a Cython page; **unverified**.
- **cfront.** `https://www.stroustrup.com/bs_faq.html`, *Which language did
  you use to write C++?*: *The version that generated C, did not rely on C for
  any type checking. It simply used C as an assembler.* verified. What
  followed: `https://softwarepreservation.computerhistory.org/c_plus_plus`
  lists releases E (February 1985), 1.0 (October 1985), 2.0 (June 1989), 3.0
  (1991), with Stroustrup's *Cfront 3 is pre-standard and emphatically not
  recommended for use or further development*; it names no 4.0 and no
  abandonment. verified. *Cfront 4.0 was abandoned in 1993 after a failed
  attempt to add exceptions* appears in search results from Wikipedia only;
  **unverified**, no primary page opened.
- **V, the opposite intention.** `https://github.com/vlang/v/wiki/FAQ`, *Does
  V use LLVM?*: *No. V uses C as its backend and will compile directly to
  machine code by the time of the 1.0 release. A separate LLVM backend is
  developed by the community.* verified; whether that happened was not read.

### 2b. Emitted C first, later a second backend, and what the project said it cost or bought

- **GHC: C first, then a native code generator, then LLVM; C kept only for
  porting.** verified, every page.
  - Terei and Chakravarty, *An LLVM Backend for GHC*, Haskell Symposium 2010,
    `https://llvm.org/pubs/2010-09-HASKELLSYM-LLVM-GHC.pdf`, pages 1-2 read:
    *The idea was that targeting C would make the compiler portable due to the
    ubiquity of C compilers*; *Unfortunately, it turned out that C is a less
    than ideal intermediate language, especially for compilers of lazy
    functional languages with their non-standard control flow*; *C does not
    support proper tail calls, first-class labels, access to the runtime stack
    for garbage collection*. §2.1: *The GHC C code generator consists of a
    reasonably manageable 5,400 lines of code*, then a Perl script over GCC's
    assembly, *heavily dependent on the target architecture and also on the
    specific version of GNU C* (*nicknamed "the evil mangler"*); *changes in
    the code generator of the GNU C compiler can break, and have in the past
    broken, GHC*; and *another serious shortcoming of the C backend is its
    relatively long compilation time*. §2.2: the NCG *is at about 20,570 lines
    of code nearly four times the size of the C backend*, and *can generally
    compile a Haskell program in half the time of the C backend*.
  - Ian Lynagh, 14 February 2010,
    `https://mail.haskell.org/pipermail/glasgow-haskell-users/2010-February/018425.html`:
    *We are planning to remove the -fvia-c way of compiling code (unregisterised
    compilers will continue to compile via C only, but registerised compilers
    will only use the native code generator)*; the reason given, a fix to the
    NCG's floating point: *That was the last reason we know of to prefer via-C
    to the native code generators*.
  - GHC 9.14.2's guide, `https://downloads.haskell.org/ghc/latest/docs/users_guide/codegens.html`:
    the NCG *The default backend for GHC*; the C code generator *Only supposed
    in unregisterised GHC builds* [sic, the page's word, read twice] and *The C
    code generator is only supported when GHC is built in unregisterised mode*,
    *generally not included any more having been deprecated around GHC 7.0*;
    unregisterised compilation *can be useful when porting GHC to a new
    machine, since it reduces the prerequisite tools to gcc, as, and ld and
    nothing more*.
  - GHC's reason for leaving C is C's fit to its control flow and GCC's
    assembly; it is not a header or FFI reason. That is the page's content,
    stated so that the precedent is not read for more than it says.
- **Mercury: second backends added, then deleted.** verified.
  - Julien Fischer, 22 January 2020, NEWS for review,
    `https://lists.mercurylang.org/archives/reviews/2020-January/021063.html`:
    *The old IL back-end has been deleted*; *The Erlang backend is deprecated
    and will be removed in a future release*. No reason given on that page.
  - Release notes 22.01, `https://dl.mercurylang.org/release/release-notes-22.01.html`:
    *We have removed the Erlang backend as it was unmaintained*; and, of the
    backends that remain, *The compiler can implement tabling only when
    generating C code*, a `pragma memo` in a non-C grade being ignored with a
    warning.
  - Peter Wang, 20 October 2020, `https://lists.mercurylang.org/archives/users/2020-October/008920.html`:
    *If anyone happens to be using the Erlang backend, please let us know
    before we commit to deleting it for good*.
- **Lobster: C++ emission kept, a direct wasm backend removed.** verified.
  `https://github.com/aardappel/lobster/discussions/339`, *Using Lobster as
  WASM module*, opened 10 December 2024, a reply by `aardappel`, marked
  *Maintainer*: *a backed to compile Lobster directly TO Wasm, which was
  removed because it didn't work as well as just going via C++*. The removed
  backend's own page, `https://aardappel.github.io/lobster/implementation_wasm.html`,
  which search engines still index, returned **404**.
- **Nim: two backend families, the second with fewer features.** verified.
  `https://nim-lang.org/docs/backends.html`: *The Nim compiler supports mainly
  two backend families: the C, C++ and Objective-C targets and the JavaScript
  target*; on the second, *Features or modules that the JavaScript platform
  does not support are not available*, listing manual memory management,
  casts, file management, OS-specific operations, threading and some standard
  modules. The page says nothing on whether the two share an intermediate
  representation (asked; absent).
- **Zig: a C backend among its own, used to bootstrap, counted against LLVM.**
  verified.
  - `https://ziglang.org/news/goodbye-cpp/`, Andrew Kelley, 7 December 2022:
    the committed `zig1.wasm` is converted to C, and *All backends in this
    binary are disabled except for the C backend*; *zig3 and zig4 are
    identical*.
  - `https://ziglang.org/download/0.11.0/release-notes.html`, *C Backend*:
    *Now passing 1652/1679 (98%) of the behavior tests, compared to the LLVM
    Backend*; *This backend is now used for Bootstrapping and is no longer
    considered experimental*.
  - `https://ziglang.org/download/0.15.1/release-notes.html`: the self-hosted
    x86_64 backend default in Debug mode, *Debug compilation is 5 times faster*,
    and it *already passes a larger subset of our 'behavior test suite' than
    the LLVM backend does*, *1984/2008 vs 1977/2008*. These notes do not
    mention the C backend.
- **Koka: C the main backend, JavaScript beside it.** verified.
  `https://github.com/koka-lang/koka`: Perceus *lets Koka compile directly to C
  code without needing a garbage collector or runtime system*; *Optional:
  nodejs if using the Javascript backend*; under *Branches*, *this is Koka with
  the Javascript (and C#) backend which does not use evidence translation*.
- **Go: not a C emitter, so dropped for 2b**; its back-end switch is entered
  under point 3. **Gambit Scheme**: named by search results only, no page
  opened; dropped.

### 2c. An IR claimed independent of its target, and what tested the claim

- **GHC's Cmm, by three backends.** Terei and Chakravarty, §3.1, page 3 read:
  Cmm *is the starting point for the two original code generators, the C
  backend and the NCG, and it also serves as the input to our LLVM backend*.
  verified.
- **Cranelift's IR, by an interpreter run against the native code.**
  `https://github.com/bytecodealliance/wasmtime/blob/main/fuzz/README.md`,
  `cranelift-fuzzgen`: *Generate a Cranelift function and check that it
  returns the same results when compiled to the host and when using the
  Cranelift interpreter; only a subset of Cranelift IR is currently
  supported*. And `differential`: Wasmtime checked against *the `wasmi`
  interpreter, V8 ... or Wasmtime itself run with a different configuration*.
  verified.
- **Pascal-P's P-code, by an interpreter that carried its host.** Pemberton
  and Daniels, *Pascal Implementation*,
  `https://homepages.cwi.nl/~steven/pascal/book/0intro.html`: the compiler
  *produces code, that has come to be called 'P-code', for a hypothetical
  stack-based computer*; *while the compiler was designed to be machine
  independent, the interpreter was written to run on a CDC machine, and so
  reflects many aspects of the CDC architecture, such as the word-length*;
  and to port it, *the interpreter may then be translated by hand into another
  language*, or *a translator from P-code to an available assembly language
  could be written*. verified. The Pascal-P implementation notes themselves
  (Nori et al., ETH Bericht 10) were not opened; **unverified** beyond the
  book's citation of them.

## 3. A written contract for a second implementation

**Goose's sentence stands, and the tree's quotation elides one clause that
bears on a C boundary.** `https://raw.githubusercontent.com/aardappel/goose/master/docs/implementation.md`
(the rendered `blob` page returned only GitHub's chrome), its preamble, under
the line *What an equivalent implementation must preserve.*: *Equivalence
means the same type and lifetime decisions within that supported subset, the
same evaluation, mutation, results and required runtime failures, and the
specified layouts where bytes or C interfaces expose them. It does not require
the same AST, specialization count, stack numbering, optimization thresholds,
generated C text, or diagnostic wording.* `M-qbe-backend.md:16-19` quotes it
with *...* where the page says *and the specified layouts where bytes or C
interfaces expose them*, and calls it a *second implementation*; the page's
word is *equivalent*. verified.

**What the page says tests it.** The whole page was read in five windows
(characters 0 to 499,490) for *equivalen*, *differential*, *second
implementation*, *another implementation*, *oracle*, *conformance*,
*interpreter*, *backend*. The preamble names no test. What it does name,
verified:

- §8 *Testing the analyses*: *the JIT backend runs everything a second way,
  and a sanitizer job runs the generated C under ASan/UBSan*.
- §9.8 *Backends*: *The generated C is the same for every backend; the
  differences measured in `bench/notes.md` come from the backends
  themselves*; *the JIT backend (TinyCC) is for running without a toolchain,
  not for speed*. Goose's *backends* are C compilers (clang, MSVC, TinyCC).
- §6.9 *Text compatibility*: formatting done *rather than from the C library,
  so every backend prints the same text*.
- §10: *The JIT backend refuses programs that use workers or queues*.
- `https://raw.githubusercontent.com/aardappel/goose/master/docs/design/jit_backend.md`:
  *Both modes generate identical C for the program*; *`test/run_tests.py` and
  `samples/run_samples.py` run every program a second time, through this
  backend, and compare its output against the same expected output*; two bugs
  *made a Goose value's text representation depend on the backend, contrary
  to the language's requirements*; and the refusal's cause, *TinyCC's
  in-memory runner rejects any section with `SHF_TLS`*.

So Goose's second way is **the same emitted C through a second C compiler**,
held to the same expected output, not a second emission from its IR; and that
second compiler brought a refusal of its own.

**Other projects that wrote down what two backends owe each other**,
verified:

- **Go 1.7**, `https://go.dev/doc/go1.7`: the new SSA back end for 64-bit x86
  could be disabled with `-ssa=0`, and *If you find that your program compiles
  or runs successfully only with the new back end disabled, please file a bug
  report*: the same observable behaviour, a divergence being a bug.
  `https://go.dev/doc/go1.8`: the back end *is now used for all
  architectures*, and *The temporary `-ssa=0` compiler flag introduced in Go
  1.7 to disable the new back end has been removed in Go 1.8*. Two back ends
  coexisted for one release.
- **Zig**, the 0.11.0 and 0.15.1 notes above: one behaviour-test suite, each
  backend's pass count published against the LLVM backend's.
- **GHC**, Terei and Chakravarty §2.2: *code generated by the NCG is binary
  compatible with code generated by the C backend*.

## 4. Q-C as precedent: how C emitters reached wasm

- **Koka: its C compiled by emscripten.** verified.
  `https://github.com/koka-lang/koka`, *Tasks*: *Compile to WASM (using
  emscripten on the current C backend)*; *Optional: emscripten and wasmtime if
  using the Wasm backend*. `https://koka-lang.github.io/koka/doc/book.html`,
  *News*: *Koka v2.3.2 released, with initial wasm support (use
  `--target=wasm`, and install emscripten and wasmtime)*, 2021-10-15.
- **Cython in Pyodide: its C compiled by emscripten.** verified.
  `https://pyodide-build.readthedocs.io/en/stable/tutorials/c-extension.html`:
  *Cython extensions work the same way — pyodide-build intercepts the C
  compilation step that Cython generates*; the build *Intercepts the `gcc`/
  `cc` call and redirects it to Emscripten's `emcc`*; *No special
  configuration is needed for Cython*.
- **Nelua: its C compiled by emscripten**, its FAQ above: *Nelua can run
  anywhere, including the web (with the Emscripten compiler)*. verified.
- **Lobster: its C++ compiled by emscripten, after its own wasm backend was
  removed.** verified. `https://aardappel.github.io/lobster/implementation.html`:
  *The Wasm implementation does not support the JIT, so you should first
  compile your .lobster code to C++*; *You need the Emscripten toolchain
  installed*; translation to C++ *is necessary for building for mobile/web
  platforms*. And the removal, 2b above.
- **GHC: backends of its own, tech previews.** verified.
  `https://downloads.haskell.org/ghc/9.6.1/docs/users_guide/9.6.1-notes.html`:
  *The WebAssembly backend has been merged*, *a cross-compiler that targets
  `wasm32-wasi`*, *presented in this GHC version as a technology preview*; and
  *The JavaScript backend has been merged*. The 9.14.2 guide's wasm page,
  `https://downloads.haskell.org/ghc/latest/docs/users_guide/wasm.html`:
  *The wasm backend is still a tech preview and not included in the official
  bindists yet*, and *User code can take advantage of JSFFI and C FFI
  together, and make use of third party C/C++ code*. Neither page says how
  wasm is generated from Cmm (asked; absent).
- **Nim: its own JavaScript backend for the browser** (2b). Nim's compiler
  guide, `https://nim-lang.org/docs/nimc.html`, names no emscripten, wasm or
  WebAssembly (searched; none); the emscripten route appears in this sitting's
  search results only on community pages, not opened, so **unverified**.
- **Zig, the inverse direction**, beside M-online-compiler: the compiler
  itself kept as `zig1.wasm` and turned back into C to bootstrap
  (`goodbye-cpp`, 2b). verified.

**Of the six C or C++ emitters read here for this point, four reach the
browser by compiling their emitted code with emscripten** (Koka, Cython,
Nelua, Lobster, the last after removing its own wasm backend); **Nim does it
by a JavaScript backend of its own, and GHC by wasm and JavaScript backends of
its own**, which GHC calls tech previews on both pages read.

## Verdicts on the questions, as precedent reads them

The shared brief asks each seat for an option to adopt and one to refuse. This
seat's are advisory and rest on the pages above, nothing else.

- **Point 1 (§3.2's QBE bullet).** Adopt: a refusal that states its reason and
  dates its reading of QBE, or describes QBE no further than the reason.
  Refuse: the ten lines kept as they are, one of them false in part since QBE
  1.2 and three unsettled by QBE's own pages. A named tool's page drifts: QBE's
  front page and release notes disagree on Windows today, and Lobster's own
  site no longer serves the page of the backend it removed.
- **Q-A (the falsifier).** Precedent speaks to one candidate: *a platform
  with another code generator and no clang*. Of the emitters read here that
  reached the browser, four did it through a C or C++ compiler targeting
  wasm; Nim and GHC did it by backends of their own, and GHC kept its C route
  precisely as the one needing the fewest tools on a new machine. So the
  candidate precedent supports is *a needed program that cannot run for want
  of a C compiler on its target* (CLAUDE.md § 13's compiler-need). The one
  precedent can say nothing about: *a class of defect only two
  implementations find*; no page read reports such a class found by a second
  backend that a second C compiler or an interpreter would have missed.
- **Q-B (the claim).** Adopt: the sentence restated so that an instrument
  holds it, or kept and redeemed by an interpreter of the IR run against the
  binary (Cranelift's `cranelift-fuzzgen` is that instrument, for that
  purpose), **with Pascal-P's warning written beside it**: an interpreter of a
  machine-independent code *reflects many aspects of* the machine it runs on.
  Refuse: *only redeemable by actually building a second backend* kept as
  written; GHC, Cranelift and Goose each tested their claim another way or
  more ways than one.
- **Q-C (width and place).** Adopt: (3), the refusal by property, the shape
  Nelua's FAQ and the Vala reply use (they refuse what would *remove the
  option of using other great compilers*, not a tool by name); with (4)'s
  second emission of C left open, since four of the six emitters read for
  point 4 reached the browser through their C or C++. Refuse: (2), QBE by
  name alone, because a name goes stale where a property does not (point 1),
  and because cproc, M-standalone-compiler's candidate, runs on QBE (its
  README: *At runtime, you will need QBE, an assembler, and a linker*).
- **Q-D (the neighbours).** Goose is the tcc neighbour exactly: the same C
  through TinyCC, every program run twice against one expected output, and a
  refusal TinyCC imposed (`SHF_TLS`). TinyCC's token table on the `mob`
  branch, read on its GitHub mirror (`https://raw.githubusercontent.com/TinyCC/tinycc/mob/tcctok.h`;
  `repo.or.cz` refused the read), names `_Generic`, `_Static_assert`,
  `__typeof__` and `__builtin_types_compatible_p`, and no
  `__builtin_add_overflow` and no `__builtin_classify_type`; `include/tccdefs.h`
  defines neither (read). So for Heroes' C today the tcc route is either a
  second emission or a change to the one emission; the brief's reading stands.
  cproc tests no macOS and no Windows target (its README).
- **Q-E (earlier rulings).** Precedent for recording an end: Go said in the
  next release's notes that its `-ssa=0` switch was gone; Mercury announced a
  deprecation in one NEWS and the removal, with its reason, in a later release
  note. Adopt: a decision issue that names decision 6 as superseded, in the
  same dated form. Refuse: leaving decision 6 standing unanswered. Panel 019's
  mortgage and panel 107's prediction are this project's own and no precedent
  reaches them.

## Prediction

**If a route by which a Heroes program runs in a browser lands by
2027-12-03, it compiles the emitted C with a C compiler that targets wasm, and
is not a wasm code generator from the IR.** Scored on 2027-12-03 by reading
`docs/roadmap/milestones/M-online-compiler.md`, `ROADMAP.md`'s chain and
design.md's Part 7: false if a wasm generator from the IR is what landed; void
if no browser route has landed.

## Framing facts of the briefs, checked

**None found false**, of those this seat could check without a shell:

- `docs/design.md:866-875` holds the QBE bullet, every statement point 1
  lists; `:892-893` and `:5085-5087` name the six emitters; Part 7 item 15
  opens at `:4265`, and `:4262-4264` is the tail of an item on `private` and
  `export` markers, consistent with item 14 being declaration visibility; the
  backend-agnostic sentence is `:632-634` inside §1.11. read.
- Issue 938's two expirations, as the shared brief gives them, agree with
  QBE's pages today: 1.2 added `dbgfile` and `dbgloc`, 1.3 added Windows ABI
  support, and the front page still omits Windows. The issue itself was not
  opened.
- `M-qbe-backend.md:14-22`'s Goose quotation stands; it elides *and the
  specified layouts where bytes or C interfaces expose them* and says *second*
  where the page says *equivalent*. Not false; incomplete on a clause about C
  interfaces.
- `M-standalone-compiler.md:50-52`'s TinyCC token table and `:59`'s cproc
  *needing QBE*: consistent with the pages read (cproc: *At runtime, you will
  need QBE, an assembler, and a linker*).

**One sentence beside the brief's table that today's sources contradict.**
`docs/design.md:893`, in the passage the brief tabulates as `:893-894`, says
*`tcc` is not usable on Apple Silicon*. TinyCC's workflow on its GitHub mirror,
`https://raw.githubusercontent.com/TinyCC/tinycc/mob/.github/workflows/build.yml`,
has a job `test-aarch64-osx` on `macos-15` running `./configure && make && make
test -k`, and GitHub's runner reference,
`https://docs.github.com/en/actions/reference/runners/github-hosted-runners`,
gives `macos-15` as `arm64`. The runs' results were not read here;
`M-standalone-compiler.md:48-50` says ten newest runs passed. Whether TinyCC is
*usable* for Heroes is another question (Q-D); whether it builds and tests on
Apple Silicon, its own CI says it does.

## Condition

This reading changes if any of these is found on a project's own page:

- a C emitter that refused a second backend and later recorded a class of
  defect, or a platform it could not reach, that only a code generator from
  its IR would have given it; the nearest read here, GHC's wasm and JS
  backends, call themselves tech previews;
- a project that redeemed an IR-independence claim by a second backend and
  wrote that an interpreter or a second C compiler would not have found what
  it found;
- QBE's own pages stating that it reads C headers, or that it emits DWARF
  beyond line tables, which would move point 1's rows;
- a primary page on Cfront 4.0, which would settle 2a's one unverified line
  about what followed it.

## Search

**Tools.** WebSearch (standard mode) and WebFetch only; no shell, no
installation, no download beyond what WebFetch saved on its own (the GHC PDF,
above). Every page was asked for the specific sentences its row needed, and a
negative sentence above names the words it was searched for.

**Queries made, in order:**
1. `GHC deprecate -fvia-C C backend removed native code generator LLVM backend release notes`
2. `Terei Chakravarty "An LLVM backend for GHC" Haskell Symposium 2010 evil mangler C backend pdf`
3. `Zig C backend "-ofmt=c" bootstrap zig1.wasm wasm2c release notes self-hosted backends x86 default debug`
4. `Stroustrup cfront generated C portability "Cfront" history exceptions abandoned 1993 HOPL`
5. `Vala compiler valac generates C code only backend GObject FAQ "Vala" second backend LLVM Dova`
6. `Stroustrup "Evolving a language in and for the real world" Cfront exceptions native compilers HOPL-III`
7. `CHICKEN Scheme FAQ why compile to C native code generator backend "Cheney on the M.T.A."`
8. `Cython generates C code only; Cython backend for other targets IronPython .NET backend abandoned; Cython wasm Pyodide emscripten`
9. `nim-lang.org docs nimc emscripten WebAssembly compile Nim to wasm via C backend`
10. `Koka language compiles to C wasm emscripten "--target=wasm" documentation backend JavaScript C#`
11. `cranelift-fuzzgen fuzz target interpreter compare compiled results differential cranelift-interpreter`
12. `Pascal-P compiler implementation notes Nori Ammann Jensen Nägeli Jacobi P-code interpreter portability 1974`
13. `Mercury compiler NEWS removed Erlang backend removed IL .NET backend removed GCC backend high-level C grades`
14. `Gambit Scheme universal backend JavaScript compiles to C Feeley "universal backend" targets`
15. `Lobster language aardappel wasm backend removed C++ backend emscripten implementation notes`
16. `"compiles to C" language FAQ "no plans" native backend LLVM backend "why not LLVM" C code generation only`

**Pages opened** (all 2026-12-03): QBE's front, releases, 1.3 notes, IL,
LLVM comparison, docs, users and code pages, and its cgit (`tree/`,
`tree/tools`, `tree/README`, `log/`, `main.c`, `emit.c`, `parse.c`,
`arm64/abi.c`, `arm64/targ.c`, `tools/abifuzz.sh`); GNU `as`'s `.loc`; cproc's
README; acwj's chapter 63; Goose's `implementation.md` (raw, five windows) and
`docs/design/jit_backend.md`; Ian Lynagh's 2010 post; GHC 9.14.2's
`codegens.html` (twice) and `wasm.html`; GHC 9.6.1's notes; Terei and
Chakravarty pages 1-3; Zig's `goodbye-cpp`, 0.11.0 notes (two windows) and
0.15.1 notes; the Vala list reply (three readings) and Vala's compiler guide;
Stroustrup's FAQ (twice); the Computer History Museum's C++ collection;
CHICKEN's FAQ; the 2011 cython-devel post; Pyodide's C-extension tutorial;
Nim's `backends.html` (twice), `nimc.html` and `faq.html`; Koka's README and
book; Wasmtime's fuzz README; Pemberton and Daniels's introduction; Mercury's
2020 review post, 22.01 notes and Peter Wang's post; Go's FAQ, 1.7 and 1.8
notes; Lobster's `implementation.html` and discussion 339; Nelua's FAQ; V's
FAQ; TinyCC's `tcctok.h`, `include/tccdefs.h`, workflow directory and
`build.yml` on the GitHub mirror; GitHub's runner reference.

**Pages that did not open, and are not cited for content:**
`https://c9x.me/compile/release/qbe-1.2.html` (404); Goose's rendered `blob`
page (chrome only; the raw file was read instead); the GHC paper through
WebFetch (undecoded; read from the copy WebFetch saved);
`https://repo.or.cz/tinycc.git/blob_plain/HEAD:/tcctok.h` (refused by the
host's bot wall; the GitHub mirror was read instead);
`https://aardappel.github.io/lobster/implementation_wasm.html` (404);
`https://www.softwarepreservation.org/projects/c_plus_plus` (a redirect,
followed to the Computer History Museum's host).

**Named in search results and not opened, so nothing above rests on them:**
Wikipedia's Cfront, Chicken and Mercury articles; Stroustrup's HOPL-II and
HOPL-III papers; the Pascal-P implementation notes at ETH; the 2019 Nim
emscripten mailing-list post and community tutorials; Gambit's pages; the
Wasmtime Zulip thread; the CLIR paper; the Debian-hosted old CHICKEN FAQ.

**What a sentence about absence rests on.** *No project's page says C will
stay its one route for ever* (2a) rests on the sixteen queries above and the
FAQs and lists opened: CHICKEN, Cython, Nim, Vala, Nelua, V, cfront's pages.
A project outside that vocabulary (a C emitter whose name none of these
queries reached) may have said it; that is a question, not a finding.
