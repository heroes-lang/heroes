/**
 * The claims the prose makes, checked against the tree at build time.
 *
 * Everything else on this site is already checked or generated: the code
 * blocks are re-cut from their files, the version is read from the compiler,
 * the example counts are computed. What was left unchecked was the prose, and
 * the language veteran's seat put the finding in one sentence after four
 * sittings: **every false claim it had found was in hand-written prose making a
 * claim about a magnitude or a named thing.** Four words that can start a line
 * where the parser dispatches on seven. Three judges who can refuse where four
 * carry a veto. Twelve chapters on a page beside thirteen. A `0` beside `180+`
 * that no instrument produced.
 *
 * Each of those is a number the tree knows. This module reads the number from
 * the tree and asserts the page spells it, in the edition's own number word, so
 * the day the fact moves the build goes red and names the page, instead of the
 * sentence going on reading as correct.
 *
 * Three things the same seat found about the first version of this file, each
 * now closed and each worth knowing about the shape of an instrument:
 *
 * - A row whose page never rendered was skipped in silence, so renaming a page
 *   killed its claims without a sound. Every row is now ticked off as its page
 *   passes through, and `assertEveryClaimVisited()` runs when the build ends.
 * - A count is a weak fact. `topLevelWords()` counted `else if` arms and would
 *   have read six if the first arm were spelled `if`. The parser carries a
 *   SECOND enumeration of the same words, in the `expected_declaration`
 *   message, so the two are read and asserted equal: a mismatch is the
 *   compiler disagreeing with itself, which is a better red than a number.
 * - A count survives a rename. Eleven verbs stayed eleven if `mutate` became
 *   something else, and the page listing them went stale. The names themselves
 *   are asserted on the page now, each as `<code>name</code>`.
 *
 * What this does NOT do: it cannot verify a sentence it does not know about.
 * A claim enters this table when it is written, and a claim that is not here
 * is a claim only a reader checks. That is the honest scope.
 */

import { appendFileSync, readFileSync, existsSync, unlinkSync, mkdirSync } from 'node:fs';
import { dirname } from 'node:path';
import { readText, filesIn, absolute, countLines } from './repo.ts';
import { number } from './i18n.ts';
import { version } from './tables.ts';
import { checkNods, nodCount } from './nods.ts';
import { tokenize, type Token } from './highlight.ts';

const AGENTS_DIR = '.claude/agents';
const DECL_FILE = 'compiler/parse/decl.hero';
const TOP_LEVEL_FILE = 'compiler/parse/top_level.hero';
const TABLE_FILE = 'compiler/cli/table.hero';
const DOCTOR_FILE = 'compiler/cli/doctor.hero';
const CHAPTERS_DIR = 'site/src/html/docs';
const SPEC_SUITE = 'tests/harness/suite_spec.hero';
const MUTATION_RECORD = 'docs/measurements/024-the-corpus-at-one-hundred-and-twenty-files.md';
const CHECK_JSON_FILE = 'compiler/cli/check_json.hero';
const SPEC_FILE = 'spec/heroes-spec.md';
const LATENCY_LEDGER = 'docs/measurements/061-the-latency-ledger.md';

/**
 * The repository's front page on GitHub, checked as a page is: it says facts
 * the site says, and a reader meets it first. Author instruction 2026-10-20,
 * meant as: *whenever you update the site, always update GitHub's README as
 * well* (`site/CLAUDE.md` § The README follows the site). No page wrapper
 * passes it through `checkClaims`, so `checkReadme` does, from the build-done
 * hook.
 */
const README = 'README.md';

/* -- The facts, each read from the one place the tree keeps it ------------- */

/**
 * The specification's token ceiling, read from the suite that holds the
 * specification under it on every commit, never typed here. The claim under
 * the name on both home pages carries it and the specification page shows it,
 * so a panel that raised it would otherwise leave three pages quoting the old
 * number. It was a literal in `spec-page.ts` until the home started saying it.
 */
export function specCeiling(): number {
  const text = readText(SPEC_SUITE);
  const found = /^constant CEILING: i64\n\s+(\d+)$/m.exec(text);
  if (found === null) {
    throw new Error(`${SPEC_SUITE}: no \`constant CEILING: i64\` with its number on the line under it.`);
  }
  const n = Number(found[1]);
  if (n < 1024) throw new Error(`${SPEC_SUITE}: the ceiling reads ${n}, below any budget the language has had.`);
  return n;
}

/**
 * The schema `heroes check --json` writes, read from the writer's own
 * constant (panel 193's R8): the page a model reads and the errors page say
 * it, and a schema that moves moves them or turns the build red.
 */
export function jsonSchema(): number {
  const text = readText(CHECK_JSON_FILE);
  const found = /^constant SCHEMA: i64\n\s+(\d+)$/m.exec(text);
  if (found === null) {
    throw new Error(`${CHECK_JSON_FILE}: no \`constant SCHEMA: i64\` with its number on the line under it.`);
  }
  return Number(found[1]);
}

/**
 * The ceiling as the pages say it, in whole K — the author's own word for it
 * (2026-09-09, *"fewer than 6K tokens"*, when the ceiling was 6144). Derived,
 * never typed, and refused if the ceiling stops being a whole number of K: a
 * claim that rounds would be a claim the tree does not make.
 *
 * The quotation keeps its own number because it is dated and a record is not
 * rewritten. No CURRENT number appears in this comment: it said `6K` in the
 * present tense until 2026-09-12, three days after the ceiling reached 8192,
 * which is what a number costs when it lives where nothing reads it.
 */
export function ceilingK(): string {
  const n = specCeiling();
  if (n % 1024 !== 0) throw new Error(`${SPEC_SUITE}: the ceiling ${n} is not a whole number of K, and the pages say it in K.`);
  return `${n / 1024}K`;
}

/**
 * The specification's REAL count and the model that produced it, read from the
 * same suite, which pins them under the ceiling on every commit and refuses a
 * text that moved without them (the suite's `real` row and `SPEC_DIGEST`). The specification
 * page says the number beside the ceiling because a reader about to paste the
 * document into a prompt asks "how much fewer?", and a threshold alone left the
 * question open (marketing seat, 2026-09-09). Generated, so it cannot go stale;
 * the date the count was taken stays off the page (`site/CLAUDE.md`).
 */
export function specReal(): { tokens: number; model: string } {
  const text = readText(SPEC_SUITE);
  const tokens = /^constant REAL_TOKENS: i64\n\s+(\d+)$/m.exec(text);
  const model = /^constant REAL_MODEL: str\n\s+"([a-z0-9.-]+)"$/m.exec(text);
  if (tokens === null || model === null) {
    throw new Error(`${SPEC_SUITE}: no \`constant REAL_TOKENS: i64\` and \`constant REAL_MODEL: str\` with their values on the line under them.`);
  }
  const n = Number(tokens[1]);
  if (n >= specCeiling()) throw new Error(`${SPEC_SUITE}: the real count ${n} is not below the ceiling ${specCeiling()}, and the pages say it is.`);
  return { tokens: n, model: model[1] };
}

/**
 * The corpus the mutation table on the errors page was taken over, read from
 * the measurement that recorded that run.
 *
 * The table is a verbatim transcript, so its counts are a fact about a past run
 * and cannot rot; what CAN rot is the page's sentence about how big the corpus
 * was, and the devex seat measured the drift the other way round (2026-09-10):
 * the table's counts were 36 mutants short of a corpus that had grown from 118
 * files to 120, and one row read 95% where the compiler had reached 100%, so
 * the page was quoting the project as weaker than it is. The table is a fresh
 * run now (`docs/measurements/024`) and the prose says the corpus it was taken
 * over; this binds that sentence to the record, so regenerating the table
 * without moving the sentence, or the other way round, is a red build.
 */
function mutationCorpus(): number {
  const text = readText(MUTATION_RECORD);
  const found = /^corpus: (\d+) programs under examples$/m.exec(text);
  if (found === null) {
    throw new Error(`${MUTATION_RECORD}: no \`corpus: <n> programs under examples\` line, which is what the run prints and the errors page quotes.`);
  }
  return Number(found[1]);
}

const HELD_OUT_SUITE = 'tests/thesis/held-out/hashes.txt';
const HELD_OUT_RESERVE = 'tests/thesis/held-out/hashes-reserve.txt';

/**
 * How many tasks a sealed held-out archive holds, read from the suite line the
 * freeze committed for it (`tests/thesis/held-out/README.md`): `seal` writes
 * it and `tasks --sealed` prints it again from the archive, `suite <digest>
 * held-out <n> canary`. The measured pages show that line itself as a figure
 * cut from the file, which `figures.ts` holds byte for byte; what this binds is
 * the sentence around it that says how many tasks the claim will be tested on
 * and how many wait in reserve, so a suite replaced or extended moves the
 * sentence too or turns the build red.
 */
