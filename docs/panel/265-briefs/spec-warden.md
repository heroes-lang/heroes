# Panel 265, spec-warden

Read `docs/panel/265-briefs/00-shared.md` first. Your seat is the indicator
(design.md §1.2 and §1.6) and Principle 0's burden of proof, and here the
second matters more than the first. Your report is
`docs/panel/265-reports/spec-warden.md`, written as you go.

## The count, measured

`./heroes-next measure spec/heroes-spec.md`, run 2026-12-03 in this tree:
the `real` row reads **14,517** tokens (its pin is of 2026-11-30), with 1,867
of headroom under the 16,384 ceiling as that command prints it. **Before and
after are the same number under every option the shared brief lists**: none
of them writes a token of the specification. That is a claim about the option
set, so say if you find an option that needs one.

## What you are asked

1. **Does the specification already say this?** Spec § 13,
   `spec/heroes-spec.md:413-414`: *clang checks every result type, constant
   and record field against that header*. Read § 13 whole. Does a code
   generator whose path leaves clang out contradict a sentence of the
   specification, so that the refusal is the spec's before it is
   design.md's? Or does § 13 promise a check and leave who generates the code
   unsaid? Say which words carry it.

2. **The burden of proof on a permanent refusal.** Part 6's rule came from
   your seat (panel 039): *a row here must be falsifiable by the compiler*
   (`docs/design.md:3615-3625`), and CLAUDE.md § 12 holds a refusal to a
   feature's standard. The critic names a tension the first draft did not:
   **a falsifier turns the author's *never* into *never unless X***, and
   §3.2, which records alternatives *so they don't get relitigated*, asks
   none. So, of Q-C's options:
   - is a second backend a *feature or tool* of the kind Part 6's table
     holds (`docs/design.md:3626`), or architecture whose record is §3.2?
     Items 1, 8, 9, 11 and 14 of Part 7 left for Part 6, at panels 119, 137,
     138, 140 and 141, and item 12 left for neither, *examined and
     deliberately unplaced, in the paragraph under Part 6's table, with
     three joint return conditions* (`grep -n 'Left this list'
     docs/design.md`, six lines, `:3792` to `:4209`): read what kind of thing
     each was, and whether item 12's form, a third home, fits this one;
   - if the refusal lives in §3.2 or in Part 2, does CLAUDE.md § 12's
     standard still reach it, or has a permanent refusal then been made with
     no burden of proof, the asymmetry Part 6's rule exists to close?
   - whichever home: is *never unless X* a weakening of what the author said,
     or what a refusal means in this document? The author reads the sittings
     and will choose; say it so that the choice is clear.

3. **Q-A, the candidates, held to the rule.** For each candidate falsifier the
   shared brief lists, say whether it names *the program or the compiler fact
   that would make it wrong* in a form a reader can check, and where its
   witness would live (`tests/golden/` for a program, `docs/measurements/`
   for a measurement). A falsifier nobody can run is the thing your rule
   refuses.

4. **Q-B, the sentence that replaces §1.11's point 1.** Of the options, which
   leaves design.md making no claim that nothing tests? A sentence withdrawn
   costs nothing; a sentence kept on an instrument that does not exist yet is
   a prediction, and you know what an unscored prediction becomes here
   (`/step` § 5's checklist, *score every prediction whose milestone this
   is*). Panel 107's prediction, to be scored at *M-qbe-backend close*, is
   the live example: say what the ledger owes it now.

## Your veto

On a budget breach, which no option listed can cause, and on a refusal
entered with no burden of proof.
