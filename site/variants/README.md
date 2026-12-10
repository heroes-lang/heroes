# Variants of the site, kept out of the build

Five versions of heroes-lang.org, kept here beside `site/parking/` and for
the same reason: so the work is not lost, and a later redesign can take from
them.

- `original-light-up/` is the site as it stood when the redesign began.
- Three are redesigns that were drawn and not chosen.
- `midnight-to-dawn/` is the direction the author chose. It stays here as the
  prototype the real pages follow until they carry it.

The redesigns were made in a design studio between 2026-11-29 and
2026-11-30. Each was drawn by a design agent from a written brief, and the
author picked among them. The studio itself lived under `.claude/worktrees/`,
which git ignores; this folder is what remains of it. The briefs and the
stylesheets' comments call each one a route and number it, in the order they
were drawn. The folders carry names only.

## The variants

| Folder | The idea | Faces it names |
|---|---|---|
| `original-light-up/` | **The site as it was**, kept for reference: the built home page and the first chapter of the documentation, copied from the build of the site's sources at `251df5d6f` (no commit has touched `site/src/` or `site/public/` since). It shows the page as a stage with one light, the bolt and the gold quotation marks the redesigns started from. | the faces of the visitor's own system |
| `berlin-1977/` | Two inks on one stock. Black does the work; red appears only where something is refused. What a person typed is set in a typewriter face, what a machine prints in a monospace. | DIN Condensed, Helvetica Neue, American Typewriter, Menlo |
| `the-instrument/` | Red means no, and nothing else is red: ink on paper by day, graphite at night. Everything an instrument would print, its names and numbers, is set in a monospace. | Charter, JetBrains Mono |
| `lights-up/` | The identity the site already wears, with the light turned on: the giant bolt as the light source, the bolt's red and blue zigzag as the cut between scenes, the name at poster size. Its weights refined after a first draft. | Avenir Next Condensed, Charter |
| `midnight-to-dawn/` | **Chosen.** The night the book runs through, an hour per section of the home, ending at dawn in the cover's corridor. The name is `heroes` in lower case, in the book title's own face, between curled orange quotation marks. The bolt beside it takes the cover bolt's colours, slate above and orange below. The menu stays on screen and folds into a Menu button below 1024 pixels. | Libre Bodoni, XCharter, Inter, Old Standard (the quotation marks), DejaVu Sans Mono, all served from its `fonts/` |

Each folder holds:

- the home page and one chapter of the documentation, `index.html` and
  `chapter.html`;
- its stylesheet;
- the pictures the pages use, copies of the site's own;
- `shots/`, renders at 1440 pixels wide.

`lights-up/` also keeps its two briefs. `midnight-to-dawn/` keeps the two it
was finished from: the name's face (`brief-wordmark.md`) and the open faces
(`brief-webfonts.md`). The brief every redesign started from is
`brief-studio.md`, here at the top.

## How to look at them

Serve the folder and open a variant:

```
python3 -m http.server 4410 --directory site/variants
```

Then open `http://127.0.0.1:4410/berlin-1977/index.html`, and likewise for
the others. Only the two pages of each variant exist. The menu's other links
point at the real site's paths and lead nowhere here.

The pages load nothing from the network. `original-light-up/` uses the faces
of the visitor's system, as the site does. The three redesigns not chosen load
no font file either: they name the faces installed on the Mac they were drawn
on, so on another system the browser substitutes its own and the type looks
different. The renders in `shots/` show them as drawn. `midnight-to-dawn/`
serves every face it shows from its own `fonts/`, each file beside its
licence, so it looks the same on any system. All five of its faces are under
free licences:

- the SIL Open Font License, for Libre Bodoni, Inter and Old Standard;
- Bitstream's free licence, for XCharter;
- the Bitstream Vera licence, for DejaVu.

## What they are not

- **Not part of the site.** The build reads `site/src/` and `site/public/`,
  and the audits read the built pages in `site/dist/` and the sources in
  `site/src/html/`. Nothing here is built or deployed. A commit that touches
  this folder still re-runs the deploy workflow, because every path under
  `site/` is in its trigger, and the deploy builds the same site.
- **The original designs.** The variants use the author’s current portrait,
  including the Dawn screenshot. The briefs keep their original wording and
  studio paths. Two changes were made when copying the designs:
  - In the SVG path data of `lights-up/` and `midnight-to-dawn/`, the move
    command that opens each path, the letter `M`, now has a space between it
    and its first coordinate. That is the same path, but the records suite
    reads an `M` written against a digit as a retired milestone number. A
    render of the page before and after the change is byte for byte the same.
  - In `original-light-up/`, the paths of the stylesheet, the icons, the cover
    and the home link are made relative, so the pages work from this folder.
    Rendered at 1440 pixels in both themes, home and chapter are byte for
    byte the renders of the build they were copied from.
- **The em dashes inside the code samples are evidence**, as `site/CLAUDE.md`
  allows. One is compiler output shown verbatim. The other is a comment copied
  byte for byte from `examples/gallery/01-points.hero`.