function sealedTasks(file: string): number {
  const found = /^suite [0-9a-f]{64} held-out (\d+) canary$/m.exec(readText(file));
  if (found === null) {
    throw new Error(`${file}: no \`suite <digest> held-out <n> canary\` line, which is what \`seal\` writes and the measured pages quote.`);
  }
  return Number(found[1]);
}

/** The seats of the language panel, and how many of them carry a veto. */
function judges(): { seats: number; vetoes: number } {
  // `filesIn` returns repository-relative paths, so each brief is read by the
  // path it came back as. Case-insensitive, because the historian's brief
  // opens "Advisory panel judge" and the other four "Panel judge": the fifth
  // seat is a seat without a veto, and a capital P silently made it four seats
  // with four vetoes on the first run of this file.
  const briefs = filesIn(AGENTS_DIR).filter((f) => f.endsWith('.md'));
  const panel = briefs.filter((f) => /panel judge/i.test(readText(f)));
  const vetoes = panel.filter((f) => /Has veto power/.test(readText(f)));
  if (panel.length < 3) {
    throw new Error(`${AGENTS_DIR}: read only ${panel.length} panel briefs, and the panel has five seats.`);
  }
  return { seats: panel.length, vetoes: vetoes.length };
}

/**
 * The words that can begin a top-level line, read TWICE from the parser and
 * asserted equal: once from the keywords its top-level loop dispatches on,
 * once from the `expected_declaration` message that lists them for a reader
 * who typed something else. The loop is `file` in `compiler/parse/decl.hero`;
 * the message is `expected_here` in `compiler/parse/top_level.hero` since
 * 2026-10-02, when lane recovery-b8 moved the arm that opens no declaration
 * there for decl.hero's line ceiling, and this reader went on looking for
 * `function unexpected_top_level` in decl.hero until the round's gate built
 * the site. So each enumeration is read from its own function, by name, and a
 * function that is not where this says is a red naming its file.
 */
function topLevelWords(): Set<string> {
  const loop = functionText(DECL_FILE, 'file');
  const dispatched = new Set([...loop.matchAll(/if k == \.kw_([a-z]+)/g)].map((m) => m[1]));

  // The message reads: ... `use`, `constant`, `function`, `record`, `variant`,
  // `test \"…\"`, or `extern`. Each word is the first token inside its backticks.
  // The message is a concatenation of string pieces around `cursor.found(...)`,
  // so the whole `message:` argument is read, from that label to the `span:`
  // label that follows it. The first version read from the function to the end
  // of the file and picked up `header` and `return` from unrelated messages
  // further down, which is exactly the kind of premise this file exists to refuse.
  // The code is not unique in the parser (`parse/records.hero` tells it too), so
  // the message is read inside `expected_here` alone.
  const report = functionText(TOP_LEVEL_FILE, 'expected_here');
  const label = report.indexOf('code: "expected_declaration"');
  const from = label < 0 ? -1 : report.indexOf('message:', label);
  const to = from < 0 ? -1 : report.indexOf('span:', from);
  if (from < 0 || to < 0) {
    throw new Error(`${TOP_LEVEL_FILE}: no expected_declaration message in \`function expected_here\` to read the words from.`);
  }
  const listed = new Set([...report.slice(from, to).matchAll(/`([a-z]+)[^`]*`/g)].map((m) => m[1]));

  const same = dispatched.size === listed.size && [...dispatched].every((w) => listed.has(w));
  if (!same) {
    throw new Error(
      `${DECL_FILE}: the top-level loop dispatches on {${[...dispatched].sort().join(' ')}} and\n` +
        `  ${TOP_LEVEL_FILE}'s expected_declaration message lists {${[...listed].sort().join(' ')}}. The compiler\n` +
        `  disagrees with itself about which words can begin a line, and the site cannot say a number until it does not.`
    );
  }
  if (dispatched.size < 5) {
    throw new Error(`${DECL_FILE}: read ${dispatched.size} top-level words, and the language has seven.`);
  }
  return dispatched;
}

/**
 * The text of `function <name>(` in a Heroes module, from its head to the next
 * line that begins at the margin: a function's body is indented, so the first
 * unindented line after its head is whatever comes next in the module.
 */
function functionText(file: string, name: string): string {
  // A line end is put in front so that a head on the module's first line is
  // found the same way as one further down.
  const text = '\n' + readText(file);
  const start = text.indexOf(`\nfunction ${name}(`);
  if (start < 0) throw new Error(`${file}: no \`function ${name}\` to read the table from.`);
  const rest = text.slice(start + 1);
  const next = rest.search(/\n\S/);
  return next < 0 ? rest : rest.slice(0, next);
}

/**
 * The verbs of the one command: the `name:` of each `Command(` row of the argv
 * table, read by tokens and never by lines.
 *
 * It read each row with one regular expression that wanted `Command(tag: ...,
 * name: "..."` on one line, and defect 2881's formatter opens an argument list
 * that passes 120 columns into one argument a line: fourteen of the seventeen
 * rows opened, the reader found three, and the build went red under its floor
 * of eight. How a row is laid out is the formatter's to decide, so the row is
 * read as the site's tokenizer reads a program (`tokenize`, which `lexed.ts`
 * holds to the compiler's lexer at every build): a string is one token, so a
 * parenthesis inside a summary is text; a comment is one token, so a row
 * written in prose is not a row. Each `Command(` is followed to the
 * parenthesis that closes it, whatever lines it spans, and its `name:`
 * argument is the label at the call's own depth with one string literal for
 * its value. A row with no such name, or with two, is refused with its line:
 * skipping it would make the count short in silence, which is the failure this
 * reader exists to refuse.
 *
 * The tree and not the binary: `heroes --help` prints the verbs too, and the
 * claims on the pages are about the tree being published, while the `heroes`
 * at the root can be an earlier day's build (defect 2352).
 */
function verbs(): string[] {
  const source = readText(TABLE_FILE);
  const tokens: { text: string; kind: Token['kind']; at: number }[] = [];
  let offset = 0;
  for (const token of tokenize(source)) {
    if (token.kind !== 'c' && !(token.kind === 'other' && token.text.trim() === '')) {
      tokens.push({ text: token.text, kind: token.kind, at: offset });
    }
    offset += token.text.length;
  }
  const lineOf = (at: number) => source.slice(0, at).split('\n').length;

  const names: string[] = [];
  for (let i = 0; i + 1 < tokens.length; i += 1) {
    if (tokens[i].text !== 'Command' || tokens[i + 1].text !== '(') continue;
    const where = `${TABLE_FILE}:${lineOf(tokens[i].at)}`;
    const found: string[] = [];
    let depth = 0;
    let j = i + 1;
    for (; j < tokens.length; j += 1) {
      const text = tokens[j].text;
      if (text === '(' || text === '[' || text === '{') {
        depth += 1;
      } else if (text === ')' || text === ']' || text === '}') {
        depth -= 1;
        if (depth === 0) break;
      } else if (depth === 1 && text === 'name' && tokens[j + 1]?.text === ':' && tokens[j + 2]?.text !== ':') {
        // The label of an argument of this call, and not of a call nested in
        // one: punctuation is one token a character, so `::` is two colons.
        const value = tokens[j + 2];
        const after = tokens[j + 3]?.text;
        const literal = value === undefined || value.kind !== 's' ? null : /^"([a-z]+)"$/.exec(value.text);
        if (literal === null || (after !== ',' && after !== ')')) {
          throw new Error(`${where}: a Command row whose \`name:\` is not one string literal of lowercase letters, which is what this reader takes for a verb.`);
        }
        found.push(literal[1]);
      }
    }
    if (j === tokens.length) throw new Error(`${where}: a \`Command(\` that no parenthesis closes, so this reader cannot tell where the row ends.`);
    if (found.length !== 1) {
      throw new Error(`${where}: a Command row with ${found.length} \`name:\` arguments, and a row names one verb.`);
    }
    names.push(found[0]);
    i = j;
  }
  if (names.length < 8) {
    throw new Error(`${TABLE_FILE}: read ${names.length} Command rows, and the floor is eight.`);
  }
  return names;
}

/**
 * The lines of the Zen: the numbered lines of the string `heroes this` prints,
 * read from the function that returns it. `site/CLAUDE.md` lists "the twenty
 * lines of the Zen" among the numbers that stay exact, so a twenty-first law
 * goes red here before it goes stale on the page.
 */
