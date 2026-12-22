#!/usr/bin/env python3
"""Which tree a written file or a command stands in, and how old its compiler is.

Why this exists. Until 2026-10-07 both hooks took the tree to be the session's
working directory. A session whose directory is the trunk and which writes a
lane's file under `.claude/worktrees/<lane>/` had that file formatted by the
trunk's compiler and named `.claude/worktrees/<lane>/compiler/...`, which is not
`compiler/`, so the whole compiler's check never ran for it (defect 254); the
guard judged a lane's harness run with the trunk's compiler against the trunk's
sources, and refused it, while the lane's own compiler was newer than every file
of the lane (defect 348); and a compiler older than its tree said *does not
parse* of a file the tree's language writes, two false sentences, because
nothing asked its age before its verdict was read (defect 384).

A TREE is the nearest directory, from a path upward, that holds
`seed/heroes.c` and a `.git` entry: a directory in a clone, a file in a
worktree. So a lane under `.claude/worktrees/<lane>/` is its own tree, with its
own compiler, `<tree>/heroes`, and its own sources, and a file's path is read
relative to the tree it stands in.

The AGE is asked of the sources the compiler is built from, the seed and every
file under `compiler/` and `runtime/` (`.claude/rules/verification.md` § The
compiler that judges is a build artifact), with one file left out where the
question is about that file: the file just written is newer than the compiler
on every write, and is the subject being judged rather than the language
judging it.

**A harness run's compiler is asked what it was compiled from instead, since
2026-10-17** (panel 222, `provenance.py`, `guard_bash.stale_compiler`): an age
asks about the file, never about what the binary was built from, and passed a
copy built before an edit while refusing a compiler whose sources were
rewritten with the same bytes. The age stays the write hook's question, how a
refusal is told, because there the file just written is one of the sources a
digest covers, and a key of the tree with it would differ on every write.
"""

import os
import time

SEED = os.path.join("seed", "heroes.c")
# A build and the write of its newest source can share a second on a
# filesystem that keeps whole seconds; the guard has allowed this since
# 2026-09-29.
SLACK = 1.0

# THE COMPILER'S DIRECTORY IS ASKED OF THE TREE, since 2026-12-03. It is
# `selfhost/` until M-compiler-layout step 5 names it `compiler/`, and these
# hooks run from the main checkout over every tree a session touches, a lane
# opened on the other side of the rename among them, so a constant judges one
# of the two wrongly while both stand: measured 2026-12-03, the main checkout's
# guard refused a harness run in the renamed lane, its mirror unable to read
# the lane's `selfhost/main.hero`. So each tree answers for itself: the first
# of these it holds as a directory, the new name first; the first where it
# holds neither, which is what a fresh tree is given.
COMPILER_DIRS = ("compiler", "selfhost")


def compiler_dir(tree):
    """The directory `tree` keeps its compiler in, relative to the tree: the
    first of `COMPILER_DIRS` the tree holds, else the first."""
    if tree is not None:
        for name in COMPILER_DIRS:
            if os.path.isdir(os.path.join(tree, name)):
                return name
    return COMPILER_DIRS[0]


def sources_of(tree):
    """The sources a compiler of `tree` is built from, relative to it: the
    seed, the compiler's directory and the runtime."""
    return (SEED, compiler_dir(tree), "runtime")


def tree_of(path):
    """The nearest directory at or above `path` holding `seed/heroes.c` and a
    `.git` entry, as an absolute path, or None when no directory does."""
    if not path:
        return None
    here = os.path.abspath(path)
    if not os.path.isdir(here):
        here = os.path.dirname(here)
    while True:
        if os.path.isfile(os.path.join(here, SEED)) and os.path.lexists(os.path.join(here, ".git")):
            return here
        parent = os.path.dirname(here)
        if parent == here:
            return None
        here = parent


def compiler_of(tree):
    """The compiler a tree builds for itself, `<tree>/heroes`."""
    return os.path.join(tree, "heroes")


def runnable(path):
    return os.path.isfile(path) and os.access(path, os.X_OK)


