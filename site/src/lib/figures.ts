/**
 * The check the site has promised since it existed and never had.
 *
 * `site/README.md` states the rule for every code block on this site: it is a
 * slice of a file in `examples/`, copied from the file and never retyped, with
 * `data-src` and an optional `data-lines` as the machine-readable half. Then it
 * says, in its own words, **"Nothing enforces it"**, and adds that the paragraph
 * once credited a `check.py` that does not exist, which is the more expensive
 * half of the failure, because a sentence naming an instrument stops anybody
 * from writing it.
 *
 * This is that instrument, and it lives in the build rather than in the harness
 * for one reason: the build is what the deploy runs, so a drifted figure is a
 * red workflow and never a live page. `docs/work/SCHEDULED.md (retired 2026-09-12)` planned it as a
 * row in the net instead and said "not a build of the site, which the one
 * command rule keeps out of `heroes`". That rule is about the `heroes` binary's
 * surface, and this is not a `heroes` subcommand: it is the site's own build
 * checking the site's own claim. Both places could hold it; this is the one that
 * can stop a bad page reaching a reader.
 *
 * The generated examples pages do not need it, because they cut their blocks
 * from the file at build time and cannot drift. What needs it is the 160 figures
 * written by hand across the 46 pages that came before, and every one written
 * from here on. Since 2026-10-24 those carry their text alone, and the build
 * colours them from the file as it does the examples (`fillFigures`).
 */

import { readText, isFile } from './repo.ts';
import { assertRoundTrip, escapeHtml, highlight, plain } from './highlight.ts';
import { tracklist } from './nods.ts';
import { version } from './tables.ts';
import { checkClaims, specReal, ceilingK } from './claims.ts';
import { fillSizes, significant } from './sizes.ts';
import { chainSection } from './chain.ts';
import { fillRebel } from './rebel-catalogue.ts';

/** One figure, as the check reads it. */
interface Figure {
  src: string;
  from: number | null;
  to: number | null;
  body: string;
  caption: string | null;
}

const FIGURE =
  /<figure class="example[^"]*"([^>]*)>\s*<pre><code>([\s\S]*?)<\/code><\/pre>\s*(?:<figcaption>([\s\S]*?)<\/figcaption>)?/g;

function figuresIn(html: string): Figure[] {
  const out: Figure[] = [];
  for (const match of html.matchAll(FIGURE)) {
    const attributes = match[1];
    const src = /data-src="([^"]+)"/.exec(attributes)?.[1];
    if (src === undefined) continue;
    const range = /data-lines="(\d+)-(\d+)"/.exec(attributes);
    out.push({
      src,
      from: range === null ? null : Number(range[1]),
      to: range === null ? null : Number(range[2]),
      body: match[2],
      caption: match[3] ?? null,
    });
  }
  return out;
}

/**
 * Check every figure on one page against the file it names.
 *
 * Throws with the page, the figure's position, the file, the range and the
 * first line that differs, because a message saying only "a figure drifted"
 * sends somebody hunting through 160 of them.
 */
export function checkFigures(html: string, pagePath: string): void {
  const problems: string[] = [];
  const figures = figuresIn(html);

  for (const [index, figure] of figures.entries()) {
    const where = `${pagePath}: figure ${index + 1} (${figure.src}${
      figure.from === null ? '' : ` lines ${figure.from}-${figure.to}`
    })`;

    if (!isFile(figure.src)) {
      problems.push(`${where}: that file does not exist`);
      continue;
    }

    const source = readText(figure.src);
    const lines = source.split('\n');

    if (figure.from !== null) {
      if (figure.from < 1 || figure.to! > lines.length) {
        problems.push(`${where}: the slice is outside the file, which has ${lines.length} lines`);
        continue;
      }
    }

    const want =
      figure.from === null
        ? source.replace(/\n$/, '')
        : lines.slice(figure.from - 1, figure.to!).join('\n');
    const got = plain(figure.body);

    if (got !== want) {
      const a = got.split('\n');
      const b = want.split('\n');
      let at = 0;
      while (at < a.length && at < b.length && a[at] === b[at]) at += 1;
      problems.push(
        `${where}: first difference at line ${at + 1}\n` +
          `      page: ${JSON.stringify(a[at] ?? null)}\n` +
          `      file: ${JSON.stringify(b[at] ?? null)}`
      );
      continue;
    }

    // The caption is the same promise made to a reader, so it may not disagree
    // with the attribute. `site/README.md` says so and nothing checked it.
    if (figure.caption !== null) {
      const caption = figure.caption.replace(/\s+/g, ' ').trim();
      if (!caption.includes(figure.src)) {
        problems.push(`${where}: the caption does not name that file: ${JSON.stringify(caption)}`);
      } else if (figure.from !== null) {
        const numbers: string[] = caption.match(/\d+/g) ?? [];
        if (!numbers.includes(String(figure.from)) || !numbers.includes(String(figure.to))) {
          problems.push(
            `${where}: the caption does not carry that range: ${JSON.stringify(caption)}`
          );
        }
      }
    }
  }

  if (problems.length > 0) {
    throw new Error(
      `${problems.length} code block(s) no longer match the file they are cut from.\n    ` +
        problems.join('\n    ') +
        `\n  Every block on this site is a slice of a repository file (site/README.md).\n` +
        `  Re-cut the block from the file rather than editing the page to agree with it.\n`
    );
  }
}

