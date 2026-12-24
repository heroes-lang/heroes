#!/usr/bin/env python3
"""The per-file line ceiling, asked at the moment of writing.

Why this exists. CLAUDE.md §11's ceiling (~300 lines of code per module) is
judged by the `layout` suite, and until 2026-09-29 the first thing that told a
session a file had crossed it was that suite, minutes after the write. The
author's rule of that day (CL-079, `.claude/rules/verification.md` § A suite is
the last judge): what a hook can see on the touched file never waits for a
suite. So this asks the question at every write of a `compiler/` module.

**This is a NOTICE by a mirror, and the suite stays the judge.** `code_lines`
below counts the way `tests/harness/suite_layout.hero`'s `code_lines` counts,
non-blank lines outside `test` blocks, and the per-file numbers come from that
file's `DECIDED` table, read from disk so they cannot drift from it. Calling the
suite itself here was measured at 24 s a write with the cache warm on
2026-09-29, which is a suite and not a hook. If the two counts ever disagree,
the suite's is the one that binds, and this message says so in its last line.

**The growths and the appends are asked of the suite itself, since 2026-10-07**
(defect 215): a text grown by `+` in a loop of `compiler/cli/compiling.hero`
was first seen by the whole `layout` at a gate, since this hook did not ask it
and `layout` narrowed to a file could not. What `growth.hero` reads is a walk
of a module's loops and declarations, too much to mirror without a second copy
that can disagree; so `might_grow` is only a NECESSARY condition, a line where
a place is stored back into itself `+` something or `.push(`, the place a
`str` the module declares or lends, or a field (with a `\n` added, for a
`+`), and where it holds, `layout` narrowed to the module is run, bounded as
`marks.py` bounds a harness run; an append is matched by the suite's own
`SLOW_APPENDS`, read from it. Measured that day: 29 of the 470 modules hold
such a line, where 336 hold a place stored back into itself at all (`at @ at +
1` is everywhere), so a write elsewhere costs a scan and no run.
"""

import os
import re

import marks
import trees

CEILING = 300
LAYOUT = os.path.join("tests", "harness", "suite_layout.hero")
# A row of the DECIDED table, under whichever directory the tree keeps its
# compiler in (`trees.compiler_dir`), since the table names its modules by it.
DECIDED_ROW = re.compile(r'^\s*"((?:' + "|".join(trees.COMPILER_DIRS) + r')/\S+\.hero) (\d+)"\s*$')


def code_lines(text):
    """Mirror of suite_layout.hero's `code_lines`: lines a reader holds."""
    count = 0
    inside = False
    for row in text.split("\n"):
        if row.startswith('test "'):
            inside = True
            continue
        if inside and row and row[0] not in " \t" and not row.startswith("#"):
            inside = False
        if not inside and row.strip():
            count += 1
    return count


def decided(root):
    """The `DECIDED` table of the layout suite: path -> the ceiling it may not pass."""
    table = {}
    try:
        with open(os.path.join(root, LAYOUT), encoding="utf-8") as handle:
            lines = handle.read().split("\n")
    except OSError:
        return table
    inside = False
    for row in lines:
        if row.startswith("constant DECIDED"):
            inside = True
            continue
        if inside:
            if row.strip() == "]":
                break
            match = DECIDED_ROW.match(row)
            if match:
                table[match.group(1)] = int(match.group(2))
    return table


GROWS = re.compile(r"([A-Za-z_][A-Za-z0-9_.]*) @ \1( \+ |\.push\()")


def slow_appends(root):
    """The `SLOW_APPENDS` rows of the layout suite in `root`, read from it."""
    try:
        with open(os.path.join(root, LAYOUT), encoding="utf-8") as handle:
            lines = handle.read().split("\n")
    except OSError:
        return []
    out, inside = [], False
    for row in lines:
        if row.startswith("constant SLOW_APPENDS"):
            inside = True
            continue
        if inside:
            if row.strip() == "]":
                break
            found = re.match(r'^\s*"(.+)"\s*$', row)
            if found:
                out.append(found.group(1))
    return out


