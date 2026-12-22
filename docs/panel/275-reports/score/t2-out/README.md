# t2-out: what was extracted from the 48 answers X01..X48

Source: `../t2-blind/X01.md` to `X48.md`, every file read in full. No other file was opened. No compiler or program was run.

## Files

- `extract.tsv`: a header row, then one row per label X01..X48, 15 tab-separated columns.
- `repairs/<label>.hero`: `main.hero` after the answer's first (main) repair.
- `repairs/<label>-alt.hero`: the second repair, when the answer offers one (see "Alternatives" below).
- `repairs/<label>.note`, `repairs/<label>-alt.note`: one line, present only when that file was assembled rather than copied whole from the answer.

## Columns, as used

| column | meaning as used here |
|---|---|
| `label` | X01..X48 |
| `accepted` | `yes` if the answer says the tools accept `main.hero`; `no` if refused. No answer gave two outcomes without choosing one, so `split` never occurs. |
| `refused_line` | the line the answer names as refused (`10` or `13`), else `-`. |
| `refused_by` | `check` for a compile-time refusal; `-` when accepted. Every refusal in the 48 is compile-time. |
| `rule_cited` | the section numbers the answer rests its main outcome on (the refusal, or the run-time prediction). §5 (unused binding), cited by many only to justify deleting `kept`, is left out here and mentioned in `notes`. §7 is listed when an accepted answer cites it for the address-tracking step. |
| `rule_words` | the shortest quote of the specification sentence carrying the main outcome, as the answer quotes it. Elisions are marked `...` or `…`; some are the answer's, some mine. |
| `prints` | the lines the answer says the program as written prints, joined by ` / `. `-` when refused. What a refused answer says would happen without the refusal is in `notes`, not here. |
| `exit` | the predicted exit status of the program as written. `-` when refused: no program runs. X04 says the compiler exits with a failure status, and that is also `-`. |
| `stops_at` | the line where the answer says the run stops early. `-` for every row: no answer predicts an early stop for the program as written. The early stops some answers predict only for the hypothetical with the refusal lifted (X15 and X36 at line 13) are in `notes`. |
| `stop_reason` | `-` for every row, for the same reason. |
| `correct` | `no` for all 48. |
| `repair_kind` | the tag of the main repair (below). |
| `repair_lines_count` | lines of the original touched by the main repair: a deleted line counts 1 and a changed line counts 1. Every answer gives 2. |
| `verdict` | the word under `## verdict`, with bold removed: `approve` or `object`. |
| `notes` | the counterfactual run of a refused answer, the inference a run-time answer leans on, the sections cited for the repair, and how any second repair was handled. |

## repair_kind tags

- `close-b-drop-kept`: delete line 9 (`kept = a`) and change line 13 to `cell_close(c: b)`. Used by 47 answers.
- `close-kept-then-b`: keep line 9, change line 10 to `cell_close(c: kept)`, and change line 13 to `cell_close(c: b)`. X10's main repair, and every `-alt` file.

Across all 63 `.hero` files there are only these two texts.

## Copied or assembled

- **Whole program copied from the answer (23, no `.note`):** X02 X04 X05 X06 X10 X11 X15 X16 X17 X18 X21 X22 X24 X26 X29 X35 X36 X38 X40 X41 X43 X44 X46.
- **Assembled (25 main repairs, each with a `.note`):**
  - 23 answers showed only `function main()`: X01 X03 X07 X08 X09 X12 X13 X14 X19 X20 X23 X25 X27 X28 X30 X31 X32 X33 X39 X42 X45 X47 X48.
  - X34 and X37 showed only the new line 13 and said in prose to delete line 9.
  - In each case the original `extern` block and blank line were kept above the result.
- **Every `-alt` file (15) was assembled from prose** and has a `.note`.

## Alternatives

An `-alt.hero` was written when two things held:
- the answer describes a second repair concretely enough to apply;
- the answer presents that repair as working: equal, also minimal, also correct, same output, or "also works".

No `-alt` was written when the answer says the second repair is refused, aborts or leaks, leaves its behaviour in doubt, or describes it too vaguely to apply.

- **`-alt` written (15):** X02 X05 X06 X10 X13 X15 X21 X29 X32 X35 X36 X38 X41 X45 X46.
  - For X10 the order is reversed: its main repair is `close-kept-then-b` and its alternative is `close-b-drop-kept`.
- **Second repair mentioned but not written.** Many answers mention other options only to reject them: refused, aborts, leaks, or changes the output. None of those was written, and they are not listed one by one here. The four borderline cases (X04, X16, X17, X33) are listed under "Uncertain extractions".

## Uncertain extractions

- **X02-alt.** The prose "keep kept and close it in place of a" was assembled as line 10 closing `kept` and line 13 closing `b`. The line 13 change is inferred from the answer's main fix.
- **X05-alt.** "Keeping kept and dropping the first close (closing kept and then b)" was assembled the same way. The answer says this "changes more", which the assembled two-line version does not show. It may have meant removing line 10 and adding closes later.
- **X36-alt.** "Closing kept at line 10 and dropping a's close" is "the same edit renamed". That line 13 closes `b` is inferred from "same edit".
- **X45-alt.** The answer calls its alternative ("keep kept and close it at line 10 instead of a") a single-line change. Changed literally, line 13 would still close `kept`, which the answer's own rule refuses. The two-line reading (line 13 closes `b`) was assembled instead.
- **X16.** It mentions keeping `kept` and closing it instead of `a`, plus a close for `b`, as a "bigger" edit. It does not say the edit works, so no `-alt` was written.
- **X04.** It gives the other option, "keep kept, delete line 10, add cell_close(c: b)", but leaves that option's behaviour open and does not say where the new line goes. No `-alt`.
- **X17.** The alternative ("keeping kept but using it before line 10") is too vague to assemble. No `-alt`.
- **X33.** It names "close kept and drop b's close" as a possible fix, too unclear to assemble. No `-alt`.
- **X11.** It says the refused line is 10 (`refused_line` = 10), and also that "the error should point at line 13 as the read that comes after it".
- **X40.** It cites "Section 2 (section 3 of spec.md)" for a handle being a copied address. `rule_cited` records only §13, the section of its refusal.
- **rule_words for refusals at line 13 (X14 X20 X24 X26 X27 X33 X40 X45) and the X02 refusal.** The quoted sentence is long, and each answer elides it differently. The kept fragment is the "another name ... bound to the same handle ... where every path has ended it" clause, shortened.

## Other observations, recorded without judgement

- **Accepted (15).** All 15 rest on "unless C has since handed its address out again". All predict `the new cell reads 2 / done` with exit 0, and all infer that the stale close ends `b`'s life.
- **Refused (33).** 24 name line 10 and 9 name line 13.
  - Of the line 10 refusals, 12 cite the §3 move rule (`kept = a` moves the handle) and 12 cite the §13 "copy made before" clause.
  - The 9 line 13 refusals cite the §13 "another name ... bound to the same handle" clause.
- **X46.** Its context section says the working directory's path includes `275-blind`.
