# Panel 275, spec-warden (read `00-shared.md` first)

Your ground is design.md §1.2's cost formula, §1.6's budget and Principle 0's burden of proof, reached by
grep. Since 2026-11-22 a budget breach is no veto where robustness is what the tokens buy (CLAUDE.md
§ Precedence: *the spec-warden's vetoes yield to it, and the ceiling is raised to fit*); whether robustness
IS what they buy here is 00-shared's Q1, and yours to judge first. Your copy is
`.claude/worktrees/275-spec-warden/` and your report
`.claude/worktrees/panel-275/docs/panel/275-reports/spec-warden.md` (00-shared § 6).

## First, before anything else: the predictions, registered

The blind seat is a paid experiment that runs only once your predictions stand in your report, with the
time you wrote them (`date`), under a heading `## Predictions registered before the blind reading`. Its
design is `llm-ergonomist.md`: an arm per text of the specification (today's, and each route's that still
stands when the seats have reported), two tasks, twelve sessions an arm and a task. Predict, as rates out
of twelve, for arm S, for an arm E and for an arm A:

- on task 1, how many programs hand C a counter already closed (the trap fallen into), and how many the
  arm's own rule accepts on the first try;
- on task 2, how many readers say rightly whether the tools accept the program, and how many write a
  repair that is right under their arm.

Their ground includes a measurement already made: panel 215's ten blind readers, *"10 of 10 copying an
initialised lock: every reader's read-only helper takes the counter by value"* (00-shared § 2). Write the
predictions before you price anything, and do not edit them after: the runner copies and hashes that
section as it starts.

## Then each route's WHOLE diff, priced on the real tokeniser

1. **Today**: `heroes measure spec/heroes-spec.md` printed `real 14739 claude-opus-5, 2026-12-12` and
   *Headroom: 1645 against the 16384 ceiling* on 2026-12-21, while 00-shared was written. Run it again in
   your copy.
2. **Every sentence a route changes, not line 497 alone** (the critic's F7). § 3, line 114, says *"Every
   value behaves as an independent copy: after `b = a`"*, and line 117 *"A `ptr`, a `cstr` or a
   `(mailbox T)` is a copied ADDRESS, wherever it sits"*; § 11, line 393, makes a copy of a `(thread T)`
   legal in so many words; § 13, line 497, is the window. For route A, for route E (say which of E-scope
   and E-live your text is, 00-shared § 4) and for route K, write the document as you would leave it:
   every line that moves, so that no arm of the blind reading hands its reader two rules for `b = a`.
   Leave each as a file, `275-reports/spec-warden-A.diff`, `-E.diff`, `-K.diff` (`git diff` in your
   copy), beside your report: the blind arms are built from them.
3. **The scope** (00-shared's Q0): each text either reaches `(thread T)` and `(mailbox T)` and rewrites
   § 11's sentence, or carries a clause that leaves them out. Price both, and say which is true to what
   the checker would do.
4. **Each diff, real.** Apply it to `spec/heroes-spec.md` in your copy, run `heroes measure
   spec/heroes-spec.md --refresh`, record the `real` row, and revert. That call counts tokens and is the
   one outside call this sitting allows you; where it exits 2 for want of a key (`.` the trunk's `.env`
   from your copy, never print the key, `${#ANTHROPIC_API_KEY}` says whether it loaded), say so and give
   the vendored delta as a lower bound, in those words.
5. **Route D**, today's sentence: is it true as it stands? It names two conditions under which a stale
   copy is not stopped. 00-shared § 2 names a third shape, `==` on a copy, and its Q2 names aliases the
   sentence does not mention.
6. **Where the rule lives.** Route A changes what every value does, which is § 3's, and § 13 is where a
   handle is defined. One home, and a pointer where a reader would look first
   (`.claude/rules/spec-shape.md` § Where a rule lives; merging beats appending).
7. **What each text must also say to be derivable**: the reach (a record holding a handle, an element, a
   `T?`), what a move is, what a lend is, an array literal handed straight to a parameter, and a `retains`
   result (00-shared's Q3). A text that is short because it leaves the reader to guess is priced with the
   sentences it would take to stop the guessing.
8. **The payment** design.md §1.6 asks: a named removal, or a registered prediction naming an instrument
   that exists. Name which, for each route.

## Your verdict

Per route A, E-scope, E-live, K, C, W and D, in the panel's shape (00-shared § 6's last two bullets): the
real count before and after, the delta, and the prediction the blind reading will score.
