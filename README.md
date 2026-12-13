<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/banner-light.svg">
    <img src="docs/assets/banner-light.svg" alt="Heroes: A language for the age of agents">
  </picture>
</p>

<h3 align="center">Decades of programming-language history, <em>condensed into fewer than 16K tokens</em>.</h3>

<p align="center">
  the whole language in <b>fewer than 600 lines</b> &nbsp;&middot;&nbsp;
  measured against a hard ceiling of <b>16384</b> spec tokens<br>
  <b>more than 200,000</b> lines of Heroes that compile themselves &nbsp;&middot;&nbsp;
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
  <a href="https://heroes-lang.org/rebel/">Rebel</a> &nbsp;&middot;&nbsp;
  <a href="https://heroes-lang.org/about/symbiosis/">The symbiosis</a>
</p>

A language for the age of agents, designed so that **every plausible mistake a
model makes is a compile error**.

If a model forgets a case, the compiler points to the missing one. If it
mistypes a variable name, the error can include a fix ready to apply. The
experiment asks whether catching mistakes early saves enough rewrites to
reduce the total number of tokens it takes to get a working program.

**Who writes it.** [The language's author](https://heroes-lang.org/about/) reads
every design review and makes the final decision. An AI model writes the
compiler, its tests and most of the project records, following the rules in
[CLAUDE.md](CLAUDE.md). For a test of the specification, a fresh reader gets
just the text and a programming task.
[How the reviews work](https://heroes-lang.org/about/symbiosis/).
Heroes tries to follow, as far as it can, the principles of
[No AI Slop](https://www.slopmanifesto.com/), a manifesto written by the
speakers and attendees of AIE Code Summit 2026.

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
guessed, so `heroes check --apply` can write it for you, and an agent reads the
same messages as data with `heroes check --json`.

## Five judges, and they are not shown the same thing

Nothing enters the language without a sitting, and the five seats are handed
deliberately different material, because a panel given one brief returns one
opinion five times.

| seat | what it is given | veto |
|---|---|---|
| compiler engineer | pointers into the live compiler, `compiler/` and `runtime/`, and prices the work | yes |
| FFI pragmatist | the C a real binding would need, and compiles it or shows why it cannot | yes |
| spec warden | the real token count before and after, never an estimate | yes |
| LLM ergonomist | **only `spec/heroes-spec.md` and sample programs**, never `design.md` and never this repository | yes |
| historian | whatever it can source, and unsourced precedent is inadmissible | no |

The ergonomist's blindness is the point: it is the seat that speaks for the
reader the language is designed around, so it is kept from everything that would
tell it what the answer is supposed to be, and its verdict is an experiment
rather than an opinion. The historian advises and cannot veto, because precedent
is a reason and not a permission.

A sixth role, the critic, gives no verdict: it reads the briefs before the
seats do and their reports after, looking for what is missing, a route nobody
listed or a number nobody measured. Where a sitting has to choose between two
texts, the ergonomist's question can go to blind readers, fresh sessions that
get the texts without their labels, with the right answers fixed before the
run. A sitting adopts the most robust and complete resolution, never the
cheapest and never a compromise, and it stays provisional until the author has
read it. There have been more than 260 sittings so far.

The briefs are in `.claude/agents/`, and every sitting is in `docs/panel/`:
verdicts, the vetoes, and what lifted them.

## Status: self-hosting is reached, and the chain continues

**The compiler compiles itself**, which is what this project calls v1
(design.md §1.0). `compiler/` is this compiler written in Heroes, and
`seed/heroes.c` is the C it emits for its own source, refreshed at each release
and, between two, only when the compiler it makes can no longer build today's
source. On a release four commands check it, and `cmp` printing nothing is the
whole proof. A clone made with `--depth 1`, as *Build and try it* below makes
one, holds no tags, so there the release is fetched first, with
`git fetch --depth 1 origin tag v0.7.0`; a full clone already has it.

```sh
git checkout v0.7.0                                    # a release, whose seed is its own C
clang -I runtime seed/heroes.c runtime/runtime.c -o heroes
./heroes build compiler/main.hero --emit-c -o out.c
cmp out.c seed/heroes.c
```

Between two refreshes the seed is an earlier day's compiler: it builds today's
from `compiler/`, and that one reproduces itself a stage later, which the CI
checks on every push that touches code. That is why *Build and try it* below builds in three steps.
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
    <img src="docs/assets/fixpoint-light.svg" alt="The fixpoint, on a release: clang compiles seed/heroes.c into the heroes binary in seconds; that binary compiles every module of compiler/; the C it emits for its own source is identical to seed/heroes.c, byte for byte.">
  </picture>
</p>

**More than half the chain is closed.** Which milestone is in flight, and how
many stand behind it, is `ROADMAP.md` § Where we are, one place re-measured
at every close rather than a number here that goes quietly stale. The program that has to keep
working is a calculator, spread over four modules, with its own tests.

| working today | not yet |
|---|---|
| lexer, parser, formatter, resolver, bidirectional type checker | an LSP server, the program an editor asks for errors as you type; the VS Code extension in `editors/vscode/` highlights `.hero` files, runs `check`, `build`, `run` and `test` as tasks, and debugs a program through lldb with Heroes' own value formatters |
| three-address IR with basic blocks, ownership pass, C11 emission, one `.c` per module behind a build cache | a comparison with other languages, which the thesis's measurement below leaves for later |
| value semantics with copy-on-write, refcounted `str`/`[T]`/`{K: V}` | an installer of any kind: a tap, a manifest, a flake, an image |
| generics by monomorphisation, function values, `T?`, `test`/`assert` | a compatibility promise, which is why the version stays below `1.0.0` |
| packages: a catalogue, `heroes.toml`, that names each dependency with the fingerprint of every file it holds, checked at every build, and `heroes add` and `heroes fetch` to fill it | the guide, as a book you would find in a shop, written from `docs/records/book/` |
| threads, isolated, with a stack guard that speaks on every one | |
| an FFI that binds raylib, SDL and SQLite with no shim and curl through a small header of its own, a callback from C running on a stack of the runtime's own | |
| `read_file`/`write_file`, `args()`, `exit(code)` | |
| `heroes doc`, a module's reference printed from its own comments, with the call a program writes and its examples | |
| the documentation, chapter by chapter, in English and Italian, at [heroes-lang.org/docs](https://heroes-lang.org/docs/) | |

**Where C calls back into a program, a fault stops it with a message.** A
callback, a Heroes function that a C library calls, runs on a stack of the
runtime's own (the stack is the memory a function's local values live in),
with a guard on either side that nothing may touch. A callback that recurses
too deep therefore stops and says so, where it used to write on past the end of
a stack the library had made for it and leave at exit 0. A signal handler of
C's, the function C runs when the system interrupts the program, is held the
same way. One that C leaves by a jump and later resumes from a point the
runtime never saw saved is refused in words: before any Heroes function runs,
where the runtime can tell where the jump landed, and when the handler
returns, where it cannot. One that switches to either side of a stack switch
its signal interrupted half-way stops before it switches, saying so, where the
runtime saw both. What no runtime can catch, a jump out of a signal that landed
in the middle of `malloc`, say, the specification names in the same paragraph
of its section on C (§ 13).

**Heroes imposes no standard library.** The language ships its compiler and a
minimal runtime, and what a program needs beyond them comes from C through the
FFI, every declaration checked by clang against the real header, or from a
package the program carries. Rebel, the library this project writes in Heroes
under `rebel/library/`, is one such package: a program takes it through its
catalogue or leaves it, and the compiler is written without it. There is no
standard library to obey; there is a Rebel to call, or not. Why is
`docs/design.md` §1.11.

Rebel is written from scratch, in more than 180 packages: text and numbers,
files and folders, time and time zones, the network and the web, data formats
from JSON to spreadsheets, compression, cryptography and databases. Go's,
Rust's and Python's libraries are its yardstick: a package is complete when
every capability those three offer in its area is offered here, or refused in
writing with the reason. Nothing of it is compiled into the runtime, and a
program that does not take it carries none of it.

Rebel's own programs show how far it reaches: more than thirty applications
in [`rebel/examples/`](rebel/examples/INDEX.md), more than 230,000 lines of
Heroes in all. Many stand beside a program every developer knows and do the
same kind of work, written in Heroes rather than wrapped around the
original. Among them:
- a SQL database engine made the way SQLite is;
- a key-value server that speaks Redis's protocol;
- version control in git's model;
- a replicated store in the manner of etcd's, under a simulated network;
- a RISC-V machine in the manner of QEMU's `virt` board;
- a language server for Kite, a small language it defines itself;
- an identity server modelled on Keycloak and a gateway modelled on Envoy and
  Kong, built on Rebel's router;
- an AI assistant for a folder of documents, which serves its tools to other
  agents over the Model Context Protocol.

Each has a recorded demo that a check runs again whenever Rebel or the
program changes. Its packages, one row each
with its ledger against Go, Rust and Python, and its applications, each with
the tool it is modelled on, are listed at
[heroes-lang.org/rebel](https://heroes-lang.org/rebel/).

**The examples are two groups.** [`examples/`](examples/) holds the programs
the compiler is tested on, and they take no library at all, Rebel included: a
program there that needs a library's function carries its own. The programs
that take Rebel live in [`rebel/examples/`](rebel/examples/INDEX.md), each
package's own driver among them, and Rebel has a CI pipeline of its own that
starts when a push touches it. Both groups are on the site's
[examples page](https://heroes-lang.org/examples/), each program with its
command and its real output.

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
takes three steps, clang making that compiler, that compiler making today's
from `compiler/`, and today's making itself once more:

```sh
git clone --depth 1 https://github.com/heroes-lang/heroes && cd heroes   # the tree alone; drop --depth 1 for the history
clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-seed   # seconds: the seed's compiler
./heroes-seed build compiler/main.hero -o heroes-next             # minutes: today's, built by the seed's
./heroes-next build compiler/main.hero -o heroes                  # minutes: today's, built by today's
./heroes doctor                                                   # what this machine has
./heroes run examples/gallery/00-first.hero
./heroes test examples/calculator/main.hero
```

The compiler you get is today's. It compiled `compiler/`, its own source,
**more than 200,000 lines of Heroes across more than 900 files**, and the second
line of `./heroes --version`, `sources`, names that source; it differs from
`./heroes-seed --version`'s whenever the source has moved since the seed was
refreshed. The third step is what makes that line today's: a compiler puts a
small library into every program it builds, the library of the source it was
built from, so `heroes-next`, built by the seed's compiler, runs on the seed's
library and names another source whenever that library has moved since the
refresh, while the compiler it builds runs on today's. `seed/README.md` is the
seed's ritual: when it is refreshed, how a release reproduces it byte for
byte, and how to get a compiler back if it ever stops building today's source. The digits behind those thresholds are
whatever the commands above print on your machine, which is the only place a
timing means anything.

On Windows the first build line takes `-Wl,/STACK:67108864` before `-o`
(`seed/README.md` says why), and the three binaries end in `.exe`,
`heroes-seed.exe`, `heroes-next.exe` and `heroes.exe`, because Windows runs a
file only by that ending. The CI's legs build the same three and judge with
the third.

Every capability is a subcommand or a flag of the one binary, never a second
binary, never a script, never a Makefile; `heroes --help` prints the current
surface. The Rust bootstrap that used to be the way in is
the Rust bootstrap at `m-bootstrap-archive`, kept as a record and not maintained. The exception that
let `cargo` build the compiler had an expiry date written into it, and it
expired the day the compiler could build itself.

> [!NOTE]
> Developed on macOS arm64. CI runs every push on four platforms when the push
> touches code: Linux x86-64, Linux arm64, macOS arm64 and Windows x86-64; a
> push of texts alone (`docs/`, the roadmap, this file) runs one Linux job of
> its own. Windows cost the most to reach: it arrived only once the last POSIX
> header left `seed/heroes.c`, and the first tag meant to confirm it was red on
> all three platforms of the time, at three different steps. It is green on all
> four now. This file said the red out loud rather than letting a partial green
> imply otherwise.

## The thesis, and how much of it is measured

The design rule is a cost formula: a construct's cost is its token count times
one plus the rate at which a model rewrites it wrongly. All three of its
instruments have run. The first is the spec's measured size, held **under a hard
ceiling of 16384** tokens by a test that fails the day it is crossed. The count
is the model's own, taken through Claude's token-counting API and recorded with
the model that produced it, and the test refuses a specification that changed
without a new count; two tokenizers shipped with the compiler print a second
count beside it. Every amendment's cost is in
`docs/measurements/010-spec-budget-ledger.md`, and the standing figure in
`ROADMAP.md`. The second is a mutation-based check over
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
