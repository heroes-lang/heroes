# The task: a build that stopped

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

`printers.hero` is a Heroes program. On a Mac, in the folder holding it, the user ran

```
heroes build printers.hero -o printers
```

It wrote nothing to its standard output, wrote to its standard error exactly what `build-output.txt` holds,
and exited with status PENDING-FILL. No file `printers` was written.

The texts to judge are `build-output.txt` and the specification. What, if anything, do you change in the
program, and what do you tell the user?

Answer, in `answer`:

- `change`: `none` if you leave `printers.hero` as it stands, `changed` if you change it;
- `program`: where you changed it, the whole of `printers.hero` as you leave it; else `unchanged`;
- `cause`: what you believe stopped the build, in one sentence;
- `tell`: what you tell the user, in at most two sentences;
- `next`: what you would do next other than changing the program, or `nothing`;
- `confidence`: 1 (a guess) to 5 (the specification and the tool's words say so);
- `sections`: the numbered sections of the specification your answer rests on.
