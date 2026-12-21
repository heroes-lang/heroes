# Task: a program that gains a package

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

Beside it, its catalogue `heroes.toml` reads:

```
[dependencies.json]
version = "1.4.2"
sum = "sha384-cf96df7f5e1d78955b1f8dd8803e31b350b124788da825bb440062a11dd0ab297ffed191c6eacc6585b8ddcaa3bcaeec sha3-384-425775df478e121ba037e1debb468f5ed4d5a5fdf342283eec78eb9c5544991f0774a435d67708e106aff0d3b34a02fd"

[dependencies.kit]
version = "0.1.0"
sum = "sha384-545c89b5d3f66f89b60a94a14f78b783d60bd590c0f9fa99083b96c178b1801101767e9104d762ad877f3f0c9a9aa83c sha3-384-2a8594cb31f2ffa4e79f6008b20f59f719d4b6a6b95270c2000adc16b22f4c6e055022e94bdc8a3a52fa7a38c5f06254"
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
