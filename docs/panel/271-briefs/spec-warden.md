# Panel 271, spec-warden (read `00-shared.md` first; written 2026-12-11 between 00:56 and 01:00:34 CET (`date`, `stat`); repaired from 01:20 on the critic's first pass)

**Your copy**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/271-spec-warden/`, a detached worktree of
`792b884f2` (the shared brief's rules say how it is made and checked); take its compiler there by stage 3 or as a
byte copy of `.claude/worktrees/round-274/heroes` (the shared brief's rules), `./heroes --version` reading `sources
0d8e35f037428249` before any run, since the seed's compiler alone is `6a6f271f7d98b0d9` and its `measure` would not be
the one the shared brief's counts used. **Never
print a credential** (`gh auth status`, never `gh auth token`; the API key is read from the trunk's `.env` in a
subshell, `. /Users/joseph/Temp/heroes/heroes-lang/.env`, and only its length, `${#ANTHROPIC_API_KEY}`, may be
printed). **The one request to the network your brief names** is `measure --refresh`, one per candidate text and at
most nine in all, **the count this sitting's candidates need** (item 3 lists them: the four diffs, c2, a shorter 3006
sentence, the 3006 sentence at § 9:341, a 2358 replacement word, and the no-sentence route of the shared brief's
question 4(a)); not a count carried from an earlier sitting: panel 263's warden made **one** request (its report,
lines 6, 26 and 314, *"the one paid request"*) and panel 270's **five** (`270-reports/spec-warden.md:87`, *"Five
requests to `count_tokens` in all"*). What it bills, if anything, is unread here. No other paid run. **Write your report as you go** to
`.claude/worktrees/panel-271/docs/panel/271-reports/spec-warden.md`, and nothing else in that tree.

Your ceiling is the indicator (design.md §1.2, the spec's budget §1.6; grep them) and Principle 0's burden of proof;
you veto on a budget breach. Since 2026-11-22 CLAUDE.md § Precedence says the most robust solution wins, a new form
included, at the cost of the spec's size, and the ceiling is raised to fit; so say for each sentence whether
robustness is at stake, since that decides which rule pays for it.

1. **Register your prediction first**, before you read any code, as the first section of your report, headed
   exactly `## The prediction for the blind reading, registered first`, with the clock (`date`): for each blind task
   and arm (`docs/panel/271-briefs/blind/`: the three tasks, the four variants' diffs under `variants/`, and the key,
   `runner/key-answers.md`), the share of readers you predict answer as the key says, program by program, and for
   task 1 arm A the share answering `REFUSED`. **The blind runner refuses to start until that heading stands in that
   file, and copies your report, as it is then, beside its log** (`.claude/worktrees/271-blind/runner/run.sh`, its
   `WARDEN` and `HEADING`). Write it before anything below.
2. **Re-measure the spec**: `./heroes measure spec/heroes-spec.md` in your copy (the shared brief read 11,066
   cl100k_base, 10,879 claude-legacy and real 14,553, taken 2026-12-08, with the compiler of the frozen tree).
3. **Price every candidate on the real instrument**, in your copy, **from its root and with the path literally
   `spec/heroes-spec.md`** (`measure --refresh` refuses any path but `spec/heroes-spec.md` and `CLAUDE.md`,
   `compiler/measure/pinned.hero:106-112`): apply one
   candidate, `./heroes measure spec/heroes-spec.md --refresh`, record vendored and real, restore the file by
   `git checkout -- spec/heroes-spec.md` in your copy, `shasum` equal, and the next; read `git status --short` after
   each (panel 263's warden's, lines 26-31: `--refresh` printed the constants to pin, `SPEC_REAL_TOKENS` and the rest,
   and its `git status` then showed its report alone). The candidates: the four diffs under `blind/variants/` (vendored, measured by `heroes measure` on
   each whole file: (S) +29, (M) +48, 3006's sentence +67 cl100k_base / +64 legacy, 2358's removal -27 / -28); panel
   263's c2 in place of c1 at § 9:341 (its text, `docs/panel/263-briefs/blind/registration.md:30`); the shared brief's
   question 4(a), no sentence in § 13 and § 9:341's *"the stack C called the callback on"* corrected to *"a stack this
   runtime gives it"* alone, priced beside the +67 one; and any wording you would rather adopt, in particular a
   shorter 3006 sentence, whether it lives at § 9:341 or § 13:438, and a word replacing 2358's clause. If (M) is to
   reach a call through a function value (the shared brief's question 1(g)), its mark enters § 3's `TypeArg`
   (`spec/heroes-spec.md:128`) as well as `Param`, which `spec-1C.diff` does not price: say what that adds, by the vendored count unless one of
   the nine requests is spared for it.
4. **Question 1(c), yours above all**: does today's text promise the compile-time refusal through a wrapper? Read
   § 13:487-497 whole and § 9; the words *one function at a time* stand in the compiler's note and in no line of the
   spec (the shared brief's grep). If it does, the repair is the compiler's under CLAUDE.md § 12 and the sentence
   (S) or (M) adds is a clarification, not a payment; if it does not, which of (S) or (M) the text should carry, and
   what (M)'s grammar line costs. Say what a reader of a package's signature alone can know under each.
5. **Question 3(e)**: does § 13:464's clause go whole with feature 2358, or must a word replace it (a value C leaves
   undefined in a fetched header, refused at build either way)? `grep -n -i undefined spec/heroes-spec.md` prints one
   line, 438, where a signal handler's jump interrupted a C library function that is not async-signal-safe and
   *"POSIX leaves every later call of such a function undefined"* (`longjmp`'s page), not a constant; no line says that a constant C leaves undefined is
   refused (`grep -n -i 'C leaves'` reaches only line 438's callback clause).
6. **Question 4**: is the 3006 candidate true as the shared brief measured it (4,210,688 and 81,920 bytes held per
   callback, 16 KiB above the room and the floor, the 16 KiB being the stack's record's page by the code,
   `runtime/parts/cbstack.c:74-76` and `:1484-1498`, so 4 KiB on a 4 KiB-page Linux by the same code, unrun there),
   and does a sentence that leaves the page out stay true? Which of
   (S), (M), 3006's sentence and c2 are paid by design.md §1.6, by the payment rule's own terms, and with what.
7. Verdict per question you judge (1, 3, 4, 5), your conditions, and one prediction with the milestone at which it
   becomes checkable.
