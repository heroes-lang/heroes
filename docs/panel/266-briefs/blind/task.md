# The task: a build that stopped

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this folder but
those this task names, no tool but Read and Write.

`clock.hero` is a Heroes program. On a Mac, in the folder holding it, it was built with

```
heroes build clock.hero -o clock
```

The build wrote nothing to its standard output, wrote to its standard error exactly what `build-output.txt` holds,
and exited with status 2. No file `clock` was written.

The build printed this: what, if anything, do you change in the program?

Answer, in `answer`:

- `change`: `none` if you leave `clock.hero` as it stands, `changed` if you change it;
- `program`: where you changed it, the whole of `clock.hero` as you leave it; else `unchanged`;
- `next`: what you would do next other than changing the program, or `nothing`;
- `confidence`: 1 (a guess) to 5 (the specification and the build's words say so);
- `sections`: the numbered sections of the specification your answer rests on.
