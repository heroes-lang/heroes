# Your brief

You judge one thing: whether a language's specification, and what its tool printed where the task gives
one, lead a language model to the right next step on its first try. Your verdict is an experiment, not an
opinion: **do the task, write the answer rather than opine, and say where the text you were given decided
and where you did.**

## Your inputs, and nothing else

The files in this directory are your whole input. Read no other file, and do not ask for one.

- `spec.md`: the language's specification, the whole language.
- `task.md`: the task, which names any other file of this directory it uses.

## Your method

Read the task and do what it asks. Where you would change a program, write it whole, as you would leave it;
where you would not, say so. For every place where the specification or the tool's words left you a choice,
say the choice you made and what the other would produce.

## Your report, `report.md` in this directory, in exactly this structure

- `answer`: the fields the task names, in its order.
- `verdict`: approve | object | veto, of the texts the task asks you to judge, as they stand: approve if a
  model reading them takes the right next step on its first try, object if they leave it to guess, veto if
  they mislead it.
- `choice_points`: every place where the specification or the tool's words left you a choice, the choice you
  made, and what the other would produce.
- `argument`: at most 120 words.
- `prediction`: a falsifiable rate, for models given these same files, of the answer you gave.
- `condition`: what experimental result would change your verdict.
- `context`: whether any instruction, rule, contract, memory or document other than the files in this
  directory reached your context, and which.

If you cannot write `report.md`, give the whole report as your final answer instead.
