I couldn't save `report.md` because I only have a Read tool here, so the full report is below.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program isn't the problem: the check stopped inside the `textkit` 0.2.0 package, which needs heroes 0.8.0, and you are running heroes 0.7.0. Install heroes 0.8.0 (tag `v0.8.0`) and run `heroes check main.hero` again. If you need to stay on 0.7.0, run `heroes add textkit` instead; it rewrites `heroes.toml` to the newest `textkit` that 0.7.0 can check, and then you check again in case that version's `strings` functions differ.
- **cause**: The `textkit` 0.2.0 package uses a parameter mark, `shared` (`strings.hero:437`), that heroes 0.7.0 can't parse, because the package needs heroes 0.8.0.
- **confidence**: 5
- **sections**: 1 (packages, `heroes.toml`, `heroes add`, a `use <pkg>/module` line), 4 and 9 (the parameter grammar, `Param = … ident ":" Type [ "lent" ]`, which has no `shared`)

## verdict

**approve**. The error is in a package file (`heroes.packages/textkit@0.2.0-…/strings.hero`), not in `main.hero`. The tool's note names the cause (version 0.7.0 against a need for 0.8.0) and gives two exact fixes. Section 1 confirms that `heroes add` is what writes a catalogue entry, so the right first step is to change nothing by hand.

## choice_points

1. **Edit nothing, or edit a file.** I edited nothing. The alternative is hand-editing `heroes.toml`, for example lowering `version`. That would need a `sum` I can't know, so verification would fail. Rewriting `lines(s: str shared)` would mean patching a downloaded package the user doesn't own. The tool's words decided this one.
2. **Which fix to recommend first.** I put upgrading to heroes 0.8.0 first, because it keeps the package version the program was written against. The other fix, `heroes add textkit`, changes the toml and may bring an older `textkit` with a different `strings` API (for example `between`, `split_once`, or labels like `s:` and `sep:`), which could cause new errors in `main.hero`. I made this choice; the tool offered both options equally.
3. **Whether to also check `main.hero` for other errors.** I scanned it and found nothing that clearly breaks the spec, so I didn't claim any. The check never reached `main.hero`, so I'm only saying it may have its own errors once the package parses. I decided this.
4. **What `shared` means.** I didn't try to interpret it. The spec I was given (seemingly the 0.7 language) has no such mark, which matches the parse error. The text decided this.

## argument

The tool printed where it failed (a package's file, not the user's), why (the package needs a newer compiler), and how to fix it (heroes 0.8.0, or `heroes add textkit`). Section 1 says `heroes add` writes catalogue entries along with the exact version and `sum`. So hand-editing `heroes.toml` is wrong, and so is touching `main.hero`. The one thing left to judgement is which fix to put first. A model that reads the note doesn't need to guess the cause. The main way to go wrong is to "fix" line 437 or the toml by hand, and the note heads that off.

## prediction

At least 80% of models given these files will answer `change: none` and point the user to heroes 0.8.0 or `heroes add textkit`. Under 10% will edit `main.hero`.

## condition

I would move to **object** if more than 25% of models edited `heroes.toml` or the package source by hand, or blamed `main.hero`. I would move to **veto** if `heroes add textkit` under 0.7.0 actually picked a version that is incompatible with the documented API without saying so.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `check-output.txt`), only the agent's system setup reached me: that I'm a Claude agent, plus the working directory and date. No other rule, memory or document from this project did.