/**
 * The reading template: every page of both editions but the two landings, in
 * route 3b, "Midnight to dawn" (the author's choice of route, 2026-11-30).
 *
 * The prototype, `site/variants/midnight-to-dawn/chapter.html`, is one chapter
 * written by hand: a head with the chapter's numeral, its title, its
 * standfirst and the horizon with the sun on it, then three columns, the
 * book's chapters, the text and the chapter's own sections. The site's pages
 * are fragments that never knew that shape (`site/src/html/`), and more than a
 * hundred of them are generated (the examples, Rebel's reference). So the
 * shape is made here, once, out of what every page already opens with, and no
 * fragment moved a word to get it:
 *
 * - the head is the page's crumb, its title (`h1.chapter`, or `h1.page` in its
 *   `div.page-head` with the song nod beside it) and the paragraph under the
 *   title where that is a `tagline` or a `lede`, then the horizon;
 * - a chapter of the docs adds its numeral, the list of the chapters, read from
 *   the docs' own index (`site/src/html/docs/index.html` and its Italian twin),
 *   and its sections, "In this chapter", and its first paragraph opens on a
 *   drop cap;
 * - every other page lists its own sections, where it has two or more;
 * - every slice of a file is numbered with the lines it has in that file.
 *
 * What it adds to a page is furniture: the two rails' labels (`site/src/lib/i18n.ts`), the
 * chapters' titles as the index writes them, the sections' headings as the page
 * writes them. The numeral and the line numbers are drawn by the stylesheet
 * from attributes, so they are no text a copy or a screen reader meets.
 *
 * A page that does not open with a title is refused, because a template that
 * guessed would put a page's first paragraph where its title belongs and
 * nothing would say so.
 */

import { readText } from './repo.ts';
import { numberLines } from './highlight.ts';
import { t, type Lang } from './i18n.ts';

/** The crumb, the title, the paragraph under it: the three things a page opens with. */
const HEAD =
  /^\s*(<p class="crumb">[\s\S]*?<\/p>\s*)?(<h1 class="chapter">[\s\S]*?<\/h1>|<div class="page-head">[\s\S]*?<\/div>)\s*(<p class="(?:tagline|lede)"[^>]*>[\s\S]*?<\/p>)?/;

const SECTION = /<h2(\s[^>]*)?>([\s\S]*?)<\/h2>/g;

/** A slice of a file, as `site/src/lib/figures.ts` and `site/src/lib/examples-render.ts` write it. */
const SLICE = /(<figure class="example([^"]*)"([^>]*)>\s*)<pre><code>([\s\S]*?)<\/code><\/pre>/g;

interface Entry {
  href: string;
  title: string;
}

interface Section {
  id: string;
  label: string;
}

function editionOf(url: string): Lang {
  return url.startsWith('/it/') ? 'it' : 'en';
}

/**
 * The chapters, in the order the docs' index lists them: the one list of them
 * the site keeps, so the rail beside a chapter and the index cannot disagree.
 */
function chapters(lang: Lang): Entry[] {
  const path = lang === 'it' ? 'site/src/html/it/docs/index.html' : 'site/src/html/docs/index.html';
  const list = /<ol class="chapters">([\s\S]*?)<\/ol>/.exec(readText(path));
  if (list === null) throw new Error(`${path}: no <ol class="chapters"> to read the chapters from.`);
  const out = [...list[1].matchAll(/<li>\s*<a href="([^"]+)">([\s\S]*?)<\/a>/g)].map((m) => ({
    href: m[1],
    title: m[2].replace(/\s+/g, ' ').trim(),
  }));
  if (out.length < 10) {
    throw new Error(`${path}: read ${out.length} chapters from its list, and the floor is ten.`);
  }
  return out;
}

