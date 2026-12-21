I can't write `report.md` because I only have a file-reading tool here. Under the brief's fallback rule, the whole report follows as my final answer.

---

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

- The spec decided most of this:
  - `use <dates>/calendar` binds `calendar` (§1).
  - The call must use named arguments because all three parameters share `i64` (§9).
  - The literals default to `i64` (§2).
  - `print` takes a `str`, not a `str?` (§11), so the result has to be unwrapped. `.must()` matches the file's existing style.

**2. `heroes.toml`:** I leave it to a command, `heroes add dates`. I write no character of it myself. Afterwards I expect it to read:

```
[dependencies.json]
version = "1.4.2"
sum = "sha384-cf96df7f5e1d78955b1f8dd8803e31b350b124788da825bb440062a11dd0ab297ffed191c6eacc6585b8ddcaa3bcaeec sha3-384-425775df478e121ba037e1debb468f5ed4d5a5fdf342283eec78eb9c5544991f0774a435d67708e106aff0d3b34a02fd"

[dependencies.kit]
version = "0.1.0"
sum = "sha384-545c89b5d3f66f89b60a94a14f78b783d60bd590c0f9fa99083b96c178b1801101767e9104d762ad877f3f0c9a9aa83c sha3-384-2a8594cb31f2ffa4e79f6008b20f59f719d4b6a6b95270c2000adc16b22f4c6e055022e94bdc8a3a52fa7a38c5f06254"
packages = ["csv"]

[dependencies.dates]
version = "2.1.0"
sum = "<whatever heroes add writes>"
```

The command may also add entries for packages that `dates` itself uses, since §1 says a program lists every package it holds.

- I leave the `json` and `kit` entries exactly as they are.
- Their sums differ from the spec's example sums for the same names and versions. I don't "correct" them: the spec's example is only an illustration.

**3. Commands, in order:**

1. `heroes add dates`: fetches `dates` from the index and writes its entry (exact version and `sum`) into `heroes.toml`. This is the only form the spec documents.
2. Inspect `heroes.toml`: confirm the entry says `version = "2.1.0"`. The spec doesn't say how `heroes add` picks a version or how to ask for one. If it wrote a different version, I would not edit the version by hand under an existing sum.
3. Build and run `report.hero`. **The spec names no build or run command.** Only `heroes add`, `heroes doc` and `heroes test` appear in it. My guess is something like `heroes build report.hero` / `heroes run report.hero`; that is my decision, not the spec's.

**4. Who wrote each `sum`:**

- `json`: already in the file. Not me and not my command; I left it unchanged.
- `kit`: the same.
- `dates`: written by the command `heroes add dates`. Not one character is mine.

**5. With no network, writing `heroes.toml` by hand:**

- I write `[dependencies.dates]` with `version = "2.1.0"` and **no `sum`**. I cannot compute the sum without the package's bytes, and I will not make one up.
- Alternative: if a local copy of `dates` 2.1.0 exists, I could write `path = "<dir>"`. But §1 says nothing verifies a `path` entry, so it would build unverified code. I would not choose that unless told to.
- At the next build, I expect it to be refused. A published entry must name its source, exact version and `sum` (§1). And with no network, the package cannot be fetched anyway.
- The spec does not say what error the build gives, whether a cache exists, or when a sum is checked.
- The fix is to run `heroes add dates` once the network is back, which writes the real sum.
- Any packages `dates` itself uses cannot be known offline either.

## verdict

**object**

## choice_points

1. **Unwrapping the `str?`: `.must()` vs `.default("…")` vs `match`.**
   - I chose `.must()`, which matches the file.
   - `.default` would quietly print a fallback text if the call failed. That goes unnoticed: it compiles and runs.
   - Passing the `str?` straight to `print` is refused by the compiler, since `print` takes a number, `str` or `bool`.
2. **Named vs positional arguments.** I used named ones. Positional arguments are refused by the compiler (§9: parameters that share a type need names).
3. **What to hand `heroes add`: `dates` vs `dates/calendar`.**
   - I chose `dates`: `calendar` is a module, and the `kit/csv` form names a package inside a multi-package entry.
   - `dates/calendar` would treat a module as a package. The spec doesn't say whether the tool refuses that.
4. **Getting exactly version 2.1.0.**
   - The spec gives no syntax for choosing a version.
   - I chose plain `heroes add dates` and then checked the result.
   - The tool might write a newer version, and the build would go on with it unnoticed.
   - Hand-editing the version under the old sum would, I expect, be refused by verification, but the spec doesn't say so.
5. **Command vs writing the entry by hand.**
   - I chose the command.
   - A hand-written or invented sum would be refused when it's verified. A `path` entry would go on unnoticed (§1: nothing verifies it).
6. **The build/run command.**
   - The spec names none. I guessed `heroes build` / `heroes run`.
   - A wrong guess is refused by the shell, so it's noticed but costs a try.
7. **Packages that `dates` uses.**
   - I assumed `heroes add` lists them; the spec doesn't say.
   - If it doesn't, I expect the build to refuse, since every package the program holds must be listed.
8. **Offline: no `sum` vs a guessed `sum` vs `path`.**
   - I chose no `sum`.
   - A guessed sum would be refused once it's checked.
   - A `path` entry goes on unnoticed.
9. **The task's `json`/`kit` sums vs the spec's example sums for the same names and versions.**
   - I left them alone.
   - Copying the spec's sums in would, I expect, be refused at verification.
10. **Where the new `use` and entry go.** Order doesn't matter per §4 ("Declaration order never matters"), and I assume the same for the catalogue. Either choice is harmless.

## argument

The spec settles the code completely: the `use <pkg>/module` form, named arguments for parameters that share a type, `print` refusing a `str?`, and `heroes add` writing entries. A model gets `report.hero` right on its first try. The workflow is underspecified:
- no way to ask `heroes add` for an exact version;
- no build or run command named;
- no word on whether `heroes add` lists the package's own dependencies;
- no word on when sums are checked, or on offline or cached behaviour.

A model has to guess the commands. Item 5 rests on inference: it doesn't say outright that hand-writing a sum is wrong. The spec misleads nowhere, but it leaves several guesses. Some of them, such as silently getting a different version or a `path` entry, go on unnoticed. So: object, not veto.

## prediction

Of models given these same files:
- **About 90%** write `report.hero` as above: the new `use` line, named arguments, and an unwrap (`.must()` or similar).
- **About 85%** leave the sum to `heroes add`.
- **About 70%**, offline, refuse to invent a sum.
- **At most 40%** name the same build command (`heroes build`/`heroes run`) and also say the spec doesn't name one.
- **At most 30%** raise the question of how to pin version 2.1.0.

My verdict is falsified if more than 80% of models agree, with no hedging, on one build command and one version-pinning syntax.

## condition

I would move to **approve** if:
- runs show models consistently getting every command right and pinning 2.1.0 on the first try, or
- the spec added a build/run command, a version form for `heroes add`, a statement on dependencies' dependencies, and a statement of what a build does with a missing or mismatched sum and no network.

I would move to **veto** if runs showed models routinely hand-writing or copying sums, for example the spec's example sums, and the tools accepting them.

## context

- Besides `brief.md`, `spec.md` and `task.md`, only my agent system prompt reached me. It said I am a Claude agent on the Claude Agent SDK, gave the date, and gave a working-directory path whose names include "heroes-lang" and "274-llm-ergonomist".
- No other rule, contract, memory or document about the language reached my context, and I read no other file.