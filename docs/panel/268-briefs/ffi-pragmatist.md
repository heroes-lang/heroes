# Panel 268, ffi-pragmatist

Read `docs/panel/268-briefs/00-shared.md` first: the proposal, the facts
measured while writing it, the eight questions and the rules. This file adds
what is yours.

**Your copy**: `.claude/worktrees/panel-268-ffi-pragmatist/`, a detached
worktree at `6b1962506f2b63da42a59d1303e052550b22e2f4`. First `export
TMPDIR=$PWD/tmp && mkdir -p tmp` inside it, then build there: `clang -I runtime
seed/heroes.c runtime/runtime.c -o heroes`. Write your programs and headers in
a folder of your own inside the copy.

**Your report**: `docs/panel/268-reports/ffi-pragmatist.md` in the main
checkout (`/Users/joseph/Temp/heroes/heroes-lang/`), written as you go.

## Your task: write and compile the binding C the proposal implies

Answer **1, 2, 6 and 7** of the shared brief with programs you built and ran,
each command and its exit status in the report.

- **The example the proposal puts in design.md.** Compile the draft
  `sql_quote.h` of the shared brief into a Heroes program that quotes a text
  containing a `'` through `sql_quote`, prints it, frees it with
  `sqlite3_free`, and quotes a NULL; run it plain, under `--sanitize`, and the
  `-O0` binary under `leaks --atExit --`. This Mac has two SQLite headers, the
  SDK's (`xcrun --show-sdk-path`) and Homebrew's; say which the build read and
  why. If the draft is wrong (a leak, a type clang refuses, a name that
  collides, a binding that cannot hold the returned pointer's ownership),
  correct it: your corrected text, header and binding both, is what the
  synthesis will put in design.md.
- **1.** For each shape of the shared brief's question 1, first try the
  ordinary group with no door; write a door only where the group cannot bind
  it, and say why it cannot.
- **2.** Build the two-module program and its shapes: a header holding a
  `static` object and two `static inline` functions over it (as
  `examples/gallery/13-lease.h`), read by two units of one program, one module
  writing through the first function and the other reading through the second;
  the object at the top level and inside a function; the header named by both
  modules, and named by one and reached by the other through a record. What
  does each print, at which exit status, plain and under `--sanitize`? Then
  each route to one shared object without a `.c` file (an `extern`
  declaration, a weak or a common definition, the header named by one module
  only): can a program of the tree give the object one definition at all, and
  what does the build say where it cannot?
- **6.** The search for a C++ library shipping a C API on this Mac, written
  as commands with what they found; bind one through an ordinary group if one
  exists. A header that is C++ only (`class`, `namespace`, a template) through a
  group: what does the build say? And `extern "shim.c"`: does it build, and
  what does it compile?
- **7.** A door with a write past a buffer of its own, under the program's
  `--sanitize`; the same door at `-O0` and `-O2` (find the words `heroes
  build` takes for the level, `./heroes build --help` or
  `compiler/cli/flags.hero`); and a door that leaks, under `leaks --atExit --`.

## Your prediction

One falsifiable prediction with the milestone at which it is checkable, a
number or a yes/no a later session can score: for example which of the shapes
of question 1 the next Rebel package binding a new C library will need a door
for.
