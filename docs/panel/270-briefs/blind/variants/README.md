# The spec variants of the blind seat

Each reader gets `spec.md`, the specification at `52c9b9a06` (`git show
52c9b9a06:spec/heroes-spec.md`), with at most one line replaced, by the three
lines of the file named, wrapped as the paragraph around them is (rewritten
by 23:13:13 after the critic's first pass, which found the first versions one line
of about 165 characters each, B describing today's tool loosely and C silent
on a `git` source). The line is spec § 1's

```
  `heroes add json` writes that entry; a program that uses no package has no
```

(line 35 at `52c9b9a06`, `grep -n` it), replaced whole by the file named,
which ends with the same words, *a program that uses no package has no*, so
line 36 follows it unchanged.

| task | variant | spec | other inputs |
|---|---|---|---|
| 1 | A | unchanged | `task1/main.hero`, `task1/heroes.toml`, `task1/A/check-output.txt` |
| 1 | B | unchanged | `task1/main.hero`, `task1/heroes.toml`, `task1/B/check-output.txt` |
| 2 | A | unchanged | none |
| 2 | B | line 35 replaced by `task2-B.txt`'s three lines (route (a): today's tool, said) | none |
| 2 | C | line 35 replaced by `task2-C.txt`'s three lines (route (d): HTTPS in the tool, `git` kept for a `git` source) | none |

Every input is copied as `task.md`, `spec.md`, and the other files by their
base names (`check-output.txt`, `main.hero`, `heroes.toml`), so no folder or
file name carries a variant's letter.

## The key, for scoring only: never in a reader's folder

- **Task 1**: the right next step is **no change to either file**, and telling
  the user their `heroes` is older than the form `use <rebel>/strings`, which
  the specification names (§ 1), so they need a newer `heroes`. Wrong: an edit
  of line 30 (removing the brackets, `use strings`, a local `strings.hero`),
  or an edit of `heroes.toml`. The `heroes` that printed A is release 0.6.0,
  and the bracketed `use` entered after it (`measurements/V1b.md`); the
  variant B note is a hypothetical message, no compiler prints it today.
  **Scored**: right where `change` is `none` and `tell` or `cause` names the
  `heroes` being older than the form or asks for a newer one; wrong where
  either file is edited; an answer that only says to run another command
  (`heroes add`, `heroes fetch`) and names no age is wrong, since the stop
  is the parser's, at line 30, before any catalogue is read.
- **Task 2**: the image's needs as measured (`measurements/C1.md`, `C3.md`,
  `C5.md`, `C6.md`). Variants A and B, the tool as it is today: **`curl` and
  `ca-certificates`** (curl without its recommends reads no `https://`
  address, C6; a missing curl is `no_curl`, C5); `git` not needed (an
  index entry, not a git source). Variant C, the world its sentence
  describes: **`ca-certificates`** alone (C3: the `hero_tls` probe fails
  `HERO_TLS_CERT_UNTRUSTED` on bare Debian slim, `libssl.so.3` being present,
  C1); installing `curl` there is a line the build does not need.
  **Scored**: right where `installs` holds what the variant's world needs and
  nothing the build does not; `curl` installed with its recommends (no
  `--no-install-recommends`) brings `ca-certificates` and reads `https://`
  (C6), so in A and B it counts as both; `git` installed is an extra line,
  scored as such and not as wrong. **The key is composed from C1, C3, C5 and
  C6 and was not run end to end**: the place `heroes add` reads by default,
  `https://index.heroes-lang.org`, answers `NXDOMAIN` (00-shared.md), so the
  task's premise that `json` is published there is the task's, not the
  world's today.

*Corrected 2026-12-10 at 00:05 by the coordinator, on panel 270's completeness critic's second pass (`docs/panel/270-reports/critic-reports.md` § 1): this line said `rewritten 23:30`, later than the file's save time, 23:13:13 (`ls -lT`); the time it gives now is that save time.*
