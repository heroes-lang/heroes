# Studio brief: route 3b in faces anyone's screen will show

## Who you are

A typographer who makes type systems ship: you match a design drawn in
proprietary faces with open-licence ones a site can host, and you judge the
match by measurement and by eye, glyph by glyph. You have Awwwards-level
taste and a production engineer's caution about licences and file weight.

## The request (the author, meant as)

*Finish route 3b with your recommendations.* One of them: every face on the
page is Apple's, so a visitor on Windows or Android sees fallbacks. Replace
each with the closest face that is **under an open licence** and **already
on this Mac**.

## What route 3b uses

Read `route-3b/style.css`, served at `http://127.0.0.1:4407/route-3b/`;
the renders are in `route-3b/shots/`.

| Token | Today | Used for |
|---|---|---|
| `--f-display` | Didot, roman and italic, 400 (28 rules) | the hours, section titles, the promise, figures, the epigraph, the thesis, the chapter's titles |
| `--f-text` | Charter, 400, italic, 700 | reading |
| `--f-label` | Avenir Next 600, caps tracked .12 to .16em | kicker, menu, buttons, labels |
| `--f-mono` | ui-monospace, SF Mono, Menlo | code, 13 to 15px |

Two things are decided and stay as they are:
- the name `heroes` in Inter (`--f-name`, from
  `~/Library/Fonts/Inter-VariableFont_opsz,wght.ttf`);
- its quotation marks in Old Standard Bold (`--f-quote`, `route-3b/fonts/`).

My recommendation for the labels is Inter, so the page has one sans family;
confirm it or refute it by measurement.

## Where to look, and only there

- TeX Live: `/usr/local/texlive/2026/texmf-dist/fonts`, with each package's
  licence under `texmf-dist/doc/fonts/<package>/`. Already seen:
  - `truetype/sil/charissil`: Charis SIL, Charter's open descendant;
  - six Didones listed in `quotes/index.html` (Theano Didot has no italic);
  - `opentype/rsms/inter` may exist.
- `~/Library/Fonts`: Inter, JetBrains Mono, and others.
- No download, no network.

A licence counts only when you have read it in a file. Say which file.

## Method

Measure shared ink the way `quotes/iou-quotes.js` does:
- draw a sample in today's face and in the candidate;
- scale the candidate to the same ink height and lay the two ink boxes on
  each other;
- report shared ink over ink in either.

Use samples from the page's own text, roman and italic apart. Then render a
specimen and look at it with the Read tool. The tool is
`../tools/shoot.mjs`; its usage is at the top of the file. Page paths take a
leading slash, and one anchor goes in each run. An `eval` that hangs past 100
seconds is to be killed and retried, never waited on.

## Deliverables, in `webfonts/` (create it; it is served at `/webfonts/`)

1. `fonts/`: the chosen files, copied, each beside its licence text.
2. `specimen.html` and its renders: today's faces against the chosen ones, on
   the night background and on the dawn's cream.
3. `webfonts.css`: the `@font-face` rules, with URLs written as `fonts/<file>`
   relative to `route-3b/`, and the new values of the four tokens, ready for
   the coordinator to paste. Include `font-display` choices and their reasons.

## Your final message (the harness refuses agent report files)

1. A table, one row per token:
   - the face chosen and its weights and styles;
   - the shared-ink score against today's face, roman and italic;
   - the licence file you read;
   - each file's size in KB.
2. What each choice loses against today, in one line each.
3. The faces considered and rejected, one line each.
4. Weight on the wire: the total KB, and which files a production build should
   convert to woff2 or subset. Say it is unrun if no converter is installed.
5. The render paths that show the match best.

## Bounds

- Write only inside `webfonts/`. Never write in `/tmp`, `/private/tmp` or
  any scratchpad.
- Never edit `route-*`, `quotes/`, `wordmark/`, `compare*.html` or anything
  outside the studio.
- No git, no network, no download.
- Stop the processes you start, and never stop the server on port 4407.
- No em dashes.
