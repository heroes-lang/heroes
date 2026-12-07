# Panel 268, compiler-engineer

Read `docs/panel/268-briefs/00-shared.md` first: the proposal, the facts
measured while writing it, the eight questions and the rules. This file adds
what is yours.

**Your copy**: `.claude/worktrees/panel-268-compiler-engineer/`, a detached
worktree at `6b1962506f2b63da42a59d1303e052550b22e2f4`. First `export
TMPDIR=$PWD/tmp && mkdir -p tmp` inside it, then build there: `clang -I runtime
seed/heroes.c runtime/runtime.c -o heroes`. If a question needs the compiler
changed, `./heroes build compiler/main.hero -o heroes-next` inside the copy; say
what you changed and why, and leave no change anywhere else.

**Your report**: `docs/panel/268-reports/compiler-engineer.md` in the main
checkout (`/Users/joseph/Temp/heroes/heroes-lang/`), written as you go.

## Your questions

Answer **2, 3, 4, 5 and 8** of the shared brief, citing files and line numbers
of `compiler/` and `runtime/` for every claim about what the compiler does, and
a program you built and ran for every claim about what a program does.

- **The adopted sentence.** Is the coordinator's draft true of the compiler:
  which units read a group's header (`compiler/emit/unit_plan.hero` and the
  modules the shared brief lists beside it)? If it is not, write the sentence
  that is.
- **2, from the compiler's side.** Every place the header is compiled: each
  unit that reads it, the check units and probes (`compiler/cli/units.hero`,
  `compiler/cli/header_types.hero`), the one-file emission (`compiler/cli/one_file.hero`).
  Then build the two-module program and its shapes and run them. Panel 202's
  C1 and C2 (`compiler/cli/two_ways.hero`, `compiler/cli/defined_twice.hero`):
  do they see a `static` object at the top level, inside a function? If the
  copy is per unit and a program can observe it, say what closes it at the
  cost you measure: a refusal (of what, and how the compiler finds it,
  including the object inside a function), a rule the header must follow, or a
  reason it is not a hole. Run the census the question asks.
- **3.** Defined against declared, a runtime name and a mangled name; on this
  Mac and, with `clang -fsyntax-only --target=x86_64-pc-windows-msvc`, for
  Windows. Read `.claude/rules/generated-c.md` for the mangler's rule.
- **4.** `--emit-c` on Q2's program: one copy or two, against `build`.
- **5.** How the compiler resolves and compiles a header a package's group
  names (`compiler/cli/package_stand_in.hero`, `compiler/cli/package_units.hero`,
  `compiler/cli/shadowed_own.hero`, and `compiler/module/` as far as you need),
  and whether a package's door is compiled differently from a program's. Then
  say what design.md line 594 should read.
- **8.** An unused plain `static` function in a group's header, and a door
  clang warns about: find where the build sets its warning words for a
  header's region (`compiler/emit/header_region.hero` and
  `compiler/cli/flags.hero` are where to start) and cite them.

**For the record, not for adoption**: where would route (b), a `compile
"shim.c"` clause, land in the compiler (the grammar of a group's head line,
the build's link step, the cache key), and how many modules would it touch?
Count from the tree; do not build it.

## Your prediction

One falsifiable prediction with the milestone at which it is checkable, a
number or a yes/no a later session can score: for example how many tracked
programs would need a door under the adopted text that do not have one today,
or whether the first program needing a C++ library arrives before a named row
of the chain.
