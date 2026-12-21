I couldn't write `report.md` because I have no tool that writes files, so the whole report follows here as the brief allows. The spec settles the code, but it doesn't settle how to pin the version, which command builds, or what happens offline.

# report.md

## answer

**1. `report.hero`, whole:**

```
use <dates>/calendar
use <json>/parse
use <kit>/csv

function main()
    rows = csv.rows(path: "sales.csv").must()
    doc = parse.document(path: "totals.json").must()
    print(rows.len())
    print(parse.count(doc))
    print(calendar.weekday(year: 2026, month: 12, day: 21).must())
```

- **Decided by the spec:**
  - I need a new `use <dates>/calendar`, because "Every module you name needs its own `use`" and a `<pkg>` path reaches a package's module.
  - The names `year:`, `month:` and `day:` are required, because "two parameters … share a type" (all three are `i64`).
  - `weekday` gives a `str?`, and `print` only takes a number, `str` or `bool`, so the error has to be answered.
- **Decided by me:** I used `.must()` to answer that error. It matches the file's existing style.

**2. `heroes.toml`:** I leave it to a command: `heroes add dates`. Afterwards I expect it to read:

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
sum = "<written by heroes add, not by me>"
```

I don't type the `dates` block myself; the command writes it, `sum` included. If `dates` turns out to publish several packages under one version, the command would be `heroes add dates/calendar…`. The task calls `dates` "the package", so I use the plain form.

**3. Commands, in order:**

1. `heroes add dates`: fetches `dates` from the index and writes its entry (exact version and `sum`) into `heroes.toml`.
   - The spec gives no syntax for asking for 2.1.0 specifically. I would check that the entry it writes says `version = "2.1.0"`. If it doesn't, I don't know the spec's way to pin the version: that is a guess.
2. The build of `report.hero`: it checks the program, checks the packages against their sums and makes the binary.
   - The spec never names the build command. `heroes build report.hero` is my guess, not the spec's.
3. Running the binary, to see the weekday printed (it should be "Monday" in whatever form `dates` uses).

**4. Who wrote each `sum`:**

- `json` and `kit`: these were already there. I copied them character by character from the given file and didn't change them. Who first wrote them isn't stated; presumably an earlier `heroes add`.
- `dates`: written by the command `heroes add dates`, not by me.

**5. No network:** I can't produce a real `sum` without the package's bytes, and I won't invent one or copy one (for example, the spec's example sums).

- **If I have a local copy of `dates` 2.1.0:** I write the following. The spec says of `path` that "nothing verifies" it. The next build then compiles against that copy, unverified.
  ```
  [dependencies.dates]
  path = "<local copy of dates 2.1.0>"
  packages = ["calendar"]   # only if dates publishes several packages
  ```
- **If I have no local copy:** I write nothing I can't vouch for. The honest entry would be `version = "2.1.0"` with no `sum`, but what the next build does with that is **not in the spec**. It might refuse, or it might fetch and fail for lack of network. Either way no binary is produced until `heroes add dates` runs online.
- **A made-up `sum`:** I'd expect it to be refused once the package's bytes are checked. That's inferred from the contrast with `path`, which "nothing verifies"; the spec doesn't state it.

## verdict

**object**

## choice_points

1. **How to answer `weekday`'s `str?`:** I chose `.must()`.
   - The alternatives are `match` (printing `e.code` or `e.msg` on error) or `.default("?")`. Both are valid but behave differently on failure.
   - Dropping the error, or printing the `str?` directly, is refused by the compiler.
2. **Whether to use argument names:** I named them.
   - Leaving them off is refused by the compiler, since the three parameters share `i64`.
3. **Where the new `use` goes:** I put it first, in alphabetical order.
   - Any position works, since the grammar allows `use` anywhere at the top level. No effect.
4. **Writing the catalogue by hand or by command:** I chose `heroes add dates`.
   - By hand, the `sum` would have to be invented, which goes unnoticed until it is checked. If the build checks, it is refused; the spec implies this but doesn't say it.
5. **`heroes add dates` or `heroes add dates/calendar`:** I chose `dates`, because the task calls it "the package".
   - If `dates` is a multi-package entry, the wrong form would place no packages, and `use <dates>/calendar` would be refused.
6. **Pinning 2.1.0:** the spec has no syntax for it, so I chose to check the written version afterwards.
   - A different version would go unnoticed unless someone reads the file.
7. **The build command:** the spec doesn't name it. My guess is `heroes build`. A wrong guess is refused by the CLI (it's visible, so harmless).
8. **Offline entry:** I chose `path` if a local copy exists, and otherwise wrote no `sum`.
   - What the build does with a missing `sum` isn't specified.
   - A made-up `sum` goes unnoticed until it is verified, and possibly for good if nothing verifies.
9. **The existing `sum`s:** I kept the task's values.
   - Copying the spec's example `json` sum (`14a856…`) would be a wrong `sum`, refused only if the build checks it.

## argument

The code is fully decided by the spec: the module path (`use <dates>/calendar`), the required argument names, and the need to answer the `str?`. The catalogue part is not. `heroes add json` is the only command form shown. The spec gives:

- no way to ask for version 2.1.0,
- no name for the build command,
- no statement that a build checks a `sum` (only that `path` is unverified),
- no behaviour for a missing `sum` or for being offline.

So a model gets items 1 and 4 right, but must guess in 2, 3 and 5. The spec's example catalogue also shows full-looking sums, which a model writing by hand might copy or imitate. That is a risk rather than a direct misdirection, so my verdict is object, not veto.

## prediction

For models given these same files:

- **About 90% or more** write the same `report.hero`: named arguments, the new `use`, and the error answered, with about 70% or more using `.must()`.
- **About 80% or more** name `heroes add dates`.
- **At most 50%** agree on a pinning syntax or a build command name. Most will invent `dates@2.1.0` and `heroes build`, and present them as spec.
- **At least 25%** write a placeholder or made-up `sum` offline, or claim the build "fills it in".

## condition

I would move to **approve** if models given these files agreed (80% or more) on all of the following, with each one traceable to spec text:

- how to pin 2.1.0,
- which command builds,
- what the next build does with an offline `dates` entry,

and almost none of them invented a `sum`.

I would move to **veto** if 30% or more copied the spec's example sums or wrote a made-up `sum` and believed it valid.

## context

- **Inputs:** only `brief.md`, `spec.md` and `task.md` from this directory.
- **Other context:** my system prompt, which says I'm an agent built on Anthropic's Claude Agent SDK and gives the working directory and date. Nothing else reached me: no other files, memories or project rules. The working directory's path mentions "llm-ergonomist", but I read no file outside this directory.