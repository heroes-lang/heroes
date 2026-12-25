#!/usr/bin/env python3
"""Where a module may stand, asked of what a commit carries.

Why this exists (defect 3425, 2026-12-23). What may stand at the top of
`compiler/`, and what `compiler/lex/` may reach, are asked of a module at the
moment it is written (`ceiling.top_verdict`), and a module `git mv` moves is
written by no tool that hook watches: `git mv compiler/lex/zz.hero
compiler/zz.hero` and its commit passed, and the `layout` suite was the first
to say it, minutes later. So the commit guard asks the same two questions.

**Of the tree the commit leaves, never of the disk.** A move takes a name from
one folder and gives it to another in one commit, and a chain of `use` lines
runs through modules the commit does not touch, so the whole of `compiler/` and
the judge's tables are read from what git will hold. There are two such trees,
because a commit with a pathspec is built on HEAD and one without on the index:

- a module the pathspec names is asked of HEAD with the named paths as the
  working tree holds them (of the index with them, under `--include`), so a
  row of `TOP` staged and not named is not in that commit, and is told so;
- a module staged beside the pathspec, or carried by a commit of the whole
  index, is asked of the index, with the named paths as the working tree
  holds them, as its ceiling and its form are (defect 515).

**No opinion where a piece cannot be read**: a repository with no commit, a
path the shell has still to expand, a conflict left in `compiler/`, an object
git does not hold, a tree with no judge or no tables in it.

**And a row of `TOP` the commit leaves behind, since the same day**: a module
that stood at the top moved into a directory or removed, or a row added, with
no module of that name at the top of the tree the commit leaves (`left`). It
is asked of that one tree, never of what is staged beside it, and a row HEAD
already left is not this commit's: a commit that touches neither is not
refused for it.

What it costs: three git processes for one such tree and two more for a
second, one of each handing over every module at once, and only where the
commit carries a module of `compiler/`, removes one or carries the judge's
file; two more where a row is left, to ask HEAD whether it already was.
"""

import os
import subprocess

import ceiling
import staged
import trees

HOME = "compiler/"
JUDGE = staged.TABLES
LINK = b"120000"


def answer(top, *args, given=None):
    """`git <args>` run at `top`, its bytes, or None when it fails."""
    try:
        done = subprocess.run(["git"] + list(args), input=given, capture_output=True, timeout=30, cwd=top)
    except (OSError, subprocess.SubprocessError):
        return None
    return done.stdout if done.returncode == 0 else None


def read_by(rel):
    """Whether the questions read `rel`: a module of the compiler, or the
    judge's file."""
    return rel.endswith(".hero") and (rel.startswith(HOME) or rel == JUDGE)


def module_of(rel):
    """The module `rel` is, as a `use` line spells it."""
    return rel[len(HOME):-len(".hero")]


def listed(top, base):
    """The files the questions read that `base` holds, "index" or a commit:
    each path to its object, None for a link; or None where git cannot say or
    a path is in conflict."""
    if base == "index":
        out = answer(top, "ls-files", "-s", "-z", "--", HOME, JUDGE)
    else:
        out = answer(top, "ls-tree", "-r", "-z", base, "--", HOME, JUDGE)
    if out is None:
        return None
    held = {}
    for row in out.split(b"\0"):
        head, tab, path = row.partition(b"\t")
        rel = path.decode("utf-8", errors="surrogateescape")
        if not tab or not read_by(rel):
            continue
        # The index says `<mode> <object> <stage>`, a tree `<mode> <type>
        # <object>`; a stage but 0 is one side of a conflict.
        mode, second, third = head.split()
        if base == "index" and third != b"0":
            return None
        held[rel] = None if mode == LINK else second if base == "index" else third
    return held


def texts(top, objects):
    """Each of `objects` to its text, asked of one `git cat-file`, or None
    where git does not hold one of them."""
    wanted = sorted(set(objects))
    if not wanted:
        return {}
    out = answer(top, "cat-file", "--batch", given=b"".join(one + b"\n" for one in wanted))
    if out is None:
        return None
    read, at = {}, 0
    for one in wanted:
        end = out.find(b"\n", at)
        words = out[at:end].split()
        if end < 0 or len(words) != 3 or words[1] != b"blob":
            return None
        after = end + 1 + int(words[2])
        read[one] = out[end + 1:after].decode("utf-8", errors="replace")
        at = after + 1
    return read


def taken(where, paths):
    """Every path the commit's pathspec `paths`, read in `where`, takes from
    the working tree, one it deletes among them; None where git cannot say."""
    if not paths:
        return []
    out = answer(where, "diff", "-z", "--name-only", "--no-renames", "--no-relative", "HEAD", "--", *paths)
    if out is None:
        return None
    return [one.decode("utf-8", errors="surrogateescape") for one in out.split(b"\0") if one]


