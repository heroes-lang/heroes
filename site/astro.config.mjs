// @ts-check
import { defineConfig } from 'astro/config';
import sitemap from '@astrojs/sitemap';
import { readdirSync, statSync, unlinkSync, renameSync, rmdirSync, existsSync } from 'node:fs';
import { join } from 'node:path';
import { assertEveryClaimVisited, checkReadme, claimsSummary } from './src/lib/claims.ts';
import { assertNodsMirrored } from './src/lib/nods.ts';
import { lastmodFor, assertHistoryAvailable, assertSitemapDated } from './src/lib/lastmod.ts';
import { assertHeadsUsable } from './src/lib/seo.ts';
import { assertScriptsHonest } from './src/lib/scripts.ts';
import { assertCrumbsMatchTheNav } from './src/lib/crumbs.ts';
import { assertTriggersCoverReads } from './src/lib/triggers.ts';
import { assertColouringLexed } from './src/lib/lexed.ts';
import { assertEditorPaintsAsSite } from './src/lib/themed.ts';
import { assertReferenceWhole } from './src/lib/reference.ts';

const ORIGIN = 'https://heroes-lang.org';

// Astro copies `public/` into the output verbatim, and macOS writes a
// `.DS_Store` into any directory Finder has been asked to look at. Measured:
// `site/public/.DS_Store` and `site/dist/.DS_Store` had the identical hash
// after a build, so the file was reaching the output on every local run.
// `.gitignore` carries a bare `.DS_Store`, which is why it appeared in nobody's
// `git status`.
//
// WHAT THIS DOES NOT CLAIM, because the first draft of this comment claimed it
// and it was false. Nothing was published. `.github/workflows/deploy-site.yml`
// is the site's only automated deploy path, and it checks the repository out on
// a Linux runner, builds there and uploads that dist. No `.DS_Store` is tracked
// and none was ever committed, so on CI there is nothing in `public/` to copy.
// The output that carried one existed only on one Mac.
//
// The guard is still worth its lines, for the path that is left: `README.md`
// documents a `wrangler` run started by hand from a local `dist`, and that one
// would carry it. A `.DS_Store` is a directory listing, naming every file that
// was in the folder including the ones since deleted, which is why publishing
// one is worse than untidy.
//
// Deleting the file is not the fix, because Finder writes it back. The fix has
// to run at the moment the output is assembled, which is here.
function withoutFinderDroppings() {
  return {
    name: 'heroes:no-ds-store',
    hooks: {
      'astro:build:done': ({ dir, logger }) => {
        let removed = 0;
        const walk = (path) => {
          for (const entry of readdirSync(path)) {
            const full = join(path, entry);
            if (statSync(full).isDirectory()) walk(full);
            else if (entry === '.DS_Store') {
              unlinkSync(full);
              removed += 1;
            }
          }
        };
        walk(dir.pathname);
        if (removed > 0) logger.info(`removed ${removed} .DS_Store from the output`);
      },
    },
  };
}

// The Italian edition's own not-found page, moved to the one name its host
// looks for.
//
// Cloudflare Pages, asked for a path that does not exist, walks up the
// directory tree for the closest `404.html` and ends at `/404.html` (Pages
// documentation, § Serving Pages). And with NO top-level `404.html` at all it
// assumes a single-page application and answers every unknown path with `/`,
// at status 200: measured against this project's own deployments on
// 2026-09-08, where `/pagina-che-non-esiste/` returned 200 carrying the home
// page, on the two deploys before this one as well as on the live site.
//
// Astro writes the top-level one as `dist/404.html` even under
// `format: 'directory'`, which is the name Pages wants. It writes the nested
// one as `dist/it/404/index.html`, which is a page at `/it/404/` and not a
// not-found handler, so a reader who mistypes a path under `/it/` would get
// the English page. This renames it, and takes the now-empty directory with
// it: `/it/404/` was never an address anybody needs.
function nestedNotFound() {
  return {
    name: 'heroes:nested-404',
    hooks: {
      'astro:build:done': ({ dir, logger }) => {
        const nested = join(dir.pathname, 'it', '404', 'index.html');
        if (!existsSync(nested)) {
          throw new Error(
            'the Italian 404 was not built: src/pages/it/404.astro is missing, ' +
            'or Astro has changed where it writes a nested 404',
          );
        }
        renameSync(nested, join(dir.pathname, 'it', '404.html'));
        rmdirSync(join(dir.pathname, 'it', '404'));
        logger.info('it/404/index.html -> it/404.html, the name Pages looks for');
      },
    },
  };
}