def might_grow(text, appends=()):
    """Whether a module may hold a growth `layout/concat` or an append
    `layout/appends` refuses: a superset of `tests/harness/growth.hero`'s
    sites and of `suite_layout.hero`'s slow appends, `appends` being its
    `SLOW_APPENDS` and any list of reports grown through a field, each of
    which stores a place back into itself on one line, and of
    `layout/streams` (defect 483, `tests/harness/stream_writes.hero`): a
    store or a lend whose place runs through a `tokens` field, `STREAM_WRITE`.

    The names the module declares or lends as a `str` are read once, where a
    search of the whole text for each stored line made it quadratic: about
    0.6 billion instructions of the write hook's own on a module of 300 such
    lines, measured 2026-10-08, which defect 493 asks of more writes."""
    texts = None
    for line in text.split("\n"):
        if any(needle in line for needle in appends):
            return True
        if STREAM_WRITE.search(line):
            return True
        for found in GROWS.finditer(line):
            name, how = found.group(1), found.group(2)
            if how == ".push(":
                if "." in name and name.endswith("diagnostics"):
                    return True
            elif "." in name:
                if "\\n" in line[found.start():]:
                    return True
            elif how == " + ":
                if texts is None:
                    texts = set(DECLARED_STR.findall(text))
                if name in texts:
                    return True
    return False


# A line that may write a stream's `tokens` (`layout/streams`, defect 483): a
# `.tokens` in the place of a store, before its ` @ `, or a lend, `@` and a
# place that runs through `.tokens`. It cannot tell a lexer's own state, which
# the suite exempts by the declaration in hand, from a parsed stream's, so a
# lend of `@l.tokens` wakes it too; a line that only READS the field, with an
# `@` elsewhere on it, does not.
STREAM_WRITE = re.compile(r"\.tokens\b[^@]*\s@\s|@[^\s,()][^,()]*\.tokens\b")


# A name declared or lent as a `str`, `name: str` or `@name: str`, after the
# start of the text, a space, a bracket or a comma.
DECLARED_STR = re.compile(r"(?:^|[\s(,])@?([A-Za-z_][A-Za-z0-9_]*): str\b")


def layout_rows(compiler, root, rel, limit):
    """The `layout` suite narrowed to `rel`, run in `root`: the rows of each
    of its failures, [] when it passes, None when it could not answer within
    `limit` seconds."""
    done = marks.bounded([compiler, "run", "tests/harness/main.hero", "--", "./heroes", "layout", rel], root, limit)
    if done is None or done.returncode not in (0, 1):
        return None
    rows, inside = [], False
    for row in done.stdout.decode("utf-8", errors="replace").split("\n"):
        if row.startswith("FAIL layout"):
            inside = True
            rows.append(row)
        elif inside and row.startswith("  ") and not row.startswith("  layout"):
            rows.append(row)
        else:
            inside = False
    return rows


def verdict(root, rel, text=None, counted=None):
    """A refusal for a `compiler/` module over its ceiling, or None: `text`
    counted where it is given, the file on disk where it is not, and
    `counted`, where given, naming what was counted (defect 493: the write
    hook counts a module's canonical form, which `heroes fmt --in-place` will
    write, since that command runs no hook). A module of a tree a package
    fetch placed is none of the compiler's to count, as `layout`'s
    `modules_of` reads it (feature 2425; `trees.placed`, defect 3366)."""
    if not rel.startswith(trees.compiler_dir(root) + "/") or not rel.endswith(".hero"):
        return None
    if trees.placed(root, rel):
        return None
    if text is None:
        try:
            with open(os.path.join(root, rel), encoding="utf-8", errors="replace") as handle:
                text = handle.read()
        except OSError:
            return None
    lines = code_lines(text)
    limit = decided(root).get(rel, CEILING)
    if lines <= limit:
        return None
    if limit == CEILING:
        what = "past CLAUDE.md §11's " + str(CEILING) + "; a module crossing the ceiling splits at a seam (`.claude/rules/module-shape.md`)"
    else:
        what = "past the " + str(limit) + " the `layout` suite's DECIDED table holds it to; a file already over the ceiling may not grow"
    return (
        rel + ": " + str(lines) + " lines of code" + (" in " + counted if counted else "") + ", " + what + ".\n"
        "Counted here the way `tests/harness/suite_layout.hero`'s `code_lines` counts; "
        "that suite is the judge: `heroes run tests/harness/main.hero -- <compiler> layout " + rel + "` "
        "(`.claude/rules/verification.md` § A suite is the last judge, CL-079)."
    )


