/**
 * The site's pages in four groups, one table read by the site map
 * (`sitemap-page.ts`) and by the footer every page ends in
 * (`SiteFooter.astro`), so the two cannot file a page in different places.
 *
 * The author, 2026-12-01, meant as: *the order of the site map looks messy;
 * put the people first, the author, the symbiosis, thanks; give it a nicer
 * structure*, and *make a taller footer with a few more links, as Go's and
 * Rust's sites have, a mini site map, really mini*. The map had followed the
 * nav's order, eleven sections of one to sixteen pages each, the chapters
 * sorted by name; the groups are what a reader comes for, the people first by
 * the author's word, then the language, using it, the project. go.dev's footer
 * (five groups of three to nine links) and rust-lang.org's (three, of three
 * to six) were read for the shape alone: a handful of links under a short
 * label, go.dev's groups wrapping on a narrow screen and rust-lang.org's
 * stacking.
 *
 * A page is placed by the first part of its path, so a page added under a
 * section the table knows lands in that section's group on its own, after the
 * pages the table orders. A page under a section the table does not know stops
 * the build: where a new kind of page belongs is a decision, and a guess would
 * put it somewhere nobody looks. A path the table names that no page answers
 * stops it too, since a table that lists a page that has gone is a table
 * nobody is reading.
 *
 * The words are each edition's own, in `src/html/_sitemap-labels.html` and its
 * Italian twin, for the reason `sitemap-page.ts` gives: Italian belongs to the
 * edition's files and not to a module.
 */

import { readText } from './repo.ts';

export type Lang = 'en' | 'it';

export interface Group {
  /** Its id on the map, and its labels' `g-` row. */
  key: string;
  /** The first parts of a path this group holds; `''` is the home. */
  sections: string[];
  /** Its pages, edition-neutral, in the order the map lists them. */
  pages: string[];
  /** The handful the footer shows, in the footer's order; each one is in `pages`. */
  footer: string[];
}

export const GROUPS: Group[] = [
  // The people first, in the author's own order of the three.
  {
    key: 'people',
    sections: ['about'],
    pages: ['/about/', '/about/symbiosis/', '/about/thanks/'],
    footer: ['/about/', '/about/symbiosis/', '/about/thanks/'],
  },
  // What the language is and why: the front door, the argument, the doubts,
  // the evidence and the refusals, then the whole of it in one file.
  {
    key: 'language',
    sections: ['', 'why', 'spec'],
    pages: ['/', '/why/', '/why/faq/', '/why/measured/', '/why/not/', '/spec/'],
    footer: ['/why/', '/why/faq/', '/spec/'],
  },
  // Using it, in the nav's order of taking it: run it, learn it, read it,
  // then the library.
  {
    key: 'using',
    sections: ['start', 'docs', 'examples', 'rebel'],
    pages: ['/start/', '/docs/', '/examples/', '/rebel/', '/rebel/packages/', '/rebel/apps/'],
    footer: ['/start/', '/docs/', '/examples/', '/rebel/'],
  },
  // How it is decided and checked, its diary, and this map.
  {
    key: 'project',
    sections: ['project', 'log', 'sitemap'],
    pages: ['/project/', '/log/', '/sitemap/'],
    footer: ['/project/', '/log/', '/sitemap/'],
  },
];

/** A path without its edition: `/it/why/` is `/why/`, `/it/` is `/`. */
export function neutral(url: string): string {
  return url === '/it/' ? '/' : url.replace(/^\/it\//, '/');
}

/** The group a page belongs to, by the first part of its path; a section no group holds stops the build. */
export function groupOf(url: string): Group {
  const first = neutral(url).split('/').filter(Boolean)[0] ?? '';
  const group = GROUPS.find((g) => g.sections.includes(first));
  if (group === undefined) {
    throw new Error(
      `site map: ${url} is under /${first}/, which no group of GROUPS holds (site/src/lib/map-groups.ts).\n` +
        `  Name the section in the group a reader would look for it in, and its labels in both\n` +
        `  _sitemap-labels.html fragments.`
    );
  }
  return group;
}

const cache = new Map<Lang, Record<string, string>>();

/** This edition's words, the `<dt>` and `<dd>` pairs of its labels fragment. */
export function labels(lang: Lang): Record<string, string> {
  const held = cache.get(lang);
  if (held !== undefined) return held;
  const file = lang === 'it' ? 'site/src/html/it/_sitemap-labels.html' : 'site/src/html/_sitemap-labels.html';
  const out: Record<string, string> = {};
  for (const m of readText(file).matchAll(/<dt>(.*?)<\/dt><dd>(.*?)<\/dd>/g)) out[m[1]] = m[2];
  cache.set(lang, out);
  return out;
}

/** One label; a missing one stops the build rather than printing a blank. */
export function label(lang: Lang, key: string): string {
  const text = labels(lang)[key];
  if (text === undefined) {
    const file = lang === 'it' ? 'site/src/html/it/_sitemap-labels.html' : 'site/src/html/_sitemap-labels.html';
    throw new Error(`site map: no label \`${key}\` in ${file}`);
  }
  return text;
}

/** A path in this edition. */
export function inEdition(path: string, lang: Lang): string {
  return lang === 'it' ? (path === '/' ? '/it/' : `/it${path}`) : path;
}

export interface Column {
  key: string;
  heading: string;
  links: { url: string; name: string }[];
}

/**
 * The footer's mini map: each group's heading and its handful of links, by
 * their short names, the `f-` rows. Every footer path is one of its group's
 * pages, checked here, so the footer cannot name a page the map files
 * elsewhere.
 */
export function footerColumns(lang: Lang): Column[] {
  return GROUPS.map((g) => ({
    key: g.key,
    heading: label(lang, 'g-' + g.key),
    links: g.footer.map((path) => {
      if (!g.pages.includes(path)) {
        throw new Error(`site map: the footer shows ${path} under \`${g.key}\`, whose pages do not list it (site/src/lib/map-groups.ts).`);
      }
      return { url: inEdition(path, lang), name: label(lang, 'f-' + path) };
    }),
  }));
}
