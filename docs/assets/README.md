# docs/assets — the pictures on the front page, and the rules they follow

Six files, three pictures, each one an SVG with a dark and a daylight twin,
written by hand but for the banner's name (rule 7). `README.md` selects between
them with `<picture>` and `prefers-color-scheme`, so a reader gets the one that
matches their theme.

| picture | what it is |
|---|---|
| `banner-*.svg` | the marquee, drawn after the home page's hero (`site/src/html/index.html`): the corridor of the book's cover converging on the sun, its glow, and centred over it the kicker between two rules of the sun and the name in lower case between the sun's quotation marks. The kicker's words are its title, label and alt text too, held to the home's by the site's build; the promise under it is markdown (rule 6) |
| `error-*.svg` | one real diagnostic, the compiler's own output |
| `fixpoint-*.svg` | the loop: C makes the compiler, the compiler makes the C, the two are the same bytes |

The art direction is the site's, route 3b, and it is not re-invented here: the
night in the dark twins and the day's paper in the light ones; the corridor of
the book's cover, which the site draws once (`site/src/components/Corridor.astro`)
and shows under the home's name at midnight and as the road at dawn, the
banner's polygons copied from it whole, the night's colours
(`.corridor.night`) in the dark twin and the dawn's (`.corridor.day`) in the
light one; one colour that shouts, the sun, spent on the disc the corridor
converges on and its glow, the name's quotation marks, the error and its
caret, and the arc that closes the fixpoint; and the diagnostic on the night
in both twins, since every code block on the site is the night whatever the
reader's theme. The palette is copied from `site/public/style.css`, both
themes, and the rules behind it live in `site/README.md` § Style guide and
§ The visual system. Until 2026-12-02 these pictures were the site's first
style, a cream plate, red over blue, gold quotation marks and a condensed name
in capitals; the three were brought to route 3b together, their content
untouched. That day's first banner followed the share card, the name beside
the bolt over a horizon; the author asked instead for the home page, the
corridor like the book's and the name in the middle, and it is the second.

## Eight rules

1. **The banner carries no measured number** (author instruction 2026-08-31).
   The four figures that used to sit along its bottom edge are markdown in
   `README.md` now, right under the picture. A number in a drawing ages in
   silence, because nobody re-measures a drawing, while CLAUDE.md §1 wants every
   count taken in the session that writes it. Markdown is also greppable, which
   an SVG label is not in practice.

2. **No picture here carries a measured number, and rule 1 now has no
   exception** (author instruction 2026-09-08, *"do not put exact numbers in the
   README, otherwise I have to update it a thousand times"*, applied to the
   picture inside it). **This rule read the other way until then**: the fixpoint
   diagram was allowed to keep three by author decision on 2026-08-31 — the seed
   build, the emission and the seed's size — on the condition that its comment
   named what was run and when, so a reader could re-run them instead of
   trusting them.

   **Nobody re-ran them, which is the finding.** By 2026-09-08 two of the three
   had moved: the drawing said `167 files` where the compiler had 189, and a
   seed build that is faster than the figure printed. The rounding that was
   supposed to protect the third did not, either — `22 MB` is still a measured
   quantity and still grows. The boxes now say the shape, `one file of C11`,
   `seconds`, `every module`, and the digits come from the commands in
   `README.md` § Build and try it, run on the reader's own machine. What the
   picture claims is the loop and its last line, and neither is a number.

3. **Twins differ ONLY in their palette block.** A layout change is made twice or
   not at all. The palette block is the first thing in each file for exactly this
   reason, after the banner's `<title>`, which an SVG wants as its first child
   and which is the same in both.

4. **Path data is written `M 14 0`, with the space.** A bare capital `M` followed
   by a digit is the milestone shape the net refuses in a living file
   (`tests/harness/suite_records.hero`, `records/numbered`), and every path
   starts with one, the banner's corridor and lettering among them. `editors/vscode/icons/` is excluded from that walk; this
   directory is not, and should not be.

5. **Compiler output in a picture is verbatim or it is not there.** The error
   card's six lines were compared character by character against what
   `heroes check tests/golden/check/typo-not-a-new-binding.hero` printed, and
   they are identical. That is why the em dash in the message stays:
   `site/CLAUDE.md` bans em dashes in outward-facing prose and exempts evidence,
   which is never edited. Each line is one `<text xml:space="preserve">` whose
   coloured runs are `tspan`s with no `x` of their own, so the glyphs flow and
   the caret row stays under the span it marks whatever monospace font the
   reader has.

