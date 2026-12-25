#!/usr/bin/env python3
"""The words after `git commit`, read as git reads them.

Why this exists. Until 2026-12-24 the guard looked for a commit's options in
the letters of its words and for its paths after its `--`, and git reads
neither so. Measured that day in throwaway repositories, git 2.98.0:

- a word an option takes as its value was read as options: `git commit -ma --
  <path>` and `-m'fix a thing'` were refused as `git commit -a`, and `git
  commit --amend -mo --`, whose message is `o`, passed as an amend with
  `--only` and carried the whole index;
- a path before the `--` is a path to git: `git commit . -m x -- a.txt`
  passed, `a.txt` alone being read, and carried the whole tree;
- a redirection is the shell's and never reaches git: `git commit -F m --
  2>&1`, and `-- "$x" > log` with `x` empty, passed with the redirection read
  as the path, and carried the whole index;
- `--amend --onl --` was refused, though git takes any beginning of an
  option's name that no other option shares, and `-o --no-only` passed as
  `--only`, though the last of the two is the one that holds.

So the words are read once, here, with git's own list of options, and every
rule about a commit asks what was read. `test_hooks.py` holds the list to `git
commit --git-completion-helper-all` on the machine it runs on.

**A beginning that several options share is read as every one of them.** git
refuses it, so a refusal here refuses nothing git would run; and which
beginnings are shared changes with the git: `--int` is `--interactive` to one
that has no `--inter-hunk-context`.
"""

# git's options that take a value, in the word itself after a `=` or, where
# there is none, in the next word; and those that take one after a `=` alone.
VALUED = frozenset({
    "file", "author", "date", "message", "reedit-message", "reuse-message", "fixup", "squash", "trailer",
    "template", "cleanup", "unified", "inter-hunk-context", "pathspec-from-file",
})
MAY_HOLD = frozenset({"gpg-sign", "untracked-files"})
PLAIN = frozenset({
    "quiet", "verbose", "reset-author", "signoff", "edit", "status", "all", "include", "interactive", "patch",
    "only", "no-verify", "verify", "dry-run", "short", "branch", "ahead-behind", "porcelain", "long", "null",
    "amend", "no-post-rewrite", "post-rewrite", "pathspec-file-nul", "allow-empty", "allow-empty-message",
})
LONG = VALUED | MAY_HOLD | PLAIN
# The short options the rules ask about, by the long name of each.
SHORT = {"a": "all", "i": "include", "o": "only", "p": "patch"}
# The short ones that take the rest of their word as a value, and those of
# them that take the next word where the rest is empty.
SHORT_VALUED = frozenset("mFCctUuS")
SHORT_NEXT = frozenset("mFCctU")


class Words:
    """What git reads in the words after `git commit`: `options`, the long
    names of the options that hold once the last word is read; `before`, the
    paths named ahead of its `--`, and `after`, those behind it; `ended`,
    whether there is a `--` at all."""

    def __init__(self):
        self.options = set()
        self.before = []
        self.after = []
        self.ended = False


def named(name):
    """The options git may mean by `--<name>`: the one of that name, or every
    one that begins with it."""
    return {name} if name in LONG else {one for one in LONG if name and one.startswith(name)}


def unredirected(words):
    """`words` without the redirections the shell keeps for itself, `2>&1`,
    `> log`, `>log` and one written against a path, nor a `&` that sends the
    command behind; what a `$( ... )` holds is left as it stands."""
    out, depth, at = [], 0, 0
    while at < len(words):
        word = words[at]
        at += 1
        if depth or "$(" in word:
            depth = max(0, depth + word.count("$(") - word.count(")"))
            out.append(word)
            continue
        cut = next((i for i, c in enumerate(word) if c in "<>"), None)
        if cut is None:
            out += [] if word == "&" else [word]
            continue
        path = word[:cut]
        if path and not path.isdigit() and path != "&":
            out.append(path.removesuffix("&"))
        if not word[cut:].lstrip("<>|&"):
            at += 1  # what it is directed to is the next word
    return out


def read(rest):
    """The words `rest` after `git commit`, as `Words`."""
    said = Words()
    at = 0
    while at < len(rest):
        word = rest[at]
        at += 1
        if word == "--":
            said.ended = True
            said.after = list(rest[at:])
            break
        if word == "--end-of-options":
            said.before += rest[at:]
            break
        if word.startswith("--"):
            name, equals, _value = word[2:].partition("=")
            found = named(name)
            if not found and name.startswith("no-"):
                # `--no-<name>` takes back the option it names; one that may
                # name several takes back none.
                gone = named(name[len("no-"):])
                if len(gone) == 1:
                    said.options -= gone
                continue
            said.options |= found
            if found & VALUED and not equals:
                at += 1
        elif word.startswith("-") and len(word) > 1:
            for place, letter in enumerate(word[1:], start=2):
                if letter in SHORT:
                    said.options.add(SHORT[letter])
                if letter in SHORT_VALUED:
                    if letter in SHORT_NEXT and place == len(word):
                        at += 1
                    break
        else:
            said.before.append(word)
    said.before, said.after = unredirected(said.before), unredirected(said.after)
    return said
