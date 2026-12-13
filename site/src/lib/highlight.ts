/**
 * Colouring a Heroes program for the page, proving the colours changed
 * nothing, and (`lexed.ts`) holding them to what the compiler's lexer reads.
 *
 * This is a reading of the compiler's own lexer, close enough to be checkable:
 * `compiler/lex/scan.hero`'s `line_body` dispatches on the first byte of each token,
 * `compiler/lex/number.hero` says which characters are a number in each of the four
 * bases, and `compiler/lex/literals.hero` says a string and a character literal
 * stop at the end of their line. Everything here follows those three, and where
 * it cannot follow them it stays plain rather than guessing.
 *
 * It is deliberately NOT a parser. It paints the comment, the keyword, the
 * built-in type, the string and the number, as it always has, and since
 * 2026-10-24 four things more, the author's request of 2026-10-21, meant as:
 * *do for the site's highlighter what was done for the editor's plugin*: the
 * hole `???` (`h`), which the stylesheet had a class for and nothing painted;
 * the name a declaration gives (`d`), after `function`, `record`, `variant` or
 * `constant`; an escape inside a literal (`e`, a part of its token); and what
 * the lexer refuses (`x`): a word of another language, a number or a character
 * literal of a refused shape, an escape the lexer does not have, a tab or a
 * character a line cannot show outside a comment, `//`, a string in backticks,
 * a lone `}` in an `f` literal. A user's own type is left uncoloured on purpose
 * (`site/README.md` § Syntax colouring). A word after a dot stays plain too,
 * because `s.cstr()` calls a method and `cstr` there is not the type: that is a
 * fact about the character before the word rather than a premise about the
 * program, and it holds only of a word the lexer reads as a name, never of a
 * keyword or a word of another language. A type word before `(` stays plain
 * for the same kind of reason: no type is ever followed by `(` (spec § 3,
 * `Type`), so `u16(n)` calls a program's own function named `u16`, which
 * `rebel/examples/certs/challenges/tsig.hero` declares, and a space between
 * the word and its `(` changes nothing, the parser reading `u16 (n)` as the
 * same call. The keyword class also takes the contextual words, `owned` or
 * `link` or `as`, but only in the places the parser reads them as marks
 * (`markAt`), since everywhere else they are ordinary names.
 *
 * SINCE 2026-12-10, THREE THINGS MORE, the author's *2a 3a 4a* on lane
 * e-colour's proposals, painted alike by the editor's grammar and its theme,
 * which `themed.ts` holds to these at every build. A built-in (`f`), one of
 * `compiler/inventory.hero`'s names, where it is called by its bare name:
 * no file may declare one, a field's or a case's name aside (spec § 5), so
 * `print(` is the built-in and nothing else, while `x.len()` may call a
 * field of `x` that holds a function and `.ok` names a case, and both stay
 * plain; `fail`, which the lexer reserves as a keyword, is the built-in
 * wherever it stands. `true`, `false` and `nullptr` are painted as values
 * (`n`), the keywords the parser reads as a literal (`valueWords`). And the
 * marks of mutation, `@` and `@=` (`m`), the one punctuation painted.
 *
 * WHERE EACH COMES FROM, so the site holds no copy of the language: the words
 * from the compiler's tables (`tables.ts`); the shapes of a number and of a
 * character literal from the editor's grammar, the one place they are written
 * as patterns, which the `spec` suite already holds to the lexer; what a
 * string's escape may write from the compiler's own rule
 * (`raw_chars.written_by_code` over `shown_char.hero`'s `BIDI_CONTROL`), which
 * is stricter than the grammar's: the grammar paints `\u{e9}` as an escape and
 * the lexer refuses it, since a string holds `é` as itself (measured
 * 2026-10-24). And `lexed.ts` holds all of it to the lexer at every build.
 *
 * The guarantee that makes this safe to run over 118 files nobody re-reads is
 * `assertRoundTrip`: strip the spans, decode the three entities, and what comes
 * back must be the source byte for byte. A highlighter that eats a character is
 * a page that shows a program which does not exist, and the site's whole
 * mechanism is that a reader can check it.
 */

import { bidiControls, builtins, contextual, foreignWords, grammarRules, keywords, typeWords, valueWords } from './tables.ts';

