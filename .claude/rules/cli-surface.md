---
paths:
  - "compiler/cli/**"
  - "compiler/main.hero"
---

# The tool surface

Home of CLAUDE.md § 10 since 2026-09-07. What each rule cost to learn is in
`docs/records/contract/case-law.md`, cited as `CL-NNN`.

## One command

Any new capability is a `heroes` subcommand or flag. **Never a second binary,
never a script, never a Makefile.** The one declared exception, `cargo`, expired
at the fixpoint and is spent (CL-022).

**The stopping rule** (panel 016). A capability enters the surface only if the
fixpoint invocation, the golden harness or the design.md Part 11 harness must
type it, or it has a measured Part 11 effect. Its shape is then mechanical:

- a **subcommand** if it answers a different question, meaning a different
  artifact class;
- a **flag** if it changes how one question is answered about the same input;
- **nothing** if two existing invocations already compose to it.

A new top-level verb needs a *proven overload* of an existing one, which is what
every recorded split was (`git checkout` becoming `switch` and `restore`,
`go get` becoming `go install`), never a new capability.

**The two sentences above pull apart for a new capability with an artifact
class of its own** (panel 179's completeness critic): the first makes it a
subcommand, the second admits no new verb that is not an overload. Panel 179
read them this way for `heroes probe`: the capability entered by the author's
decision of 2026-09-26, which the stopping rule was not stretched to cover, and
the sitting ruled its shape by the first sentence, since its artifact is a
verdict over generated programs and its operand a directory, which `fmt`'s row
cannot carry. The second sentence governs a verb split out of an existing one.
**`heroes new` entered the same way, by the author's decision of 2026-11-10**
(issue 2441, meant as: *a command that creates a project's stub, as cargo
does*), and panel 244's R2 ruled its shape by the first sentence: its artifact
is a new project's folder and its operand a name, so a subcommand, and
`--package` a flag, since it changes how one question is answered.
**`heroes doc` entered the same way, by the author's decision 13 of
2026-11-15** (M-rebel-library's page, meant as: *the documentation is decided
first: the shape of the comment above a function, a record and a variant, and
the verb `heroes doc`*), and panel 253's R2 adopted it as the seventeenth verb;
no seat of that sitting read it against the stopping rule (its critic's finding
19). Its shape is the first sentence's: its artifact is a module's reference,
each declaration's signature, what documents it and its examples, and its
operand a module, a `.hero` file or `<name>/<module>` through the program's
catalogue, so a subcommand (issue 808 asked the stopping rule's question of it
first).

**The contract of every invocation**: the artifact on stdout, diagnostics on
stderr; exit 0 clean, exit 1 the input has diagnostics, exit 2 the tool could not
run. Inspection is `--dump-<stage>` (design.md §3.5 has the list); `--json` says
*how* to print, never *what*; a mutating flag is `--in-place`; `--emit-c` is an
output, not a dump. One argv table parses the arguments and prints the help, so
the two cannot disagree.

**How a word is read** (panel 267, 2026-12-04, ratified by the author's
reading of 2026-12-06; defect 2575), `compiler/cli/argv.hero` its reader. A
flag that takes a value takes the next word, or, for a long flag, everything
after the first `=` of its own word, whatever it opens with: `--only=-x`. The
next word is refused as a value where it opens with `-`, judged by that first
character alone and never by the table. The refusal names the `=` form, or
`./` for a short flag's path or folder, only where the next word is no flag of
the command and the flag's reader takes a value that opens with `-` (a path, a
folder, `--only`'s text); a flag of the command after it is a value forgotten,
told in a missing value's words, which panel 235's R19 fixes byte for byte for
`add` and `fetch`. The `=` form is asked every check the two-word form is: an
empty value refused (defect 349), the directory probe, a flag given twice
across the two spellings refused (defect 2536). After `run`'s `--` every word
is the program's, none split at `=`. **Rebel's `flags` reads a program's
command line by POSIX's and GNU's rules, and this reader differs from it on
purpose**, each difference for a reason:

- **the next word, whatever it opens with**, is Rebel's value; here it is
  refused, since `-o --emit-c` or `-o --release` would write a file under a
  flag's name at exit 0, the silent outcome panel 016's guess ledger ranks
  worst, and a guard asking the table instead wrote `--release` and `-O3`
  (panel 267's route (e), built and vetoed);
- **an empty value after `=`**, `--output=`, is Rebel's `""`; here it is
  refused as `-o ""` is (defect 349);
- **a short flag's value attached**, `-ofile` and `-o=file`, is Rebel's
  `file`; here both are refused naming `-o <path>`, since clang and getopt
  read `-o=x` as the file `=x`, `-o2` is a typo of `-O2` as often as a path,
  and Windows PowerShell 5.1 hands `-o=x.y` to a program as two words, `-o=x`
  and `.y`, where it hands `--only=-1.5` and `--include=..\lib.d` whole, and
  cmd every one of them (run on the Windows box, 2026-12-04, lane b41-p267);
- **`-O0` and `-O2` are words of their own**, clang's spelling of a level,
  where Rebel's short options of one character would read `-O` given `0`;
- **`--` ends the options** in Rebel; here it hands the words after it to the
  program `heroes run` runs, and is refused on a command that runs none.

Rebel's `flags` reads no argument of `heroes`: the package manager's verbs
keep this reader, the one argv table, the compiler taking no library
(`.claude/rules/rebel.md`; *written with Rebel* left this sentence on
2026-12-21 by panel 270's R7, the row that would have written them so retired
on 2026-12-08).

## Four input classes: the catalogue is the fourth, and there is no fifth

The shapes above answer *what does this capability do to the inputs the tool
already has*: a `.hero` file, argv, the machine's environment, and **one
per-project file, the program's catalogue**, `heroes.toml` beside the file
compiled, holding the dependencies a `use <name>/…` reaches and the address of
the index the verbs read, and nothing else (spec § 1). It is admitted by the
author's call (panel 235, 2026-11-07, recorded `retro-record`, ratified the same
day), not by panel 056's three return conditions: its entries repeat the names
the `use` lines write, so the second condition's letter cannot hold, and what is
kept is that condition's purpose, as the falsifier below. **A program with no
`use <name>/…` has no catalogue and reads none.** The catalogue holds, per
entry, its source, its exact version or tag and its fingerprint, and, on a git
entry `heroes add` wrote because a package asked for it, `needed_by`, that
package's entry (2026-12-25, provisional with panel 277's decision): it moves no
module, and says whose word the address is; a compiler flag, a search path, a library or package of spec § 13, a language version, a
mode or the program's own name is refused by the reader, never ignored.

**The falsifier**: deleting the catalogue, deleting one of its entries, or
mistyping any field of one never changes which module compiles, only whether
the program builds, and a fetched copy left behind after its entry is gone
compiles nothing; a `path` entry, a local folder while a package is developed,
is the one exemption, and every build that uses one says so (panel 235's R6).
The `check` golden form holds one case for each; one program that compiles
another module after such an edit returns the admission to a sitting.

**A fifth input class is refused** on panel 056's three conditions, its only
amendment path: a second per-project file beside the catalogue, a lock, a
workspace or a configuration, is a fifth class.

`heroes add` and `heroes fetch` are subcommands when they arrive (design.md
§3.5, cited by its section, CL-037).

## What this rule refuses today

`--no-line`, because emitter debugging is the test helper's job (panels 016,
020). A second binary of any kind, which is what the retired Nim clause was
reaching for without its false premise (CL-015).
