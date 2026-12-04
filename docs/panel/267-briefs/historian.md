# Panel 267, historian (read 00-shared.md first; rewritten 05:20 after the critic's first pass)

Advisory. Every precedent verified on the web with its source, marked
`verified` or not. How do command lines hand a value that opens with a dash:
POSIX's Utility Syntax Guidelines (the `--` delimiter), GNU `getopt_long`
(`--name=value`, an optional argument's `=`) and `getopt`'s short options
(`-ofile`, and `-o=x` read as the value `=x`), Go's `flag` package
(`-flag=value`, and how it treats `-flag -x`), Rust's clap
(`allow_hyphen_values`), Python's argparse (its documented trouble with values
that look like negative numbers or options), git's own options
(`--message=-x`), and what went wrong with each (a value taken as a flag, a
flag taken as a value). Which of routes (a) to (h) each one is. And the
project's own precedent, which the first brief did not name: Rebel's `flags`
already reads `--name=value` and takes the next argument whatever it is
(`rebel/library/0.1.0/files/flags.hero`, header lines 1-16), and panel 016
(`docs/panel/016-command-surface.md`, lines 50-62) refused `--dump=<stage>`:
say whether a tool that ships two readers of one command line, by two rules,
has precedent and what it cost. The coordinator writes out your report from
your final message if you cannot write it, to
`docs/panel/267-reports/historian.md`.
