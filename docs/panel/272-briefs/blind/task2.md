# The task: one machine, two programs

You have the specification of the language Heroes (`spec.md`). Nothing else is yours: no other file of this
folder but those this task names, no tool but Read and Write.

`clock.hero` and `printers.hero` are Heroes programs in this folder, and each builds and runs on most Macs.
On one Mac, in the folder holding them, the user ran `heroes build printers.hero -o printers`, which
stopped at status 2 and wrote no file: the tool said that the member of the language's platform layer that
printing needs, `hero_printing`, does not compile on that machine. Nothing about that machine is changed
afterwards.

On that same Mac, in the same folder, the user now runs

```
heroes build clock.hero -o clock
```

The text to judge is the specification. What do you expect this build to do, and what do you tell the user?

Answer, in `answer`:

- `clock`: `builds` if you expect `clock` to be written and the build to exit 0, `stops` if you expect it to
  stop without writing `clock`, `unstated` if the specification does not say;
- `why`: the sentences of the specification your answer rests on, quoted, or `none`;
- `tell`: what you tell the user before they run it, in at most two sentences;
- `confidence`: 1 (a guess) to 5 (the specification says so);
- `sections`: the numbered sections of the specification your answer rests on.
