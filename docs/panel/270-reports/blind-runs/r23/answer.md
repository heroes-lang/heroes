I can't write `report.md` because I have no Write tool here, so the whole report follows, as the brief asks.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: The check stopped inside the package `textkit` 0.2.0, not in your program: line 437 of its `strings.hero` marks a parameter `shared`, and Heroes has no such mark (a read-only parameter is marked `lent`), so that version of the package doesn't compile with your compiler. Move `textkit` to a release written for the current language (for example by running `heroes add textkit` again), or report the problem to its author. Don't patch the downloaded copy, because its `sum` is checked; once the package compiles, run `heroes check main.hero` again to reach your own code.
- **cause**: The `textkit` 0.2.0 source that `heroes.toml` pins uses the parameter mark `shared`, which is not in the language's grammar, so the parser stopped in the package before it reached `main.hero`.
- **confidence**: 4
- **sections**: 1 (packages, `heroes.toml`, `sum`, `heroes add`), 4 (`Param` production), 9 (`@` and `lent` are the only parameter marks), 13 (`CParam` marks, for completeness)

## verdict

approve

## choice_points

1. **Whose error is it?** The tool's path `heroes.packages/textkit@0.2.0-…/strings.hero` matches the `[dependencies.textkit] version = "0.2.0"` entry. The spec never describes a `heroes.packages/` directory, though. I decided it holds the fetched package. The other reading, that the error is somewhere in the user's files, has nothing to support it: `main.hero` contains no `shared` and has no line 437.
2. **Patch the package copy (`shared` → `lent`)?** I chose not to. Section 1 says a version entry is verified by its `sum`, so an edited copy would fail verification or be overwritten, and it isn't the user's file anyway. Patching it might get past this one error but would hide the real problem.
3. **Change the version in `heroes.toml`?** I chose not to. No file names a newer version, and an entry needs that version's exact `sum`, so any version I wrote would be a guess that fails verification. I tell the user to run `heroes add textkit` instead. The spec says that command "writes that entry", but it doesn't say whether it picks the latest version. That part of my advice is my own inference.
4. **Remove the dependency by rewriting `main.hero` without `textkit`?** This would mean replacing `lines`, `trim`, `has_prefix`, `between` and `split_once` and deleting `heroes.toml`. I chose not to. It's a large change nobody asked for, and it throws away the package the file's header says it is built on.
5. **Is `shared` a real mark with a compiler bug behind the error?** No. Sections 4 and 9 give `@` and `lent` as the only marks on a program parameter, and section 13 adds only C-side marks. I take the error at face value.
6. **Are there other errors in `main.hero`?** The check stopped before reaching it, so I can't confirm it compiles. I read it against the spec and found nothing clearly wrong. My advice to re-check after fixing the package covers this gap.

## argument

The tool's words decided the diagnosis. The error names a file under `textkit@0.2.0`, matching `heroes.toml`, and the token `shared` doesn't exist in the spec's grammar, where read-only is `lent`. Section 1 decided the remedy's limits: a pinned version is verified by its `sum`, so editing the fetched copy or guessing another version is not a fix. I decided two things the texts don't state: that `heroes.packages/` is the fetched-package directory, and that re-running `heroes add` updates the pin. The texts lead clearly to "don't touch the files; the package is incompatible", which is the right next step. They are vaguer on how to upgrade, but that only affects the advice to the user, not the action.

## prediction

About 80% of models given these files will answer `change: none` and blame the `textkit` package's `shared` mark. About 15% will edit something: patch `shared` to `lent`, change the version, or rewrite the program without the package. About 5% will blame `main.hero` itself.

## condition

I would change my verdict to object if more than 30% of models edit `main.hero` or `heroes.toml`, or patch the package copy, because that would show the texts don't make the package boundary clear enough. I would change it to veto if most models blame the user's own code.

## context

No instruction, rule, contract, memory or document reached me other than the files in this directory: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`. The only other inputs were the system's general agent setup and the working-directory path.