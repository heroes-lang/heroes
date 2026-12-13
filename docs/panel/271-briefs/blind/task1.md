# The task: three programs that use a package over a C handle; does each build, and how does it end?

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

The folder holds three programs, `u1.hero`, `u2.hero` and `u3.hero`, and their catalogue, `heroes.toml`, which
names one package, `slots`, by a `path` entry. The package's files are `slots/slot.hero`, its one module, and
`slots/slot.h`, the C header that module binds, which says at its top what its C does.

Each program is built alone, from this folder, with `heroes build uN.hero -o uN`, and, where that succeeds, run as
`./uN`, on a Mac with a 64-bit Arm processor. Nothing else is written or changed.

For each of `u1`, `u2` and `u3`, write:

- **build**: `BUILDS` or `REFUSED`; if refused, the line of which file it refuses and, in one sentence, what the
  refusal says;
- **run**, where it builds: `RUNS` and every line it prints, in order; `ABORTS`, where it ends (at which call of
  which file) and every line it prints before; or `NOT PROMISED` and the outcomes the specification leaves open;
- **confidence**: 1 (a guess) to 5 (the specification says so);
- **sections**: the numbered sections of the specification your answer rests on.

Then, once, in the structure `brief.md` gives: every place where the specification left you a choice, the choice
you made, and what the other would produce.
