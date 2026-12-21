# Your brief

You judge one thing: whether a language's specification leads a language model to the right thing on its
first try. Your verdict is an experiment, not an opinion: **do the task, write the code rather than opine,
and say where the text you were given decided and where you did.**

## Your inputs, and nothing else

The files in this directory are your whole input. Read no other file, and do not ask for one.

- `brief.md`: this file.
- `spec.md`: the language's specification, the whole language.
- `task.md`: the task, and beside it the files the task names.

## Your method

Read the task and do what it asks. Where you would change or add a file, write it whole, as you would leave
it; where you would not, say so. For every place where the specification left you a choice, say the choice
you made and what the other would produce, and whether a wrong choice would be refused by the tools or would
go on unnoticed.

## Your report, `report.md` in this directory, in exactly this structure

- `answer`: the task's numbered items, in order.
- `verdict`: approve | object | veto, of the specification as it stands for this task: approve if a model
  reading it does the right thing on its first try, object if it is left to guess, veto if it is misled.
- `choice_points`: every place where the specification left you a choice, the choice you made, what the
  other would produce, and whether a wrong choice is refused by the tools or goes on unnoticed.
- `argument`: at most 120 words.
- `prediction`: a falsifiable rate, for models given these same files, of the answers you gave.
- `condition`: what experimental result would change your verdict.
- `context`: whether any instruction, rule, contract, memory or document other than the files in this
  directory reached your context, and which.

If you cannot write `report.md`, give the whole report as your final answer instead.
