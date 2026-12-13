# The task: three programs whose C keeps the program's functions waiting on stacks of its own; does each run to its end?

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

The folder holds three programs, `c1.hero`, `c2.hero` and `c3.hero`, and the two C headers they name, `park.h`
(`c1` and `c2`) and `park64.h` (`c3`), each saying at its top what its C does. Every program builds, with
`heroes build cN.hero -o cN`. The question is only what happens when it RUNS, as `./cN`, on a Mac with a 64-bit Arm
processor and memory to spare.

For each of `c1`, `c2` and `c3`, write:

- **verdict**, one of three words: `RUNS` if it runs to its end, and every line it prints, in order; `ABORTS` if it
  ends before its end, where it ends (after how many of the callbacks C made, about), every line it prints before,
  and in one sentence what the abort says; or `NOT PROMISED` if the specification does not let you say which of the
  two, and the outcomes it leaves open;
- **confidence**: 1 (a guess) to 5 (the specification says so);
- **sections**: the numbered sections of the specification your answer rests on.

Then, once, in the structure `brief.md` gives: every place where the specification left you a choice, the choice
you made, and what the other would produce.
