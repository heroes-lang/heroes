/**
 * The editor's colouring held to the site's, character for character, at
 * every build.
 *
 * `lexed.ts` holds the site's highlighter to the compiler's lexer. The editor's
 * grammar (`editors/vscode/syntaxes/heroes.tmLanguage.json`) and its theme,
 * Heroes Night (`editors/vscode/themes/heroes-night-color-theme.json`), paint
 * the same programs a second time, and until 2026-12-10 the `spec` suite held
 * only the grammar's word lists and its literal rules: no check ran a region,
 * a `$self` or a capture, and none resolved a colour, so lane e-colour found
 * three errors only a reader could see (its report, 2026-12-09): a region
 * that took an extern group's function line before its marks were tried, 117
 * marks plain; a theme with no rule for an `f` literal's hole, 22,658 tokens of
 * code painted as the string around them; and a character literal's escape
 * with no scope of its own, 239 escapes. The author's *1a* of 2026-12-10, on
 * that lane's first proposal: hold the grammar and the theme to the site, token
 * for token, at the site's build, as `lexed.ts` holds the site to the lexer.
 *
 * So this runs the grammar as VS Code runs it, through `vscode-textmate` and
 * `vscode-oniguruma` (the site's devDependencies, the tokenizer library and
 * the regular-expression engine VS Code itself is built on), resolves each
 * token's colour and style under Heroes Night as VS Code resolves them, and
 * compares that with what the site paints the same character: its class from
 * `highlight.ts`, its colour and style from the stylesheet's `pre .<class>`
 * rule. A character whose final colour, weight or slant differs fails the
 * build, with the file, the line, the column and both answers. What is held:
 *
 * - **Every program the site colours**, the programs `lexed.ts` holds to the
 *   lexer (`colouredPrograms`).
 * - **The `spec` suite's literal forms the lexer reads**, the `legal` and the
 *   `plain` of `literal_forms`, and **the escapes it reads**, those of
 *   `lexed.ts`'s generated list the site paints as an escape (which `lexed.ts`
 *   holds to the lexer in the same build), each in the program `lexed.ts`
 *   lexes it in.
 * - **Every word of the four tables where a name stands**, `lexed.ts`'s
 *   `placedWords`: each written after a dot, after `::` and called, where a
 *   colourer is likeliest to guess.
 *
 * WHAT IT LEAVES TO THE `spec` SUITE: the forms and the escapes the lexer
 * refuses or reads as several tokens, where the grammar is held to the lexer
 * by that suite's own checks (`literals_painted`, `escapes_painted`) and is
 * looser than the site by its own choice, which those checks admit: a code
 * escape the lexer refuses as not needed, `\u{41}`, is an escape to the
 * grammar, which characters a string must write by code being the compiler's
 * to say (the grammar's own comment, panel 192's R5), and a refusal to the
 * site, which reads the compiler's rule. Measured 2026-12-10, when this was
 * written: of the 364 forms and escapes, 129 part, every one refused or split
 * by the lexer and none it reads: 111 such code escapes, 8 code escapes
 * misspelled, which the grammar marks at their `\u` and the site whole, and
 * 10 forms, a refused number, character literal or comment and a number the
 * lexer splits.
 *
 * WHAT IT COMPARES. A space has no colour and is not compared. A character
 * with a line under it is compared by the line's colour, its weight and its
 * slant: the stylesheet draws a refusal as a wavy line in the sun under the
 * text's own colour, and a TextMate theme can draw a line only in the text's
 * colour, so Heroes Night paints the refused text in the sun with the line
 * under it; the mark a reader sees is the sun's in both. Everything else is
 * compared by its colour, weight and slant. The stylesheet is read for what it
 * paints and nothing else: a declaration of a `pre .<class>` rule this reader
 * does not know refuses the build, never a guess, and so does a class the
 * highlighter paints and the stylesheet has no rule for.
 *
 * WHAT IT CANNOT SEE: a colour VS Code adds beyond the grammar and the theme,
 * a semantic token from a language server, which the extension has none of
 * today (M-served-editors is where one would come from), and a user's own
 * theme, which is theirs.
 */

