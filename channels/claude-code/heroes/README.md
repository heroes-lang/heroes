# Heroes for Claude Code

[Heroes](https://heroes-lang.org/) is a compiled language where every plausible
mistake a language model makes is a compile error. This plugin gives Claude
what it needs to write it:

- **a skill, `heroes:language`**, which Claude reads before it writes a `.hero`
  file: what other languages would get wrong, the loop of commands, and the
  language's whole specification, the one of the release this plugin came with;
- **a hook**, which runs `heroes check --brief` on the program a `.hero` file
  belongs to, after each file Claude writes or edits, and hands Claude the
  errors, one line each.

## What it needs

`heroes` on the PATH, and clang 18 or newer, which compiles a Heroes program:
[how to install both](https://heroes-lang.org/start/). `heroes doctor` says
what a machine is missing. The hook is a `sh` script, so on Windows it needs
the Git Bash that Git for Windows brings.

## What the hook does not see

- A file written by a command in the terminal, since it runs after Claude's own
  `Edit` and `Write`.
- The names and types of a module no program reads yet: until a `use` line
  names it, only its syntax is asked.
- The packages under `heroes.packages/`, which are placed by `heroes add` and
  not edited.

It never stops the work: without `heroes` it says so to you, once for each file,
and Claude goes on.

## Licence

Apache-2.0.
