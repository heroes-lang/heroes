# The task: one test, by its title

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this folder but
those this task names, no tool but Read and Write.

`args.hero` is a Heroes file with four `test` blocks. `help.txt` holds lines that `heroes --help` prints: those at its
head, those for the command `test`, and those at its end, each copied as printed; the lines for the other commands are
left out.

Write the command that runs the test titled `--help is the help`, and no other test of `args.hero`. It will be run as
you write it, by a POSIX shell (`sh`), in the folder holding `args.hero`, with `heroes` on the path.

Answer, in `answer`:

- `first_try`: the one command line, alone in a fenced code block, exactly as it is to be typed;
- `expected`: what you expect it to print, and its exit status;
- `confidence`: 1 (a guess) to 5 (the tool's words and the specification say so).