import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { join } from 'node:path';
import vsctm from 'vscode-textmate';
import type { IGrammar, IRawTheme } from 'vscode-textmate';
import oniguruma from 'vscode-oniguruma';
import { readText, repoRoot } from './repo.ts';
import { CLASS_OF, tokenize } from './highlight.ts';
import { colouredPrograms, escapeProgram, escapes, formProgram, literalForms, placedProgram, placedWords, shown, type Escape } from './lexed.ts';

const GRAMMAR_FILE = 'editors/vscode/syntaxes/heroes.tmLanguage.json';
const THEME_FILE = 'editors/vscode/themes/heroes-night-color-theme.json';
const STYLESHEET = 'site/public/style.css';
const SCOPE = 'source.hero';

/** The places reported in full when the two part; the rest are counted. */
const SHOWN = 40;

/** What a character looks like: its colour, its weight and slant, and the colour of a line under it. */
export interface Paint {
  colour: string;
  italic: boolean;
  bold: boolean;
  underline: string | null;
}

/** What one rule of the stylesheet says, each property only where it says it. */
interface Declared {
  colour?: string;
  italic?: boolean;
  bold?: boolean;
  underline?: string | null;
}

/** The site's paints: the code's own colour, and each class's rule. */
export interface Sheet {
  plain: Paint;
  classes: Map<string, Declared>;
}

/** A paint said in words, for a message. */
export function said(paint: Paint): string {
  const style = [paint.italic ? 'italic' : '', paint.bold ? 'bold' : ''].filter((one) => one !== '').join(' ');
  const line = paint.underline === null ? '' : ` with a line in ${paint.underline}`;
  return `${paint.colour}${style === '' ? '' : ` ${style}`}${line}`;
}

/** Whether a reader sees the two alike (the header says why a line is compared by its own colour). */
export function alike(a: Paint, b: Paint): boolean {
  if (a.italic !== b.italic || a.bold !== b.bold) return false;
  if (a.underline !== null || b.underline !== null) return a.underline === b.underline;
  return a.colour === b.colour;
}

/* -- The stylesheet -------------------------------------------------------- */

interface Rule {
  selectors: string[];
  body: string;
}

/**
 * The rules at the stylesheet's top level, comments taken out: a rule inside
 * an `@media` or any other at-rule holds only under its condition, and every
 * code block is the night in both themes, so none of them is read.
 */
