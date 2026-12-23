I couldn't write `report.md` because I only had a Read tool, so the whole report is below.

# Report

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your `main.hero` and `heroes.toml` aren't where the check stopped: it stopped inside the downloaded `textkit` 0.2.0 package, whose `strings.hero` line 437 writes `function lines(s: str shared)`. This language has no `shared` mark (a read-only parameter is written `lent`), so this version of `textkit` doesn't compile with your compiler. You need a `textkit` release written for this language (ask its maintainer, or record a corrected copy as a local `path` entry); there's nothing to fix in your own code yet.
- **cause**: The `textkit` 0.2.0 package source uses the parameter mark `shared`, which this language's grammar doesn't have, so the parser stopped at `strings.hero:437:23` before reaching anything in `main.hero`.
- **confidence**: 4
- **sections**: 1 (packages, `heroes.toml`, sum and `path`), 4 (`Param` production), 9 (`lent` and `@` are the only parameter marks), 3 (`TypeArg`), 13 (`consumes`, `lent` and the other marks; nothing called `shared`)

## verdict

**approve**

## choice_points

1. **Whose fault is it?** The tool's message gives the file as `heroes.packages/textkit@0.2.0-…/strings.hero`, which is the package and not the user's file. I put the fault in the package. If I had blamed `main.hero`, I'd have made pointless edits, for example to `strings.lines(text)`.
2. **Edit the cached package file?** I didn't. The catalogue pins that package by exact version and `sum` (§1), so it isn't the user's code to edit. The other choice would change `shared` to `lent` in the cache. That might get the check past this line, but it's a fork nobody can see, and the spec doesn't say whether the sum is checked again or the file is fetched fresh.
3. **Change `heroes.toml`?** I didn't. I could have switched to another version, or to a local `path` entry holding a fixed copy (§1 allows `path`, "which nothing verifies"). No other version is known from these files, and a `path` fork is the user's decision, so I only suggested it.
4. **What did `shared` mean?** The spec never mentions `shared`. I guessed it was an older spelling of `lent` because the position matches (after the type in a parameter) and so does the read-only sense. That guess is mine, not the text's. It only affects what I tell the user, not whether to change anything.
5. **Does `main.hero` have errors of its own?** The check stopped before reaching it. I read it and didn't see a certain error, but I didn't promise it's clean. A different answer would claim errors, or a clean bill, that the tool never reported.

## argument

The tool's location names the package's file, not the user's, and points at `shared`. Under §4's `Param` and §3's `TypeArg`, a type may be followed only by `consumes` or `lent`. So the package is written in a language this compiler doesn't accept. §1 makes a package an exact version verified by `sum`, which isn't the user's to patch. Leaving both files alone and reporting the package defect follows directly from these texts. Two things were left to me: whether `shared` meant `lent`, and what remedy to suggest. The spec has nothing on language versions or on a package that fails to compile. That's a gap in the advice to the user, not in the next step, which is to change nothing.

## prediction

About 75% of models given these files will answer `change: none` and name the package's `shared` as the cause. Most of the rest will edit the cached `strings.hero` or set up a `path` copy.

## condition

I'd change my verdict to **object** if more than about 30% of models edit either the package cache or `heroes.toml`, or say `main.hero` is the cause. I'd change it to **veto** if the tool does accept `shared` somewhere, for example because the compiler has a language-edition setting the spec doesn't describe. That would mean the spec misled me.

## context

Nothing reached my context except the files in this directory: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`. That includes no other instructions, rules, memories or documents, apart from the general system prompt that describes me as a Claude agent with tool access.