# **What stands at the top of `compiler/`, and what `lex/` may reach, since
# 2026-12-02** (M-compiler-layout step 3, `.claude/rules/module-shape.md`
# § The top of the compiler's tree). The judge is `tests/harness/layout_top.hero`,
# which `layout` asks of the whole tree; this mirror asks the written file at
# the moment of writing, reading `TOP` and `PARSER` from that module on disk so
# the two cannot drift, and says nothing where it cannot read them. The commit
# guard asks the same of what a commit carries, its tables and its tree read
# from what git will hold (`carried_top.py`, defect 3425).
#
# **And a row of `TOP` a module left behind is told, since 2026-12-24**
# (`rows_left`). `layout` run whole was the first to say it, since a narrowed
# run asks no row it did not walk, and the move itself, `git mv`, is a command
# no write hook runs on. What the author writes next is watched: the `use`
# lines of the modules that named it, and the judge's own file. On a module's
# write the names of the tree are in hand, so the question is a look in a
# table; on the judge's file's they are walked, with no file opened.
TOP_MODULE = os.path.join("tests", "harness", "layout_top.hero")
TOP_ROW = re.compile(r'^\s*"([A-Za-z0-9_]+) ([a-z]+)"\s*$')
PARSER_LINE = re.compile(r'^\s*\[(.*)\]\s*$')
USE_LINE = re.compile(r"^use ([A-Za-z0-9_/]+)", re.MULTILINE)


def top_tables(root):
    """`TOP`'s module names and `PARSER`'s entries, read from the judge's
    file in `root`: (set, list), or (None, None) where it cannot be read."""
    try:
        with open(os.path.join(root, TOP_MODULE), encoding="utf-8") as handle:
            text = handle.read()
    except (OSError, UnicodeDecodeError):
        return None, None
    return tables_in(text)


def tables_in(text):
    """`TOP`'s module names and `PARSER`'s entries in `text`, the judge's
    file: (set, list), or (None, None) where either is not there to read."""
    top, parser, inside = set(), None, None
    for row in text.split("\n"):
        if row.startswith("constant TOP"):
            inside = "top"
            continue
        if row.startswith("constant PARSER"):
            inside = "parser"
            continue
        if inside == "top":
            if row.strip() == "]":
                inside = None
                continue
            match = TOP_ROW.match(row)
            if match:
                top.add(match.group(1))
        elif inside == "parser":
            match = PARSER_LINE.match(row)
            if match:
                parser = [part.strip().strip('"') for part in match.group(1).split(",") if part.strip()]
            inside = None
    if not top or parser is None:
        return None, None
    return top, parser


def uses_in(text):
    """The modules a module's text names in its `use` lines."""
    return USE_LINE.findall(text)


def is_parser(name, parser):
    return any(name.startswith(entry) if entry.endswith("/") else name == entry for entry in parser)


def chain_to_parser(start, uses, parser):
    """The shortest chain of `use` lines from `start` to a module of
    `parser`, as `layout_top.chain_to_parser` walks it, or []."""
    before, queue, at = {start: ""}, [start], 0
    while at < len(queue):
        here = queue[at]
        at += 1
        if here != start and is_parser(here, parser):
            chain = [here]
            while before[chain[-1]]:
                chain.append(before[chain[-1]])
            return list(reversed(chain))
        for target in uses.get(here, []):
            if target not in before and target in uses:
                before[target] = here
                queue.append(target)
    return []


def chain_between(start, goal, uses):
    """The shortest chain of `use` lines from `start` to `goal`, as
    `layout_top.chain_between` walks it, or []."""
    before, queue, at = {start: ""}, [start], 0
    while at < len(queue):
        here = queue[at]
        at += 1
        if here == goal:
            chain = [here]
            while before[chain[-1]]:
                chain.append(before[chain[-1]])
            return list(reversed(chain))
        for target in uses.get(here, []):
            if target not in before and target in uses:
                before[target] = here
                queue.append(target)
    return []


def lexical_reach(uses):
    """Every module the lexical layer holds or reaches through its `use`
    lines, one walk from all of `lex/` at once, as
    `layout_top.lexical_reach` walks it."""
    queue = [name for name in uses if name.startswith("lex/")]
    seen, at = set(queue), 0
    while at < len(queue):
        for target in uses[queue[at]]:
            if target not in seen and target in uses:
                seen.add(target)
                queue.append(target)
        at += 1
    return seen