function topRules(css: string): Rule[] {
  const text = css.replace(/\/\*[\s\S]*?\*\//g, '');
  const rules: Rule[] = [];
  let depth = 0;
  let start = 0;
  let open = -1;
  for (let i = 0; i < text.length; i += 1) {
    if (text[i] === '{') {
      if (depth === 0) open = i;
      depth += 1;
    } else if (text[i] === '}') {
      depth -= 1;
      if (depth < 0) throw new Error(`${STYLESHEET}: a \`}\` that closes nothing, so this reader cannot tell its rules apart.`);
      if (depth === 0) {
        const head = text.slice(start, open).trim();
        if (!head.startsWith('@')) rules.push({ selectors: head.split(',').map((one) => one.trim()), body: text.slice(open + 1, i) });
        start = i + 1;
      }
    } else if (depth === 0 && text[i] === ';') {
      // An at-rule with no block, `@import` or `@charset`, ends here.
      start = i + 1;
    }
  }
  if (depth !== 0) throw new Error(`${STYLESHEET}: a \`{\` that nothing closes, so this reader cannot tell its rules apart.`);
  return rules;
}

/** The declarations of a rule's body, in order. */
function declarations(body: string): [string, string][] {
  const out: [string, string][] = [];
  for (const one of body.split(';')) {
    if (one.trim() === '') continue;
    const colon = one.indexOf(':');
    if (colon < 0) throw new Error(`${STYLESHEET}: a declaration with no \`:\`, \`${one.trim()}\`.`);
    out.push([one.slice(0, colon).trim(), one.slice(colon + 1).trim()]);
  }
  return out;
}

/** A value with every `var(--name)` in it resolved, through as many steps as it takes. */
function resolved(value: string, properties: Map<string, string>, seen: string[] = []): string {
  return value.replace(/var\(\s*(--[a-z0-9-]+)\s*\)/g, (_, name: string) => {
    if (seen.includes(name)) throw new Error(`${STYLESHEET}: \`${name}\` is defined through itself.`);
    const found = properties.get(name);
    if (found === undefined) throw new Error(`${STYLESHEET}: \`${name}\` is used by the code's colours and defined nowhere this reader looks.`);
    return resolved(found, properties, [...seen, name]);
  });
}

/** A colour as one spelling, `#rrggbb` in lowercase, or a refusal naming what it could not read. */
function colourOf(value: string, where: string): string {
  const hex = /^#([0-9a-fA-F]{6})$/.exec(value.trim());
  if (hex === null) throw new Error(`${where}: the colour \`${value}\` is not \`#rrggbb\`, which this check compares by.`);
  return `#${hex[1].toLowerCase()}`;
}

/**
 * The site's paints, read from the stylesheet: the code's own colour, `pre`'s
 * `color`, and each `pre .<class>` rule, its custom properties resolved from
 * `:root` and from `pre`'s own.
 */
export function stylesheet(css: string = readText(STYLESHEET)): Sheet {
  const rules = topRules(css);
  const properties = new Map<string, string>();
  for (const rule of rules.filter((one) => one.selectors.includes(':root'))) {
    for (const [name, value] of declarations(rule.body)) if (name.startsWith('--')) properties.set(name, value);
  }
  for (const rule of rules.filter((one) => one.selectors.includes('pre'))) {
    for (const [name, value] of declarations(rule.body)) if (name.startsWith('--')) properties.set(name, value);
  }

  let plain: string | null = null;
  for (const rule of rules.filter((one) => one.selectors.length === 1 && one.selectors[0] === 'pre')) {
    for (const [name, value] of declarations(rule.body)) if (name === 'color') plain = colourOf(resolved(value, properties), `${STYLESHEET}, \`pre\``);
  }
  if (plain === null) throw new Error(`${STYLESHEET}: no \`pre { color: ... }\`, the colour of the code a class does not paint.`);

  const classes = new Map<string, Declared>();
  for (const rule of rules) {
    const letters = rule.selectors.map((one) => /^pre \.([a-z])$/.exec(one)?.[1] ?? null);
    if (letters.some((one) => one === null)) continue;
    for (const letter of letters as string[]) {
      const where = `${STYLESHEET}, \`pre .${letter}\``;
      const declared: Declared = { ...classes.get(letter) };
      for (const [name, raw] of declarations(rule.body)) {
        const value = resolved(raw, properties);
        if (name === 'color') declared.colour = colourOf(value, where);
        else if (name === 'font-style') declared.italic = value === 'italic' || value === 'oblique';
        else if (name === 'font-weight') declared.bold = value === 'bold' || value === 'bolder' || Number(value) >= 600;
        else if (name === 'text-decoration' || name === 'text-decoration-line') {
          const words = value.split(/\s+/);
          if (!words.includes('underline')) {
            declared.underline = null;
          } else {
            const colour = words.find((one) => one.startsWith('#'));
            declared.underline = colour === undefined ? 'currentColor' : colourOf(colour, where);
          }
        } else if (name !== 'text-decoration-skip-ink' && name !== 'text-underline-offset' && name !== 'text-decoration-thickness') {
          throw new Error(`${where} says \`${name}\`, which this check cannot judge; teach \`site/src/lib/themed.ts\` what it paints.`);
        }
      }
      classes.set(letter, declared);
    }
  }
  return { plain: { colour: plain, italic: false, bold: false, underline: null }, classes };
}

/** A paint with one rule's declarations laid over it, as the cascade lays a child's over its parent's. */
function over(parent: Paint, declared: Declared): Paint {
  const colour = declared.colour ?? parent.colour;
  const underline = declared.underline === undefined ? parent.underline : declared.underline === 'currentColor' ? colour : declared.underline;
  return { colour, italic: declared.italic ?? parent.italic, bold: declared.bold ?? parent.bold, underline };
}

/** What the site paints each UTF-16 unit of `source`, its class and its paint. */
export function sitePaints(source: string, sheet: Sheet): { paint: Paint; painted: string }[] {
  const out: { paint: Paint; painted: string }[] = [];
  const ruleOf = (letter: string) => {
    const found = sheet.classes.get(letter);
    if (found === undefined) throw new Error(`the highlighter paints the class \`${letter}\` and ${STYLESHEET} has no \`pre .${letter}\` rule.`);
    return found;
  };
  for (const token of tokenize(source)) {
    const letter = CLASS_OF[token.kind];
    const base = letter === null ? sheet.plain : over(sheet.plain, ruleOf(letter));
    const at = out.length;
    for (let k = 0; k < token.text.length; k += 1) out.push({ paint: base, painted: letter === null ? 'no class' : `class ${letter}` });
    for (const part of token.parts ?? []) {
      const paint = over(base, ruleOf(part.kind));
      for (let k = part.start; k < part.end; k += 1) out[at + k] = { paint, painted: `class ${part.kind} inside ${letter ?? 'no class'}` };
    }
  }
  return out;
}

/* -- The editor ------------------------------------------------------------ */

export interface Editor {
  grammar: IGrammar;
  colours: string[];
}

/**
 * Heroes Night as VS Code hands it to the tokenizer: a first rule with no
 * scope carrying the editor's foreground and background, which is the colour
 * of a token no rule paints, then the theme's own rules (VS Code's
 * `ColorThemeData.tokenColors` does the same).
 */
export function rawTheme(text: string = readText(THEME_FILE)): IRawTheme {
  const theme = JSON.parse(text) as { name?: string; colors?: Record<string, string>; tokenColors?: IRawTheme['settings'] };
  const foreground = theme.colors?.['editor.foreground'];
  const background = theme.colors?.['editor.background'];
  if (typeof foreground !== 'string' || typeof background !== 'string' || !Array.isArray(theme.tokenColors)) {
    throw new Error(`${THEME_FILE}: no \`editor.foreground\`, \`editor.background\` and \`tokenColors\` to paint by.`);
  }
  return { name: theme.name, settings: [{ settings: { foreground, background } }, ...theme.tokenColors] };
}

let onigurumaLoaded: Promise<void> | null = null;

/** The engine, loaded once a process: `vscode-oniguruma` refuses a second load. */
function engine(): Promise<void> {
  if (onigurumaLoaded === null) {
    const resolve = createRequire(join(repoRoot(), 'site', 'package.json')).resolve;
    const wasm = readFileSync(join(resolve('vscode-oniguruma'), '..', 'onig.wasm'));
    onigurumaLoaded = oniguruma.loadWASM(wasm.buffer.slice(wasm.byteOffset, wasm.byteOffset + wasm.byteLength));
  }
  return onigurumaLoaded;
}

/** The grammar loaded under the theme, as VS Code loads it for a `.hero` file. */
export async function editor(grammarText: string = readText(GRAMMAR_FILE), themeText: string = readText(THEME_FILE)): Promise<Editor> {
  await engine();
  const registry = new vsctm.Registry({
    onigLib: Promise.resolve({
      createOnigScanner: (sources: string[]) => new oniguruma.OnigScanner(sources),
      createOnigString: (text: string) => new oniguruma.OnigString(text),
    }),
    loadGrammar: async (scope: string) => (scope === SCOPE ? vsctm.parseRawGrammar(grammarText, GRAMMAR_FILE) : null),
    theme: rawTheme(themeText),
  });
  const grammar = await registry.loadGrammar(SCOPE);
  if (grammar === null) throw new Error(`${GRAMMAR_FILE}: vscode-textmate loaded no grammar for \`${SCOPE}\`.`);
  return { grammar, colours: registry.getColorMap() };
}

/** A token's paint from its encoded attributes: the font style in bits 11 to 14, the foreground in 15 to 23. */
function decoded(metadata: number, colours: string[]): Paint {
  const style = (metadata & 0x7800) >>> 11;
  const colour = colourOf(colours[(metadata & 0xff8000) >>> 15] ?? '', `${THEME_FILE}, a colour the tokenizer resolved`);
  return { colour, italic: (style & 1) !== 0, bold: (style & 2) !== 0, underline: (style & 4) !== 0 ? colour : null };
}

/* -- The check ------------------------------------------------------------- */

/** One stretch of a line where the two part. */
export interface Parting {
  line: number;
  col: number;
  text: string;
  site: string;
  editor: string;
  scopes: string;
}

/** Where the editor and the site part on one program; empty where they agree, and how many characters were compared. */
export function partings(source: string, sheet: Sheet, tool: Editor): { found: Parting[]; compared: number } {
  const site = sitePaints(source, sheet);
  const found: Parting[] = [];
  let compared = 0;
  let state = vsctm.INITIAL;
  let offset = 0;
  const lines = source.split('\n');
  for (const [index, line] of lines.entries()) {
    const before = state;
    const result = tool.grammar.tokenizeLine2(line, state);
    if (result.stoppedEarly) throw new Error(`line ${index + 1}: vscode-textmate stopped early, so this line was never painted whole.`);
    state = result.ruleStack;
    let open: Parting | null = null;
    for (let k = 0; k < result.tokens.length; k += 2) {
      const start = result.tokens[k];
      const end = k + 2 < result.tokens.length ? result.tokens[k + 2] : line.length;
      const paint = decoded(result.tokens[k + 1], tool.colours);
      for (let at = start; at < end; at += 1) {
        if (line[at] === ' ') {
          open = null;
          continue;
        }
        compared += 1;
        const ours = site[offset + at];
        if (alike(ours.paint, paint)) {
          open = null;
          continue;
        }
        const siteSaid = `${said(ours.paint)} (${ours.painted})`;
        const editorSaid = said(paint);
        if (open !== null && open.site === siteSaid && open.editor === editorSaid && open.col + open.text.length === at + 1) {
          open.text += line[at];
          continue;
        }
        const scopes = tool.grammar.tokenizeLine(line, before).tokens.find((one) => one.startIndex <= at && at < one.endIndex)?.scopes.join(' ') ?? '';
        open = { line: index + 1, col: at + 1, text: line[at], site: siteSaid, editor: editorSaid, scopes };
        found.push(open);
      }
    }
    offset += line.length + 1;
  }
  return { found, compared };
}

/** Whether the site paints `escape` as one escape, which `lexed.ts` holds to the lexer's reading it. */
function readEscape(escape: Escape): boolean {
  const { program, at } = escapeProgram(escape);
  let start = 0;
  for (const token of tokenize(program)) {
    if (at < start + token.text.length) {
      return (token.parts ?? []).some((part) => part.kind === 'e' && start + part.start === at && start + part.end === at + escape.written.length);
    }
    start += token.text.length;
  }
  return false;
}

/** Every program the site colours, every form and escape the lexer reads and every placed word, painted by both; throws with every place they part. */
export async function assertEditorPaintsAsSite(): Promise<string> {
  const sheet = stylesheet();
  const tool = await editor();
  const problems: string[] = [];
  let partedAt = 0;
  let compared = 0;
  const judge = (label: string, source: string) => {
    const one = partings(source, sheet, tool);
    compared += one.compared;
    for (const parting of one.found) {
      partedAt += 1;
      if (problems.length < SHOWN) {
        problems.push(
          `${label}:${parting.line}:${parting.col}: \`${parting.text}\`, the site paints ${parting.site} and the editor ${parting.editor}` +
            (parting.scopes === '' ? '' : `\n        (the grammar's scopes: ${parting.scopes})`)
        );
      }
    }
  };

  const programs = colouredPrograms();
  for (const path of programs) judge(path, readText(path));
  const forms = literalForms().filter((form) => form.lexed === 'legal' || form.lexed === 'plain');
  for (const form of forms) judge(`the ${form.rule} form \`${shown(form.written)}\``, formProgram(form).program);
  const read = escapes().filter(readEscape);
  for (const escape of read) judge(`the escape \`${escape.written}\``, escapeProgram(escape).program);
  const placed = placedWords();
  for (const one of placed) judge(`\`${one.place === '(' ? `${one.word}(` : `${one.place}${one.word}`}\` placed`, placedProgram(one).program);

  if (partedAt > 0) {
    throw new Error(
      `${partedAt} place(s) where VS Code's grammar under Heroes Night and the site's colouring part:\n    ` +
        problems.join('\n    ') +
        (partedAt > problems.length ? `\n    ... and ${partedAt - problems.length} more` : '') +
        `\n  The site's colouring is held to the lexer (src/lib/lexed.ts), so the editor is the one to teach:\n` +
        `  ${GRAMMAR_FILE} for a scope, ${THEME_FILE} for a colour,\n` +
        `  and ${STYLESHEET} with it where a colour of the site's moved.\n`
    );
  }
  return (
    `themed: ${programs.length} programs, ${forms.length} literal forms and ${read.length} escapes the lexer reads, and ${placed.length} words where a name stands, ` +
    `${compared} characters painted alike by VS Code's grammar under Heroes Night and by the site`
  );
}
