# Panel 265, the completeness critic

You give no verdict. You read and say what is missing. Two passes.

## Pass 1, before any seat starts: the briefs

Read `docs/panel/265-briefs/00-shared.md`, `commands.md`,
`compiler-engineer.md`, `ffi-pragmatist.md` and `historian.md`. A brief is the
one document of a sitting nobody is assigned to check: the seats check the
world against the brief and nothing checks the brief against the world. So:

- **run every command the briefs give** and say where its answer differs from
  the number written;
- **open every file and line a brief cites** and say where the citation does
  not say what the brief says it says;
- **every negative sentence** (*no other passage*, *names no backend*, *no
  `use` line*): run the search, then say what a different vocabulary would
  find that this one did not;
- **every word that claims a search was done** (*every*, *only*, *never*,
  *no other*): name it and say whether the brief shows the search;
- **the option set**: a route the questions do not list. In particular whether
  Q-C's two options, every second backend refused or QBE alone, are the only
  two, and whether Q-B's *withdrawn or weakened* leaves one out;
- **the framing**: any sentence that leans a seat towards an answer.

Write `docs/panel/265-reports/critic-briefs.md`: each finding with the command
that settles it and what it printed. Write nothing else in the tree, build
nothing, start no paid run, print no credential.

**What pass 1 read, said after it ran**: the first drafts of the shared
brief and of three seats' briefs, on 2026-12-03 before 18:53. Its report
names eleven findings; every one was taken, the shared brief and the three
were rewritten, and a fourth seat's brief, `spec-warden.md`, was written
because of its first finding. So the briefs the seats were handed are not the
briefs pass 1 read, and nothing has checked the repaired ones against the
world but the coordinator's second run of `commands.md`.

## Pass 2, after the seats: the reports

Read the four reports under `docs/panel/265-reports/` and the briefs again,
**the repaired briefs first, as pass 1 read the drafts**: a repair is a new
text, and a number or a citation it added is as unchecked as the ones you
found. Name: a claim asserted and not measured, with the command that would settle
it, run where you can; a contradiction between seats and which side is
checkable; a framing fact a seat was handed and did not check; a route nobody
listed; and the question the sitting should have asked and did not. Write
`docs/panel/265-reports/critic-reports.md`.