function zenLines(): number {
  const text = readText(DOCTOR_FILE);
  const start = text.indexOf('function zen()');
  if (start < 0) throw new Error(`${DOCTOR_FILE}: no \`function zen()\` to count the Zen from.`);
  const body = text.slice(start, text.indexOf('\n\n', start));
  const numbered = body.match(/\\n\s?\d+\. /g) ?? [];
  if (numbered.length < 10) {
    throw new Error(`${DOCTOR_FILE}: counted ${numbered.length} numbered Zen lines, and there are twenty.`);
  }
  return numbered.length;
}

/**
 * What the continuous integration actually does, read from the step and not from
 * the trigger. A sentence on `/project/` said the fixpoint ran on three
 * platforms at a tag; the matrix does widen at a tag, and the step that runs
 * `cmp seed/heroes.c` carries `if: runner.os == 'Linux'` whatever started the
 * run. The repair before this one read lines 40 to 52 and 186 to 200 of the
 * workflow and never line 650, which is the fifth time a sentence about the
 * record was written from part of the record. So the step is read here.
 */
const CI_FILE = '.github/workflows/ci.yml';

function ci(): { fixpointLinuxOnly: boolean; pushPlatforms: number } {
  const text = readText(CI_FILE);
  const lines = text.split('\n');
  const at = lines.findIndex((l) => l.includes('cmp seed/heroes.c'));
  if (at < 0) throw new Error(`${CI_FILE}: no step runs \`cmp seed/heroes.c\`, and the fixpoint proof on /project/ says one does.`);
  // Walk up from the `cmp` line to the step's `- name:` and collect its `if:`.
  let head = at;
  while (head > 0 && !/^\s*- name:/.test(lines[head])) head -= 1;
  const step = lines.slice(head, at + 1).join('\n');
  const gate = /^\s*if:\s*(.+)$/m.exec(step);
  // Equality, not containment. `/Linux/.test(...)` read "Linux || macOS" as one
  // leg and "Linux && tag" as every run; the seat measured five spellings. A
  // gate spelled any other way is a shape this instrument cannot read, and it
  // says so loudly rather than guessing, the way `topLevelWords()` does.
  let fixpointLinuxOnly = false;
  if (gate !== null) {
    const expr = gate[1].trim();
    if (expr === "runner.os == 'Linux'") fixpointLinuxOnly = true;
    else throw new Error(`${CI_FILE}: the fixpoint step's gate is spelled \`${expr}\`, which this instrument cannot read; read the step and say so on the page.`);
  }
  // The FIRST command's claim, "on three platforms on every push", rests
  // on the matrix alone unless the step that builds from the seed is read too:
  // an `if:` added there would falsify the page with the build green.
  const seedAt = lines.findIndex((l) => l.includes('seed/heroes.c runtime/runtime.c'));
  if (seedAt < 0) throw new Error(`${CI_FILE}: no step compiles \`seed/heroes.c runtime/runtime.c\`, and /project/ says one runs on every leg.`);
  let seedHead = seedAt;
  while (seedHead > 0 && !/^\s*- name:/.test(lines[seedHead])) seedHead -= 1;
  const seedStep = lines.slice(seedHead, seedAt + 1).join('\n');
  if (/^\s*if:/m.test(seedStep)) {
    throw new Error(`${CI_FILE}: the step that builds from the seed now carries an \`if:\`, and /project/ says it runs on every leg of every run.`);
  }
  // **The arm a plain push takes is the LAST one, and since 2026-09-10 it is
  // every platform.** This read one platform and asserted Linux, because the
  // matrix narrowed between tags while a runner minute cost money; the author
  // widened it the day that expired, and the check went red naming the page,
  // which is what it is for. What it asserts now is the shape the page
  // describes: the fallback names the same legs as the whole matrix, so a push
  // and a release tag run the same legs, and a leg quietly dropped from the
  // default is still a red build.
  const fallback = /\|\|\s*'(\[[^\n]*\])'\s*\n\s*\)\s*\}\}/.exec(text);
  if (fallback === null) throw new Error(`${CI_FILE}: no fallback matrix literal to read the push platforms from.`);
  const pushPlatforms = (fallback[1].match(/"name":/g) ?? []).length;
  // Linux is any `ubuntu-` label, not `ubuntu-latest` alone: since 2026-10-26
  // both Linux legs name their release, `ubuntu-26.04` and `ubuntu-26.04-arm`
  // (defect 2229), and a check that knew Linux by one label's spelling read a
  // matrix with two Linux legs as one with none.
  if (pushPlatforms < 3 || !/"os":"ubuntu-[0-9a-z.-]+"/.test(fallback[1])) {
    throw new Error(`${CI_FILE}: the push matrix names ${pushPlatforms} platform(s) including Linux, and /project/ says a push runs on all of them.`);
  }
  return { fixpointLinuxOnly, pushPlatforms };
}

/** The chapters of the documentation: every fragment under docs/ but the index. */
function chapters(): number {
  return filesIn(CHAPTERS_DIR).filter((f) => f.endsWith('.html') && !f.endsWith('/index.html')).length;
}

/* -- The number words, so a page is checked in its own language ----------- */

const WORDS: Record<'en' | 'it', string[]> = {
  en: ['zero', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten',
       'eleven', 'twelve', 'thirteen', 'fourteen', 'fifteen', 'sixteen', 'seventeen', 'eighteen',
       'nineteen', 'twenty'],
  it: ['zero', 'uno', 'due', 'tre', 'quattro', 'cinque', 'sei', 'sette', 'otto', 'nove', 'dieci',
       'undici', 'dodici', 'tredici', 'quattordici', 'quindici', 'sedici', 'diciassette', 'diciotto',
       'diciannove', 'venti'],
};

/**
 * How long clang takes to build the compiler from the seed on the machine the
 * site names, as the page's threshold: the next whole second above the best of
 * the latency ledger's newest row, which `tests/harness/latency.hero record`
 * appends at every milestone close (M-latency-ceiling). The start page and the
 * home page said *under four seconds* from a reading of 3.4 s on the seed of
 * August, and went on saying it while the seed grew past 28 MB and the build
 * past eight seconds on the same MacBook Air (defect 2281): a threshold typed
 * from one reading expires in silence, and one held to the ledger turns the
 * build red the day a row crosses it. The ledger is a site path
 * (`deploy-site.yml`), so a new row rebuilds the site that reads it.
 */
function seedSeconds(): number {
  const rows = readText(LATENCY_LEDGER).split('\n').filter((line) => line.trim().startsWith('|'));
  if (rows.length < 3) {
    throw new Error(`${LATENCY_LEDGER}: no row under its table's header, which is what the start page's build time is read from.`);
  }
  const head = rows[0].split('|').map((cell) => cell.trim());
  const at = head.indexOf('seed');
  if (at < 0) throw new Error(`${LATENCY_LEDGER}: its header names no column \`seed\`.`);
  const cells = rows[rows.length - 1].split('|').map((cell) => cell.trim());
  const best = Number(cells[at]);
  if (!Number.isFinite(best) || best <= 0) {
    throw new Error(`${LATENCY_LEDGER}: the newest row's \`seed\` is \`${cells[at]}\`, not a number of seconds.`);
  }
  return Math.floor(best) + 1;
}

function word(n: number, lang: 'en' | 'it'): string {
  const table = WORDS[lang];
  if (n < 0) throw new Error(`no number word for ${n}`);
  // Up to twenty a page writes the word; above it the digits, grouped the way
  // the edition groups them (`4,096` and `4.096`), which is the convention
  // site/README.md sets for the Italian edition's numbers. Through the site's
  // own `number` and not `toLocaleString`: the Italian locale in ICU puts no
  // separator under five digits, so it spelled 4096 as "4096" and the check
  // refused the home page that correctly said 4.096.
  if (n >= table.length) return number(n, lang);
  return table[n];
}

/* -- The claims: which page says what, and how the sentence spells it ------ */

interface Claim {
  /** The fragment that carries the sentence. */
  page: string;
  /** What the sentence is about, for the error message. */
  what: string;
  /** The number the tree gives. */
  fact: () => number;
  /** The sentence shape, with the number word where the page spells it. */
  shape: (n: string) => RegExp;
}

const langOf = (page: string) => (page.startsWith('site/src/html/it/') ? 'it' : 'en');

/**
 * The table. A claim's `shape` is matched case-insensitively against the raw
 * fragment, and the number word is the edition's own. A page that stops
 * carrying a listed sentence altogether also fails, because a claim that
 * quietly leaves the page is the same drift in the other direction.
 */
