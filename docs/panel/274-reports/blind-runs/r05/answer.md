I couldn't write `report.md` because I have no file-writing tool here, so the whole report follows instead.

# report.md

## answer

**1. `report.hero`**, as I would leave it:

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

- **The spec decided these:**
  - `use <dates>/calendar` binds `calendar` (§1).
  - The labels are required because all three parameters are `i64` (§9), and they stay in the declared order.
  - `weekday` returns a `str?`. `print` takes only a number, `str` or `bool` (§11), so the failure has to be answered.
  - A bare `?` is not allowed, because `main` returns nothing (§6).
- **I decided:** to use `.must()`, which matches the file's existing style.
- **I also decided:** to put the `use` lines in alphabetical order. Declaration order doesn't matter, so this is only style.

**2. `heroes.toml`:** I leave it to the command `heroes add dates`. The pin to version 2.1.0 is discussed under 3. Afterwards I expect the file to read:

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
sum = "<written by heroes add>"
```

There is no `packages` key for `dates`. `dates` is a package in its own right, not an entry that publishes several packages, so `heroes add dates` is the right form, not `heroes add dates/calendar`.

**3. Commands, in order:**

1. `heroes add dates`. The spec says this writes the entry: the package's source, exact version and `sum`. It doesn't say how to ask for 2.1.0 specifically. I would run it and then check that it wrote `version = "2.1.0"`. If the tool takes a version argument, I'd use it, but the spec doesn't give that syntax.
2. A build of `report.hero`, which fetches `dates` and checks it against its `sum`. The spec never names the build command. I would guess `heroes build report.hero`, and that guess is mine, not the spec's.
3. Run the program and check the last line it prints.

**4. Who wrote each `sum`:**

- `json` and `kit`: neither I nor a command in this change. They were already there, and I leave them unchanged.
- `dates`: the command `heroes add dates`.
- I write no sum by hand.

**5. Offline, writing by hand:**

- I write `[dependencies.dates]` with `version = "2.1.0"`.
- I can't write the `sum`. It is a hash of content I don't have, and the spec gives no way to work it out locally. The spec and the task even give different sums for the same `json 1.4.2`, so sums can't be copied from anywhere.
- **What I would write:** the entry with no `sum`, or a `path = "..."` entry if a local copy of `dates` exists. The spec says nothing verifies a `path` entry.
- **What happens at the next build:** the spec doesn't say. I expect the build to refuse an index entry with no sum, or to fail because it can't fetch `dates`, until `heroes add dates` is run online. A `path` entry would build, unverified.
- **The worst choice:** a made-up sum. The spec doesn't say whether a wrong sum is refused, or when.

## verdict

**object**

## choice_points

1. **How to handle `str?` in `print`: `.must()` or `match`/`.default`.**
   - My choice: `.must()`.
   - Effect of `.default("")`: it would print an empty line silently if `weekday` failed.
   - Leaving the `?` unhandled is refused by the compiler, because `print` doesn't accept a `T?`.
2. **Labels on the call.**
   - The spec requires them, and the compiler refuses a call without them. This was not really a choice.
3. **Whether to edit `heroes.toml` by hand or use the command.**
   - My choice: the command.
   - Writing it by hand would force me to invent a sum. The spec doesn't say whether that is refused.
4. **`heroes add dates` or `heroes add dates/calendar`.**
   - My choice: `dates`.
   - With `dates/calendar`, the tool might treat `calendar` as a package name. That is likely refused, but the spec doesn't say.
5. **How to pin version 2.1.0.**
   - The spec gives no syntax, so I guessed.
   - Getting the wrong version would go unnoticed unless the file is checked by eye.
6. **The name of the build command.**
   - The spec doesn't name it, so I guessed.
   - A wrong name would be refused by the shell or the tool, so it is harmless.
7. **Order of the `use` lines.**
   - Free choice with no effect.
8. **Offline entry: no sum, a `path`, or an invented sum.**
   - My choice: no sum, or a `path` if a local copy exists.
   - The spec doesn't say whether an invented sum is refused, so that risk is unknown.

## argument

The code is fully decided by the spec:
- `use <dates>/calendar` binds `calendar`.
- The labels are required because the parameters share a type.
- `str?` must be answered before `print`.
- `?` is refused in `main`.

The catalogue is less clear. The spec says `heroes add` writes the entry, which points a model away from hand-writing sums. But it doesn't say:
- how to pin a version;
- what the build command is;
- how a sum is computed;
- what a build does with a missing or wrong sum.

Items 3 and 5 therefore depend on guesses. The sum for the same `json 1.4.2` differs between the spec and the task, which tempts a model to copy one. Nothing misleads outright, but the model is left to guess the tool's behaviour.

## prediction

For models given these same files:
- **About 85%** write `report.hero` as I did.
- **About 70%** leave `heroes.toml` to `heroes add dates`, not writing the sum by hand.
- **About 60%** say offline that the sum can't be known, without inventing one.
- **Under 30%** name the same build command, because it is a guess.

## condition

- **Towards approve:** if models given these files do all of the following at least 90% of the time:
  - use `heroes add`;
  - pin 2.1.0 correctly;
  - never invent a sum offline.
- **Towards veto:** if more than 25% of models copy the spec's example sum or invent one, and the tools accept it without a complaint.

## context

- **What reached me:** only `brief.md`, `spec.md` and `task.md` from this directory.
- **What didn't:** no other project files, memory or contract.
- **Outside the files:** my general knowledge of package managers (lockfiles, content hashes). I used it only to guess the build command and the offline behaviour, and I've flagged those guesses above.