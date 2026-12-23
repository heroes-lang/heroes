I couldn't write `report.md` because I have no Write tool in this session. As the brief allows, the whole report is below.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program didn't stop the check: the error is inside the published package `textkit` 0.2.0 (`heroes.packages/textkit@0.2.0-…/strings.hero`, line 437), which uses a parameter mark `shared` that this version of Heroes doesn't have (the read-only mark is now `lent`). Pick a `textkit` version that compiles with your compiler, or ask its author to fix it. Don't edit the downloaded copy, because the `sum` in `heroes.toml` pins exactly those bytes.
- **cause**: The parser stopped on `function lines(s: str shared) -> [str]` in textkit 0.2.0's `strings.hero`: `shared` isn't a parameter mark in the language (`Param = "@" ident ":" Type ["consumes"] | ident ":" Type ["lent"]`).
- **confidence**: 4
- **sections**: 1, 4, 9, 13

## verdict

approve

## choice_points

1. **Whose code is at fault.** The tool's path, `heroes.packages/textkit@0.2.0-…/strings.hero`, plus the fact that `main.hero` has no line 437, told me the error is in the package. That was the tool's decision, not mine. Blaming `main.hero` would mean editing a program the error never reached.
2. **Whether to patch the package.** I chose not to touch it. Rewriting `shared` to `lent` in the downloaded copy goes against §1: the catalogue entry names an exact version and `sum`, so the edit would break that check. It's also outside the files I'm allowed to change, and it would only push the problem along to whatever else the package does differently.
3. **Whether to change `heroes.toml`.** Section 1 allows a local `path` entry "which nothing verifies", so I could have pointed it at a fixed local copy. I decided against it: no fixed copy exists among my inputs, and I don't know of any other `textkit` version, so I can't write a `version`/`sum` I could stand behind. Changing it would produce a catalogue that names something I can't vouch for.
4. **Reading `shared` as an old spelling of `lent`.** This is my guess, not the text's. The spec only shows that `shared` isn't a mark. The other reading is that the package was written for a different or newer language version, and that would make the same advice ("use a version that compiles here") slightly less sure.
5. **Errors still hidden in `main.hero`.** The check stopped before reaching my file. I read it against §§5–9 (named arguments where parameters share a type, `_` use, arm bodies, `f`-literals) and found nothing to fix. A real error there would only show up after the package is fixed, so I didn't make any speculative edits.

## argument

The tool message gives the file, line and token. The path shows the file is a package under `heroes.packages/` with an exact version, not the user's program. The spec's `Param` and `TypeArg` productions have no `shared`; the read-only mark is `lent`. Section 1 says a published package is pinned by version and `sum`, so changing its source is not the user's move. The right next step is to leave `main.hero` and `heroes.toml` as they are and send the user to a different package version or to its author. What remains a guess is the remedy itself: the spec describes `heroes add` but no way to upgrade a package or to tell which language version it targets. That's why my confidence is 4, not 5.

## prediction

About 75% of models given these files will answer `change: none` and blame `shared` in textkit's `strings.hero`. Most of the rest will patch `shared`→`lent` in the package copy or switch to a `path` entry. Fewer than 10% will edit `main.hero`.

## condition

I would change to **object** if more than 30% of runs edit the package copy, the catalogue or `main.hero`. That would show the tool's words don't make "this is a dependency's fault, and it's pinned" clear enough on the first try. I would change to **veto** if a run showed that `shared` is valid in the compiler the user runs, so the error comes from something else.

## context

Nothing beyond this directory reached my context except my operating instructions: that I'm a Claude agent on the Agent SDK, the working-directory path, the date, and the tool descriptions. I read only `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`.