const CLAIMS: Claim[] = [
  // The panel: five judges, four of whom can refuse. Said on the home, on the
  // project page where the five are listed, and on the thanks page.
  { page: 'site/src/html/index.html', what: 'the number of judges',
    fact: () => judges().seats, shape: (n) => new RegExp(`${n} judges`, 'i') },
  // The README says the judges twice, as the home page and the project page do.
  { page: README, what: 'the number of judges in its heading',
    fact: () => judges().seats, shape: (n) => new RegExp(`${n} judges, and they are not shown the same thing`, 'i') },
  { page: README, what: 'the number of judges in its table of where things are written down',
    fact: () => judges().seats, shape: (n) => new RegExp(`${n} judges with differentiated inputs`, 'i') },
  // And the ceiling three times, as a number where the site writes it in K:
  // the figures under the title, the thesis's paragraph, and the table.
  { page: README, what: 'the specification ceiling in the figures under the title',
    fact: specCeiling, shape: () => new RegExp(`a hard ceiling of <b>${specCeiling()}</b> spec tokens`) },
  { page: README, what: 'the specification ceiling in the paragraph on the thesis',
    fact: specCeiling, shape: () => new RegExp(`under a hard\\s+ceiling of ${specCeiling()}\\*\\* tokens`) },
  { page: README, what: 'the specification ceiling in its table of where things are written down',
    fact: specCeiling, shape: () => new RegExp(`budgeted at ${specCeiling()} tokens`) },
  { page: 'site/src/html/index.html', what: 'the judges who can refuse',
    fact: () => judges().vetoes, shape: (n) => new RegExp(`${n} can veto`, 'i') },
  { page: 'site/src/html/it/index.html', what: 'the number of judges',
    fact: () => judges().seats, shape: (n) => new RegExp(`${n} giudici`, 'i') },
  { page: 'site/src/html/it/index.html', what: 'the judges who can refuse',
    fact: () => judges().vetoes, shape: (n) => new RegExp(`${n} dei quali possono porre un veto`, 'i') },
  { page: 'site/src/html/project.html', what: 'the seats of the panel',
    fact: () => judges().seats, shape: (n) => new RegExp(`panel of ${n} seats`, 'i') },
  { page: 'site/src/html/project.html', what: 'the seats that can refuse',
    fact: () => judges().vetoes, shape: (n) => new RegExp(`${n} can veto`, 'i') },
  { page: 'site/src/html/it/project.html', what: 'the seats of the panel',
    fact: () => judges().seats, shape: (n) => new RegExp(`panel di ${n} seggi`, 'i') },
  { page: 'site/src/html/it/project.html', what: 'the seats that can refuse',
    fact: () => judges().vetoes, shape: (n) => new RegExp(`${n} possono porre un veto`, 'i') },
  { page: 'site/src/html/about/thanks.html', what: 'the number of judges',
    fact: () => judges().seats, shape: (n) => new RegExp(`${n} judges review proposals`, 'i') },
  { page: 'site/src/html/it/about/thanks.html', what: 'the number of judges',
    fact: () => judges().seats, shape: (n) => new RegExp(`${n} giudici valutano le proposte`, 'i') },
  // The refusals page opens with how a no is made, and says the two numbers
  // the project page says. Same shapes, so the two pages cannot disagree.
  { page: 'site/src/html/why/not.html', what: 'the seats of the panel',
    fact: () => judges().seats, shape: (n) => new RegExp(`panel of ${n} seats`, 'i') },
  { page: 'site/src/html/why/not.html', what: 'the seats that can refuse',
    fact: () => judges().vetoes, shape: (n) => new RegExp(`${n} can veto`, 'i') },
  { page: 'site/src/html/it/why/not.html', what: 'the seats of the panel',
    fact: () => judges().seats, shape: (n) => new RegExp(`panel di ${n} seggi`, 'i') },
  { page: 'site/src/html/it/why/not.html', what: 'the seats that can refuse',
    fact: () => judges().vetoes, shape: (n) => new RegExp(`${n} possono porre un veto`, 'i') },

  // The nods, and the key to them. The sentence claims the list is complete, so
  // the count comes from the rows the build prints and `assertNodsMirrored`
  // closes the other half by refusing a row no nod spends. The ledger that
  // tracked these by hand said twenty against a markup carrying thirteen.
  { page: 'site/src/html/about/thanks.html', what: 'the titles spent as section nods',
    fact: nodCount, shape: (n) => new RegExp(`All ${n} are above`, 'i') },
  { page: 'site/src/html/it/about/thanks.html', what: 'the titles spent as section nods',
    fact: nodCount, shape: (n) => new RegExp(`Sono tutte e ${n} qui sopra`, 'i') },

  // The specification's ceiling, in the author's own word for it — whole K,
  // 2026-09-09 — derived from the suite by `ceilingK` and said on the two home
  // pages, the two why pages and the two specification pages. The shape ignores
  // the formatted number it is handed and reads the K form itself.
  //
  // SIX SENTENCES AND NOT THE WHOLE OF THE SIX PAGES. Each row below reads ONE
  // sentence, and on the two home pages that sentence is the strapline. The
  // figure card and the note under it say the ceiling too, and they went stale
  // at `6K` for three days because no row here reached them. They are not
  // repaired by adding rows: they carry `{{ceilingK}}` now and the build writes
  // them (`figures.ts::fillCeiling`), which this checker cannot see, because
  // `page()` runs `checkClaims` BEFORE the fills. That ordering is what divides
  // the work — a sentence somebody types gets a row here, a sentence the build
  // writes gets a placeholder — and it is why these six rows stay.
  { page: 'site/src/html/index.html', what: 'the specification ceiling in tokens',
    fact: specCeiling, shape: () => new RegExp(`fewer than ${ceilingK()} tokens`) },
  { page: 'site/src/html/it/index.html', what: 'the specification ceiling in tokens',
    fact: specCeiling, shape: () => new RegExp(`meno di ${ceilingK()} token`) },
  { page: 'site/src/html/why.html', what: 'the specification ceiling in tokens',
    fact: specCeiling, shape: () => new RegExp(`below ${ceilingK()} tokens`) },
  { page: 'site/src/html/it/why.html', what: 'the specification ceiling in tokens',
    fact: specCeiling, shape: () => new RegExp(`sotto il limite di ${ceilingK()} token`) },
  { page: 'site/src/html/spec.html', what: 'the specification ceiling in tokens',
    fact: specCeiling, shape: () => new RegExp(`below ${ceilingK()} tokens`) },
  { page: 'site/src/html/it/spec.html', what: 'the specification ceiling in tokens',
    fact: specCeiling, shape: () => new RegExp(`sotto il limite di ${ceilingK()} token`) },

  // The words that can begin a top-level line.
  { page: 'site/src/html/why.html', what: 'the words that can begin a line',
    fact: () => topLevelWords().size, shape: (n) => new RegExp(`${n} words can begin a line`, 'i') },
  { page: 'site/src/html/it/why.html', what: 'the words that can begin a line',
    fact: () => topLevelWords().size, shape: (n) => new RegExp(`${n} parole possono aprire una riga`, 'i') },
  { page: 'site/src/html/docs/the-c-boundary.html', what: 'the words that can begin a line',
    fact: () => topLevelWords().size, shape: (n) => new RegExp(`${n} words that can start a\\s+top-level line`, 'i') },
  { page: 'site/src/html/it/docs/the-c-boundary.html', what: 'the words that can begin a line',
    fact: () => topLevelWords().size, shape: (n) => new RegExp(`${n} parole che possono aprire una\\s+riga`, 'i') },

  // How long the third line of the quick start takes, the seed built by clang,
  // as a threshold the latency ledger's newest row holds (defect 2281).
  { page: 'site/src/html/start.html', what: 'the seconds the seed takes to build',
    fact: seedSeconds, shape: (n) => new RegExp(`<b>under ${n} seconds</b> on a MacBook Air`, 'i') },
  { page: 'site/src/html/it/start.html', what: 'the seconds the seed takes to build',
    fact: seedSeconds, shape: (n) => new RegExp(`<b>meno di ${n} secondi</b> su un MacBook Air`, 'i') },
  { page: 'site/src/html/index.html', what: 'the seconds the seed takes to build',
    fact: seedSeconds, shape: (n) => new RegExp(`under\\s+${n}\\s+seconds\\s+on\\s+a\\s+MacBook\\s+Air`, 'i') },
  { page: 'site/src/html/it/index.html', what: 'the seconds the seed takes to build',
    fact: seedSeconds, shape: (n) => new RegExp(`meno\\s+di\\s+${n}\\s+secondi\\s+su\\s+un\\s+MacBook\\s+Air`, 'i') },

  // The verbs of the one command: the count in the heading.
  { page: 'site/src/html/start.html', what: 'the verbs of the command',
    fact: () => verbs().length, shape: (n) => new RegExp(`One command, ${n} verbs`, 'i') },
  { page: 'site/src/html/it/start.html', what: 'the verbs of the command',
    fact: () => verbs().length, shape: (n) => new RegExp(`Un comando, ${n} verbi`, 'i') },

  // The lines of the Zen.
  { page: 'site/src/html/project.html', what: 'the lines of the Zen',
    fact: zenLines, shape: (n) => new RegExp(`<h2 id="zen">${n} lines</h2>`, 'i') },
  { page: 'site/src/html/it/project.html', what: 'the lines of the Zen',
    fact: zenLines, shape: (n) => new RegExp(`<h2 id="zen">${n} righe</h2>`, 'i') },

  // What the continuous integration does, from the workflow's own steps.
  { page: 'site/src/html/project.html', what: 'the platforms a push runs on',
    fact: () => ci().pushPlatforms, shape: (n) => new RegExp(`on all ${n} platforms`, 'i') },
  { page: 'site/src/html/it/project.html', what: 'the platforms a push runs on',
    fact: () => ci().pushPlatforms, shape: (n) => new RegExp(`su tutte e ${n} le piattaforme`, 'i') },
  { page: README, what: 'the platforms a push runs on',
    fact: () => ci().pushPlatforms, shape: (n) => new RegExp(`CI runs every push on ${n} platforms`, 'i') },

  // The chapters of the documentation.
  { page: 'site/src/html/docs/index.html', what: 'the number of chapters',
    fact: chapters, shape: (n) => new RegExp(`These ${n} chapters`, 'i') },
  { page: 'site/src/html/it/docs/index.html', what: 'the number of chapters',
    fact: chapters, shape: (n) => new RegExp(`Questi ${n}\\s+capitoli`, 'i') },

  // The corpus the mutation table was taken over. Bound to the measurement that
  // recorded the run, not to today's `examples/`: the transcript is evidence
  // about a past run and the sentence around it has to keep saying which run.
  // Since 2026-11-30 the sentence says the size as a threshold, "every program
  // in examples/, more than a hundred" (the site panel's languages seat: "the
  // 120 programs examples/ holds today" was false once the folder held 144),
  // so the row asks the record's count to stand above that threshold and the
  // page to spell it: a record of a smaller run turns the build red.
  { page: 'site/src/html/docs/errors.html', what: 'the corpus the mutation table was taken over',
    fact: mutationCorpus, shape: () => (mutationCorpus() > 100
      ? /complete run on every program in\s+<code>examples\/<\/code>,\s+more than a hundred/i
      : /(?!)/) },
  { page: 'site/src/html/it/docs/errors.html', what: 'the corpus the mutation table was taken over',
    fact: mutationCorpus, shape: () => (mutationCorpus() > 100
      ? /completa su ogni programma di\s+<code>examples\/<\/code>,\s+più di cento/i
      : /(?!)/) },
  // The held-out suite and its reserve, from the suite lines the freeze
  // committed: how many tasks the claim's test is scored on, and how many wait
  // to replace a task its canary burns.
  { page: 'site/src/html/why/measured.html', what: 'the tasks of the sealed held-out suite',
    fact: () => sealedTasks(HELD_OUT_SUITE), shape: (n) => new RegExp(`${n}\\s+programming\\s+tasks\\s+written\\s+by\\s+the\\s+author`, 'i') },
  { page: 'site/src/html/it/why/measured.html', what: 'the tasks of the sealed held-out suite',
    fact: () => sealedTasks(HELD_OUT_SUITE), shape: (n) => new RegExp(`${n}\\s+compiti\\s+di\\s+programmazione\\s+scritti`, 'i') },
  { page: 'site/src/html/why/measured.html', what: 'the tasks of the sealed reserve',
    fact: () => sealedTasks(HELD_OUT_RESERVE), shape: (n) => new RegExp(`${n}\\s+more\\s+in\\s+reserve`, 'i') },
  { page: 'site/src/html/it/why/measured.html', what: 'the tasks of the sealed reserve',
    fact: () => sealedTasks(HELD_OUT_RESERVE), shape: (n) => new RegExp(`altri\\s+${n}\\s+di\\s+riserva`, 'i') },

  // The schema `check --json` writes and the stream it writes to (panel 193's
  // R8). A version is written in digits, so the shape reads the fact itself
  // and ignores the number word it is handed.
  { page: 'site/src/html/docs/errors.html', what: 'the schema check --json writes, on stderr',
    fact: jsonSchema, shape: () => new RegExp(`JSON, schema ${jsonSchema()}, written to stderr, when\\s+the command carries <code>--json</code>`, 'i') },
  { page: 'site/src/html/it/docs/errors.html', what: 'the schema check --json writes, on stderr',
    fact: jsonSchema, shape: () => new RegExp(`JSON, schema ${jsonSchema()}, scritto su stderr, se\\s+il comando porta <code>--json</code>`, 'i') },
];

