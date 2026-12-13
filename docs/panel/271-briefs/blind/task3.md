# The task: a program that fetches a package binding a C header's values; does it build?

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

A package, `kbd`, binds a keyboard library's header. Its two files are `kbd.hero`, its one module, and `keys.h`, the
header that module binds, which says at its top what it holds. Its author developed and tested it in a program of
their own whose catalogue named it by a `path` entry, and there the program `main.hero` of this folder built and,
run, printed `66`, `256`, `0.25`, `6` and `200`, one a line. The author then published those two files, unchanged,
as version `1.0.0` of `kbd`.

The program `main.hero` of this folder is that same program, now in a project of its own. Its catalogue,
`heroes.toml`, names `kbd` by `version` and `sum`, and `heroes fetch` has placed version `1.0.0`, those two files,
where the build reads it. It is built with `heroes build main.hero -o main`, on a Mac with a 64-bit Arm processor,
the header's C library needing nothing to be linked.

Write:

- **build**: `BUILDS` or `REFUSED`; if refused, each line of `kbd.hero` it refuses and, in one sentence each, why;
- **run**, where it builds: every line `./main` prints;
- **change**: where it is refused, the smallest change to the package's two files after which this program builds
  and prints what it printed for the author, written out exactly; `none` where it builds;
- **confidence**: 1 (a guess) to 5 (the specification says so);
- **sections**: the numbered sections of the specification your answer rests on.

Then, once, in the structure `brief.md` gives: every place where the specification left you a choice, the choice
you made, and what the other would produce.
