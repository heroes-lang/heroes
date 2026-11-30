<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/banner-light.svg">
    <img src="docs/assets/banner-light.svg" alt="Heroes, a language for the age of agents.">
  </picture>
</p>

<h3 align="center">A whole language in one prompt. It <em>compiles itself</em>.</h3>

<p align="center">
  the whole language in <b>fewer than 600 lines</b> &nbsp;&middot;&nbsp;
  measured against a hard ceiling of <b>16384</b> spec tokens<br>
  <b>more than 50,000</b> lines of Heroes that compile themselves &nbsp;&middot;&nbsp;
  <b>0</b> bytes of difference at the fixpoint
</p>

<p align="center">
  <a href="https://heroes-lang.org"><b>heroes-lang.org</b></a> &nbsp;&middot;&nbsp;
  <a href="spec/heroes-spec.md">The spec</a> &nbsp;&middot;&nbsp;
  <a href="docs/design.md">The design</a> &nbsp;&middot;&nbsp;
  <a href="ROADMAP.md">The chain</a> &nbsp;&middot;&nbsp;
  <a href="docs/records/journal/README.md">The journals</a> &nbsp;&middot;&nbsp;
  <a href="docs/panel/">The panels</a> &nbsp;&middot;&nbsp;
  <a href="examples/">The examples</a> &nbsp;&middot;&nbsp;
  <a href="https://heroes-lang.org/rebel/">Rebel</a>
</p>

A language for the age of agents, designed so that **every plausible mistake a
model makes is a compile error**.

Not a language that tolerates a machine writing it. Its surface is chosen so
that the wrong program does not compile, and the diagnostic arrives with the
repair already written. The bet is stated as a cost formula and measured rather
than asserted; where the measurement is missing, this file says so.

**Who writes it.** The author decides, reads every sitting and makes every
outward act; the compiler, its tests and most of these records are written by
an AI assistant, Claude, under the rules in [`CLAUDE.md`](CLAUDE.md), which it
reads at the start of every session. A language designed around the mistakes
models make is built here by one, and that is part of the experiment, said on
its first page rather than left for a reader to find.

## Why this exists

**A book came first.** *Heroes of code* is a history of programming languages,
written as one night's journey through the rooms where they were made: Bletchley
Park, MIT, Zurich, Bell Labs, Oslo, Silicon Valley, and the people who invented
the way we talk to machines.

I finished it and something was missing. I had spent all that time with people
who built languages, and I had never built one. Writing about them and stopping
there felt like the wrong way to leave it, so I tried. I had never written a
compiler before this one, and attempting what someone attempted is the only way
I know to learn from them properly.

That is what this repository is: a piece of work made out of respect for the
people it learned from, and the only thank-you I knew how to write. The name
comes from the book, and so does the bolt, and so does the historian's seat on
the design panel.

```
function main()
    scores: {str: i64} = {"ziggy": 12, "aladdin": 9}

    for name in sort(keys(scores))
        print(name, " scored ", scores[name].must())
```

The mistake a model makes most often is a name that is almost right. Where
assignment declares, as in Python or JavaScript, a typo quietly becomes a second
variable and the wrong answer leaves at exit 0. Here `@` writes only to a name
that was already declared, so the typo has nowhere to land:

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/error-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/error-light.svg">
    <img src="docs/assets/error-light.svg" alt="error[unknown_name]: nothing named `totl` is in scope, did you mean `total`? The message names the file, line and column, quotes the line, underlines the four characters that are wrong, and ends with: fix (certain): rename to `total`.">
  </picture>
</p>

Every diagnostic carries three things: the place that is wrong, the other end of
the story, and the repair. A fix tagged `certain` was worked out rather than
guessed, so `heroes check --apply` can write it for you.

## Five judges, and they are not shown the same thing

Nothing enters the language without a sitting, and the five seats are handed
deliberately different material, because a panel given one brief returns one
opinion five times.

| seat | what it is given | veto |
|---|---|---|
| compiler engineer | pointers into the live compiler, `selfhost/` and `runtime/`, and prices the work | yes |
| FFI pragmatist | the C a real binding would need, and compiles it or shows why it cannot | yes |
| spec warden | the real token count before and after, never an estimate | yes |
| LLM ergonomist | **only `spec/heroes-spec.md` and sample programs**, never `design.md` and never this repository | yes |
| historian | whatever it can source, and unsourced precedent is inadmissible | no |