/**
 * The pages that must name every verb, each as `<code>verb</code>`. A count
 * survives a rename; the names do not.
 */
const NAME_EVERY_VERB = ['site/src/html/start.html', 'site/src/html/it/start.html'];

/**
 * A chapter's footer says how many diagnostics the page showed: "The two
 * diagnostics are that file with one label removed ..." The number is a claim
 * about the page itself, and it drifts the same way the others do, when a
 * fourth transcript is added above a footer that still says three. Both are on
 * the same page, so the check needs no tree fact: count the `$ heroes check` and
 * `$ heroes build` transcripts and compare. Measured over all 26 chapters before
 * this was written: every count matched, which is the moment to pin it.
 */
function checkChapterDiagnostics(html: string, pagePath: string): string[] {
  if (!/\/docs\/[^/]+\.html$/.test(pagePath) || pagePath.endsWith('/index.html')) return [];
  const flat = html.replace(/\s+/g, ' ');
  const said = /The (\w+) diagnostics? (?:are|is) |Le (\w+) diagnostiche sono |(La) diagnostica /.exec(flat);
  if (said === null) return [];
  const w = (said[1] ?? said[2] ?? said[3]).toLowerCase();
  const lang = langOf(pagePath);
  const n = w === 'la' ? 1 : WORDS[lang].indexOf(w);
  if (n < 0) return [`${pagePath}: the footer counts diagnostics with a word this table cannot read: "${w}".`];
  // A transcript is a `<pre>` whatever class it carries: `pre.diag` marks the
  // ones whose message may wrap, and this count saw one of two the day that
  // class reached the chapters (2026-09-09).
  const shown = (flat.match(/<pre(?: class="[^"]*")?><code>\$ heroes (?:check|build) /g) ?? []).length;
  if (shown !== n) {
    return [`${pagePath}: the footer says ${w} diagnostic(s) and the page shows ${shown} \`heroes check\`/\`heroes build\` transcript(s).`];
  }
  return [];
}

/**
 * What number each chapter says it is, from its own crumb.
 *
 * A chapter's number is the site's own structure, which makes it the cheapest
 * fact on the site to check and, until this existed, the only class of number
 * with no instrument behind it. The guide renumbered when Errors became chapter
 * 2: every crumb was updated and five prose cross-references were not, ten
 * across the two editions, each linking a chapter whose own crumb said a
 * different number. The languages seat found them by reading; nothing could
 * have told.
 */
function chapterNumbers(): Map<string, number> {
  const out = new Map<string, number>();
  for (const file of filesIn(CHAPTERS_DIR)) {
    if (!file.endsWith('.html') || file.includes('/index.html')) continue;
    const said = /\/\s*(?:chapter|capitolo)\s+(\d+)/.exec(readText(file));
    if (said) out.set(file.replace(`${CHAPTERS_DIR}/`, '').replace('.html', ''), Number(said[1]));
  }
  return out;
}

/**
 * Every linked "chapter N" on a page names the number that chapter claims.
 *
 * Covers the linked form, which is how the site writes a cross-reference. A
 * bare "as chapter 12 shows" with no link beside it is not reachable from here
 * and stays a sentence only a reader checks.
 */
function checkChapterRefs(html: string, pagePath: string): string[] {
  if (!pagePath.startsWith('site/src/html/')) return [];
  const numbers = chapterNumbers();
  const problems: string[] = [];
  const REF = /href="\/(?:it\/)?docs\/([a-z0-9-]+)\/">(?:chapter|capitolo)\s+(\d+)</g;
  for (const [, slug, said] of html.matchAll(REF)) {
    const real = numbers.get(slug);
    if (real !== undefined && real !== Number(said)) {
      problems.push(
        `${pagePath}: the prose says chapter ${said} and links /docs/${slug}/, whose own crumb ` +
          `says chapter ${real}. The chapters' numbering moved and this sentence stayed behind.`
      );
    }
  }
  return problems;
}

/**
 * A transcript of a check case is that case's `.expected`, line for line.
 *
 * A `pre.diag` on a page is compiler output, copied, and the cases under
 * `tests/golden/check/` pin what the compiler prints for each of them in a
 * `.expected` beside it, one `<path>:<line>:<column>: <message>` a line. The
 * site panel's devex seat found the drift on 2026-11-30: chapter 2's two
 * messages about swapped arguments were an older compiler's words, a
 * `certain` fix where today's offers two guesses, and the keywords' three
 * places pointed seventeen lines above where the case now holds them, while
 * every `.expected` had moved with the compiler. Nothing on the page was
 * held to the case. So every message line of a `pre.diag` that names a check
 * case must be a whole line of that case's `.expected`, with its place: the
 * one-line form `heroes check --brief` prints carries the place on the
 * message line itself, and the full form on the `at` line under it.
 *
 * It holds the message line, the line a compiler change moves, and not the
 * excerpt, the caret or the fixes, which `.expected` does not pin; those are
 * still copied from a run, as the brief of every site change asks.
 */
const CHECK_CASES = 'tests/golden/check/';

const ENTITIES: Record<string, string> = { '&lt;': '<', '&gt;': '>', '&amp;': '&', '&quot;': '"', '&#39;': "'" };

/** A line of a code block as a reader sees it: no markup, entities read. */
function shownText(line: string): string {
  return line.replace(/<[^>]*>/g, '').replace(/&(?:lt|gt|amp|quot|#39);/g, (e) => ENTITIES[e]);
}

export function checkDiagTranscripts(html: string, pagePath: string): string[] {
  const out: string[] = [];
  const expected = new Map<string, Set<string> | null>();
  const linesOf = (file: string): Set<string> | null => {
    if (!expected.has(file)) {
      const path = file.replace(/\.hero$/, '.expected');
      let text: string | null = null;
      try { text = readText(path); } catch { text = null; }
      expected.set(file, text === null ? null : new Set(text.split('\n')));
    }
    return expected.get(file)!;
  };
  for (const block of html.matchAll(/<pre class="diag[^"]*"><code>([\s\S]*?)<\/code><\/pre>/g)) {
    const lines = block[1].split('\n');
    for (let i = 0; i < lines.length; i++) {
      if (!lines[i].startsWith('<span class="msg">')) continue;
      const shown = shownText(lines[i]);
      const brief = /^(\S+\.hero):\d+:\d+: /.exec(shown);
      const at = i + 1 < lines.length ? /^\s+at (\S+\.hero):(\d+):(\d+)\s*$/.exec(shownText(lines[i + 1])) : null;
      const file = brief !== null ? brief[1] : at !== null ? at[1] : null;
      if (file === null || !file.startsWith(CHECK_CASES)) continue;
      const line = brief !== null ? shown : `${at![1]}:${at![2]}:${at![3]}: ${shown}`;
      const pinned = linesOf(file);
      if (pinned === null) {
        out.push(`${pagePath}: a diagnostic names ${file}, and the tree holds no ${file.replace(/\.hero$/, '.expected')} to hold it to.`);
      } else if (!pinned.has(line)) {
        out.push(
          `${pagePath}: a diagnostic on the page is not a line of ${file.replace(/\.hero$/, '.expected')}:\n` +
            `      ${line}\n` +
            `    Copy the message from the compiler's output for that case, with its place.`
        );
      }
    }
  }
  return out;
}

/**
 * The pages whose claims have been checked in this build, for the end-of-build
 * audit. A FILE rather than a Set, and the reason is a module boundary: the
 * pages run this code from Astro's prerender bundle, and the build-done hook in
 * `astro.config.mjs` imports this file from source, so the two never share an
 * in-memory variable. What they share is the output directory. The hook reads
 * this file, runs the audit and deletes it, so it never ships.
 */
const VISITED_FILE = 'site/dist/.claims-visited';

function markVisited(pagePath: string): void {
  const file = absolute(VISITED_FILE);
  mkdirSync(dirname(file), { recursive: true });
  appendFileSync(file, `${pagePath}\n`);
}

/**
 * Check every claim a page carries. Throws with the page, the claim, what the
 * tree says and how the page would have to spell it, because "a claim drifted"
 * sends somebody reading twelve pages.
 */
export function checkClaims(html: string, pagePath: string): void {
  const problems: string[] = [];
  for (const claim of CLAIMS) {
    if (claim.page !== pagePath) continue;
    markVisited(pagePath);
    const n = claim.fact();
    const spelled = word(n, langOf(pagePath));
    if (!claim.shape(spelled).test(html)) {
      problems.push(
        `${pagePath}: ${claim.what} is ${n} in the tree, and the page does not say "${spelled}" where it should.\n` +
          `      expected a sentence matching: ${claim.shape(spelled)}`
      );
    }
  }
  problems.push(...checkChapterDiagnostics(html, pagePath));
  problems.push(...checkChapterRefs(html, pagePath));
  problems.push(...checkDiagTranscripts(html, pagePath));
  problems.push(...checkNods(html, pagePath));
  problems.push(...checkNoWrongTwin(html, pagePath));
  problems.push(...checkFixpointLeg(html, pagePath));
  problems.push(...checkRepositoryIsOpen(html, pagePath));
  problems.push(...checkContributionsOpen(html, pagePath));
  problems.push(...checkSpecLinesThreshold(html, pagePath));
  problems.push(...checkReadmePromise(html, pagePath));
  problems.push(...checkBannerLabel(html, pagePath));
  problems.push(...checkBuildLines(html, pagePath));
  if (NAME_EVERY_VERB.includes(pagePath)) {
    markVisited(pagePath);
    for (const verb of verbs()) {
      if (!html.includes(`<code>${verb}</code>`)) {
        problems.push(`${pagePath}: the command has a verb \`${verb}\` and the page does not name it as <code>${verb}</code>.`);
      }
    }
  }
  if (problems.length > 0) {
    throw new Error(
      `${problems.length} claim(s) on the page disagree with the repository, or left the page.\n    ` +
        problems.join('\n    ') +
        `\n  A number in prose is a claim about the tree, and so is a promise about what a reader\n` +
        `  cannot do yet (site/src/lib/claims.ts). Change the sentence to what the tree says, or if\n` +
        `  the sentence was deliberately removed, remove its row from the table.\n`
    );
  }
}

/**
 * The repository is open, and no page may say otherwise.
 *
 * This is the check the site did not have on the day it needed one. For five
 * days the site was public and the repository was not, and more than twenty
 * sentences across nine pages in two editions said so: the download command
 * *"is not available yet"*, the issue tracker *"will open when the code becomes
 * public"*, `GitHub · private` in the nav of every page. The moment the
 * repository opened, every one of them became false at once, and nothing here
 * could tell: this file checks numbers and named things, and its own header
 * says what that leaves out, that it cannot verify a sentence it does not know
 * about.
 *
 * So the sentence is known about now. This is a forbidden-phrase check rather
 * than a live one on purpose: the build is offline and deterministic, and
 * asking GitHub at build time would make a page's correctness depend on a
 * network call. What it actually guards is the realistic failure, a page or a
 * paragraph restored from an older copy, which is how a promise like this comes
 * back.
 *
 * A phrase leaves this list only when the repository stops being open.
 */
const CLOSED_REPOSITORY: { phrase: RegExp; lang: 'en' | 'it' }[] = [
  { phrase: /repository is still private/i, lang: 'en' },
  { phrase: /repository, still\s+private/i, lang: 'en' },
  { phrase: /which is still private/i, lang: 'en' },
  { phrase: /when the code is (?:made )?public/i, lang: 'en' },
  { phrase: /when the code becomes public/i, lang: 'en' },
  { phrase: /will open with the code/i, lang: 'en' },
  { phrase: /GitHub · private/i, lang: 'en' },
  { phrase: /repository è ancora privato/i, lang: 'it' },
  { phrase: /repository, ancora\s+privato/i, lang: 'it' },
  { phrase: /che è ancora privato/i, lang: 'it' },
  { phrase: /quando il codice (?:verrà|sarà|diventerà)/i, lang: 'it' },
  { phrase: /si apre insieme al codice/i, lang: 'it' },
  { phrase: /GitHub · privato/i, lang: 'it' },
];

function checkRepositoryIsOpen(html: string, pagePath: string): string[] {
  const out: string[] = [];
  const flat = html.replace(/\s+/g, ' ');
  for (const { phrase } of CLOSED_REPOSITORY) {
    const m = flat.match(phrase);
    if (m) {
      out.push(
        `${pagePath}: says "${m[0]}". The repository is open, so this promise is a false claim. ` +
          `Write what a reader can do now, not what they will be able to do.`
      );
    }
  }
  return out;
}

/**
 * The second promise that expired the same way. Code contributions opened to
 * authorized contributors, through an issue first, on 2026-10-11 (cbead4c5,
 * `CONTRIBUTING.md`), and that commit's own decision issue said no page of the
 * site stated the policy. Six passages in two editions did, and `llms.txt`
 * a seventh: *"Code is not accepted here yet, so there is no patch to send"*,
 * *"code contributions are not open yet"*, *"takes no code contributions
 * yet"*. They were found the next day by reading, which is the failure this
 * list exists so that nobody has to repeat.
 *
 * The phrases are exactly the sentences removed, and narrow on purpose: the
 * build log's entry for the repository opening says that changes sent in were
 * not accepted, which was true at its date, and a log entry is a record.
 *
 * A phrase leaves this list only when code contributions close again.
 */
const CLOSED_CONTRIBUTIONS: { phrase: RegExp; lang: 'en' | 'it' }[] = [
  { phrase: /code is not accepted here yet/i, lang: 'en' },
  { phrase: /no patch to send/i, lang: 'en' },
  { phrase: /no patch is taken/i, lang: 'en' },
  { phrase: /takes no code\s+contributions yet/i, lang: 'en' },
  { phrase: /code contributions are not open yet/i, lang: 'en' },
  { phrase: /il codice non si accetta ancora/i, lang: 'it' },
  { phrase: /una\s+patch da mandare/i, lang: 'it' },
  { phrase: /non accetta\s+ancora contributi di codice/i, lang: 'it' },
  { phrase: /contributi di codice non sono ancora aperti/i, lang: 'it' },
];

function checkContributionsOpen(html: string, pagePath: string): string[] {
  const out: string[] = [];
  const flat = html.replace(/\s+/g, ' ');
  for (const { phrase } of CLOSED_CONTRIBUTIONS) {
    const m = flat.match(phrase);
    if (m) {
      out.push(
        `${pagePath}: says "${m[0]}". Code is welcome from authorized contributors, through an issue first ` +
          `(CONTRIBUTING.md), so this is a false claim. Say what a reader can do now.`
      );
    }
  }
  return out;
}

/**
 * Both promises asked of a text no page wrapper passes through, `llms.txt`
 * first: the file a model reads was the one place neither list looked.
 */
export function staleOpenness(text: string, path: string): string[] {
  return [...checkRepositoryIsOpen(text, path), ...checkContributionsOpen(text, path)];
}

/**
 * Presence is not absence. Every row above asserts the right sentence exists;
 * none said a wrong twin does not, so "five judges" in one paragraph and "four
 * judges" in the next would have passed. For the nouns whose count is one fact
 * on the whole page, every number word written before the noun must be that
 * fact's word. Only nouns that mean one thing on the page: `judges` is always
 * the panel, where `lines` is the Zen in one paragraph and Rust in another.
 */
const UNAMBIGUOUS: { page: RegExp; noun: RegExp; fact: () => number }[] = [
  { page: /^site\/src\/html\/(index|project|about\/thanks|why\/not)\.html$/, noun: /(judges|seats)/, fact: () => judges().seats },
  { page: /^README\.md$/, noun: /(judges|seats)/, fact: () => judges().seats },
  { page: /^site\/src\/html\/it\/(index|project|about\/thanks|why\/not)\.html$/, noun: /(giudici|seggi)/, fact: () => judges().seats },
  { page: /^site\/src\/html\/start\.html$/, noun: /verbs/, fact: () => verbs().length },
  { page: /^site\/src\/html\/it\/start\.html$/, noun: /verbi/, fact: () => verbs().length },
  { page: /^site\/src\/html\/docs\/index\.html$/, noun: /chapters/, fact: chapters },
  { page: /^site\/src\/html\/it\/docs\/index\.html$/, noun: /capitoli/, fact: chapters },
];

function checkNoWrongTwin(html: string, pagePath: string): string[] {
  const out: string[] = [];
  const lang = langOf(pagePath);
  const flat = html.replace(/\s+/g, ' ');
  for (const rule of UNAMBIGUOUS) {
    if (!rule.page.test(pagePath)) continue;
    const right = word(rule.fact(), lang);
    // A digit counts, and so does one adjective between the number and the noun:
    // "4 judges" and "four separate judges" both slipped past the first version.
    const re = new RegExp(`\\b([a-z0-9]+)\\s+(?:[a-z]+\\s+)?${rule.noun.source}\\b`, 'gi');
    for (const m of flat.matchAll(re)) {
      const w = m[1].toLowerCase();
      const asWord = /^\d+$/.test(w) ? (WORDS[lang][Number(w)] ?? w) : w;
      if ((WORDS[lang].includes(asWord)) && asWord !== right) {
        out.push(`${pagePath}: says "${m[0]}" where the tree says ${right}. A wrong count beside the right one is still a wrong count.`);
      }
    }
  }
  return out;
}

/**
 * The fixpoint proof's footer says which leg runs it. That sentence must be
 * present exactly when the workflow gates the `cmp` step to Linux, and absent
 * when it does not, because either drift is the page contradicting the step.
 */
function checkFixpointLeg(html: string, pagePath: string): string[] {
  const en = pagePath === 'site/src/html/project.html';
  const it = pagePath === 'site/src/html/it/project.html';
  if (!en && !it) return [];
  const flat = html.replace(/\s+/g, ' ');
  const says = en ? /run only on Linux/.test(flat) : /vengono eseguiti solo su Linux/.test(flat);
  const gated = ci().fixpointLinuxOnly;
  if (gated && !says) return [`${pagePath}: ${CI_FILE} gates the fixpoint step to Linux and the page no longer says so.`];
  if (!gated && says) return [`${pagePath}: the page says the fixpoint runs on the Linux leg alone and ${CI_FILE} no longer gates it.`];
  return [];
}

/**
 * The README's line count of the specification, which is a threshold and must
 * be the right one (`site/CLAUDE.md` § A number on the page is generated, or
 * it is a threshold). The site's specification page prints the exact count,
 * generated; the README cannot be generated, and the specification changes
 * length in nearly every commit that touches it (37 of 37 in the thirty days
 * to 2026-10-24), so the README says *fewer than* the next hundred, and this
 * asks that it is that hundred: true, and close enough to say something. It
 * said *fewer than 400* from 2026-09-12, and was false from the day the
 * specification passed 400 lines until 2026-10-24, with nothing to say so.
 */
function checkSpecLinesThreshold(text: string, pagePath: string): string[] {
  if (pagePath !== README) return [];
  const lines = countLines(readText(SPEC_FILE));
  const next = (Math.floor(lines / 100) + 1) * 100;
  const said = /the whole language in <b>fewer than (\d+) lines<\/b>/.exec(text);
  if (said === null) {
    return [`${README}: the figure "the whole language in <b>fewer than N lines</b>" left the README; ${SPEC_FILE} has ${lines} lines.`];
  }
  if (Number(said[1]) !== next) {
    return [`${README}: says the whole language is in fewer than ${said[1]} lines, and ${SPEC_FILE} has ${lines}: write "fewer than ${next} lines".`];
  }
  return [];
}

/**
 * The line under the README's banner is the home's promise, word for word and
 * with the same `<em>` (`docs/assets/README.md`, rule 6, since 2026-09-03:
 * when one moves the other follows). Nothing read the two together, and the
 * README went on saying *A whole language in one prompt* after the home's
 * promise had become *Decades of programming-language history, condensed into
 * fewer than 16K tokens*, found by reading on 2026-12-02. So the README's
 * `<h3 align="center">` is held to the home's `<p class="promise">`, its
 * spans (which only set where the line breaks) taken out and a
 * `{{ceilingK}}` the home may carry written as the build writes it; the
 * home's own row above holds the ceiling inside that line, and through it the
 * README's.
 */
const HOME = 'site/src/html/index.html';

function checkReadmePromise(text: string, pagePath: string): string[] {
  if (pagePath !== README) return [];
  const flat = (s: string) => s.replace(/\s+/g, ' ').trim();
  const home = /<p class="promise">([\s\S]*?)<\/p>/.exec(readText(HOME));
  if (home === null) {
    return [`${HOME}: no <p class="promise">, the line ${README} repeats under its banner (docs/assets/README.md, rule 6).`];
  }
  const promise = flat(home[1].replace(/<span\b[^>]*>|<\/span>/g, '').replaceAll('{{ceilingK}}', ceilingK()));
  const line = /<h3 align="center">([\s\S]*?)<\/h3>/.exec(text);
  if (line === null) {
    return [`${README}: no <h3 align="center"> under the banner, the line that repeats the home's promise: write\n      <h3 align="center">${promise}</h3>`];
  }
  if (flat(line[1]) !== promise) {
    return [`${README}: the line under the banner says\n      ${flat(line[1])}\n    and the home's promise is\n      ${promise}\n    docs/assets/README.md, rule 6: when one moves the other follows.`];
  }
  return [];
}

/**
 * The banner draws the home's kicker over the name since 2026-12-02 (the
 * author's instruction that day, meant as: *put the writing "A language for
 * the age of agents" in the logo*), which `docs/assets/README.md` rule 6 had
 * refused since 2026-09-03 for a reason that still holds: the site once
 * changed its line and the drawing kept the old one, and a drawing is read by
 * nothing. The lettering is outlines, which no check can read, so its words
 * travel beside it where one can: each banner's `<title>` and `aria-label`,
 * and the README's `alt` for it, are `Heroes: ` and the home's
 * `<p class="kicker">`. A kicker changed on the home turns this red until the
 * banners are drawn again with it (rule 7) and their words say so.
 */
const BANNERS = ['docs/assets/banner-dark.svg', 'docs/assets/banner-light.svg'];

function checkBannerLabel(text: string, pagePath: string): string[] {
  if (pagePath !== README) return [];
  const kicker = /<p class="kicker">([^<]*)<\/p>/.exec(readText(HOME));
  if (kicker === null) {
    return [`${HOME}: no <p class="kicker">, the words the README's banner draws over the name (docs/assets/README.md, rule 6).`];
  }
  const label = `Heroes: ${kicker[1].replace(/\s+/g, ' ').trim()}`;
  const redraw = `draw the banners again with the home's kicker (docs/assets/README.md, rule 7) and write "${label}"`;
  const out: string[] = [];
  for (const banner of BANNERS) {
    const svg = readText(banner);
    const aria = /<svg\b[^>]*\baria-label="([^"]*)"/.exec(svg)?.[1] ?? null;
    const title = /<title>([^<]*)<\/title>/.exec(svg)?.[1] ?? null;
    if (aria !== label) out.push(`${banner}: its aria-label is ${aria === null ? 'missing' : `"${aria}"`}, and the home's kicker makes it "${label}": ${redraw}.`);
    if (title !== label) out.push(`${banner}: its <title> is ${title === null ? 'missing' : `"${title}"`}, and the home's kicker makes it "${label}": ${redraw}.`);
  }
  const alt = /<img src="docs\/assets\/banner-light\.svg" alt="([^"]*)">/.exec(text)?.[1] ?? null;
  if (alt !== label) out.push(`${README}: the banner's alt is ${alt === null ? 'missing' : `"${alt}"`}, and the home's kicker makes it "${label}".`);
  return out;
}

