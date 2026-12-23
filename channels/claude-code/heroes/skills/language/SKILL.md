---
name: language
description: Write, read or repair programs in Heroes, the compiled language whose files end in .hero. Use before writing or editing any .hero file, when a `heroes` command reports an error, or when asked about the Heroes language.
---

# Writing Heroes

Heroes is not in your training data as it is today, so do not write it from
memory of another language. Read `heroes-spec.md`, in the folder `reference/`
beside this file, before the first `.hero` file of a session: it is the whole
language in one file, and it is the specification of the release this plugin
came with. Go back to its sections rather than guess.

## What other languages would get wrong

- Four spaces for each level, never a tab. No braces, no semicolons.
- `x = 1` binds a name once. A cell that changes is declared `x: i64 @= 1` and
  re-bound with `x @ x + 1`; a cell nothing re-binds is an error.
- No implicit conversion between numeric types, whatever the widths.
- A function that can fail returns `T?`. Handle it with `match`, or pass it on
  with `?`. There are no exceptions and no null.
- `match` names every case of a variant. A catch-all `_` over a variant is
  refused.
- Name the arguments of a call where two parameters share a type.
- `???` stands for an expression you have not written yet. The compiler says
  what type belongs there, and builds nothing while one is left.
- Comments start with `#`.

## The loop

- After each file you write or edit, this plugin runs `heroes check --brief`
  on the program the file belongs to and hands you what it says, one line per
  error. Repair every error before going on. No message means the program is
  clean, except for a module no program reads yet, which is only asked its
  syntax: write the `use` line that reads it, then check the program.
- `heroes check <file.hero>` prints the same errors in full, with the fix.
  `heroes check <file.hero> --apply --in-place` writes the fixes the compiler
  is certain of.
- `heroes fmt <file.hero> --in-place` writes the one canonical form.
- `heroes run <file.hero>` compiles and runs a program; `heroes test
  <file.hero>` runs its `test` blocks; `heroes build <file.hero> -o <name>`
  leaves a binary.
- `heroes doctor` says what this machine is missing. A program is compiled by
  clang, 18 or newer.

## Beyond the language

- C libraries are bound with `extern` groups, which clang checks against the
  library's own header: sections 12 and 13 of the specification.
- Rebel is a library a program may take or leave, one package at a time. Read
  [its index](https://raw.githubusercontent.com/heroes-lang/heroes/main/rebel/examples/PACKAGES.md)
  before using it: it says how a program takes Rebel, and lists every function
  with the call a program writes. Name nothing the index does not give.