/**
 * What a page wrapper passes to `set:html`, checked on the way through.
 *
 * One line per wrapper, so the 46 hand-written pages gain the check without
 * changing shape.
 */
export function page(html: string, pagePath: string): string {
  checkFigures(html, pagePath);
  // The prose's own numbers, against the tree. The code blocks were the first
  // thing this function checked and the prose around them was the last thing
  // anybody did, which is where four false claims in one day came from.
  checkClaims(html, pagePath);
  // The figures last, so no fill above reads a program's `{{x}}` as its own.
  return fillFigures(
    fillOutbound(
      fillChain(fillTracklist(fillCeiling(fillMeasured(fillSizes(fillRebel(fillVersion(html, pagePath), pagePath)))), pagePath), pagePath)
    ),
    pagePath
  );
}

const FIGURE_BODY = /(<figure class="example[^"]*"([^>]*)>\s*<pre><code>)([\s\S]*?)(<\/code><\/pre>)/g;

/**
 * Every figure's body, written by the build from the file it is cut from:
 * a program coloured by the one highlighter (`highlight.ts`), which the build
 * holds to the compiler's lexer (`lexed.ts`), and any other file as its text.
 *
 * Since 2026-10-24 a figure carries its slice as text and no span. Until then
 * each of the 170 program figures carried spans written by hand, which
 * `checkFigures` could not judge, comparing text and never markup, and which
 * the highlighter could not reach: 8 of them, measured that day, still painted
 * `as` and `link` plain on lines where the highlighter had learned on
 * 2026-10-14 to paint them the marks they are. The text check stays, run on the
 * page as written; what a reader sees is generated from the same slice.
 */
export function fillFigures(html: string, pagePath: string): string {
  return html.replace(FIGURE_BODY, (whole, open: string, attributes: string, _body: string, close: string) => {
    const src = /data-src="([^"]+)"/.exec(attributes)?.[1];
    if (src === undefined) return whole;
    const range = /data-lines="(\d+)-(\d+)"/.exec(attributes);
    const source = readText(src);
    const slice =
      range === null ? source.replace(/\n$/, '') : source.split('\n').slice(Number(range[1]) - 1, Number(range[2])).join('\n');
    if (!src.endsWith('.hero')) return open + escapeHtml(slice) + close;
    assertRoundTrip(slice, `${pagePath}: the figure of ${src}`);
    return open + highlight(slice) + close;
  });
}

/**
 * Every link that leaves the site opens in a new tab (author instruction
 * 2026-09-10, asked of the tracklist first and then of the rule in general).
 *
 * Done here and not in the fragments for the reason everything on this site is
 * done here: there are over a hundred outbound links across 46 hand-written
 * pages, and an attribute a fragment has to remember is an attribute a fragment
 * will forget. One rule, one place, and it reaches the generated rows too.
 *
 * `rel="noopener"` travels with it, because a page opened this way can
 * otherwise reach back through `window.opener`.
 *
 * WHAT THIS COSTS, written down rather than left implied: a reader using a
 * screen reader is not told that a new tab is about to open, and the site has
 * no visually-hidden text convention to tell them with. The reason it is
 * accepted is that the rule has no exceptions: everything that leaves behaves
 * the same way, and every next step the site offers is internal and stays in
 * the tab the reader is in.
 *
 * An absolute link back to this site is not outbound and keeps the tab.
 */
export function fillOutbound(html: string): string {
  return html.replace(/<a\s+([^>]*href="https?:\/\/[^"]+"[^>]*)>/g, (whole, attrs: string) => {
    if (/target\s*=/.test(attrs)) return whole;
    if (/href="https?:\/\/(?:www\.)?heroes-lang\.org/.test(attrs)) return whole;
    return `<a ${attrs} target="_blank" rel="noopener">`;
  });
}

/**
 * `{{tracklist}}` in a fragment becomes the twelve nods, each linked to where
 * the song can be heard, with the record it comes from.
 *
 * Generated for the reason `site/src/lib/nods.ts` gives at length: the ledger
 * that tracked these by hand drifted to twenty against a markup carrying
 * thirteen, and nothing could tell. A row cannot go missing from a list the
 * build prints, and a nod whose data is missing is a red build.
 */
