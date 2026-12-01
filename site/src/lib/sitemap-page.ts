/**
 * The site map as a page, beside `sitemap-index.xml` (the author, 2026-12-01:
 * *add a sitemap page as well as the XML one*). It is built from what the
 * build already knows, so a page added tomorrow is on it without anybody
 * remembering: every hand-written page from its own `.astro` file (the URL and
 * the title it hands `BaseLayout`), every chapter from the docs' index, every
 * example from `examples()`, and every reference page of Rebel from `faces()`.
 * A page whose wrapper computes its title is named from `COMPUTED`, five
 * entries, and a wrapper this walk finds neither in its source nor there stops
 * the build rather than leaving the page off the map.
 *
 * **Drawn in groups since the same afternoon** (the author, meant as: *the
 * order looks messy; put the people first; give it a nicer structure*). The
 * pages stand in the four groups of `map-groups.ts`, the table the footer's
 * mini map reads too, each page a tile with its name and, under it, what the
 * page is, the half of its title after the colon. Then the long lists, in full:
 * the chapters in the docs' own order, where the first map sorted them by name,
 * every example, and each package's reference.
 */

import { readText, walk } from './repo.ts';
import { examples } from './examples-model.ts';
import { faces, referenceUrl } from './reference.ts';
import { GROUPS, groupOf, label, labels, neutral, type Lang } from './map-groups.ts';

interface Entry {
  url: string;
  name: string;
  rest: string;
}

// Paths are the repository's, through `repo.ts`: the module runs from the
// build's bundle, where a path beside `import.meta.url` reaches nothing.
const PAGES = 'site/src/pages';

/** The pages whose wrapper computes its title; their names are the labels' `c-` rows. */
const COMPUTED = ['examples/index.astro', 'rebel.astro', 'rebel/apps.astro', 'rebel/packages.astro', 'spec.astro'];

function escape(text: string): string {
  return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}

/** A page's title, split at its first colon into the link and the rest. */
function split(title: string): { name: string; rest: string } {
  const at = title.indexOf(': ');
  return at < 0 ? { name: title, rest: '' } : { name: title.slice(0, at), rest: title.slice(at + 2) };
}

function handWritten(lang: Lang): Entry[] {
  const root = lang === 'it' ? `${PAGES}/it` : PAGES;
  const out: Entry[] = [];
  for (const file of walk(root)) {
    const rel = file.slice(root.length + 1);
    if (!rel.endsWith('.astro') || rel.split('/').pop()!.startsWith('[')) continue;
    if (lang === 'en' && rel.startsWith('it/')) continue;
    const source = readText(file);
    const url = /url="([^"]+)"/.exec(source)?.[1] ?? null;
    const title = /title=\{"((?:[^"\\]|\\.)*)"\}/.exec(source)?.[1] ?? null;
    if (url !== null && /\/404\/?$/.test(url)) continue;
    if (url !== null && title !== null) {
      out.push({ url, ...split(title.replace(/\\(.)/g, '$1')) });
      continue;
    }
    if (!COMPUTED.includes(rel)) {
      throw new Error(`site map: ${file} names no URL and title in its source and has no row in COMPUTED (site/src/lib/sitemap-page.ts)`);
    }
    const path = rel.replace(/(^|\/)index\.astro$/, '$1').replace(/\.astro$/, '/');
    out.push({ url: (lang === 'it' ? '/it/' : '/') + path, ...split(label(lang, 'c-' + rel)) });
  }
  return out;
}

interface Chapter {
  url: string;
  title: string;
  what: string;
}

/**
 * The chapters as the docs' index lists them, its own order and its own
 * titles, and what each covers, the words of its `span.src` before the file
 * it is cut from, both kept as the index's HTML, so an entity or a code word
 * there reaches the map as the index shows it. The reading template's rail reads the same list
 * (`reading.ts`), so the map, the rail and the index cannot disagree.
 */
function chapters(lang: Lang): Chapter[] {
  const path = lang === 'it' ? 'site/src/html/it/docs/index.html' : 'site/src/html/docs/index.html';
  const list = /<ol class="chapters">([\s\S]*?)<\/ol>/.exec(readText(path));
  if (list === null) throw new Error(`site map: ${path} has no <ol class="chapters"> to read the chapters from.`);
  const out = [...list[1].matchAll(/<li>\s*<a href="([^"]+)">([\s\S]*?)<\/a>\s*(?:<span class="src">([\s\S]*?)<\/span>)?/g)].map((m) => ({
    url: m[1],
    title: m[2].replace(/\s+/g, ' ').trim(),
    what: (m[3] ?? '').split(' · ')[0].replace(/\s+/g, ' ').trim(),
  }));
  if (out.length < 10) throw new Error(`site map: read ${out.length} chapters from ${path}, and the floor is ten.`);
  return out;
}