/** An id a heading can be reached by, from its words. */
function slug(label: string): string {
  return label
    .replace(/<[^>]*>/g, '')
    .replace(/&[a-z]+;|&#\d+;/g, '')
    .normalize('NFD')
    .replace(/[\u0300-\u036f]/g, '')
    .toLowerCase()
    .replace(/[^a-z0-9]+/g, '-')
    .replace(/^-+|-+$/g, '');
}

/**
 * Every `h2` given an id it can be reached by, the ones it has kept, and the
 * list of them. A heading's nod is the heading's ornament and not its name, so
 * it stays out of the list, and so do the links inside a heading.
 */
function sections(body: string, taken: Set<string>): { body: string; list: Section[] } {
  const list: Section[] = [];
  const out = body.replace(SECTION, (_whole, attrs: string | undefined, inner: string) => {
    const label = inner
      .replace(/<span class="nod">[\s\S]*?<\/span>/g, '')
      .replace(/<\/?a\b[^>]*>/g, '')
      .replace(/\s+/g, ' ')
      .trim();
    let id = /\sid="([^"]+)"/.exec(attrs ?? '')?.[1];
    let rest = attrs ?? '';
    if (id === undefined) {
      const base = slug(label) || 'section';
      id = base;
      for (let n = 2; taken.has(id); n += 1) id = `${base}-${n}`;
      taken.add(id);
      rest = ` id="${id}"${rest}`;
    }
    list.push({ id, label });
    return `<h2${rest}>${inner}</h2>`;
  });
  // The build log has no h2: its sections are its entries, each an `li` with
  // an id and its milestone's name in `span.when`. A page with fewer than two
  // headings lists those instead, so `/log/` gets its index in the rail as
  // every other long page does (the site panel's design seat, 2026-11-30).
  if (list.length < 2) {
    const log = /<ol class="log">([\s\S]*?)<\/ol>/.exec(out);
    if (log !== null) {
      const entries = [...log[1].matchAll(/<li id="([^"]+)">\s*<span class="when">([\s\S]*?)<\/span>/g)].map((m) => ({
        id: m[1],
        label: m[2].replace(/<\/?a\b[^>]*>/g, '').replace(/\s+/g, ' ').trim(),
      }));
      if (entries.length >= 2) return { body: out, list: entries };
    }
  }
  return { body: out, list };
}

/**
 * Each slice of a file numbered with its own lines: `data-lines="31-31"` shows
 * 31, a whole file starts at 1. The specification, a record and Rebel's
 * reference are documents that wrap, not files read by the line, and stay as
 * they are. A slice whose lines and range disagree is refused: the numbers
 * would then be a claim about the file that the file does not make.
 */
function numbered(html: string, url: string): string {
  return html.replace(SLICE, (whole, open: string, classes: string, attrs: string, body: string) => {
    if (/\b(spec|record|reference)\b/.test(classes)) return whole;
    if (!/data-src="[^"]+"/.test(attrs)) return whole;
    const range = /data-lines="(\d+)-(\d+)"/.exec(attrs);
    const from = range === null ? 1 : Number(range[1]);
    const count = body.split('\n').length;
    if (range !== null && Number(range[2]) - from + 1 !== count) {
      throw new Error(`${url}: a figure says lines ${range[1]}-${range[2]} and holds ${count}.`);
    }
    const digits = String(from + count - 1).length;
    return `${open}<pre class="lines" style="--from: ${from - 1}; --digits: ${digits}"><code>${numberLines(body)}</code></pre>`;
  });
}

function rail(kind: string, label: string, items: string): string {
  return (
    `<aside class="${kind}">\n<nav aria-label="${label}">\n<p class="label">${label}</p>\n<ol>\n${items}</ol>\n</nav>\n</aside>`
  );
}

function sectionRail(kind: string, label: string, list: Section[]): string {
  return rail(kind, label, list.map((s) => `<li><a href="#${s.id}">${s.label}</a></li>\n`).join(''));
}

/**
 * The section being read, named in the rail as the reader scrolls (the
 * author's instruction of 2026-12-07, meant as: *the aside "On this page"
 * always highlights the section I am in, not only under the mouse, on the
 * whole site wherever it appears*). Without it only the mouse marked a link.
 *
 * The section being read is the last one whose heading stands above the
 * reading line: the page's own `scroll-padding-top`, where a followed link
 * puts its heading, and 20px of slack, so the link followed is the link
 * marked. The line sits at the top and not lower in the window because the
 * build log's entries stand 138px apart at the closest (measured in Chrome at
 * 1600 by 1000): a line a third of the way down marked the entry below the
 * one followed. At the foot of a page that scrolls a short last section never
 * reaches the line, so there the section the address names wins where its
 * heading is in the window, else the last heading in the window. Above the
 * first heading none is marked.
 * The link takes `aria-current="location"`, which the stylesheet draws and a
 * screen reader says, and where the rail is taller than the window its list
 * scrolls to bring that link to its middle once it nears an edge, the page
 * standing still (the build log's rail kept it on its bottom edge, half cut,
 * where it only scrolled the link back into view).
 *
 * The rule a script here obeys is `site/README.md`'s *JavaScript is never
 * the only way*, held by `src/lib/scripts.ts`: inline, declared, writing
 * nothing to the browser. Without it the rail is the same list of links, each
 * followed by a click.
 */