The ergonomist's blindness is the point: it is the seat that speaks for the
reader the language is designed around, so it is kept from everything that would
tell it what the answer is supposed to be, and its verdict is an experiment
rather than an opinion. The historian advises and cannot veto, because precedent
is a reason and not a permission.

The briefs are in `.claude/agents/`, and every sitting is in `docs/panel/`:
verdicts, the vetoes, and what lifted them.

## Status: self-hosting is reached, and the chain continues

**The compiler compiles itself**, which is what this project calls v1
(design.md §1.0). `selfhost/` is this compiler written in Heroes, and
`seed/heroes.c` is the C it emits for its own source, refreshed at each release
and, between two, only when the compiler it makes can no longer build today's
source. On a release four commands check it, and `cmp` printing nothing is the
whole proof. A clone made with `--depth 1`, as *Build and try it* below makes
one, holds no tags, so there the release is fetched first, with
`git fetch --depth 1 origin tag v0.6.0`; a full clone already has it.

```sh
git checkout v0.6.0                                    # a release, whose seed is its own C
clang -I runtime seed/heroes.c runtime/runtime.c -o heroes
./heroes build selfhost/main.hero --emit-c -o out.c
cmp out.c seed/heroes.c
```

Between two refreshes the seed is an earlier day's compiler: it builds today's
from `selfhost/`, and that one reproduces itself a stage later, which the CI
checks on every push. That is why *Build and try it* below builds in two steps.
`heroes --version` says which compiler you hold on its second line, `sources`,
the key of the modules, the library and the runtime it was compiled from.