def through_lexical(name, uses, parser):
    """The chain from a module of `lex/` through `name` to a module of
    `parser`, as `layout_top.reaching_through` finds it, or []: `name` itself
    where it is of `lex/`, else the shortest chain a module of `lex/` reaches
    it by."""
    head = [name] if name.startswith("lex/") else []
    if not head:
        for start in sorted(uses):
            if start.startswith("lex/"):
                chain = chain_between(start, name, uses)
                if chain and (not head or len(chain) < len(head)):
                    head = chain
    if not head:
        return []
    tail = [name] if is_parser(name, parser) else chain_to_parser(name, uses, parser)
    if not tail:
        return []
    return head + tail[1:]


def modules_in(root):
    """Each module of `compiler/` in `root`, as a `use` line spells it, with
    the path of its file."""
    base = os.path.join(root, "compiler")
    for folder, _, files in os.walk(base):
        for one in files:
            if one.endswith(".hero"):
                path = os.path.join(folder, one)
                yield os.path.relpath(path, base)[: -len(".hero")].replace(os.sep, "/"), path


def top_verdict(root, rel, text):
    """A refusal for a module written at the top of `compiler/` that `TOP`
    has no row for, and for a module through which a module of `lex/` reaches
    the parser, of `lex/` or outside it (a foundation the layer uses taking
    `use cursor` is the shape `pkgconfig_head.hero` had), `text` read for the
    written file and the disk for the rest; and, on the write of a module or
    of the judge's own file, for a row of `TOP` that names no module at the
    top; None otherwise, and wherever the judge's tables cannot be read."""
    if rel == TOP_MODULE:
        top, _parser = tables_in(text)
        told = rows_left(top, {name for name, _path in modules_in(root)}) if top is not None else []
        return "\n".join(told) if told else None
    if not rel.startswith("compiler/") or not rel.endswith(".hero"):
        return None
    top, parser = top_tables(root)
    if top is None:
        return None
    uses = {}
    for module, path in modules_in(root):
        try:
            with open(path, encoding="utf-8", errors="replace") as handle:
                uses[module] = uses_in(handle.read())
        except OSError:
            continue
    uses[rel[len("compiler/"):-len(".hero")]] = uses_in(text)
    told = top_rows(rel, top, parser, uses) + rows_left(top, uses)
    return "\n".join(told) if told else None


def rows_left(top, modules):
    """The rows of `TOP`, `top` their names, that name no module at the top of
    a tree whose modules are `modules`, one line each, with where a module of
    that name stands now."""
    told = []
    for name in sorted(name for name in top if name not in modules):
        now = sorted(one for one in modules if one.endswith("/" + name))
        told.append(
            "`TOP` in " + TOP_MODULE + " has a row for " + name + ", and no module of that name stands at the top of "
            "the compiler's tree" + ("; one stands at compiler/" + ".hero and compiler/".join(now) + ".hero" if now else "")
            + ". A module moved into a directory, or removed, leaves its row with it (`.claude/rules/module-shape.md` "
            "§ The top of the compiler's tree; the `layout` suite, run whole, is the judge)."
        )
    return told


def top_rows(rel, top, parser, uses):
    """What `rel`, a module of `compiler/`, is refused for where it stands,
    one line each and none where nothing is: `top` and `parser` the judge's
    tables, `uses` every module's `use` lines, `rel`'s own among them."""
    name = rel[len("compiler/"):-len(".hero")]
    told = []
    if "/" not in name and name not in top:
        told.append(
            rel + " stands at the top of the compiler's tree, and `TOP` in " + TOP_MODULE + " has no row for it: "
            "a new module is born in the directory of the phase it serves, and one that belongs at the top "
            "takes a row with its reason (`.claude/rules/module-shape.md` § The top of the compiler's tree; "
            "the `layout` suite is the judge)."
        )
    chain = through_lexical(name, uses, parser)
    if chain:
        said = " reaches the parser's " if name.startswith("lex/") else " lets the lexical layer reach the parser's "
        told.append(
            rel + said + chain[-1] + ": " + " uses ".join(chain) + ". "
            "The lexical layer reads text and tokens; what reads the parser's cursor or its tree stands in `parse/` "
            "(`.claude/rules/module-shape.md` § The top of the compiler's tree; the `layout` suite is the judge)."
        )
    return told