def tree_of(top, base, over):
    """What the questions read of `base` with the paths `over` as the working
    tree holds them, each path to its text, "" for a link; or None where a
    piece of it cannot be read."""
    held = listed(top, base)
    if held is None:
        return None
    kept = {rel: one for rel, one in held.items() if rel not in over}
    read = texts(top, [one for one in kept.values() if one is not None])
    if read is None:
        return None
    tree = {rel: "" if one is None else read[one] for rel, one in kept.items()}
    for rel in over:
        path = os.path.join(top, rel)
        if os.path.islink(path):
            tree[rel] = ""
        elif os.path.lexists(path):
            try:
                with open(path, encoding="utf-8", errors="replace") as handle:
                    tree[rel] = handle.read()
            except OSError:
                return None
    return tree


def asked(top, rows, tree):
    """What the modules `rows` are refused for in `tree`, one line each."""
    if tree is None or JUDGE not in tree:
        return []
    names, parser = ceiling.tables_in(tree[JUDGE])
    if names is None:
        return []
    uses = {module_of(rel): ceiling.uses_in(text) for rel, text in tree.items() if rel != JUDGE}
    # One walk says whether there is any chain to look for, before each module
    # is asked for its own: a merge carries modules by the hundred.
    chained = any(ceiling.is_parser(name, parser) for name in ceiling.lexical_reach(uses))
    found = []
    for rel in rows:
        name = module_of(rel)
        if name not in uses:
            continue
        said = ceiling.top_rows(rel, names, parser, uses if chained else {})
        if "/" not in name and name not in names:
            said[0] += row_elsewhere(top, name)
        found += said
    return found


def row_elsewhere(top, name):
    """What to do where the working tree holds the row of `name` and what the
    commit carries does not, or ""."""
    names, _parser = ceiling.top_tables(top)
    if names is None or name not in names:
        return ""
    return (
        " The working tree's " + JUDGE + " has its row and this commit does not carry it: "
        "name that file after `--` too, or stage it for a commit that takes the index."
    )


def left(top, tree):
    """The rows of `TOP` that `tree`, what the commit leaves, holds for no
    module at the top, one line each, where HEAD did not already."""
    if tree is None or JUDGE not in tree:
        return []
    names, _parser = ceiling.tables_in(tree[JUDGE])
    modules = {module_of(rel) for rel in tree if rel != JUDGE}
    stale = names - modules if names is not None else set()
    if not stale:
        return []
    before = tree_of(top, "HEAD", set())
    if before is not None and JUDGE in before:
        stood, _parser = ceiling.tables_in(before[JUDGE])
        stale -= (stood or set()) - {module_of(rel) for rel in before if rel != JUDGE}
    return [said + row_taken_out(top, name) for name, said in zip(sorted(stale), ceiling.rows_left(stale, modules))]


def row_taken_out(top, name):
    """What to do where the working tree's tables no longer hold the row of
    `name` and the commit's still do, or ""."""
    names, _parser = ceiling.top_tables(top)
    if names is None or name in names:
        return ""
    return (
        " The working tree's " + JUDGE + " has it out and this commit does not carry that: "
        "name that file after `--` too, or stage it for a commit that takes the index."
    )


def offences(top, where, paths, named, beside, gone, base):
    """What the modules of `compiler/` a commit carries are refused for by
    where they stand, one line each, and the rows of `TOP` it leaves behind.
    `named` are the files its pathspec `paths`, read in `where`, takes from
    the working tree, `beside` the others the index holds and `gone` the ones
    either removes; `base` is what git builds the commit on, "HEAD" or
    "index", or None where its words do not say, and then the named ones are
    not asked, nor the rows."""
    folder = trees.placed_folder(top)

    def modules(rows):
        return [rel for rel in rows if rel.startswith(HOME) and folder not in rel.split("/")[:-1]]

    def moves_a_row(rows):
        """Whether one of `rows` moves a row's answer: the judge's file, or a
        module at the top."""
        return any(rel == JUDGE or rel.startswith(HOME) and "/" not in rel[len(HOME):] for rel in rows)

    mine = modules(named) if base is not None else []
    rows = base is not None and moves_a_row(named + beside + gone)
    beside = modules(beside)
    if not mine and not beside and not rows:
        return []
    over = taken(where, paths)
    if over is None:
        return []
    over = {rel for rel in over if read_by(rel)}
    if base == "index":
        tree = tree_of(top, "index", over)
        return asked(top, mine + beside, tree) + (left(top, tree) if rows else [])
    found = []
    rows = rows and moves_a_row(over)
    if mine or rows:
        tree = tree_of(top, "HEAD", over)
        found = asked(top, mine, tree) + (left(top, tree) if rows else [])
    return found + (asked(top, beside, tree_of(top, "index", over)) if beside else [])
