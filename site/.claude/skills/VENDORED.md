# Skills written elsewhere, kept here

Two of the skills in this folder are not this repository's: they were written
by other people, are published under the MIT licence, and are kept here as
their authors wrote them, so that every session that edits the site has them.
The author of Heroes asked for them on 2026-12-01: the whole site, both
editions, goes through `humanizer` in English and through
`italiano-scrittura-anti-ai` in Italian, after `no-ai-slop`, which is this
repository's own and wins where they disagree (`site/CLAUDE.md`).

| skill | upstream | commit | licence |
|---|---|---|---|
| `humanizer` | https://github.com/blader/humanizer | `a32f244` | MIT, `humanizer/LICENSE` |
| `italiano-scrittura-anti-ai` | https://github.com/mario-montanari/italiano-scrittura-anti-ai | `f8f29d8` | MIT, `italiano-scrittura-anti-ai/LICENSE` |

**What was kept**: each `SKILL.md`, its `LICENSE`, and for the Italian skill the
fourteen files of `references/`, byte for byte as upstream holds them at the
commit above, with one exception below.

**What was left out, and why**: everything that runs. `humanizer`'s
`scripts/validate-package.py`; the Italian skill's `scripts/` (a text checker
and a voice profiler with their tests), its `commands/` (`/calibra-voce`,
`/difendi`, `/traduci`), its `extras/` (a hook among them) and its images. A
session here runs no code fetched from elsewhere, and both skills say their
tools are optional.

**The one change**: the Italian `SKILL.md`'s section *Strumenti inclusi*
described those tools and told the reader to copy the commands into a
folder of commands this repository does not have. The section now
says, in one English paragraph, that they are not here. Without the change
the `records` suite read three citations of a path that does not exist.

**Why the Italian one is not English**: CLAUDE.md § 11 asks for everything
written here to be English. The author's decision of 2026-12-01 keeps this
skill in Italian, the language it teaches; `records` reads its folder as
Italian by design (`tests/harness/suite_records.hero`, `ITALIAN_BY_DESIGN`).

**To update one**: copy the same files from a newer upstream commit, apply the
change above again if the section still names those tools, and change the
commit in the table.
