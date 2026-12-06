# M-qbe-backend — the proof that the IR is not C in disguise


**Scheduled, no warrant**, and its warrant is stated here more honestly than
"a second backend" ever did. Two things were bought when panel 001 replaced QBE
with C emission, and one of them was never paid for: **as long as exactly one
backend exists, "the IR is target-agnostic" is an assertion no artifact tests**,
and the IR could be a C pre-processor wearing an abstraction's name without
anything in this repository noticing. QBE from the same IR (~500 lines) is what
turns that sentence into a measurement — and it restores the register-allocation
and instruction-selection lesson, which is the half of a compiler this project
deliberately handed to clang (DESIGN-LOG 2026-08-03, panel 001).

**A comparison read on 2026-10-25, and this row's first item.** Goose's
implementation notes open with what a second implementation must preserve and
what it need not (github.com/aardappel/goose, [goose/docs/implementation.md](https://github.com/aardappel/goose/blob/master/docs/implementation.md)): "the
same evaluation, mutation, results and required runtime failures ... It does
not require the same AST, specialization count, stack numbering, optimization
thresholds, generated C text, or diagnostic wording." The fixpoint here
compares emitted C byte for byte, which a second backend cannot share, so the
sitting that opens this row writes that contract first, before a line of the
backend.

## Retired into none, 2026-12-03

**Retired 2026-12-03 into none**, by the author's answer of that day, *never*, given to the
question whether taking this backend out of the chain meant not now or never
(`docs/roadmap/scheduling.md`, the entry of 2026-12-03). No milestone takes this row's work, so
the page has no row and owes none (`records/homes`). What it argued stands at its dates and is
not answered by leaving: *as long as exactly one backend exists, "the IR is target-agnostic" is
an assertion no artifact tests* is as true without this row as it was with it, and design.md
still says the opposite of the author's answer in two places, Part 7 item 15, *scheduled,
post-fixpoint*, and §1.11, which rests *the IR stays clean and backend-agnostic* on that
schedule. Both sentences go to a sitting (CLAUDE.md § 4), whose file under `docs/panel/` is
where the refusal and the fact that would make it wrong are written. The row's two issues: task
938, *the QBE the sitting will meet is not the one panel 001 rejected*, is that sitting's
reading; feature 813, *every local is hoisted, so a recursive frame is sized by the whole body*,
is about the C the compiler emits today, whatever the backend, and M-homed-issues gives it its
outcome.

**The sitting sat on 2026-12-03, panel 265** (`docs/panel/265-no-code-generator-but-the-c-emitter-reads-the-ir-refused-with-the-one-falsifier-the-c-route-can-show-and-the-claims-that-rested-on-a-second-backend-withdrawn.md`, ratified by the author's readings of 2026-12-04 and
2026-12-06, decision issue 3065). design.md Part 6 now refuses every code generator
that reads this compiler's IR and writes anything but C, with the falsifier the C route can show;
Part 7 item 15 is struck and left for Part 6; §1.11's *backend-agnostic* claim is withdrawn and
the IR's measured facts stand in its place (`fa301b7ce`). Task 938 closed with that commit;
feature 813 stays on M-homed-issues, the home the sitting confirmed; and this row's GitHub
milestone holds no open issue, closing it being the author's write.