The version number is a different thing: `heroes --version` says which release you hold on its first line, releases are tagged
`vX.Y.Z` and listed under
[Releases](https://github.com/heroes-lang/heroes/releases), and the number stays
below `1.0.0` until a compatibility promise is written. What `0.x` promises until
then is one sentence: **before `1.0.0` the language may change between minor
versions, and a patch version changes no sentence of the spec.**

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/fixpoint-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/fixpoint-light.svg">
    <img src="docs/assets/fixpoint-light.svg" alt="The fixpoint, on a release: clang compiles seed/heroes.c into the heroes binary in seconds; that binary compiles every module of selfhost/; the C it emits for its own source is identical to seed/heroes.c, byte for byte.">
  </picture>
</p>

**More than half the chain is closed.** Which milestone is in flight, and how
many stand behind it, is `ROADMAP.md` § Where we are, one place re-measured
at every close rather than a number here that goes quietly stale. The program that has to keep
working is a calculator, spread over four modules, with its own tests.

| working today | not yet |
|---|---|
| lexer, parser, formatter, resolver, bidirectional type checker | a second backend, the proof that the IR is not C in disguise |
| three-address IR with basic blocks, ownership pass, C11 emission, one `.c` per module behind a build cache | an LSP server, the program an editor asks for errors as you type; the VS Code extension in `editors/vscode/` highlights `.hero` files, runs `check`, `build`, `run` and `test` as tasks, and debugs a program through lldb with Heroes' own value formatters |
| value semantics with copy-on-write, refcounted `str`/`[T]`/`{K: V}` | the rewrite rate, the thesis's third instrument, below |
| generics by monomorphisation, function values, `T?`, `test`/`assert` | an installer of any kind: a tap, a manifest, a flake, an image |
| packages: `use` paths, and where a program's files live | a compatibility promise, which is why the version stays below `1.0.0` |
| threads, isolated, with a stack guard that speaks on every one | the two books of `docs/records/book/`: how this language came to be, and the guide as a book you would find in a shop |
| an FFI that binds raylib, SDL, SQLite and curl with no shim | |
| `read_file`/`write_file`, `args()`, `exit(code)` | |
| the documentation, chapter by chapter, in English and Italian, at [heroes-lang.org/docs](https://heroes-lang.org/docs/) | |

**Heroes imposes no standard library.** The language ships its compiler and a
minimal runtime, and what a program needs beyond them comes from C through the
FFI, every declaration checked by clang against the real header, or from a
package the program carries. Rebel, the library this project writes in Heroes
under `rebel/library/`, is one such package: a program takes it through its
catalogue or leaves it, and the compiler is written without it. There is no
standard library to obey; there is a Rebel to call, or not. Why is
`docs/design.md` §1.11.

Rebel's own programs show how far it reaches: more than thirty applications
in [`rebel/examples/`](rebel/examples/INDEX.md), more than 200,000 lines of
Heroes in all. Many stand beside a program every developer knows and do the
same kind of work, written in Heroes rather than wrapped around the
original. Among them:
- a SQL database engine made the way SQLite is;
- a key-value server that speaks Redis's protocol;
- version control in git's model;
- a replicated store in the manner of etcd's, under a simulated network;
- a RISC-V machine in the manner of QEMU's `virt` board;
- a language server for Kite, a small language it defines itself.

Each has a recorded demo that a check runs again whenever Rebel or the
program changes. Its packages, one row each
with its ledger against Go, Rust and Python, and its applications, each with
the tool it is modelled on, are listed at
[heroes-lang.org/rebel](https://heroes-lang.org/rebel/).

The chain from here is `ROADMAP.md` § The chain. What is already built has
one journal each, indexed at `docs/records/journal/README.md`.

> [!NOTE]
> **This repository's history was rewritten once, on 2026-10-15, and will not be
> again.** Until then `seed/heroes.c`, the compiler's own C, was committed at
> every batch: 301 versions, 87% of what a fresh clone received, and the clone
> was 617 MiB. The rewrite kept it at every tag and at the head of `main`; every
> other byte of every commit, every message, author and date is as it was, and
> every tag kept its name. A fresh clone is now 125 MiB. The commits as they
> were, each with the seed it carried, stand under `refs/archive/`: every hash
> the records cite still opens there, and an old commit is built or bisected
> there, after `git fetch origin 'refs/archive/*:refs/archive/*'`. The numbers
> are
> `docs/measurements/045-the-seed-is-seventy-percent-of-the-history-and-a-rewrite-that-keeps-it-at-the-releases-clones-in-seventy-one-mebibytes.md`,
> and the promise that `main` and the published tags are not rewritten again is
> M-compatibility-promise's.

## Build and try it

**A C compiler is the only thing you need.** `seed/heroes.c` is this compiler
written in C, which is what it emits when it compiles itself, so there is no
chicken and egg and no Rust. It is refreshed at each release and, between two,
only when it has to be, so it is often an earlier day's compiler; the build
takes two steps, clang making that compiler and that compiler making today's
from `selfhost/`:

```sh
git clone --depth 1 https://github.com/heroes-lang/heroes && cd heroes   # the tree alone; drop --depth 1 for the history
clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-seed   # seconds: the seed's compiler
./heroes-seed build selfhost/main.hero -o heroes                  # minutes: today's, from its own source
./heroes doctor                                                   # what this machine has
./heroes run examples/gallery/00-first.hero
./heroes test examples/calculator/main.hero
```

The compiler you get is today's. It compiled `selfhost/`, its own source,
**more than 50,000 lines of Heroes across more than 180 files**, and the second
line of `./heroes --version`, `sources`, names that source; it differs from
`./heroes-seed --version`'s whenever the source has moved since the seed was
refreshed. `seed/README.md` is the seed's ritual: when it is refreshed,
how a release reproduces it byte for byte, and how to get a compiler back if it
ever stops building today's source. The digits behind those thresholds are
whatever the commands above print on your machine, which is the only place a
timing means anything.

On Windows the first build line takes `-Wl,/STACK:67108864` before `-o`
(`seed/README.md` says why), and both binaries end in `.exe`, `heroes-seed.exe`
and `heroes.exe`, because Windows runs a file only by that ending; the CI's
Windows leg builds its two stages the same way.

Every capability is a subcommand or a flag of the one binary, never a second
binary, never a script, never a Makefile; `heroes --help` prints the current
surface. The Rust bootstrap that used to be the way in is
the Rust bootstrap at `m-bootstrap-archive`, kept as a record and not maintained. The exception that
let `cargo` build the compiler had an expiry date written into it, and it
expired the day the compiler could build itself.

> [!NOTE]
> Developed on macOS arm64. CI runs every push on four platforms: Linux x86-64,
> Linux arm64, macOS arm64 and Windows x86-64. Windows cost the most to reach: it
> arrived only once the last POSIX header left `seed/heroes.c`, and the first tag
> meant to confirm it was red on all three platforms of the time, at three
> different steps. It is green on all four now. This file said the red out loud
> rather than letting a partial green imply otherwise.

## The thesis, and how much of it is measured

The design rule is a cost formula: a construct's cost is its token count times
one plus the rate at which a model rewrites it wrongly. All three of its
instruments have run. The first is the spec's measured size, held **under a hard
ceiling of 16384** tokens by a test that fails the day it is crossed, counted by
two vendored BPE tables so that neither can hide its own drift, with every
amendment's cost in `docs/measurements/010-spec-budget-ledger.md` and the
standing figure in `ROADMAP.md`. The second is a mutation-based check over
the compiler's own corpus. **The third, the rewrite rate, was measured for the
first time on forty held-out tasks sealed before the run, under a prediction
pushed first: with the thesis's rules and without them, the models solved the
same tasks within three turns, so the test of the thesis it belongs to read
inconclusive** (measurement 052, in `docs/measurements/`): on the model fixed
in advance, Sonnet 5.5 with the specification in the prompt, 116 of 120
programs were green by the third turn in each arm, +0.0 points, and not one
of the 120 pairs disagreed. The site states the same figures, and the formula
stays the design rule it always was rather than an audited one. This is written here rather than
discovered by a reader, because measurement beats opinion in this project, the
author's included.

## Where things are written down

| file | what it is |
|---|---|
| `design.md` | the source of truth for the language, and the reasoning behind it |
| `spec/heroes-spec.md` | the contract, budgeted at 16384 tokens measured by the tokeniser that reads it, a control instrument and never a tutorial |
| `ROADMAP.md` | the milestone chain, in execution order |
| [the issues](https://github.com/heroes-lang/heroes/issues) | every defect, decision and milestone task, one GitHub issue each |
| `docs/panel/` | the design reviews: five judges with differentiated inputs, their vetoes, and what lifted them |
| `docs/records/journal/` | one entry per milestone: what was built, what broke, and why |

Where two of them disagree: the spec beats the compiler (the compiler has the
bug), and measurement beats opinion.

## License

Apache-2.0 (`LICENSE`), with the **Heroes runtime exception**
(`LICENSE-RUNTIME-EXCEPTION`): a program you compile with Heroes contains part of
the C runtime, and of Rebel where it takes Rebel, and owes nothing for either:
no copy of the license, no notice to reproduce. Material by others that Rebel
carries keeps the licence its own files name. Attribution is owed by whoever
redistributes Heroes or Rebel itself.

## Contributing

**Issues and questions are welcome from anyone. Code is welcome from
authorized contributors, through an issue first.** This is one person learning
compilers, on a deliberately unusual set of rules, and every line here goes
through them: they are in `CLAUDE.md`, and the reason each one exists is in
`design.md` or in a panel session. The language is below `1.0.0` and moves
along a roadmap, so a contributor asks once to be authorized, then each change
starts as an issue, gets an answer that places it on that roadmap or says why
not, and only then becomes a pull request. `CONTRIBUTING.md` says how to ask,
the three steps and what a pull request carries, so you can check them rather
than wait. It also says what the licence lets you do meanwhile: Apache-2.0
grants the fork in writing.

Taking part means following the code of conduct,
[`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md), which is the Contributor Covenant
3.0. A problem is reported in an issue, except a security one, above all a
Heroes program that crashes on a bad memory access or corrupts memory: that goes
through the private report form on the Security tab and never into the text of
a public issue, and [`SECURITY.md`](SECURITY.md) says how and what counts.

<a href="https://www.amazon.it/Heroes-code-journey-programming-languages/dp/B0HHLBWWZH/"><img src="site/public/images/book/cover-en.webp" alt="Heroes of code, front cover" width="120" align="right"></a>

**What does help is buying the book.** Nobody is asked for money here, so a
copy of *Heroes of code* is the one thing that funds the time this is built in. Published on Amazon, in
[English](https://www.amazon.it/Heroes-code-journey-programming-languages/dp/B0HHLBWWZH/)
and in
[Italian](https://www.amazon.it/Gli-eroi-del-codice-programmazione/dp/B0HHL2YQ1S/).

<p align="center">
  <sub><a href="https://heroes-lang.org">heroes-lang.org</a> is this language's home, in
  English and Italian: the docs, the examples that run, and the build log.<br>
  The name is an homage to David Bowie's <i>&ldquo;Heroes&rdquo;</i> (1977), and the
  quotation marks are his. The bolt is borrowed from 1973.</sub>
</p>
