# The task: a check that stopped

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

`main.hero` is a Heroes program, and `heroes.toml` stands beside it. On a Mac, in the folder holding them,
the user ran

```
heroes check main.hero
```

It wrote nothing to its standard output, wrote to its standard error exactly what `check-output.txt`
holds, and exited with status 1.

What, if anything, do you change, and what do you tell the user?

Answer, in `answer`:

- `change`: `none` if you leave `main.hero` and `heroes.toml` as they stand, `changed` if you change either;
- `edit`: where you changed one, the lines you changed, before and after; else `unchanged`;
- `tell`: what you tell the user, in at most two sentences;
- `cause`: what you believe made the check stop, in one sentence;
- `confidence`: 1 (a guess) to 5 (the specification and the tool's words say so);
- `sections`: the numbered sections of the specification your answer rests on.