const HERE_SCRIPT = `<script data-enhances="onpage-here">
(() => {
  const rail = document.querySelector('aside.onpage');
  const nav = rail && rail.querySelector('nav');
  if (!nav) return;
  const pairs = [...nav.querySelectorAll('a[href^="#"]')]
    .map((a) => [a, document.getElementById(decodeURIComponent(a.hash.slice(1)))])
    .filter((pair) => pair[1] !== null);
  if (pairs.length === 0) return;
  const root = document.documentElement;
  let shown = null;
  let queued = false;
  const pick = () => {
    queued = false;
    if (rail.offsetParent === null) return;
    const pad = parseFloat(getComputedStyle(root).scrollPaddingTop) || 0;
    const line = pad + 20;
    let at = null;
    for (const [a, h] of pairs) if (h.getBoundingClientRect().top <= line) at = a;
    const end = root.scrollHeight - innerHeight;
    if (end > 2 && scrollY >= end - 2) {
      const seen = (h) => h.getBoundingClientRect().top >= 0 && h.getBoundingClientRect().top < innerHeight;
      const named = pairs.find(([a]) => a.hash === location.hash);
      if (named !== undefined && seen(named[1])) at = named[0];
      else for (const [a, h] of pairs) if (h.getBoundingClientRect().top < innerHeight) at = a;
    }
    if (at === shown) return;
    if (shown !== null) shown.removeAttribute('aria-current');
    shown = at;
    if (at === null) return;
    at.setAttribute('aria-current', 'location');
    const r = at.getBoundingClientRect();
    const n = nav.getBoundingClientRect();
    if (r.top < n.top + 8 || r.bottom > n.bottom - 8) nav.scrollTop += r.top - n.top - (n.height - r.height) / 2;
  };
  const soon = () => {
    if (!queued) {
      queued = true;
      requestAnimationFrame(pick);
    }
  };
  addEventListener('scroll', soon, { passive: true });
  addEventListener('resize', soon);
  addEventListener('hashchange', soon);
  addEventListener('load', soon);
  pick();
})();
</script>
`;

/**
 * The page in the reading template. `html` is the page's body as the layout
 * holds it, its own `<footer>` already lifted out (`site/src/lib/footer.ts`).
 */
export function reading(html: string, url: string): string {
  const lang = editionOf(url);
  const head = HEAD.exec(html);
  if (head === null) {
    throw new Error(
      `${url}: the page does not open with its title.\n` +
        `  The reading template (site/src/lib/reading.ts) expects an optional <p class="crumb">, then\n` +
        `  <h1 class="chapter"> or <div class="page-head">, then an optional tagline or lede.`
    );
  }
  const [whole, crumb = '', title, standfirst = ''] = head;
  // The ids the page holds, and the layout's own (the Menu's panel, the
  // corridor's drawing), so a heading's new id never takes one of them.
  const taken = new Set([
    ...[...html.matchAll(/\sid="([^"]+)"/g)].map((m) => m[1]),
    'site-links', 'road-path', 'road-path-day', 'road-glow', 'road-corridor',
  ]);
  const shaped = sections(html.slice(whole.length), taken);
  let body = numbered(shaped.body, url);

  // A chapter is a page of the docs that the docs' index lists.
  const all = /^(?:\/it)?\/docs\/[a-z0-9-]+\/$/.test(url) ? chapters(lang) : [];
  const at = all.findIndex((c) => c.href === url);
  const chapter = at >= 0;

  if (chapter) {
    // The crumb names the chapter's number too, and it is checked against the
    // index rather than trusted: two places that say where a chapter stands
    // either agree or the build says which one moved.
    const said = /(?:chapter|capitolo) (\d+)/.exec(crumb)?.[1];
    if (said !== undefined && Number(said) !== at + 1) {
      throw new Error(`${url}: the crumb says chapter ${said} and the docs' index lists it ${at + 1}th.`);
    }
    // The drop cap, where the first paragraph opens on a word of two letters
    // or more. On a code span or a quotation mark it would set a fragment of
    // something else; on a word of one letter, "A record", the space after it
    // goes with the float: Chrome's `innerText` read "Arecord" on chapter 3
    // (measured), and a reader that takes the text that way hears one word.
    body = body.replace(/^(\s*)<p>(?=\s*[A-Za-z\u00C0-\u024F]{2})/, '$1<p class="first">');
  }

  const toc = chapter
    ? rail(
        'toc',
        t('theChapters', lang),
        all
          .map((c, i) =>
            i === at
              ? `<li class="here"><a href="${c.href}" aria-current="page">${c.title}</a></li>\n`
              : `<li><a href="${c.href}">${c.title}</a></li>\n`
          )
          .join('')
      )
    : '';
  const onpage =
    shaped.list.length >= 2
      ? sectionRail('onpage', t(chapter ? 'inThisChapter' : 'onThisPage', lang), shaped.list)
      : '';

  return (
    `<header class="page-top${chapter ? ' chapter-head' : ''}">\n` +
    crumb +
    (chapter ? `<div class="num" data-n="${at + 1}" aria-hidden="true"></div>\n` : '') +
    `${title}\n` +
    (standfirst ? `${standfirst}\n` : '') +
    `<div class="horizon" aria-hidden="true"></div>\n` +
    `</header>\n` +
    `<div class="pages${chapter ? ' chaptered' : onpage ? ' sectioned' : ''}">\n` +
    toc +
    `<div class="text">\n${body}</div>\n` +
    onpage +
    (onpage ? `\n${HERE_SCRIPT}` : '') +
    `</div>\n`
  );
}
