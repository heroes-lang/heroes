I couldn't write `report.md` because I only have a read tool, so the whole report is below as the brief allows. I used only `brief.md`, `task.md` and `spec.md`.

# Report

## answer

**1. `report.hero`, whole:**

```
use <json>/parse
use <kit>/csv
use <dates>/calendar

function main()
    rows = csv.rows(path: "sales.csv").must()
    doc = parse.document(path: "totals.json").must()
    print(rows.len())
    print(parse.count(doc))
    print(calendar.weekday(year: 2026, month: 12, day: 21).must())
```

- **The `use` line:** `use <dates>/calendar` binds `calendar` (§1: "binds `decl`, the last part").
- **Argument names:** all three parameters are `i64`, so the names are required (§9).
- **Literal types:** the literals take `i64` from the parameters (§2).
- **The `str?` result:** it must be handled; §5 says "a `_` never drops a `T?`". I used `.must()`, as the file already does, and `print` accepts the `str` it gives (§11).

**2. `heroes.toml`:** I leave it to `heroes add dates` (§1: "`heroes add json` writes that entry"). I would not edit it by hand. After the command it should read:

```
[dependencies.json]
version = "1.4.2"
sum = "sha256-eec4f9abe0953517ba70e7808297848de2c50676f231a1a9a9390b51cedc296b"

[dependencies.kit]
version = "0.1.0"
sum = "sha256-946e1fa2b6a56c821ca59247d26aa6fc1abb4d0dfc941ee240547aac06e94363"
packages = ["csv"]

[dependencies.dates]
version = "2.1.0"
sum = "<whatever heroes add writes>"
```

- **The `dates` sum:** I don't know it and cannot know it, so I don't make one up.
- **No `packages` key:** `dates` is one package, not an entry that publishes several.
- **The `json` and `kit` entries:** they stay exactly as given.

**3. Commands, in order:**

1. **`heroes add dates`:** fetches `dates` from the index and writes its `[dependencies.dates]` entry, with exact version and `sum`.
   - The spec gives no way to ask for version 2.1.0. Afterwards I would check that the entry says `version = "2.1.0"`.
   - If it doesn't, I would not change the version by hand, because that would leave a sum for a different version.
2. **A build or run of `report.hero`:** compiles the program, with the package checked against its sum, and runs it.
   - The spec never names this command. It names only `heroes add`, `heroes doc` and `heroes test`.
   - I would try `heroes build report.hero`, then `heroes run report.hero`. Both are guesses.

**4. Who wrote each `sum`:**

| Entry | Written by |
|---|---|
| `json` | Neither me nor any command I ran. It was already there, and I left it unchanged. |
| `kit` | Same as `json`: already there, left unchanged. |
| `dates` | The command `heroes add dates`. None of its characters are mine. |

**5. No network, catalogue written by hand:**

- **What I write:** `[dependencies.dates]` with `version = "2.1.0"` and no `sum`.
  - A correct sum depends on the package contents, which I can't get offline.
  - An invented sum would be a lie in the file. Copying any sum I've seen would also be wrong.
- **What happens at the next build:** the spec doesn't say. My inference:
  - An index entry needs a sum (§1: "names with its source, exact version and `sum`"), so the build should refuse the entry, or fail because it can't fetch `dates`.
  - It should not silently succeed. §1 says a `path` entry is "which nothing verifies", which implies sums are checked.
- **The honest result:** the change can't be finished offline. Run `heroes add dates` once the network is back.
- **A `path` option:** a local copy of `dates`, if there were one, could be named by `path` with no sum. But nothing would verify it, and it would not be "as published to the index".

## verdict

**object**

## choice_points

1. **Argument names on `weekday`:** I wrote `year:`, `month:` and `day:`.
   - The spec decided this, not me: names are required when parameters share a type.
   - Leaving them out would be refused by the compiler.
2. **Handling the `str?`:** I chose `.must()`.
   - The spec allows `match`, `.default(...)` or `.must()`, so this was my choice.
   - A `match` or `.default("?")` would print something else if there were an error. Any of them compiles, so a different choice goes unnoticed. Dropping the value is refused.
3. **Where the new `print` goes:** I put it last.
   - The task's "also" left this open. Another position changes the output order, which no tool notices.
4. **`use` path:** `<dates>/calendar`.
   - Writing `use <dates>/calendar/weekday`, or `use calendar`, would presumably be refused when the module can't be resolved.
5. **Hand edit or command:** I chose the command, because the spec says `heroes add` writes the entry.
   - A hand edit with an invented sum would presumably be refused when the sum is checked. The spec only implies this.
6. **Argument to `heroes add`:** I chose `dates`.
   - `dates/calendar` would treat a module as a package, which is probably refused.
   - Asking for the version, for example `dates@2.1.0`, has no syntax in the spec. The command would refuse it, or would silently ignore it and pick another version, which goes unnoticed unless you check.
7. **Build command:** the spec names none, so it's my guess. A wrong name is refused by the command-line tool.
8. **The existing sums:** I left them unchanged.
   - The spec's example lists different sums for `json 1.4.2` and `kit 0.1.0`. "Correcting" the task's sums to match the example would break checking. That would probably be refused when the sum is checked, but the spec doesn't say so.
9. **Offline:** I wrote no sum rather than an invented one.
   - An invented sum would be refused when checked, or, if there's a cache the spec doesn't mention, would fail in an unspecified way.
   - The spec doesn't describe what a build does when it is offline or when a sum is missing.

## argument

The language rules fixed `report.hero` completely: required names for parameters that share a type, the rule that a `T?` can't be dropped, and how `use` binds a name. A model gets that right the first time. The package workflow is underspecified:
- `heroes add` has no syntax for choosing a version.
- No build command is named.
- Sum checking, fetching and offline behaviour are only implied ("which nothing verifies").
- The spec's example shows different sums for the same `json 1.4.2` and `kit 0.1.0`. That invites copying or "correcting" sums.

A model is left to guess the commands and the offline behaviour, though nothing actively misleads it. That makes the verdict "object", not "veto".

## prediction

For models given these same files:
- **≥90%** write `report.hero` equivalent to mine: the new `use`, named arguments, and handling of the `str?`.
- **≥80%** leave the entry to `heroes add dates` in some form.
- **≥40%** invent a version syntax, such as `@2.1.0` or `--version`.
- **≥70%** invent a build command name.
- **≥25%** write a made-up or copied hex `sum` in the offline item rather than leaving it out.
- **≤50%** state that the spec doesn't say what the next offline build does.

## condition

- **Toward approve:** I'd move to approve if runs show at least 90% of models converging on the same commands and the same offline answer without inventing syntax. Equally, if the tool turns out to accept `heroes add dates` alone and pins the right version, and the build command is obvious from tool output, then the gaps don't matter in practice.
- **Toward veto:** I'd move to veto if at least 25% of models write a made-up sum and the tools accept it without complaint.

## context

Only `brief.md`, `task.md` and `spec.md` informed this work. Outside them, the only things in my context were the agent's system framing: that I'm a Claude agent, the working-directory path and the date. No other rules, memory or documents reached me.