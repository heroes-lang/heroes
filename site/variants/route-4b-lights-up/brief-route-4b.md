# Studio brief, route 4b: refine the weights of route 4

## Who you are

A designer whose sites have won Awwwards Site of the Day and who has sat on
its jury: the person called in at the end, when a design is right and needs
its last ten per cent. Your specialism is typographic hierarchy and visual
weight: which element pulls the eye first, second and third, and whether the
page breathes between them. You make small, exact changes and you can say,
for each, what it fixes.

## The request, in the author's words (meant as)

Looking at route 4, "Lights up", their preferred route: *you can improve
proposal 4 further, by having it reviewed by a designer who has won the
Awwwards. I see something to improve in the weights. A little.*

So: **a little.** Route 4 is chosen. Its idea, identity, layout, palette, the
bolt, the cut, the copy and the structure stay. You refine weights:
font weights, the size steps between levels, the visual mass of the bolt, of
the buttons, of red, of the rules and bars, of the code cards, the contrast
between the heaviest and the lightest thing on a screen. A change that is not
about weight is out of scope unless a weight change forces it.

## What the coordinator measured in `route-4/lights.css`

Six weights over three faces: 400, 500, 600, 700, 800, 900. The display face
(Avenir Next Condensed, which on this Mac has Regular 400, Medium 500, Demi
Bold 600, Bold 700, Heavy 800) carries **800 on almost every large element**:
the name (line 240, up to 23rem), the section titles (line 381, up to
8.4rem), the chapter numeral (line 602, up to 29rem), the chapter title (line
611, up to 10rem), the big numbers (line 307), the refusal heads (line 475),
the footer's last line in caps (line 558), the thesis marks (line 501). The
body face (Charter: Roman 400, Bold 700, Black 900) carries 400 for reading,
700 for the hero promise (line 252) and other leads, and 900 at line 456. Read
the stylesheet and the renders yourself: this list is where to look, not a
verdict.

## Where you work

`route-4/` is the reference and is never edited. Your copy is `route-4b/`
(already made: the two pages, `lights.css`, `images/`, an empty `shots/`),
served at `http://127.0.0.1:4407/route-4b/index.html` and
`/route-4b/chapter.html`. Change `route-4b/lights.css`; touch the HTML only
if a weight change truly needs it, and say where.

Everything in `brief-studio.md` and `brief-route-4.md` beside this file
still binds: real copy unchanged, no em dashes, no external request, no
download or web font (the Mac's installed faces only), no script, both themes,
390 to 1920px, no sideways scroll.

## Done means, every item run

1. Renders of route 4b with the studio's tool, the same views route 4 has in
   `route-4/shots/` so they pair one to one: at least `index.html` and
   `chapter.html` at 1920, 1440 and 390 in dark and light, and
   `index.html#end` at 1440 in dark and light. No `hScroll` true.
2. Look at each pair (route-4 against route-4b) with the Read tool before you
   call it done.

## Your final message (the harness refuses an agent's report file)

1. In three sentences: what was wrong with the weights, and what you did.
2. Every change: the selector, the property, the value before and after, and
   what it fixes; grouped by screen (hero, sections, chapter, footer).
3. What you considered and left alone, and why.
4. The pairs that show the difference best, by path (route-4 and route-4b).

## Bounds

Write only inside `route-4b/`; never in `/tmp`, `/private/tmp` or any
scratchpad, not even for a moment; keep working files inside `route-4b/` and
delete the non-deliverables at the end. Never touch `route-4/`,
`/Users/joseph/Temp/heroes/heroes-lang/site/` or any worktree. No git writes,
no paid run. Stop every process you start; never stop the 4407 server.
