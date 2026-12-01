/**
 * The site map as a page, beside `sitemap-index.xml` (the author, 2026-12-01:
 * *add a sitemap page as well as the XML one*). It is built from what the
 * build already knows, so a page added tomorrow is on it without anybody
 * remembering: every hand-written page from its own `.astro` file (the URL and
 * the title it hands `BaseLayout`), every example from `examples()`, and every
 * reference page of Rebel from `faces()`. A page whose wrapper computes its
 * title is named from `COMPUTED`, five entries, and a wrapper this walk finds
 * neither in its source nor there stops the build rather than leaving the page
 * off the map.
 */

import { readText, walk } from './repo.ts';
import { examples } from './examples-model.ts';
import { faces, referenceUrl } from './reference.ts';

type Lang = 'en' | 'it';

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

/** The sections, in the order of the nav; their names are the labels' `s-` rows. */
const SECTIONS = ['', 'why', 'examples', 'start', 'docs', 'spec', 'rebel', 'about', 'project', 'log', 'sitemap'];

/** This edition's words, from `src/html/_sitemap-labels.html` or its Italian twin,
 *  since Italian prose belongs to the edition's own files and not to a module. */
function labels(lang: Lang): Record<string, string> {
  const file = lang === 'it' ? 'site/src/html/it/_sitemap-labels.html' : 'site/src/html/_sitemap-labels.html';
  const out: Record<string, string> = {};
  for (const m of readText(file).matchAll(/<dt>(.*?)<\/dt><dd>(.*?)<\/dd>/g)) out[m[1]] = m[2];
  return out;
}

function label(words: Record<string, string>, key: string): string {
  const text = words[key];
  if (text === undefined) throw new Error(`site map: no label \`${key}\` in _sitemap-labels.html`);
  return text;
}

function escape(text: string): string {
  return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}

/** A page's title, split at its first colon into the link and the rest. */
function split(title: string): { name: string; rest: string } {
  const at = title.indexOf(': ');
  return at < 0 ? { name: title, rest: '' } : { name: title.slice(0, at), rest: title.slice(at + 2) };
}

function handWritten(lang: Lang, words: Record<string, string>): Entry[] {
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
    out.push({ url: (lang === 'it' ? '/it/' : '/') + path, ...split(label(words, 'c-' + rel)) });
  }
  return out;
}

function sectionOf(url: string): string {
  const path = url.replace(/^\/it\//, '/');
  return path.split('/').filter(Boolean)[0] ?? '';
}

function list(entries: Entry[]): string {
  const sorted = [...entries].sort((a, b) => {
    const depth = (u: string) => u.split('/').filter(Boolean).length;
    return depth(a.url) - depth(b.url) || a.name.localeCompare(b.name);
  });
  return '<ul>\n' + sorted.map((e) =>
    `    <li><a href="${e.url}">${escape(e.name)}</a>${e.rest ? ': ' + escape(e.rest) : ''}</li>`).join('\n') + '\n  </ul>';
}

function names(links: { url: string; name: string }[]): string {
  return '<p class="map-names">' + links.map((l) => `<a href="${l.url}"><code>${escape(l.name)}</code></a>`).join(' <span aria-hidden="true">&middot;</span> ') + '</p>';
}

export function sitemapPage(lang: Lang): string {
  const words = labels(lang);
  const prefix = lang === 'it' ? '/it' : '';
  const pages = handWritten(lang, words);
  const parts: string[] = [];
  parts.push(`  <p class="crumb"><a href="${prefix}/">Heroes</a> / ${label(words, 'crumb')}</p>`);
  parts.push(`  <div class="page-head">\n    <h1 class="page">${label(words, 'title')}</h1>\n  </div>`);
  parts.push(`  <p class="lede">\n    ${label(words, 'lede')}\n  </p>`);
  for (const key of SECTIONS) {
    const here = pages.filter((p) => sectionOf(p.url) === key);
    const name = label(words, 's-' + (key || 'home'));
    if (key === 'examples') {
      const all = examples();
      const programs = all.filter((e) => e.group === 'examples' && e.kind === 'program');
      const gallery = all.filter((e) => e.kind === 'gallery');
      const rebel = all.filter((e) => e.group === 'rebel');
      const link = (slug: string) => ({ url: `${prefix}/examples/${slug}/`, name: slug.split('/').pop() ?? slug });
      parts.push(`  <h2 id="examples">${name}</h2>\n  ${list(here)}`);
      parts.push(`  <h3>${label(words, 'gallery')}</h3>\n  ${names(gallery.map((e) => link(e.slug)))}`);
      parts.push(`  <h3>${label(words, 'programs')}</h3>\n  ${names(programs.map((e) => link(e.slug)))}`);
      parts.push(`  <h3>${label(words, 'rebel-programs')}</h3>\n  ${names(rebel.map((e) => link(e.slug)))}`);
      continue;
    }
    if (here.length === 0) continue;
    parts.push(`  <h2 id="${key || 'home'}">${name}</h2>\n  ${list(here)}`);
    if (key === 'rebel') {
      const refs = faces().map((face) => ({ url: referenceUrl(face, lang), name: face }));
      parts.push(`  <h3>${label(words, 'references')}</h3>\n  ${names(refs)}`);
    }
  }
  return parts.join('\n\n') + '\n';
}
