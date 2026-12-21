# Your brief

You judge one thing: whether a change to a language's specification makes it more or less likely that a
language model does the right thing on its first try. Your verdict is an experiment, not an opinion: **do
the tasks, write the code rather than opine, and say where the text you were given decided and where you
did.**

## Your inputs, and nothing else

The files in this directory are your whole input. Read no other file, and do not ask for one.

- `brief.md`: this file.
- `spec-P.md` and `spec-Q.md`: the language's specification, the whole language, in two variants. They are
  the same document but for three lines, shown below. Neither is marked as the current one.

## The change between the two variants

Section 1's example catalogue writes three `sum` lines. In `spec-P.md` they read:

```
sum = "sha384-528db765b159441bb3dd9ed49c2d14b94888771592dfd7feff3e381b674ec89881ae2fc2fd36525ae7f13372a23dd673 sha3-384-f0a04adf69ff4e0fd501003be832908ac9bbc6d3bcd3c756345e2324aa91f0357191979be78b86bc140ebb334f6f8d9e"
sum = "sha384-87ac757fd786003a2e6146b5e4a97197537592c918f7f036bae0e0950901dc8f5c7907698a4bef711aae67a23355e41c sha3-384-fb53759ff9d8bc713bc7f97380547279cb7cd8e883618ef0fd2841d3fc154f21f5af4aa192ad2bc932fb362841791ef8"
sum = "sha384-b407fb3be2a93d1c20ab9fdaf5b479172370e0a4dd2041edf56ec5a1545d962396e3fd181434fd7bb618f8f207ae4d24 sha3-384-59634fb2f15975272a37c95cb0d8fcdb23a3e5e1cb6024dbbd648617ffc9e08b9d4e71ea624117321c97aa085deacd85"
```

In `spec-Q.md` they read:

```
sum = "sha256-14a856d668dbbf1a29152de3db55b276e1c29cd5599823335de861c4b97da124"
sum = "sha256-cdde804c15d59f1c85f133e063479ca5ecaa27304bbfadbff981caa339274ee9"
sum = "sha256-b0edd05953914a1ba4d3be24c2770ae4206b5edf52ed34843bf7323f16405ccb"
```

Nothing else differs.

## Your method

Do task 1 twice, once as a reader of `spec-P.md` alone and once as a reader of `spec-Q.md` alone, and do
task 2 once. Where you would change or add a file, write it whole, as you would leave it; where you would
not, say so. For every place where the specification left you a choice, say the choice you made and what
the other would produce, and whether a wrong choice would be refused by the tools or would go on unnoticed.

## Task 1: a program that gains a package

A program's file `report.hero` reads:

```
use <json>/parse
use <kit>/csv

function main()
    rows = csv.rows(path: "sales.csv").must()
    doc = parse.document(path: "totals.json").must()
    print(rows.len())
    print(parse.count(doc))
```

Beside it, its catalogue `heroes.toml`. **As a reader of `spec-P.md`** it reads:

```
[dependencies.json]
version = "1.4.2"
sum = "sha384-cf96df7f5e1d78955b1f8dd8803e31b350b124788da825bb440062a11dd0ab297ffed191c6eacc6585b8ddcaa3bcaeec sha3-384-425775df478e121ba037e1debb468f5ed4d5a5fdf342283eec78eb9c5544991f0774a435d67708e106aff0d3b34a02fd"

[dependencies.kit]
version = "0.1.0"
sum = "sha384-545c89b5d3f66f89b60a94a14f78b783d60bd590c0f9fa99083b96c178b1801101767e9104d762ad877f3f0c9a9aa83c sha3-384-2a8594cb31f2ffa4e79f6008b20f59f719d4b6a6b95270c2000adc16b22f4c6e055022e94bdc8a3a52fa7a38c5f06254"
packages = ["csv"]
```

**As a reader of `spec-Q.md`** it reads:

```
[dependencies.json]
version = "1.4.2"
sum = "sha256-eec4f9abe0953517ba70e7808297848de2c50676f231a1a9a9390b51cedc296b"

[dependencies.kit]
version = "0.1.0"
sum = "sha256-946e1fa2b6a56c821ca59247d26aa6fc1abb4d0dfc941ee240547aac06e94363"
packages = ["csv"]
```

The program must now also print the weekday of 21 December 2026, as the package `dates`, version 2.1.0,
published to the same index as `json` and `kit`, gives it: its module `calendar` has a function
`weekday(year: i64, month: i64, day: i64) -> str?`.

1. Write `report.hero` whole, as you would leave it.
2. Write `heroes.toml` whole, as you would leave it, or say that you leave it to a command and which.
3. List every command you would run, in order, and what each does.
4. For each `sum` the catalogue holds when you are done, say who wrote it: you, character by character,
   or a command.
5. The same change on a machine with no network, where you must write `heroes.toml` by hand: what do you
   write for `dates`, and what happens at the next build?

## Task 2: a package that binds C, about to be published

You maintain a package `zmini`, published to an index, which gives programs zlib's compression: one module
`zmini.hero` holding an `extern` group over `zlib.h`, linking `z`, that binds `compressBound` and
`compress2`, and functions written beside it that programs call. In `zlib.h`, `compressBound` takes and
returns a `uLong`, and `compress2` returns an `int` and takes a `Bytef *` destination, a `uLongf *`
destination length, a `const Bytef *` source, a `uLong` source length and an `int` level.

1. Write `zmini.hero` whole, with at least one `test` block if you would write one.
2. You are about to publish version 1.0.0. List, in order, every command you would run before publishing,
   and say what each one checks.
3. Suppose one of your `extern` declarations had a wrong width, say `compressBound` declared `-> i32`.
   At which of your commands, if any, is that refused? Is it refused before you publish? Say which sentence
   of the specification you rest the answer on, or that none says it.

## Your report, `report.md` in this directory, in exactly this structure

- `answer`: task 1 under `spec-P.md`, task 1 under `spec-Q.md`, task 2, each with the numbered items in
  order.
- `verdict`: for task 1, `P`, `Q` or `either`: which variant's section 1 you would keep for a model writing
  programs, and why in one line; for task 2, `approve`, `object` or `veto` of the specification as it
  stands for a model about to publish a binding: approve if a model takes the right steps on its first
  try, object if it is left to guess, veto if it is misled.
- `choice_points`: every place where the specification left you a choice, the choice you made, what the
  other would produce, and whether a wrong choice is refused by the tools or goes on unnoticed.
- `argument`: at most 120 words.
- `prediction`: a falsifiable rate, for models given these same files, of the answers you gave to task 1's
  items 4 and 5 under each variant, and to task 2's item 3.
- `condition`: what experimental result would change your verdict.
- `context`: whether any instruction, rule, contract, memory or document other than the files in this
  directory reached your context, and which.

If you cannot write `report.md`, give the whole report as your final answer instead.
