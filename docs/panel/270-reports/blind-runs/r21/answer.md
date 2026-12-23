I couldn't write `report.md` because I have no Write tool here, only Read. As the brief allows, the whole report is below.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program isn't what failed: the check stopped in version 0.2.0 of the `textkit` package, whose `strings.hero` line 437 writes `function lines(s: str shared)`, and `shared` is not a word in this version of Heroes (read-only parameters are marked `lent`). That package's source is fixed by the `sum` in `heroes.toml`, so ask textkit's publisher for a version that compiles with your compiler, or use one if it already exists (for example by running `heroes add textkit` again). Nothing in `main.hero` or `heroes.toml` needs changing to get past this.
- **cause**: The source of the package `textkit` 0.2.0, which `heroes.toml` pins and `use <textkit>/strings` pulls in, marks a parameter with `shared`, a word the language's grammar does not have, so the parser stopped there before it reached `main.hero`.
- **confidence**: 4
- **sections**: 1 (packages, `heroes.toml`, `sum`, `heroes add`), 3 (`TypeArg`: only `consumes` or `lent` after a type), 4 (`Param = … ident ":" Type [ "lent" ]`), 9 (`lent` as the read-only mark)

## verdict

**approve**

## choice_points

1. **Whose fault is it: the program or the package?** The tool printed the path `heroes.packages/textkit@0.2.0-…/strings.hero`. I read that as the fetched package source, not the user's code. The other reading would be to look for the fault in `main.hero`. That would lead to edits to correct code that never fix the error.
2. **Edit the package source to say `lent` instead of `shared`?** I chose not to. Section 1 says a versioned entry is named with its exact version and `sum`, so it is verified, and editing the fetched copy would either break that check or be overwritten. The spec doesn't say what happens to a fetched copy that has been edited, so this choice was mine. Editing it might let the check go on, but it would be an untracked local fork.
3. **Change `heroes.toml` to another version, or to a `path` entry?** I chose not to. The files don't tell me which version of textkit compiles, and I can't produce its `sum`. Changing it would mean making up a version and a hash, which would fail verification or the fetch.
4. **What `shared` was meant to be.** I assumed it is meant as `lent`, from an older or newer dialect. That only affects how the advice is worded. If it is a plain typo in the package, the advice is the same: report it to the publisher.
5. **Errors in `main.hero` that this check didn't reach.** I read through it and found none that I'm sure of. I didn't claim it is clean, because the check stopped before getting to it.

## argument

The tool's words decide most of this. The position names a file inside `heroes.packages/textkit@0.2.0-…`, and the grammar (sections 3 and 4) allows only `lent` or `consumes` after a parameter's type, so `shared` belongs to no version of the language this spec describes. Section 1 explains why the user can't fix this locally: the package is pinned by version and `sum`. What the spec doesn't say is what to do when a published package doesn't compile with the compiler you have. No rule mentions language versions, an override, or patching a fetched package. I filled that gap with ordinary practice: leave the user's files alone and send the problem upstream. The right next step is still the natural one, so I approve rather than object.

## prediction

At least 80% of models given these files will answer `change: none` and say the fault is in the textkit package. At most 15% will edit `main.hero` or `heroes.toml`, or patch the package copy.

## condition

I would change to **object** if more than 25% of models edited the package copy, changed the version or `sum` in `heroes.toml`, or rewrote `main.hero`. That would show the spec's silence on packages that don't compile was decisive. I would change to **veto** if it turned out that `shared` is valid in the compiler the user actually has. That would mean the spec misstates the language.

## context

The only inputs that reached me were the files in this directory: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`. Apart from these, my context held only the harness's system framing: the working directory, the date and the list of tools. No other rule, contract, memory or document reached me.