/**
 * `{{chain}}` in a fragment becomes the chain: one row per milestone, read out
 * of `ROADMAP.md` § The chain at build time (`chain.ts`).
 *
 * The project page said what the project believes and nothing about what is
 * built and what is next, which is the question a visitor brings to a project
 * page (author instruction 2026-09-11). The answer has lived in one table of the
 * repository all along, so the page reads that table: `site/CLAUDE.md` § A
 * number on the page is generated, or it is a threshold. Sixty-nine rows is too
 * many to read, so the closed ones collapse behind a `details` and the open and
 * scheduled ones stand.
 */
export function fillChain(html: string, pagePath: string): string {
  if (!html.includes('{{chain}}')) return html;
  const lang = pagePath.startsWith('site/src/html/it/') ? 'it' : 'en';
  return html.replaceAll('{{chain}}', chainSection(lang));
}

export function fillTracklist(html: string, pagePath: string): string {
  if (!html.includes('{{tracklist}}')) return html;
  const lang = pagePath.startsWith('site/src/html/it/') ? 'it' : 'en';
  return html.replaceAll('{{tracklist}}', tracklist(lang));
}

/**
 * `{{realTokens}}` and `{{realModel}}` in a fragment become the specification's
 * measured count and the model that counted it, read from the suite that pins
 * them (`claims.ts::specReal`). Same shape as `{{version}}` and for the same
 * reason: the fragments stay plain HTML, and the two values a measurement moves
 * are filled by the build rather than typed by a hand that will forget.
 *
 * `{{realTokensK}}` is the same count as the pages say a size, in thousands
 * floored to two significant digits, printed after "more than" with a `k`
 * (`site/CLAUDE.md` § A number on the page is generated, or it is a
 * threshold; the site panel's marketing seat, 2026-11-30). The ceiling stays
 * exact, being the language's structure and not its size.
 */
export function realTokensK(): string {
  const k = significant(specReal().tokens, 2) / 1000;
  if (!Number.isInteger(k)) {
    throw new Error(`the specification's real count floors to ${k}k, not a whole number of thousands; write its size another way.`);
  }
  return String(k);
}

export function fillMeasured(html: string): string {
  if (!html.includes('{{realTokens') && !html.includes('{{realModel}}')) return html;
  const real = specReal();
  // No thousands separator: a comma is English and a dot is Italian, and a
  // token count is a number a reader compares with `heroes measure`'s output,
  // which prints it bare.
  return html
    .replaceAll('{{realTokensK}}', realTokensK())
    .replaceAll('{{realTokens}}', String(real.tokens))
    .replaceAll('{{realModel}}', real.model);
}

/**
 * `{{ceilingK}}` in a fragment becomes the specification's ceiling as the pages
 * say it, `10K` today, derived from the suite that holds the document under it
 * (`claims.ts::ceilingK`, which refuses a ceiling that is not a whole number
 * of K).
 *
 * IT EXISTS BECAUSE THE HAND-WRITTEN COPY WENT STALE AND NOTHING SAW IT. The
 * ceiling moved 6144 -> 8192 on 2026-09-12 (panel 133). The strapline on both
 * home pages moved with it, because a claim in `claims.ts` reads that sentence;
 * the figure card below it and the note under the card did not, because nothing
 * read those. They sat at `6K` against a document measuring 7531 — a threshold
 * the text was already over, printed as reassurance.
 *
 * A CLAIM WOULD NOT HAVE BEEN THE REPAIR, and the ordering in `page()` is the
 * reason: `checkClaims` runs BEFORE the fills, so a claim over a generated
 * value would read the braces and never the number. The two mechanisms are
 * exclusive by construction, which makes the choice per sentence rather than
 * per page — a number typed by a hand gets a claim, a number the build writes
 * gets this. The strapline stays typed and keeps its claim; the card and the
 * note are written here.
 */
export function fillCeiling(html: string): string {
  if (!html.includes('{{ceilingK}}')) return html;
  return html.replaceAll('{{ceilingK}}', ceilingK());
}

/**
 * `{{version}}` in a fragment becomes the version the compiler prints.
 *
 * One placeholder rather than a second templating idea: the fragments are plain
 * HTML files anybody can edit, and this is the only value in them that a
 * release moves. A fragment that carries the placeholder and gets no
 * substitution would ship the braces at a reader, so the substitution is
 * unconditional and the absence of the placeholder is simply nothing to do.
 */
export function fillVersion(html: string, pagePath: string): string {
  if (!html.includes('{{version}}')) return html;
  const value = version();
  if (!/^[0-9]+\.[0-9]+\.[0-9]+$/.test(value)) {
    throw new Error(`${pagePath}: the version read from the compiler is not X.Y.Z: ${value}`);
  }
  return html.replaceAll('{{version}}', value);
}
