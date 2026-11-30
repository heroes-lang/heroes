# Variants of the site, kept out of the build

Three redesigns of heroes-lang.org that were drawn and not chosen, and the one
that was. They are kept here, beside `site/parking/` and for the same reason:
so the work is not lost, and a later redesign can take from them. The fourth
folder, route 3b, "Midnight to dawn", is the direction the author chose. It
stays here as the prototype the real pages follow until they carry it.

They were made in a design studio between 2026-11-29 and 2026-11-30. Each
route was drawn by a design agent from a written brief, and the author picked
among them. The studio itself lived under `.claude/worktrees/`, which git
ignores; this folder is what remains of it.

## The routes

| Folder | The idea | Faces it names |
|---|---|---|
| `route-1-berlin-1977/` | Two inks on one stock. Black does the work; red appears only where something is refused. What a person typed is set in a typewriter face, what a machine prints in a monospace. | DIN Condensed, Helvetica Neue, American Typewriter, Menlo |
| `route-2-the-instrument/` | Red means no, and nothing else is red: ink on paper by day, graphite at night. Everything an instrument would print, its names and numbers, is set in a monospace. | Charter, JetBrains Mono |
| `route-4b-lights-up/` | The identity the site already wears, with the light turned on: the giant bolt as the light source, the bolt's red and blue zigzag as the cut between scenes, the name at poster size. Route 4 with its weights refined. | Avenir Next Condensed, Charter |
| `route-3b-midnight-to-dawn/` | **Chosen.** The night the book runs through, an hour per section of the home, ending at dawn in the cover's corridor. The name is `heroes` in lower case, in the book title's own face, between curled orange quotation marks. The bolt beside it takes the cover bolt's colours, slate above and orange below. The menu stays on screen and folds into a Menu button below 1024 pixels. | Libre Bodoni, XCharter, Inter, Old Standard (the quotation marks), DejaVu Sans Mono, all served from its `fonts/` |

Each folder holds:

- the home page and one chapter of the documentation, `index.html` and
  `chapter.html`;
- the route's stylesheet;
- the two pictures the pages use, copies of the site's own;
- `shots/`, renders at 1440 pixels wide.

Route 4b also keeps its two briefs. Route 3b keeps the two it was finished
from: the name's face (`brief-wordmark.md`) and the open faces
(`brief-webfonts.md`). The brief every route started from is `brief-studio.md`,
here at the top.

## How to look at them

Serve the folder and open a route:

```
python3 -m http.server 4410 --directory site/variants
```

Then open `http://127.0.0.1:4410/route-1-berlin-1977/index.html`, and
likewise for the others. Only the two pages of each route exist. The menu's
other links point at the real site's paths and lead nowhere here.

The pages load nothing from the network. Routes 1, 2 and 4b load no font file
either: they name the faces installed on the Mac they were drawn on, so on
another system the browser substitutes its own and the type looks different.
The renders in `shots/` show them as drawn. Route 3b serves every face it
shows from its own `fonts/`, each file beside its licence, so it looks the
same on any system. All five faces are under free licences:
- the SIL Open Font License, for Libre Bodoni, Inter and Old Standard;
- Bitstream's free licence, for XCharter;
- the Bitstream Vera licence, for DejaVu.

## What they are not

- **Not part of the site.** The build reads `site/src/` and `site/public/`,
  and the audits read the built pages in `site/dist/` and the sources in
  `site/src/html/`. Nothing here is built or deployed. A commit that touches
  this folder still re-runs the deploy workflow, because every path under
  `site/` is in its trigger, and the deploy builds the same site.
- **Not edited after the fact,** with one exception. The briefs stand as they
  were given, and their paths point at the studio as it was that day. The
  exception is in the SVG path data of routes 4b and 3b: the move command that
  opens each path, the letter `M`, now has a space between it and its first
  coordinate. That is the same path,
  but the records suite reads an `M` written against a digit as a retired
  milestone number. A render of the page before and after the change is byte
  for byte the same.
- **The em dashes inside the code samples are evidence**, as `site/CLAUDE.md`
  allows. One is compiler output shown verbatim. The other is a comment copied
  byte for byte from `examples/gallery/01-points.hero`.
