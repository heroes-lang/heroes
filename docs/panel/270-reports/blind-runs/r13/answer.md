I couldn't write `report.md` because the only tool I have here is Read. As the brief instructs in that case, the whole report follows.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: The check stopped inside the `textkit` 0.2.0 package, not in your code: line 437 of its `strings.hero` marks a parameter `shared`, and Heroes has no such word (a read-only parameter is marked `lent`), so the compiler can't parse it. `main.hero` and `heroes.toml` are fine as written; you need a `textkit` release that compiles under your `heroes` (use it with `heroes add textkit`), or a fix from its author. Don't edit the downloaded copy in `heroes.packages/`, because the `sum` in your catalogue pins that exact source.
- **cause**: The source of the `textkit` 0.2.0 package declares `function lines(s: str shared) -> [str]`, and the parser rejects `shared` because the language's only parameter marks are `@`, `consumes` and `lent`.
- **confidence**: 4
- **sections**: 1 (packages, the `heroes.toml` catalogue with its exact version and `sum`, `heroes add`, and `path` entries that nothing verifies), 3 and 4 (the `TypeArg` and `Param` rules, which allow only `lent` or `consumes` after a type), 9 (`lent` as the read-only mark).

## verdict

**approve**

## choice_points

1. **Whose fault is it?** The tool names the file `heroes.packages/textkit@0.2.0-…/strings.hero:437`, not `main.hero`. Section 4's `Param = … ident ":" Type [ "lent" ]` and the spec's silence on `shared` decided this; I made no choice. Blaming `main.hero` would lead to a pointless edit of the user's code.
2. **Patch the package copy (`shared` → `lent`) or leave it?** I left it. Section 1 says a versioned entry is named "with its source, exact version and `sum`" and that only a `path` entry is unverified. That implies an edited copy fails verification, but the spec never says when `sum` is checked against the cache, so this was partly my inference. Patching might let the check get further, but it would hide the problem and probably fail the next verification.
3. **Change `heroes.toml` to another version?** I didn't. No working version is given anywhere, and a hand-written `sum` would be invented, so `heroes add` is the right route. Inventing a version and sum would most likely produce a verification failure.
4. **Is `shared` an older or newer spelling of `lent`?** This was my guess: the spec doesn't name it at all. Saying "the package targets a different language version" would also fit, and the action would be the same.
5. **Does `main.hero` hide other errors?** I read through it and found none. The check stopped at the first error, so this can't be confirmed, and I didn't promise the user a clean check.

## argument

The tool's message points at the exact file, line and token. That file is in the package cache, and the token, `shared`, isn't in the grammar, which offers `lent` in that position. So the fault belongs to the package, and nothing the user wrote causes it. Section 1 says a versioned entry is pinned by an exact `sum`, so hand-patching the cache is clearly the wrong move, and changing the catalogue means going through `heroes add`. A model reading these texts should end up with "leave your files, report the broken package, get a version that compiles" on its first try. The gaps are small: the spec doesn't say when `sum` is checked, and it doesn't describe a package that fails to compile. They don't change what you should do.

## prediction

About 75% of models given these files will answer `change: none` and blame the package's `shared`. About 15% will patch the cached `strings.hero` to `lent`. About 10% will edit `main.hero` or `heroes.toml`.

## condition

I would move to **object** if more than 30% of models patch the package cache or invent a new version and `sum` in `heroes.toml`. That would show the spec's silence on cache verification and broken packages leaves them guessing.

## context

Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`. Beyond that, the system prompt only identified me as a Claude agent and gave the working directory and date. No other rules, memory or documents reached me.