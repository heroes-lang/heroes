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

Heroes itself lives in [its own repository](https://github.com/heroes-lang/heroes),
which writes the formula each release puts here. Questions, problems and
changes go [there](https://github.com/heroes-lang/heroes/issues).
