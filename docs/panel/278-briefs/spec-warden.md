# Panel 278, spec-warden (read `00-shared.md` first)

Your indicator is design.md § 1.2's cost and § 1.6's budget, reached by grep, and Principle 0's burden of
proof. Since 2026-11-22 robustness outranks both and the ceiling is raised to fit it: price, do not refuse by
price. Your copy is `.claude/worktrees/278-spec-warden/` and your report `docs/panel/278-reports/spec-warden.md`
(00-shared § 4).

## Before anything paid: your predictions, registered

The author allowed the llm-ergonomist's run (`llm-ergonomist.md`: 16 sessions, eight a variant). Your predictions for
it stand in your report **first**, under the line `## The prediction for the blind reading, registered first`, exactly
so, with the clock on the line below it, before any session starts: the runner refuses to pay until they stand, and
copies and hashes your report as it starts. Name for each choice point of that page's table the count of eight you
expect under each variant, and the count that would falsify the sentence. **Variant Y's six sentences are in
`blind/variant_y.py`**: read them first, since a sentence you would word otherwise is changed there before you
register, and never after. Do not open the area's `key.txt`.

## What you judge

1. **The count.** Re-run `heroes measure spec/heroes-spec.md` from your copy's root: 11,454 `maximum`, 15,012 `real`,
   1,312 free after the FFI's 60. The drafts of 00-shared § 3 are priced on the vendored tables alone. **The real
   price is `measure --refresh`, an API request: you make it only on the coordinator's word**, and what it costs falls
   inside the blind run's 20 USD, whose runner holds 1.00 for it. A landing needs one refresh in any case: `measure`
   gives no verdict on a changed specification until its pin moves (exit 1, `STALE`, run). Four runs, three requests
   each (`compiler/cli/refresh.hero`, two probes and the document, as panel 274's brief read it): the base, the short
   set, the whole set, the set you propose. Until the word arrives your counts are marked `provisional`, with the
   ratio named as an inference.
2. **Your own wording of each sentence**, attacked first at its truth and then at its length:
   - 3346: does § 1 name `heroes build` and `heroes run`, or the word that lists them all? Does § 13 name three
     commands, or is *"when a program is compiled"* true and shorter? A sentence that lists commands is one
     feature 974 would make false.
   - 3347: is the width of C's `long` the language's to tell or C's? The reader who writes a package on one platform
     learns nothing until another platform refuses it. Which positions must be named: the three that have a width (a
     value parameter, a result, a constant), or the five that have none? **12 of 12 readers already knew that
     `unsigned long` is 32 bits on Windows and none wrote the narrower parameter** (00-shared § 3), so the half that
     states the two widths may pay for nothing. And the first short draft is wrong on the program the defect comes
     from: it names no `unsigned long`, and on zlib's `uLong` it yields `i32` and `i64`, both refused, run.
   - 3347's sign: *"a result may be wider than C's"* accepts `int` to `u64` by its letter, and the compiler refuses
     it. This one is a sentence that is wrong today. The four-token repair is false in its turn, of `f64` for an
     `int`; the corrected one is 18 by the lower bound.
   - 3345: does *"its parameters follow the same rule"* already say that a `ptr` in a callback takes any pointee? If
     it does, the repair costs the specification nothing. And the handle's sentence, lines 457 to 460, already gives
     the spelling: is an example there worth more than a clause on `ptr`?
3. **The payment** design.md § 1.6 asks: for each addition a named removal, or a registered prediction naming an
   instrument that exists. Look for the removal first where the additions go: line 438, § 13's callback paragraph, is
   the longest line of the document, 628 words of 7,001 (`awk`, `wc -w`). `DELTA_GATE` is 50 and the commit's body
   says what paid.
4. **Panel 270's prediction**, *"spec § 1 at most +20 real tokens over 14,553 for everything the milestone
   delivers"* (its line 438): the whole document reads 15,012. How much of 459 is this milestone's, and what
   3346's sentence in § 1 adds. A prediction is scored, never worded again.
5. **What panel 277 may add**: if it gives `heroes` a verb that publishes, spec § 1 owes a sentence, whose draft it
   priced at 15 by the vendored count. Say only whether 3346's sentence, in your wording, would have to be
   written again beside it. The word *publish* stands in the specification twice today, lines 32 and 36, and neither
   says how (`grep -n -i publish`).
6. **design.md**: the words of the correction to Part 7 item 10, and whether **Part 8** item 19 (line 4842) owes one.
   Both are corrected underneath with their date, never rewritten.

## What you return

Your seat's structure (`.claude/agents/spec-warden.md`), one `verdict` for each defect, every
count marked measured, lower bound or inference, then `## Commands`.