6. **The banner carries no sentence either: the promise is markdown, and it
   is the site's line** (author instruction 2026-09-03). The site's hero
   promise changed in `f28e86b` and the banner went on saying the old one, so a
   sentence in a drawing ages exactly the way rule 1 says a number does. The
   line under the banner in `README.md` is now the same words, with the same
   `<em>`, as the `promise` paragraph in `site/src/html/index.html`, and when
   one moves the other follows. The picture keeps what does not change: the
   name and the corridor. **It kept the kicker too until 2026-12-02**,
   when the site's style came to it, and left it for a morning.

   **Amended 2026-12-02 by the author's instruction**, meant as: *put the
   writing "A language for the age of agents" in the logo*. The banner draws
   the home's kicker over the name again, as the hero sets it, and it is the
   one sentence a picture here carries; the promise stays markdown. The cause
   of this rule still holds, a drawing is read by nothing, so the kicker's
   words travel beside its outlines where a check can read them: each banner's
   `<title>` and `aria-label`, and the README's `alt` for it, are `Heroes: `
   and the home's `<p class="kicker">`, and the site's build holds the three to
   it (`site/src/lib/claims.ts`, `checkBannerLabel`, run by `checkReadme`). A
   kicker changed on the home turns the build red until the banners are drawn
   again with it (rule 7). Shown red on a wrong label the day it was written,
   then green.

   **And since that day the build holds the line to the home's promise**
   (`site/src/lib/claims.ts`, `checkReadmePromise`, run by `checkReadme`): the
   README had gone on saying *A whole language in one prompt. It compiles
   itself.* after the home's promise had become *Decades of
   programming-language history, condensed into fewer than 16K tokens*, and
   nothing read the two together.

7. **The banner's lettering is drawn, not set** (2026-12-02). An SVG shown as
   an image loads no font from anywhere, so lettering set in the site's faces
   would reach most readers in whatever their system has; it is paths instead,
   the outlines of the site's own faces, and no reader sees a fallback face.
   They were made as the home's hero sets them (`.hero .kicker` and `.hero h1`
   in `site/public/style.css`), on a page of the hero's two rules at a 1600px
   viewport, the corridor's 1600 units: the kicker Inter 600 at 1.4vw, 22.4,
   in capitals, tracked .2em, between two rules of the sun 3.4vw long and 2px
   high set .95em from its words; the name Inter 600 at 16.4vw, 262.4, in lower
   case, its quotation marks Old Standard Bold at 0.91 of its size and raised
   0.07 of theirs, .14em under the kicker. Headless Chrome laid the page out,
   each glyph's place and each rule's box were read back from it, and each
   outline was taken from `site/public/fonts/` by fontTools, Inter instanced
   at weight 600 and the optical size Chrome gives each size (22.4 for the
   kicker, 32, the axis's top, for the name), and placed there with the
   whole moved down to the corridor. Chrome's own rendering of the
   text and the outlines differ only in the anti-aliasing at a stroke's edge. A
   redraw repeats those steps, or draws the name again by hand: no script for
   it is kept, a script being what CLAUDE.md § 10 refuses. The twins' paths are
   the same bytes, so rule 3 holds.

8. **Nothing in a picture is raster** (the author, 2026-12-02, meant as: *make
   the image retina*). An image embedded in an SVG keeps its own pixels, and a
   screen of two or three device pixels to each of the picture's would show a
   grain or a glow drawn that way blurred; so every part is a path, a shape, a
   gradient or a filter, which the browser draws again at the screen's own
   density, and none is an `<image>` or a `data:` URI (`grep` finds neither in
   the banners). Measured the day it was written: both banners rendered by
   headless Chrome at device pixel ratios 1, 2 and 3, the left edge of the
   name's `h` spans one device pixel at each of the three, where a control, the
   dark banner kept as a 1x raster and shown at 3x, spreads the same edge over
   five.

## Checking a change

Open the file in a browser, or preview `README.md` itself: nothing here needs a
build step, a font download or a network. Two things are worth a look before a
commit, because neither shows up in the source: that the SVG still parses (an
unescaped `--` inside an XML comment is a silent killer, and cost one round
here), and that the text still fits its plate under a fallback font. The
banner has no text, its lettering being outlines (rule 7). The other two name `ui-monospace`, `SF Mono` and
`Menlo`, which only Apple's systems have, so a reader on Windows or Linux sees
the system's own `monospace`. DejaVu Sans Mono's letters are as wide as Menlo's,
0.602 of the size in both font files, and rendered on 2026-12-02 with DejaVu
Sans Mono or `Courier New` in their place, every line still stood inside its
plate. Until that day the banner's name was set in `Avenir
Next Condensed`, which exists on macOS and resolved to something wider almost
everywhere else.