/**
 * The three lines that build the compiler, and the release the README checks
 * the fixpoint on (defect 2352). `seed/heroes.c` is refreshed at a release and
 * at a red two-stage build (`seed/README.md` § When this file must be
 * regenerated), so between two the compiler clang makes from it is an earlier
 * day's: on 2026-11-08 it refused a package's `use`, the one with an entry in
 * angle brackets, and listed `add` and `fetch` as not built, while 18 programs
 * of `examples/` used a package and the site taught `heroes add`, because the
 * README and every page taught the clang line alone. They teach both lines since, the README in step with the site
 * (`site/CLAUDE.md` § The README follows the site), and a page that drops the
 * second, or spells either another way, is red here. The README's fixpoint
 * commands check out a release by hand where `project.html` writes
 * `v{{version}}`, so the release they name is held to the one `VERSION` says,
 * in the checkout and in the fetch a `--depth 1` clone needs first, since such
 * a clone holds no tags (a fresh one refused `git checkout v0.6.0` until
 * `git fetch --depth 1 origin tag v0.6.0`, 2026-11-08).
 *
 * **Three lines since defect 3265** (2026-12-12): a compiler compiles its own
 * library into every program it builds, so the compiler the second line made
 * carries the seed's and its `--version` named another source than the tree's
 * once `compiler/library_source.hero` had moved since the refresh, where the
 * README said it named the tree's (79357b3ae: the two lines gave `sources
 * 03ff68db66a095bf`, a third build `69b9a2c02bc8244a`, the tree's). The third
 * line has today's compiler build itself, and a page that drops it is red here.
 */