def newest_source(tree, besides=None):
    """The newest mtime among `tree`'s sources but `besides`, and that file's
    path relative to the tree; (0.0, None) when there is none."""
    left_out = os.path.abspath(besides) if besides else None
    newest, where = 0.0, None
    for entry in sources_of(tree):
        top = os.path.join(tree, entry)
        if os.path.isfile(top):
            candidates = [top]
        elif os.path.isdir(top):
            candidates = []
            for base, _dirs, files in os.walk(top):
                candidates.extend(os.path.join(base, f) for f in files)
        else:
            continue
        for path in candidates:
            if left_out is not None and os.path.abspath(path) == left_out:
                continue
            try:
                stamp = os.path.getmtime(path)
            except OSError:
                continue
            if stamp > newest:
                newest, where = stamp, os.path.relpath(path, tree)
    return newest, where


def older_than_tree(compiler, tree, besides=None):
    """None when `compiler` was built after every source of `tree` but
    `besides`; else (the newest source's path in the tree, when the compiler
    was built, when that source was written), the two as epoch seconds."""
    try:
        built = os.path.getmtime(compiler)
    except OSError:
        return None
    newest, where = newest_source(tree, besides)
    if where is None or newest <= built + SLACK:
        return None
    return where, built, newest


# A TREE A PACKAGE FETCH PLACED IS NO SOURCE, since 2026-12-22 (defect 3366).
# The `canonical` and `layout` suites leave a folder named `heroes.packages`
# out of their walks by its name, the rule's one home in the net being
# `tests/harness/placed_trees.hero` (panel 235's R7): a placed module is the
# package author's, its bytes are its fingerprint's, and `heroes fmt
# --in-place` on one makes the catalogue's `sum` false. The commit guard and
# the write hook held such a file to `fmt` and to the ceiling all the same, and
# refused lane dt-fetch's commit over defect 2351's `av.hero`. So both ask this,
# the mirror of `placed_trees.within` that `canonical`'s `is_source` and
# `layout`'s `modules_of` ask, the folder's name read from that module in the
# tree judged; where the module or its constant cannot be read nothing is
# placed, the loud direction, every file held to `fmt` as before.
PLACED_TREES = os.path.join("tests", "harness", "placed_trees.hero")


def placed_folder(tree):
    """`FOLDER` of `tests/harness/placed_trees.hero` in `tree`, the name of the
    folder a package fetch places packages in, or None where the module or its
    constant cannot be read."""
    if tree is None:
        return None
    try:
        with open(os.path.join(tree, PLACED_TREES), encoding="utf-8") as handle:
            rows = handle.read().split("\n")
    except OSError:
        return None
    for at, row in enumerate(rows[:-1]):
        if row.startswith("constant FOLDER:"):
            value = rows[at + 1].strip()
            name = value[1:-1]
            if len(value) > 2 and value[0] == '"' and value[-1] == '"' and '"' not in name and "/" not in name:
                return name
            return None
    return None


def placed(tree, rel):
    """Whether `rel`, a path read from `tree`'s root (or a whole path), stands
    in a tree a package fetch placed: one of its folders, never its own last
    part, is named exactly as `placed_folder(tree)` says. A folder whose name
    only holds the word, `heroes.packagesx` or a case named for it, is the
    program's like any other (`placed_trees.hero`'s test of `within`)."""
    folder = placed_folder(tree)
    if folder is None or not rel:
        return False
    return folder in rel.replace(os.sep, "/").split("/")[:-1]


def stamp(seconds):
    """A moment as a reader compares two: the local day and time."""
    return time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(seconds))


def rebuild_hint(where, tree=None):
    """How to rebuild a compiler older than `where`, a path in `tree`: from
    the seed when the seed or the runtime moved, from the source when only the
    compiler's directory did, the directory being `tree`'s own."""
    directory = compiler_dir(tree)
    from_seed = "`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`"
    from_source = "`./heroes build " + directory + "/main.hero -o heroes`"
    if where.startswith(directory + "/") or where == directory:
        return from_source + " (the source as it stands), or " + from_seed
    return from_seed + ", then " + from_source + " if `" + directory + "/` moved too"
