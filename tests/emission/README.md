# The blessed emissions

One file per program: the C that **both** compilers emitted for it, byte for
byte, on 2026-08-18 — the last day the bootstrap and the self-hosted compiler
both existed and `heroes-cli/tests/differential.rs` in the Rust bootstrap at `m-bootstrap-archive` was green over all
142 of them.

Nothing here is hand-written and nothing here is edited. The instrument that
reads these bytes, the argument for storing the whole C rather than a hash, and
the four guards that keep the oracle from quietly stopping are all in
`tests/harness/suite_emission.hero`'s module doc — its only home.

**Every byte but the two the compiler writes about itself** (2026-11-29, lane
emitstamp): each file holds `{\version}` where its first line, the stamp,
names the compiler's release, and `{\sources}` where its sources line beside
`main` holds the program's key, so neither a release nor a change of
`runtime/` moves a file here. The comparison renders the two with the release
`heroes --version` names and the key the compiler writes, and compares the
whole file byte for byte; the blessing below writes the placeholders, never
the values. The form, its spellings and why no C the emitter writes holds them
are `tests/harness/emission_template.hero`'s.

    heroes run tests/harness/main.hero -- <compiler> emission

To re-bless, deliberately, after an emitter change that is *meant* to change
these bytes:

    UPDATE_EMISSION=1 heroes run tests/harness/main.hero -- <compiler> emission

and to bless the programs whose label holds a third word alone, a new program's
first of all, which is what a program with nothing blessed is told to run:

    UPDATE_EMISSION=1 heroes run tests/harness/main.hero -- <compiler> emission run/loop

CLAUDE.md §9 follows the bytes: a regeneration that turns a red suite green has
its diff read and quoted in the commit body. What changed here is what changed
for every Heroes program in the world, so it is worth the minute.

The name of each file is its program's path, flattened — `run-loop.c` is
`tests/golden/run/loop.hero`, and `examples-json-main.c` is
`examples/json/main.hero`. A case that is a folder is named by its folder:
`run-package-one-index-written-two-ways.c` is
`tests/golden/run/package-one-index-written-two-ways.case/main.hero`. A file no
program claims is a failure, not a leftover.

**A program whose emission is each platform's own has one file per platform**
and none for every platform (defect 2925, 2026-11-28): its C names what the
platform's headers declare, or marks a macro its clang defines (defect 3401),
so each platform writes other bytes, every one of them right. The program is
named, with the measurement that found it, in
`tests/harness/platform_skips.hero`'s `platform_emissions`, and its file is
its flattened path, an `@`, and the platform as
`tests/harness/platform_name.hero` names it from clang:
`examples-sqlite-main@darwin-arm64-macosx27.2.c` is this Mac's, under its
macOS 27.2 SDK, and `examples-sqlite-main@linux-aarch64-debian13.c` the Linux
arm64 image's. Each platform compares its own and blesses its own, by the
commands above run on that platform; a platform with nothing blessed is told
so, a failure that names the platform, never a pass. When a platform moves, a
new SDK or a new release of its distribution, its new name is told as a
platform with nothing blessed, and the files of the name it left are retired
in the commit that blesses the new.