const STAGE_ONE = 'clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-seed';
const STAGE_TWO = './heroes-seed build compiler/main.hero -o heroes-next';
const STAGE_THREE = './heroes-next build compiler/main.hero -o heroes';
const BUILD_PAGES = [
  README,
  'site/src/html/start.html',
  'site/src/html/it/start.html',
  'site/src/html/index.html',
  'site/src/html/it/index.html',
];

function literally(text: string): string {
  return text.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
}

function checkBuildLines(text: string, pagePath: string): string[] {
  if (!BUILD_PAGES.includes(pagePath)) return [];
  markVisited(pagePath);
  const out: string[] = [];
  // The three lines in order, on consecutive lines, each ending where its last
  // name ends (`heroes-seed.exe` is the Windows spelling, taught beside it,
  // and `-o heroes` is not `-o heroes-next`), a `$ ` prompt before the second
  // and the third or a `#` comment after the first and the second allowed.
  const all = new RegExp(
    `${literally(STAGE_ONE)}(?![\\w.-])[^\\n]*\\n(?:\\$ )?${literally(STAGE_TWO)}(?![\\w.-])[^\\n]*\\n(?:\\$ )?${literally(STAGE_THREE)}(?![\\w.-])`
  );
  if (!all.test(text)) {
    out.push(
      `${pagePath}: does not teach the three lines that build the compiler, one after the other:\n` +
        `      ${STAGE_ONE}\n      ${STAGE_TWO}\n      ${STAGE_THREE}\n` +
        `    Between two refreshes the seed's compiler alone is an earlier day's (defect 2352), and the compiler it\n` +
        `    builds carries the seed's library, so its sources are not the tree's once that library has moved (defect 3265).`
    );
  }
  if (pagePath === README) {
    const release = version();
    if (!new RegExp(`git checkout v${literally(release)}(?![\\w.])`).test(text)) {
      out.push(`${README}: its fixpoint commands do not check out v${release}, the release VERSION says and project.html writes as v{{version}}.`);
    }
    if (!new RegExp(`git fetch --depth 1 origin tag v${literally(release)}(?![\\w.])`).test(text)) {
      out.push(`${README}: does not say \`git fetch --depth 1 origin tag v${release}\`, which a clone made with --depth 1 needs before it can check the release out.`);
    }
  }
  return out;
}