// The prose's numbers were checked page by page as each rendered
// (`src/lib/claims.ts`, through `page()`). What a per-page check cannot see is a
// page that never rendered: rename or delete a fragment the claims table names
// and its rows die in silence, which the language veteran's seat proved by
// rendering the home under another path and watching every row skip. So the
// build ends by asking whether every page the table names was actually seen,
// and prints what the table holds, so a build log shows the check ran.
function claimsAudit() {
  return {
    name: 'heroes:claims',
    hooks: {
      'astro:build:done': ({ logger }) => {
        // The README is the repository's front page and no page of this site,
        // so it is checked here, before the audit asks whether every page the
        // table names was seen (`site/CLAUDE.md` § The README follows the site).
        checkReadme();
        const pages = assertEveryClaimVisited();
        logger.info(claimsSummary(pages));
        // The two editions spend the same nods, and every row of the tracklist
        // is spent by a nod. A fact about the whole tree rather than about one
        // page, so it belongs here: a nod dropped, duplicated or translated in
        // one edition is invisible to a page that renders correctly alone.
        logger.info(`nods: ${assertNodsMirrored()} in each edition, mirrored`);
      },
    },
  };
}

// The sitemap says when each page last changed, and says it about every page.
//
// Two hooks, at the two ends, and both positions were paid for. The history
// check runs at `astro:build:start` because `@astrojs/sitemap` CATCHES what
// `serialize` throws: measured in a `--depth 1` clone, the refusal fired, the
// message printed, every entry was dropped and the build wrote an empty sitemap
// and exited 0. The audit runs at `astro:build:done` and reads the file that was
// written, not a list this config kept while writing it, because the first
// version kept such a list and that is exactly the run it passed.
//
// This integration is listed AFTER `sitemap()`, since hooks of one name run in
// integration order and the sitemap is generated in `astro:build:done` too.
function lastmodAudit() {
  return {
    name: 'heroes:lastmod',
    hooks: {
      'astro:build:start': () => assertHistoryAvailable(),
      'astro:build:done': ({ dir, logger }) => {
        logger.info(assertSitemapDated(dir.pathname));
        logger.info(assertHeadsUsable(dir.pathname));
      },
    },
  };
}

// The two editions live at mirrored paths, `/x/` and `/it/x/`, which is what
// lets this be four lines instead of the pairing table an asymmetric site would
// need.
function alternates(pathname) {
  const en = pathname.startsWith('/it/') ? pathname.slice(3) : pathname;
  return [
    { lang: 'en', url: ORIGIN + en },
    { lang: 'it', url: ORIGIN + '/it' + en },
    { lang: 'x-default', url: ORIGIN + en },
  ];
}

// The tiers a crawler reads as this site's own ranking of itself: the two
// landings, then the pages the nav points at, then the chapters and the
// programs underneath them.
//
// The examples tier is the one this needed and did not have. 134 of the 180
// pages are example programs, and they were all sitting at 0.8, the same figure
// as the seven pages in the nav, which tells a crawler that `examples/nqueens/`
// matters as much as the front door of the documentation. The INDEX of them
// stays at 0.8, because that page is in the nav and is where a reader starts.
//
// The refusals page, `/why/not/`, is not in the nav either: it is one click
// below three pages that are, the same distance a program is from the examples
// index, so it takes that tier rather than the default and the tiers keep
// meaning what this comment says. The thesis's ledger, `/why/measured/`, sits
// at the same distance under the same entry, and takes the same tier.
function priority(pathname) {
  if (pathname === '/' || pathname === '/it/') return 1.0;
  const path = pathname.startsWith('/it/') ? pathname.slice(3) : pathname;
  if (path === '/examples/') return 0.8;
  if (path.startsWith('/examples/')) return 0.7;
  if (path === '/why/not/' || path === '/why/measured/') return 0.7;
  // Rebel's two catalogues sit one click below its page, as the refusals do
  // below Why's, so they take that tier rather than the reference pages'.
  if (path === '/rebel/packages/' || path === '/rebel/apps/') return 0.7;
  // The log left the nav for Rebel (2026-11-27) and stands one click below
  // Project, so it takes the same tier.
  if (path === '/log/') return 0.7;
  if (path.startsWith('/rebel/') && path !== '/rebel/') return 0.6;
  return path.startsWith('/docs/') ? 0.6 : 0.8;
}

// Every script the build wrote, read back out of the output and held to the
// rule in site/README.md: declared by name, inline, and writing nothing to the
// visitor's browser. The check reads `dist/` and not `src/`, because the rule
// is about what a visitor receives and a source-side check would bless a script
// that reached the output some other way.
function scriptsAudit() {
  return {
    name: 'heroes:scripts',
    hooks: {
      'astro:build:done': ({ dir, logger }) => {
        logger.info(assertScriptsHonest(dir.pathname));
      },
    },
  };
}