/**
 * A tile: the page's name as its link, and under it what the page is, as the
 * title or the docs' index writes it. It keeps its first letter: a chapter's
 * line may open on a word of the language, `if` or `extern`, which a capital
 * would misspell.
 */
function tile(url: string, name: string, rest: string): string {
  const what = rest ? `<span class="what">${rest}</span>` : '';
  return `    <li><a href="${url}">${name}</a>${what}</li>`;
}

/**
 * A long run of names, one per line, set in as many columns as the width
 * holds. A name may break after a slash and nowhere else, so
 * `tokenizer/tables/cl100k_base` wraps as a path and not inside a word.
 */
function names(links: { url: string; name: string }[], kind = ''): string {
  const name = (text: string) => escape(text).replace(/\//g, '/<wbr>');
  return `<ul class="map-names${kind ? ' ' + kind : ''}">\n` + links.map((l) => `    <li><a href="${l.url}"><code>${name(l.name)}</code></a></li>`).join('\n') + '\n  </ul>';
}

export function sitemapPage(lang: Lang): string {
  const prefix = lang === 'it' ? '/it' : '';
  const pages = handWritten(lang);
  const index = chapters(lang);
  const inIndex = new Set(index.map((c) => c.url));
  const parts: string[] = [];
  parts.push(`  <p class="crumb"><a href="${prefix}/">Heroes</a> / ${label(lang, 'crumb')}</p>`);
  parts.push(`  <div class="page-head">\n    <h1 class="page">${label(lang, 'title')}</h1>\n  </div>`);
  parts.push(`  <p class="lede">\n    ${label(lang, 'lede')}\n  </p>`);

  // The four groups. A chapter is listed with the chapters below; every other
  // page stands in its group, the table's order first, then any page the
  // table does not name yet, by name.
  const placed = new Set<string>();
  for (const group of GROUPS) {
    const here = pages.filter((p) => !inIndex.has(p.url) && groupOf(p.url) === group);
    const order = (p: Entry) => {
      const at = group.pages.indexOf(neutral(p.url));
      return at < 0 ? group.pages.length : at;
    };
    for (const path of group.pages) {
      if (!here.some((p) => neutral(p.url) === path)) {
        throw new Error(`site map: GROUPS lists ${path} under \`${group.key}\` and no page of the ${lang} edition answers at it (site/src/lib/map-groups.ts).`);
      }
    }
    here.sort((a, b) => order(a) - order(b) || a.name.localeCompare(b.name));
    const tiles = here.map((p) => {
      placed.add(p.url);
      // A page whose title does not name it the way a map should (the home,
      // whose title is the claim) takes its name from an `n-` row.
      const own = labels(lang)['n-' + neutral(p.url)];
      return tile(p.url, own ?? escape(p.name), escape(p.rest));
    });
    parts.push(`  <h2 id="${group.key}">${label(lang, 'g-' + group.key)}</h2>\n  <ul class="map">\n${tiles.join('\n')}\n  </ul>`);
  }

  // The long lists.
  const missing = index.filter((c) => !pages.some((p) => p.url === c.url));
  if (missing.length > 0) {
    throw new Error(`site map: the docs' index lists ${missing.map((c) => c.url).join(', ')}, which no page wrapper answers at.`);
  }
  const chapterTiles = index.map((c) => tile(c.url, c.title, c.what));
  parts.push(`  <h2 id="chapters">${label(lang, 'chapters')}</h2>\n  <ol class="map numbered">\n${chapterTiles.join('\n')}\n  </ol>`);

  const all = examples();
  const programs = all.filter((e) => e.group === 'examples' && e.kind === 'program');
  const gallery = all.filter((e) => e.kind === 'gallery');
  const rebel = all.filter((e) => e.group === 'rebel');
  const link = (slug: string) => ({ url: `${prefix}/examples/${slug}/`, name: slug.split('/').pop() ?? slug });
  parts.push(`  <h2 id="examples">${label(lang, 'examples')}</h2>`);
  parts.push(`  <h3>${label(lang, 'gallery')}</h3>\n  ${names(gallery.map((e) => link(e.slug)))}`);
  parts.push(`  <h3>${label(lang, 'programs')}</h3>\n  ${names(programs.map((e) => link(e.slug)))}`);
  parts.push(`  <h3>${label(lang, 'rebel-programs')}</h3>\n  ${names(rebel.map((e) => link(e.slug)))}`);

  const refs = faces().map((face) => ({ url: referenceUrl(face, lang), name: face }));
  parts.push(`  <h2 id="reference">${label(lang, 'references')}</h2>\n  ${names(refs, 'paths')}`);

  // Every hand-written page is on the map, in a group or with the chapters.
  const off = pages.filter((p) => !placed.has(p.url) && !inIndex.has(p.url));
  if (off.length > 0) throw new Error(`site map: ${off.map((p) => p.url).join(', ')} placed in no group.`);
  return parts.join('\n\n') + '\n';
}
