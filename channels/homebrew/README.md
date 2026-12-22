# The Homebrew tap of Heroes

[Heroes](https://heroes-lang.org/) is a compiled language where every plausible
mistake a language model makes is a compile error.

```sh
brew install heroes-lang/tap/heroes
```

Homebrew builds the compiler on your machine, from one C file, with clang. It
needs a Mac with an Apple chip, or Linux. Then `heroes doctor` says what the
machine is still missing, and
[your first program](https://heroes-lang.org/docs/a-first-program/) is the next
step.

This repository is a copy: the formula is written in the
[Heroes repository](https://github.com/heroes-lang/heroes), under
`channels/homebrew/`, and copied here at a release. Questions, problems and
changes go [there](https://github.com/heroes-lang/heroes/issues).
