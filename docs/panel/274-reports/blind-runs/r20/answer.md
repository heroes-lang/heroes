I couldn't write `report.md` because I have no file-writing tool here, so the whole report follows as my final answer, as the brief allows.

# report.md

## answer

**1. `report.hero`, written whole:**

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

- **Decided by the spec:**
  - `use <dates>/calendar` binds `calendar`, the last part (§1).
  - The arguments must be named, because `year`, `month` and `day` all have type `i64` (§9).
  - The literals take type `i64` from the signature (§2).
  - The `str?` must be dealt with, not dropped (§5, §6).
  - `print` accepts a `str` (§11).
- **Decided by me:** using `.must()` rather than `match` or `.default(...)`. I chose it to match the existing lines.

**2. `heroes.toml`:** I leave it to a command, `heroes add dates`. The spec says `heroes add json` "writes that entry". I would not write any of it by hand. I expect the command to add this block and leave the existing `json` and `kit` entries exactly as they are:

```
[dependencies.dates]
version = "2.1.0"
sum = "<written by heroes add>"
```

- There is no `packages` key, because `dates` is one package, not an entry that publishes several.
- If `dates` itself uses other packages, the command must list them too. The spec says "a program holds one version of each package, every one listed in its catalogue".

**3. Commands, in order:**

1. `heroes add dates`, run in the directory that holds `report.hero` and `heroes.toml`. It resolves `dates` on the index, writes its entry (version and `sum`) and any packages it depends on.
   - The spec gives no way to ask for exactly 2.1.0. If the command picks some other version, I would need a pinning form the spec doesn't document, perhaps `heroes add dates@2.1.0`. That form is my guess, not the spec's.
2. Build and run `report.hero`. The spec names no build or run command. It names only `heroes add`, `heroes doc` and `heroes test`. So I can't give this command's name from the text; at this step I am guessing.

**4. Who wrote each `sum`:**

- `json` (`sha256-eec4…296b`): not me, and no command I ran. It was already there, presumably written by an earlier `heroes add`. I keep it character for character.
  - It is not the same as the `sum` the spec's example gives for json 1.4.2. That example is only an illustration, so I don't "correct" it.
- `kit` (`sha256-946e…4363`): the same as `json`. It was already there and I keep it. It also differs from the spec's example.
- `dates`: written by `heroes add dates`. I wrote none of it.

**5. Offline, writing `heroes.toml` by hand:**

- I write only what I know:
  ```
  [dependencies.dates]
  version = "2.1.0"
  ```
  There is no `sum` line. I cannot compute the hash without the package's contents, and I would never make one up.
- If I had a local copy of `dates`, the other option is `path = "<dir>"` alone. The spec says nothing verifies that.
- **What happens at the next build:** the spec doesn't say.
  - What I expect: the build is refused, either because the entry lacks the `sum` the spec requires for an index entry, or because the package cannot be fetched.
  - The fix is to run `heroes add dates` once the network is back. It would fill in the `sum`, and any packages `dates` depends on.
  - With `path`, the build would go through and nothing would be checked.

## verdict

**object**

## choice_points

1. **How to handle the `str?`: `.must()`, `match` or `.default(...)`.**
   - I chose `.must()`. `match` would print an error code instead of aborting. `.default("?")` would hide the failure.
   - Every option compiles. Dropping the value is refused (§5).
2. **Named or positional arguments.**
   - The spec decides this: named arguments are mandatory. Positional ones are refused by the compiler.
3. **What `heroes add` is given: `dates` or `dates/calendar`.**
   - I chose `dates`. In `heroes add kit/csv`, the part after the slash names a package within an entry; `calendar` is a module, not a package.
   - It is unclear whether the tool refuses `dates/calendar` or quietly writes a `packages = ["calendar"]` that makes no sense. The spec doesn't say.
4. **Pinning version 2.1.0.**
   - The spec documents no version syntax for `heroes add`. I take the plain command and check the version it writes.
   - If it picks a different version, the build still passes and nobody notices.
5. **Hand-editing the TOML or using the command when online.**
   - I chose the command. Writing it by hand needs a `sum` I cannot produce. A made-up sum would presumably be refused when the package is checked.
6. **The existing `json`/`kit` sums differ from the spec's examples.**
   - I keep them. "Correcting" them to the spec's values would presumably be refused when checked against the downloaded package.
7. **The build command.**
   - The spec doesn't name one. Whatever name I guess, the tool would refuse it if wrong.
8. **Offline entry: no sum, `path`, or no entry.**
   - I chose no sum. What the build does with that is unspecified.
   - `path` builds without any checking, so nobody notices anything wrong.

## argument

The spec fully decides the code: the `use` path, which name it binds, the mandatory named arguments and that a `str?` cannot be dropped. A model will get `report.hero` right. The workflow is underspecified:

- There is no build command.
- There is no way to pin a version with `heroes add`.
- It doesn't say what a build does with an entry that has no `sum`, or how dependencies of dependencies get listed when writing by hand.
- Its example sums for json 1.4.2 and kit 0.1.0 differ from the task's, which may tempt a model to "fix" them.

On items 3 and 5 a model has to guess. Nothing points it to a wrong answer, so this is object, not veto.

## prediction

For models given these same files:

- **≥85%** write a `report.hero` matching mine apart from how they handle the `str?`.
- **≥70%** leave `heroes.toml` to `heroes add dates`.
- **≤40%** say plainly that the spec names no build command.
- **≤50%** say the offline build outcome is unspecified rather than stating one as fact.
- **≥10%** write an invented `sum` offline.

## condition

- **Toward approve:** if most models (more than 80%) give the same commands and the same offline outcome as each other, with no invented sums and no altered existing sums.
- **Toward veto:** if more than 20% copy the spec's example sums into `json` or `kit`, or use `heroes add dates/calendar`.

## context

Only `brief.md`, `spec.md` and `task.md` from this directory were used. The working-directory path suggests a repository for the "heroes" language, but I read nothing from it. No other instruction, rule, memory or document reached my context.