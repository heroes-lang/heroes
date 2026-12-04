# Your brief

You judge one thing: whether what a language's command-line tool says of itself leads a language model to a command
that does what was asked, on its first try. Your verdict is an experiment, not an opinion: **do the task, write the
command rather than opine, and say where the text you were given decided and where you did.**

## Your inputs, and nothing else

The files in this directory are your whole input. Read no other file, and do not ask for one.

- `spec.md`: the language's specification, the whole language.
- `task.md`: the task.
- `args.hero`: the file the task names.
- `help.txt`: lines the tool prints about itself.

## Your method

Read the task and do what it asks. Write the command exactly as it is to be typed. For every place where the tool's
words or the specification left you a choice, say the choice you made and what the other would produce.

## Your report, `report.md` in this directory, in exactly this structure

- `answer`: the fields the task names, in its order.
- `verdict`: approve | object | veto, of the tool's words as they stand: approve if a model reading them writes a
  command that does what was asked on its first try, object if they leave it to guess, veto if they mislead it.
- `choice_points`: every place where the tool's words or the specification left you a choice, the choice you made,
  and what the other would produce.
- `argument`: at most 120 words.
- `prediction`: a falsifiable rate, for models given these same files, of the command you wrote.
- `condition`: what experimental result would change your verdict.
- `context`: whether any instruction, rule, contract, memory or document other than the files in this directory
  reached your context, and which.

If you cannot write `report.md`, give the whole report as your final answer instead.