// A page the nav points at is never shown as somebody's child, and every page
// the nav does not point at says where it sits (author decision 2026-09-17).
// `src/lib/crumbs.ts` carries the rule and what it cost to find.
//
// Listed after `nestedNotFound`, which renames `it/404/index.html`: a not-found
// page is neither, and the check skips both 404s rather than carrying an
// exception for a file that may or may not still be an `index.html` when it
// runs.
function crumbAudit() {
  return {
    name: 'heroes:crumbs',
    hooks: {
      'astro:build:done': ({ dir, logger }) => {
        logger.info(assertCrumbsMatchTheNav(dir.pathname));
      },
    },
  };
}

// The colouring held to the compiler's lexer (`src/lib/lexed.ts`): every program
// the site colours token for token, the suite's table of literal forms, and
// every escape a string can be written with. At the end of the build, when the
// pages that colour have rendered, and before the triggers' audit, since what
// it reads is a read like any other.
function lexedAudit() {
  return {
    name: 'heroes:lexed',
    hooks: {
      'astro:build:done': ({ logger }) => {
        logger.info(assertColouringLexed());
      },
    },
  };
}

// The editor's colouring held to the site's (`src/lib/themed.ts`): VS Code's
// grammar run through VS Code's own tokenizer under Heroes Night, every
// character of what the audit above holds to the lexer painted as the site
// paints it. After that audit, since it holds the site this compares with, and
// before the triggers' audit, since the grammar, the theme and the stylesheet
// it reads are reads like any other.
function themedAudit() {
  return {
    name: 'heroes:themed',
    hooks: {
      'astro:build:done': async ({ logger }) => {
        logger.info(await assertEditorPaintsAsSite());
      },
    },
  };
}

// The deploy publishes the site on a push that touches one of its `paths:`, and
// this build reads files from all over the repository. `src/lib/triggers.ts`
// holds the two to each other at the end of every build: a read the list does
// not name is a page nobody republishes, and a path nothing reads is a deploy
// that changes nothing. LISTED LAST, because hooks of one name run in
// integration order and the audits above read files too: a read made after
// this hook ran would be a read nobody held to the list.
function triggersAudit() {
  return {
    name: 'heroes:triggers',
    hooks: {
      'astro:build:done': ({ logger }) => {
        logger.info(assertTriggersCoverReads());
      },
    },
  };
}

// Rebel's reference pages are what `heroes doc` prints for each face, and a
// face it refuses has none (`src/lib/reference.ts`). So the build's last word
// is whether every face has its page: the faces still owed, each with how many
// refusals the compiler gave, end the build red, after every page and every
// audit above has run, so what the build says of the rest is already said.
// LISTED AFTER the triggers' audit, which it does not need: it reads only the
// answers the pages wrote down, and removes them so nothing of them ships.
function referenceAudit() {
  return {
    name: 'heroes:reference',
    hooks: {
      'astro:build:done': ({ logger }) => {
        logger.info(assertReferenceWhole());
      },
    },
  };
}

export default defineConfig({
  site: ORIGIN,

  // `directory` and `always`, which is the pair the host actually serves and
  // the pair the author's other site uses. Measured live against this project's
  // own Cloudflare Pages deployment: `/why/` and `/docs/` answer 200, while
  // `/why.html`, `/why`, `/docs` and `/docs/maps/` where the file is
  // `maps.html` all answer 308. Pages strips a `.html` extension whether the
  // site wants it to or not, so the only way to advertise URLs that do not
  // redirect is to advertise the ones it serves.
  //
  // The site was ported at `format: 'file'` first, to keep the hand-written
  // `.html` URLs, and that was the wrong target: it preserved names the host
  // refuses to serve. Changing them cost nothing only because the site had
  // never been published -- no external link, no search index, no bookmark.
  build: { format: 'directory' },
  trailingSlash: 'always',

  integrations: [
    claimsAudit(),
    scriptsAudit(),
    withoutFinderDroppings(),
    nestedNotFound(),
    crumbAudit(),
    sitemap({
      // The two not-found pages are addresses, so Astro hands them to the
      // sitemap like any other page, and a sitemap that lists them asks a
      // crawler to index the page that says a page is missing. They carry
      // `noindex` as well, in `BaseLayout.astro`, and the two guards are worth
      // having separately: this one keeps them out of what we advertise, and
      // that one answers a crawler that finds the address anyway.
      filter: (page) => !/\/404\/?$/.test(new URL(page).pathname),
      serialize(item) {
        const url = new URL(item.url);
        item.links = alternates(url.pathname);
        item.priority = priority(url.pathname);
        // When this page's own sources last changed, from git. `src/lib/lastmod.ts`
        // says why it is not the build time, and what it refuses to guess.
        item.lastmod = lastmodFor(url.pathname);
        return item;
      },
    }),
    lastmodAudit(),
    lexedAudit(),
    themedAudit(),
    triggersAudit(),
    referenceAudit(),
  ],
});
