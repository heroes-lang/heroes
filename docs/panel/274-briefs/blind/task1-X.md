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