/**
 * The README through the same checks as a page, before the audit below asks
 * whether every page the table names was seen. Called by the build-done hook.
 */
export function checkReadme(): void {
  checkClaims(readText(README), README);
}

/**
 * Every page the table names must have passed through `checkClaims` by the time
 * the build ends. Otherwise a renamed or deleted page takes its claims with it
 * in silence, which the veteran's seat demonstrated by rendering the home under
 * another path and watching every row skip. Returns how many pages were seen.
 */
export function assertEveryClaimVisited(): number {
  const file = absolute(VISITED_FILE);
  const visited = new Set(existsSync(file) ? readFileSync(file, 'utf-8').split('\n').filter(Boolean) : []);
  if (existsSync(file)) unlinkSync(file);
  const named = new Set([...CLAIMS.map((c) => c.page), ...NAME_EVERY_VERB, ...BUILD_PAGES]);
  const missed = [...named].filter((p) => !visited.has(p)).sort();
  if (missed.length > 0) {
    throw new Error(
      `${missed.length} page(s) named in the claims table never reached checkClaims():\n    ` +
        missed.join('\n    ') +
        `\n  A page that was renamed or removed takes its claims with it in silence unless this fires.\n` +
        `  Point the row at the page's new path, or remove the row if the page is gone.`
    );
  }
  return visited.size;
}

/** What the table holds, for the build's own report and for a test. */
export function claimsSummary(pages: number): string {
  const j = judges();
  const c = ci();
  return `${j.seats} judges, ${j.vetoes} vetoes, ${topLevelWords().size} top-level words, ${verbs().length} verbs, ${zenLines()} Zen lines, ${chapters()} chapters, ${specCeiling()}-token ceiling, ${c.pushPlatforms} push platforms, fixpoint ${c.fixpointLinuxOnly ? 'Linux-only' : 'every leg'}; ${CLAIMS.length} claims and ${NAME_EVERY_VERB.length} verb lists checked over ${pages} pages`;
}
