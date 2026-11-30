# Studio brief: a better sans serif for the name "heroes"

## Who you are

A type-led brand designer: wordmarks, custom lettering, the face chosen for a
product's name. Your sites have won Awwwards Site of the Day; you have set
the name of a programming language or a developer tool before. You judge
letterforms one by one, and you can say why a face is right in terms of
specific glyphs, not adjectives.

## The request, in the author's words (meant as)

*Find a better sans serif font for the "heroes" lettering; study it with a
designer.* Better than what the page has now, which is below.

## Where things stand

Route 3b, "Midnight to dawn", is the author's chosen direction. Read it
yourself: `route-3b/index.html`, `route-3b/style.css`, served at
`http://127.0.0.1:4407/route-3b/index.html`; renders in `route-3b/shots/`
(`r3b-index.html-1440-dark.png`, `-1920-`, `-390-`).

- **The name today**: the hero's `h1`, rule `.hero h1` in `route-3b/style.css`:
  - lower case `heroes` (CSS `text-transform`; the source says `Heroes`);
  - Avenir Next Demi Bold 600, `letter-spacing: normal`, cream `#ece5d5` on
    the night `#0a0e1b` with grain;
  - size `clamp(min(92px, 21vw), 16.4vw, 330px)`;
  - wrapped in curled quotation marks set in Didot, in the sun `#e8622c`.
  The author set this up themselves in the browser's inspector, so lower case,
  untracked, semi-bold and the Didot quotes are their taste. What is open is
  the FACE: they ask for a better one.
- **The same name small** is the menu's mark, rule `.mark`: 25px, beside a
  two-tone bolt. A face that wins at 300px must hold at 25px and on a phone
  (the name is 82px wide at 390).
- **The rest of the page's type**: Didot for display (titles, the promise in
  two lines under the name, the hours), Charter for reading, Avenir Next for
  labels (the kicker above the name is Avenir Next 600, caps, tracked .16em).
- **The book the language grew out of**: `route-3b/images/cover-en.webp`. Its
  title, "Heroes of code", is set in a bold grotesque. Which face it is, and
  whether matching it would tie the site to the book, is worth a look: decide
  by rendering candidates beside the cover, and say *unconfirmed* unless a
  render matches.
- **What was tried before**: `route-3b/specimen.html` sets the name in caps in
  seven faces. The author then moved to lower case.

## What to deliver

Work in `wordmark/` beside this file; it is served at
`http://127.0.0.1:4407/wordmark/`.

1. **Enumerate the sans serif faces actually installed** on this Mac:
   `/System/Library/Fonts`, `/System/Library/Fonts/Supplemental`,
   `/Library/Fonts`, `~/Library/Fonts`. Say in the report where the list
   came from.
2. **A specimen page**, `wordmark/specimen.html`. It shows the name in its real
   setting for 8 to 12 candidates (faces and weights; today's Avenir Next Demi
   Bold is row 0):
   - the kicker above, the two-line promise below, the Didot quotes, the night
     background;
   - every candidate scaled to the same width as row 0, the composition's
     constraint;
   - a strip with each at 25px as the menu mark;
   - a strip at phone size.
   No other script than one that scales names to a width.
3. **Renders** with the studio's tool, `../tools/shoot.mjs`; its usage is at
   the top of the file:
   - page paths take a leading slash;
   - one anchor per run, because two anchors of one page in one run hang;
   - `WIDTHS=1440x<tall enough>` captures a long page at full size.
   **Look at every render with the Read tool** before you judge it.
4. **Your recommendation narrowed to three**, each also rendered in the hero
   at 1440 and 390. You may copy `route-3b/` into `wordmark/` to do that.

## The production question, which your report must answer

The page names faces installed on this Mac. A visitor on Windows or Android
has none of them (Avenir Next, Didot and Charter are Apple's). For the real
site the name must look the same everywhere. Say which route you recommend
for the chosen face, and why:
- the name drawn as SVG outlines;
- a self-hosted font under an open licence (SIL OFL);
- a licensed web font.
For an installed face, say what its licence allows for outlining a logo, or
that you could not establish it.

If the best face is NOT installed, you may name at most three such faces as
proposals, each with:
- its foundry;
- its licence;
- the glyph-level reason it beats every installed candidate;
- the words **not rendered**.
You must not download them or request them: the coordinator asks the author
first.

## Your final message (the harness refuses an agent's report file)

1. **The verdict in three sentences:** what is wrong or right about Avenir
   Next Demi Bold for this name, and what you recommend.
2. **The three finalists, ranked.** For each:
   - the CSS (family stack with fallbacks, weight, letter-spacing, and the size
     factor that keeps row 0's width);
   - what its h, e, r, o, s do for this word, and how it sits with the Didot
     quotes, the Didot promise and the Avenir kicker;
   - how it holds at 25px and on the phone.
3. **The production route** (above).
4. **Rejected,** and why, one line each.
5. **The paths of the renders** that show the difference best.

## Bounds

- Write only inside `wordmark/`. Never write in `/tmp`, `/private/tmp` or
  any scratchpad, not even for a moment.
- Never touch `route-*`, `compare*.html`,
  `/Users/joseph/Temp/heroes/heroes-lang/site/`, or any worktree.
- No download, no network request, no web font, no git writes.
- Stop every process you start, and never stop the server on port 4407.
- No em dashes in anything you write.