/** What a token is coloured as. `ident` and `other` carry no class. */
export type TokenKind = 'c' | 'k' | 't' | 's' | 'n' | 'h' | 'd' | 'x' | 'f' | 'm' | 'ident' | 'other';

/**
 * A stretch inside a token painted on its own: an escape inside a literal
 * (`e`), or what the lexer refuses there (`x`), a control character in a
 * comment or a backslash the language has no escape for. Offsets into the
 * token's text.
 */
export interface Part {
  kind: 'e' | 'x';
  start: number;
  end: number;
}

export interface Token {
  kind: TokenKind;
  text: string;
  parts?: Part[];
}

export const CLASS_OF: Record<TokenKind, string | null> = {
  c: 'c',
  k: 'k',
  t: 't',
  s: 's',
  n: 'n',
  h: 'h',
  d: 'd',
  x: 'x',
  f: 'f',
  m: 'm',
  ident: null,
  other: null,
};

/** The words after which an identifier is the name a declaration gives. */
const DECLARING = new Set(['function', 'record', 'variant', 'constant']);

/** What follows a word that is called: spaces, then the call's `(`. */
const CALLED = / *\(/y;

/**
 * The letters a backslash takes in a string and in an `f` literal's text, and
 * in a character literal. Held to the lexer over every printable character by
 * `lexed.ts`, which is why they can be written here: a letter added to the
 * language turns the build red until it is added.
 */
const STRING_ESCAPES = '"\\nrt';

const ENTITIES: Record<string, string> = {
  '&amp;': '&',
  '&lt;': '<',
  '&gt;': '>',
  '&quot;': '"',
  '&#39;': "'",
};

/**
 * The three characters that must be escaped inside a `<pre><code>`, and only
 * those three: it is the set the 160 figures already written by hand use, and
 * matching them means the drift check compares like with like.
 */
export function escapeHtml(text: string): string {
  return text.replace(/[&<>]/g, (ch) => (ch === '&' ? '&amp;' : ch === '<' ? '&lt;' : '&gt;'));
}

/**
 * Decode the entities a code block may carry, in ONE pass.
 *
 * Sequentially replacing `&amp;` and then `&lt;` would turn the escaped text
 * `&amp;lt;` into `<`, which is a different program from the one on the page.
 * One regular expression with one lookup cannot make that mistake.
 */
export function decodeEntities(html: string): string {
  return html.replace(/&(?:amp|lt|gt|quot|#39);/g, (entity) => ENTITIES[entity]);
}

const isDigit = (ch: string) => ch >= '0' && ch <= '9';
const isAlpha = (ch: string) => (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
const isAlnum = (ch: string) => isAlpha(ch) || isDigit(ch);
const isIdentChar = (ch: string) => isAlnum(ch) || ch === '_';
const isHex = (ch: string) => isDigit(ch) || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F');

/**
 * Whether a line cannot show the character `code` as itself:
 * `compiler/shown_char.hero`'s `unshowable`, a control character but the tab
 * and the line feed, a bidirectional control, U+2028 or U+2029, its
 * bidirectional controls read from the same file.
 */
function unshowable(code: number): boolean {
  if (code < 32) return code !== 9 && code !== 10;
  if (code < 127) return false;
  if (code < 160) return true;
  if (code === 0x2028 || code === 0x2029) return true;
  return bidiControls().some(([first, last]) => code >= first && code <= last);
}

/**
 * Whether `\u{…}` writes `code` in a string: `compiler/lex/raw_chars.hero`'s
 * `written_by_code`, a character a line cannot show but the NUL, which no
 * escape writes, and the carriage return, which `\r` writes.
 */
function writtenByCode(code: number): boolean {
  return unshowable(code) && code !== 0 && code !== 13;
}

/**
 * Where the escape whose backslash stands at `at` ends: after `\u{`, its hex
 * digits and the `}` that closes them (panel 192's R5, the escape by code), or
 * after the one character every other escape takes. Until defect 376
 * (2026-10-06) a backslash consumed one character whatever followed it, so in
 * a string with holes `\u{1b}` was read as `\u` and a hole opening at its `{`,
 * and a correct program was coloured wrong. A `\u{` left open ends where its
 * digits do, which is as far as the compiler reads it before refusing it.
 */
function escapeEnd(source: string, at: number): number {
  if (source[at + 1] === 'u' && source[at + 2] === '{') {
    let end = at + 3;
    while (end < source.length && isHex(source[end])) end += 1;
    if (source[end] === '}') end += 1;
    return end;
  }
  return at + 2;
}

/**
 * The escape whose backslash stands at `at` in a literal's text, painted `e`
 * where the lexer reads it and `x` where it refuses it. A code escape is read
 * only in its one spelling, lowercase hexadecimal with no leading zero, and
 * only for a character `writtenByCode`; every other backslash takes one of
 * `STRING_ESCAPES` or is refused.
 */
function escapeAt(text: string, at: number): Part {
  const end = Math.min(escapeEnd(text, at), text.length);
  if (text[at + 1] === 'u' && text[at + 2] === '{') {
    const closed = text[end - 1] === '}';
    const digits = text.slice(at + 3, closed ? end - 1 : end);
    const value = parseInt(digits, 16);
    const read =
      closed && /^[1-9a-f][0-9a-f]*$/.test(digits) && value < 0x110000 && !(value >= 0xd800 && value <= 0xdfff) && writtenByCode(value);
    return { kind: read ? 'e' : 'x', start: at, end };
  }
  const letter = text[at + 1];
  return { kind: letter !== undefined && STRING_ESCAPES.includes(letter) ? 'e' : 'x', start: at, end };
}

/**
 * What a string's text, or one piece of an `f` literal's, holds besides its
 * characters: each backslash's escape (`escapeAt`), `{{` and `}}` an escape in
 * a piece and a lone `}` refused there (spec § 2), and a tab or a character a
 * line cannot show refused anywhere in it. `continuation` is a piece after a
 * hole, whose first character is the `}` that closed the hole and no text.
 */
function literalParts(text: string, interpolated: boolean, continuation: boolean): Part[] {
  const parts: Part[] = [];
  let at = continuation ? 1 : 0;
  while (at < text.length) {
    if (text[at] === '\\') {
      const part = escapeAt(text, at);
      parts.push(part);
      at = part.end;
      continue;
    }
    if (interpolated && (text.startsWith('{{', at) || text.startsWith('}}', at))) {
      parts.push({ kind: 'e', start: at, end: at + 2 });
      at += 2;
      continue;
    }
    if (interpolated && text[at] === '}') {
      parts.push({ kind: 'x', start: at, end: at + 1 });
      at += 1;
      continue;
    }
    const code = text.codePointAt(at)!;
    const width = code > 0xffff ? 2 : 1;
    if (code === 9 || unshowable(code)) parts.push({ kind: 'x', start: at, end: at + width });
    at += width;
  }
  return parts;
}

/** A comment holds a tab, and refuses every other character a line cannot show. */
function commentParts(text: string): Part[] {
  const parts: Part[] = [];
  let at = 0;
  while (at < text.length) {
    const code = text.codePointAt(at)!;
    const width = code > 0xffff ? 2 : 1;
    if (unshowable(code)) parts.push({ kind: 'x', start: at, end: at + width });
    at += width;
  }
  return parts;
}

/**
 * The first of the grammar's rules for a literal that matches at the start of
 * `subject`, and what it matched; `null` where none does.
 */
function firstRule(name: 'number' | 'char', subject: string): { text: string; refused: boolean } | null {
  for (const rule of grammarRules(name)) {
    rule.pattern.lastIndex = 0;
    const found = rule.pattern.exec(subject);
    if (found !== null && found.index === 0 && found[0].length > 0) return { text: found[0], refused: rule.refused };
  }
  return null;
}

/**
 * Where a plain string or character literal starting at `start` ends: after
 * its closing quote, or at the end of the line, which is as far as one can run
 * (`literals.hero`). A backslash consumes its escape (`escapeEnd`).
 */
function literalEnd(source: string, start: number): number {
  const quote = source[start];
  let end = start + 1;
  while (end < source.length && source[end] !== '\n' && source[end] !== quote) {
    end = source[end] === '\\' ? escapeEnd(source, end) : end + 1;
  }
  if (end < source.length && source[end] === quote) end += 1;
  return Math.min(end, source.length);
}

/**
 * Where the piece of a string with holes that starts at `start` ends: after
 * the `{` that opens a hole, after the `"` that closes the literal, or at the
 * end of the line. `{{` and `}}` are one brace of text each and stay inside
 * the piece. A `}` alone in the text is a compile error (`spec/heroes-spec.md`
 * § 2), so no program on the page holds one, and it stays inside the piece
 * too: only an opening brace ever ends a piece, which is why this function
 * needs no rule for the closing one.
 */
function pieceEnd(source: string, start: number): { end: number; opensHole: boolean } {
  let end = start;
  while (end < source.length && source[end] !== '\n') {
    const ch = source[end];
    if (ch === '\\') {
      end = escapeEnd(source, end);
      continue;
    }
    if (ch === '"') return { end: end + 1, opensHole: false };
    if (ch === '{') {
      if (source[end + 1] === '{') {
        end += 2;
        continue;
      }
      return { end: end + 1, opensHole: true };
    }
    end += 1;
  }
  return { end: Math.min(end, source.length), opensHole: false };
}

/**
 * Where the hole whose code starts at `start` closes: the index of the `}`
 * that brings the bracket depth back to zero, with nested literals and nested
 * strings with holes skipped whole. The compiler's lexer does the same by
 * recording the bracket depth when a hole opens (`lex_interp.hero`).
 */
function holeEnd(source: string, start: number): number {
  let depth = 0;
  let at = start;
  while (at < source.length && source[at] !== '\n') {
    const ch = source[at];
    if (ch === 'f' && source[at + 1] === '"' && !isIdentChar(source[at - 1] ?? ' ')) {
      at = interpolatedEnd(source, at);
      continue;
    }
    if (ch === '"' || ch === "'") {
      at = literalEnd(source, at);
      continue;
    }
    if (ch === '(' || ch === '[' || ch === '{') depth += 1;
    if (ch === ')' || ch === ']') depth -= 1;
    if (ch === '}') {
      if (depth === 0) return at;
      depth -= 1;
    }
    at += 1;
  }
  return at;
}

/** Where the string with holes that starts at `start` (its `f`) ends. */
function interpolatedEnd(source: string, start: number): number {
  // The head piece begins at the `f` and includes the quote after it.
  let at = start + 2;
  for (;;) {
    const piece = pieceEnd(source, at);
    if (!piece.opensHole) return piece.end;
    const close = holeEnd(source, piece.end);
    if (close >= source.length || source[close] !== '}') return close;
    at = close;
  }
}

/**
 * The tokens of one whole string with holes: its pieces as strings, the code
 * inside each hole tokenized as the code it is. Every character of `text`
 * lands in exactly one token, which is what the round trip checks.
 */
function interpolatedTokens(text: string): Token[] {
  const out: Token[] = [];
  let at = 0;
  // The head piece includes the `f` and the quote, so it starts at 0 and the
  // scan for its end starts after them.
  let scanFrom = 2;
  for (;;) {
    const piece = pieceEnd(text, scanFrom);
    const pieceText = text.slice(at, piece.end);
    out.push({ kind: 's', text: pieceText, parts: literalParts(pieceText, true, at > 0) });
    if (!piece.opensHole) return out;
    const close = holeEnd(text, piece.end);
    for (const token of tokenize(text.slice(piece.end, close))) out.push(token);
    if (close >= text.length) return out;
    // The `}` that closed the hole is the first character of the next piece.
    at = close;
    scanFrom = close + 1;
  }
}

/**
 * Split a program into coloured tokens.
 *
 * Every character of the source lands in exactly one token, which is what
 * `assertRoundTrip` then checks: whitespace and punctuation come back as
 * `other`, so nothing is dropped on the floor.
 */
export function tokenize(source: string): Token[] {
  const kw = keywords();
  const types = typeWords();
  const marks = contextual();
  const foreign = foreignWords();
  const named = builtins();
  const values = valueWords();
  const out: Token[] = [];
  let i = 0;

  /**
   * The previous token that decides whether a word is a member, and what it
   * skips is the whole rule.
   *
   * It skips whitespace, because `x .f()` is not written here but a newline and
   * an indent sit between every two lines. It skips COMMENTS, and that one was
   * a real defect rather than a nicety: this started out remembering the last
   * non-space CHARACTER, so a comment ending in a full stop, which is how most
   * comments in this repository end, made the next word look like a member and
   * left `function` uncoloured. Measured against the 160 figures already on the
   * site, it did that 70 times for `function`, 10 for `record` and 2 for
   * `extern`. The compiler's own lexer never had the bug, and says why in its
   * own words: a comment "bypasses `emit` and leaves `last_significant` alone"
   * (`compiler/lex/scan.hero::comment`).
   */
  let previous: Token | null = null;

  /**
   * And the one before that, which only `::` needs: punctuation is pushed one
   * character at a time, so the two colons are two tokens (panel 132).
   */
  let beforePrevious: Token | null = null;

  const push = (kind: TokenKind, text: string, parts?: Part[]) => {
    const token: Token = parts !== undefined && parts.length > 0 ? { kind, text, parts } : { kind, text };
    out.push(token);
    if (kind === 'c') return;
    if (kind === 'other' && text.trim().length === 0) return;
    beforePrevious = previous;
    previous = token;
  };

  /** A word is a member when the token before it is exactly the dot. */
  const afterDot = () => previous !== null && previous.kind === 'other' && previous.text === '.';
  /**
   * `(thread T)` and `(mailbox T)`, spec § 3 (feature 2647): the two words are
   * names everywhere else, so each is a type's word only right after the `(`
   * a type opens and before the type it carries, as the parser reads it and
   * as the editor's grammar paints it (`thread-type`).
   */
  const handleType = (word: string, start: number, end: number): boolean => {
    if (word !== 'thread' && word !== 'mailbox') return false;
    let back = start - 1;
    while (back >= 0 && source[back] === ' ') back -= 1;
    if (back < 0 || source[back] !== '(') return false;
    let ahead = end;
    if (ahead >= source.length || source[ahead] !== ' ') return false;
    while (ahead < source.length && source[ahead] === ' ') ahead += 1;
    return ahead < source.length && /[A-Za-z_\[{(]/.test(source[ahead]);
  };

  /**
   * ...and also when it follows `::`, the field-name operator (`Point::x`,
   * panel 132). Punctuation is pushed one character at a time here, so the
   * token before the word is the SECOND colon and the one before that is the
   * first. Without this a field called `str` or `record` would be coloured as
   * a type or a keyword — which is the mis-colouring a highlighter does
   * instead of erroring.
   */
  const afterColons = () =>
    previous !== null &&
    previous.kind === 'other' &&
    previous.text === ':' &&
    beforePrevious !== null &&
    beforePrevious.kind === 'other' &&
    beforePrevious.text === ':';

  /**
   * Where the parser reads a contextual word as a mark, and nowhere else
   * (spec § 1's `Use`, § 13's `Extern`, `Member` and `CParam`): `as` on a
   * `use` line after its path; `layer` on an `extern` line after its header's
   * string, and `link` or `pkgconfig` after that string or that `layer`;
   * `rest` and `zero` together, as the words `rest: zero` that end a call's
   * list (spec § 13, `compiler/parse/rest_words.hero`):
   * after a `(` or a `,` or opening a line, and before a `,`, a `)`, a comment
   * or the line's end; the other eleven on the indented lines of an extern
   * group, which runs from a column-0 `extern` line to the next line whose
   * first character is neither a space nor `#`, and never where the word is
   * followed by `:`, which makes it a parameter's or a field's name. The
   * editor's grammar paints the same places by the same rule
   * (`editors/vscode/syntaxes/heroes.tmLanguage.json`, `#use`, `#extern`,
   * `#extern-member` and `#rest-zero`).
   */
  let lineHead: string | null = null;
  let inExtern = false;
  const atLineStart = (at: number) => {
    const first = source[at] ?? '';
    const head = /^[a-z_]+/.exec(source.slice(at, at + 16));
    lineHead = first !== ' ' && head !== null ? head[0] : null;
    if (first !== ' ' && first !== '#' && first !== '\n' && first !== '') inExtern = lineHead === 'extern';
  };
  /** The line after `at`, its newline left out. */
  const restOfLine = (at: number) => {
    const stop = source.indexOf('\n', at);
    return source.slice(at, stop < 0 ? source.length : stop);
  };
  /** The character before `at` that is not a space, a newline at a line's start. */
  const charBefore = (at: number) => {
    let k = at - 1;
    while (k >= 0 && source[k] === ' ') k -= 1;
    return k < 0 ? '\n' : source[k];
  };
  const markAt = (word: string, start: number, end: number): boolean => {
    if (!marks.has(word)) return false;
    // `(thread T)` and `(mailbox T)`'s words, contextual since panel 254.
    if (word === 'thread' || word === 'mailbox') return handleType(word, start, end);
    if (word === 'as') return lineHead === 'use' && source[start - 1] === ' ' && previous !== null && previous.kind === 'ident';
    // `layer` right after an extern line's string, and `link` or `pkgconfig`
    // after that string or that `layer` (panel 260).
    if (word === 'layer') return lineHead === 'extern' && previous !== null && previous.kind === 's';
    if (word === 'link' || word === 'pkgconfig') {
      return lineHead === 'extern' && previous !== null && (previous.kind === 's' || (previous.kind === 'k' && previous.text === 'layer'));
    }
    if (word === 'rest') return '(,\n'.includes(charBefore(start)) && /^ *: *zero\b *(?:[,)#]|$)/.test(restOfLine(end));
    if (word === 'zero') {
      return (
        previous !== null &&
        previous.text === ':' &&
        beforePrevious !== null &&
        beforePrevious.kind === 'k' &&
        beforePrevious.text === 'rest' &&
        /^ *(?:[,)#]|$)/.test(restOfLine(end))
      );
    }
    // A parameter of the program's own function lent read-only, `c: T lent`
    // (panel 217's R1), or one whose caller's value every call ends,
    // `@s: Slot consumes` (panel 271's R1): the parser reads the word after
    // the parameter's type, before its `,` or `)`, on the line `function`
    // opens; a parameter named `lent` or `consumes` is followed by `:` and
    // stays a name.
    const ownWord = word === 'lent' || word === 'consumes';
    if (ownWord && lineHead === 'function') return /^ *[,)]/.test(restOfLine(end));
    // A function type's position lent read-only, `(function(App lent) -> i64)`
    // (panel 261's `TypeArg`), or ended, `(function(@App consumes) -> ())`
    // (panel 271's R1), wherever a type stands: after a type's last character
    // and one space, before the position's `,` or `)`. Two words side by side
    // are no expression, so a name `lent` or `consumes` in one stays a name.
    if (ownWord && /^ *[,)]/.test(restOfLine(end)) && /[A-Za-z0-9_\])?] $/.test(source.slice(Math.max(0, start - 2), start))) return true;
    return inExtern && lineHead === null && !/^ *:/.test(source.slice(end, end + 64));
  };

  /** Whether the word ending at `end` is called: spaces, then `(`. */
  const called = (end: number) => {
    CALLED.lastIndex = end;
    return CALLED.test(source);
  };

  while (i < source.length) {
    const ch = source[i];
    if (i === 0 || source[i - 1] === '\n') atLineStart(i);

    // A comment runs to the end of the line and never includes the newline,
    // because the newline is what ends it (`scan.hero::comment`).
    if (ch === '#') {
      let end = i;
      while (end < source.length && source[end] !== '\n') end += 1;
      const text = source.slice(i, end);
      push('c', text, commentParts(text));
      i = end;
      continue;
    }

    // A string with holes, `f"line {n}: {word}"`, read as the compiler's lexer
    // reads it (`compiler/lex/lex_interp.hero`): `f"` opens one token that runs to
    // the first `{` that is not `{{`, each hole is ordinary code up to the `}`
    // that closes it at its own bracket depth, and the piece after that `}`
    // runs to the next hole or the closing quote. Before this, the string
    // class ran from the opening quote to the FIRST quote it met, so a hole
    // holding a nested literal, `f"seen {seen["Sirius"]}"`, ended the string
    // in the middle of the hole and coloured the rest of the line as code, on
    // the one page whose prose says a hole may hold a nested literal. The `f`
    // is inside the string token because that is where the lexer puts it.
    if (ch === 'f' && source[i + 1] === '"' && !isIdentChar(source[i - 1] ?? ' ')) {
      const end = interpolatedEnd(source, i);
      for (const token of interpolatedTokens(source.slice(i, end))) push(token.kind, token.text, token.parts);
      i = end;
      continue;
    }

    // A string stops at the end of the line: a string is not multi-line in
    // this language, so an unterminated one has a known extent
    // (`literals.hero`). A backslash consumes what follows it, and its escape
    // is painted on its own, `e` where the lexer reads it and `x` where not.
    if (ch === '"') {
      const end = literalEnd(source, i);
      const text = source.slice(i, end);
      push('s', text, literalParts(text, false, false));
      i = end;
      continue;
    }

    // A character literal by the editor's grammar's rules, first match
    // winning: one character or one escape is a literal, anything else between
    // two quotes is refused, and a quote no rule reads is refused alone.
    // It takes the string class. A character literal IS an integer by the
    // specification's Types table, so the number class would be defensible,
    // and the stylesheet paints `.s` and `.n` the same gold either way. What
    // settles it is the 160 figures already on the site: they were written by
    // hand, read by the author and ratified, and they say `.s`.
    if (ch === "'") {
      const rule = firstRule('char', restOfLine(i));
      if (rule === null) {
        push('x', ch);
        i += 1;
        continue;
      }
      const escaped = !rule.refused && rule.text[1] === '\\' ? [{ kind: 'e' as const, start: 1, end: rule.text.length - 1 }] : undefined;
      push(rule.refused ? 'x' : 's', rule.text, escaped);
      i += rule.text.length;
      continue;
    }

    // A number by the editor's grammar's rules, first match winning: a refused
    // shape painted as refused (`07`, `1e5`, `0X1F`, `1__000`) and a legal one
    // as a number. Where no rule reads one, the digits are what the lexer
    // reads as a number before a name, `1u8` being `1` and `u8`.
    if (isDigit(ch)) {
      const rule = firstRule('number', restOfLine(i));
      let end = i;
      if (rule !== null) {
        end = i + rule.text.length;
      } else {
        while (end < source.length && isDigit(source[end])) end += 1;
      }
      push(rule !== null && rule.refused ? 'x' : 'n', source.slice(i, end));
      i = end;
      continue;
    }

    if (isAlpha(ch) || ch === '_') {
      let end = i;
      while (end < source.length && (isAlnum(source[end]) || source[end] === '_')) end += 1;
      const word = source.slice(i, end);
      const declared = previous !== null && previous.kind === 'k' && DECLARING.has(previous.text);
      // A keyword and a word of another language are what the lexer reads
      // them as wherever they stand, after a dot or `::` too: `x.match` is
      // `kw_match` to the lexer and `x.null` a refusal (measured 2026-12-09;
      // until then both were painted plain here, as a member, while the
      // editor's grammar painted them as the lexer reads them). The dot and
      // `::` make a member only of a word the lexer reads as a name. A keyword
      // that is a value is painted as one, and `fail` as the built-in it is.
      const kind: TokenKind = kw.has(word)
        ? values.has(word)
          ? 'n'
          : named.has(word)
            ? 'f'
            : 'k'
        : foreign.has(word)
          ? 'x'
          : afterDot() || afterColons()
            ? 'ident'
            : markAt(word, i, end)
              ? 'k'
              : declared
                ? 'd'
                : named.has(word) && called(end)
                  ? 'f'
                  : types.has(word) && !called(end)
                    ? 't'
                    : 'ident';
      push(kind, word);
      i = end;
      continue;
    }

    // A mark of mutation, `@` and `@=` (spec § 5 and § 9), one token each to
    // the lexer, the longer first (`compiler/lex/punctuation.hero`).
    if (ch === '@') {
      const mark = source[i + 1] === '=' ? '@=' : '@';
      push('m', mark);
      i += mark.length;
      continue;
    }

    // The hole, one token to the lexer as it is one thing to a reader.
    if (source.startsWith('???', i)) {
      push('h', '???');
      i += 3;
      continue;
    }

    // What the lexer refuses outside a literal and a comment, as the editor's
    // grammar paints it: `//`, which is not a comment here, a string in
    // backticks, a tab, and a character a line cannot show.
    if (ch === '/' && source[i + 1] === '/') {
      push('x', '//');
      i += 2;
      continue;
    }
    if (ch === '`') {
      const close = source.indexOf('`', i + 1);
      const stop = source.indexOf('\n', i);
      const end = close >= 0 && (stop < 0 || close < stop) ? close + 1 : stop < 0 ? source.length : stop;
      push('x', source.slice(i, end));
      i = end;
      continue;
    }
    const code = source.codePointAt(i)!;
    if (code === 9 || unshowable(code)) {
      const width = code > 0xffff ? 2 : 1;
      push('x', source.slice(i, i + width));
      i += width;
      continue;
    }

    // Whitespace and the rest of the punctuation, one character at a time.
    // Nothing is coloured here, so nothing needs to know the operator table.
    push('other', ch);
    i += 1;
  }

  return out;
}

/** The program as HTML: the spans the stylesheet colours, and nothing else. */
export function highlight(source: string): string {
  let out = '';
  for (const token of tokenize(source)) {
    const className = CLASS_OF[token.kind];
    let text = '';
    let at = 0;
    for (const part of token.parts ?? []) {
      text += escapeHtml(token.text.slice(at, part.start));
      text += `<span class="${part.kind}">${escapeHtml(token.text.slice(part.start, part.end))}</span>`;
      at = part.end;
    }
    text += escapeHtml(token.text.slice(at));
    out += className === null ? text : `<span class="${className}">${text}</span>`;
  }
  return out;
}

/**
 * A code block's body, one `span.l` per line, so the stylesheet can number the
 * lines with a counter (route 3b, the file at midnight: a slice shows the
 * numbers it has in its file). The numbers are drawn by `::before` and are no
 * text of the page, so a copy takes the code alone and `plain` reads the same
 * bytes it read before.
 *
 * A token may run over a line break (a comment's span ends at its line, a
 * string's need not), and a line's span cannot hold half of one. So every span
 * open at a break is closed before it and opened again after it: the colours
 * stay as they were, and each line is whole.
 */
export function numberLines(html: string): string {
  const open: string[] = [];
  let out = '<span class="l">';
  for (const [piece] of html.matchAll(/<span\b[^>]*>|<\/span>|\n|[^<\n]+|<[^>]*>/g)) {
    if (piece.startsWith('<span')) {
      open.push(piece);
      out += piece;
    } else if (piece === '</span>') {
      if (open.pop() === undefined) throw new Error('numberLines: a </span> closes nothing');
      out += piece;
    } else if (piece === '\n') {
      out += '</span>'.repeat(open.length) + '</span>\n<span class="l">' + open.join('');
    } else {
      out += piece;
    }
  }
  if (open.length > 0) throw new Error(`numberLines: ${open.length} span(s) never close`);
  return out + '</span>';
}

/** The text a code block holds, with the markup and the entities taken off. */
export function plain(html: string): string {
  return decodeEntities(html.replace(/<span class="[a-z]">/g, '').replace(/<\/span>/g, ''));
}

/**
 * Assert that colouring a program changed none of it.
 *
 * Two comparisons, because they fail differently: the strings differing points
 * at a dropped or duplicated character, and the byte lengths differing while
 * the strings match would mean the decode invented an entity.
 */
export function assertRoundTrip(source: string, label: string): void {
  const restored = plain(highlight(source));
  if (restored === source) {
    const before = Buffer.byteLength(source, 'utf8');
    const after = Buffer.byteLength(restored, 'utf8');
    if (before === after) return;
    throw new Error(
      `${label}: the highlighter round-trips to equal text of a different size, ${before} bytes in and ${after} out.`
    );
  }

  let at = 0;
  while (at < source.length && at < restored.length && source[at] === restored[at]) at += 1;
  const line = source.slice(0, at).split('\n').length;
  const context = (text: string) => JSON.stringify(text.slice(Math.max(0, at - 30), at + 30));
  throw new Error(
    `${label}: the highlighter did not round-trip. First difference at line ${line}, offset ${at}.\n` +
      `  source: ${context(source)}\n` +
      `  after:  ${context(restored)}\n` +
      `  a page that shows a program the file does not hold is the one thing this site must never do.`
  );
}

/**
 * The identifiers a program mentions, comments and strings excluded.
 *
 * The examples model derives its badges from this rather than from a grep,
 * because `read_file` inside a comment is prose about a program and not a
 * program that reads a file.
 */
export function words(source: string): Set<string> {
  const found = new Set<string>();
  for (const token of tokenize(source)) {
    // A word painted as a value, `true`, among the numbers that share its class.
    if (WORDED.has(token.kind) && /^[A-Za-z_]/.test(token.text)) found.add(token.text);
  }
  return found;
}

/** The kinds a word may be painted as, a refused one aside. */
const WORDED = new Set<TokenKind>(['ident', 'k', 't', 'd', 'f', 'n']);

/** The string literals a program holds, with their quotes taken off. */
export function stringLiterals(source: string): string[] {
  const out: string[] = [];
  for (const token of tokenize(source)) {
    if (token.kind !== 's') continue;
    const text = token.text;
    if (text.length >= 2 && text.startsWith('"') && text.endsWith('"')) out.push(text.slice(1, -1));
  }
  return out;
}
