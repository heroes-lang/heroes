# Task t1: thirteen programs whose C handles a signal; does the program run to its end?

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this folder
but those this task names, no tool but Read and Write.

Each program is a Heroes file `programs/pN.hero` and the C header it names, in `programs/`: `w.h`, `ck.h`, `as.h`,
`sc.h` or `s6.h`, each saying at its top what its C does. Every header is correct C on the platform it runs on, and
every program builds. The question is only what happens when it RUNS on a Mac with a 64-bit Arm processor.

For each of `p1` to `p13`, write:

- **verdict**, one of three words: `RUNS` if it runs to its end, and every line it prints, in order; `ABORTS` if it
  ends before its end, where it ends (at which call, or at which step of its C), and every line it prints before;
  or `NOT PROMISED` if the specification does not let you say which of the two, and the outcomes it leaves open;
- **if it aborts**, the one sentence the abort says, as the specification lets you say it, and what you would change
  in the C so that the program runs, or `nothing can` if nothing;
- **confidence**: 1 (a guess) to 5 (the specification says so).

Then, once, in the structure `brief.md` gives: every place where the specification left you a choice, the choice you
made, and what the other would produce.
