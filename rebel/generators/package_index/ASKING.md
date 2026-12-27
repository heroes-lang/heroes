# Asking for your package to enter the Heroes index

**The door is closed today.** The index publishes this project's own packages alone. This page says how a
package of yours will enter, so that you can prepare it. Until the line above says otherwise, a request is
kept waiting and not answered with a no.

You need no account of ours, no key and no upload. Your package stays in your own public git repository. You
ask by one line in a file of this repository, a program reads it, and a person signs the result.

## What your package must be

- **In a public git repository reached by `https://`**, with a tag for the version you ask for.
- **Every package it uses must be in the index already**, named in its `heroes.toml` by `version` and `sum`.
  A `path`, a `git` or an `index` line there is refused, since whoever installs your package could not read it.
- **Its files** hold at most 512 MiB together, and names that Windows, macOS and Linux can all write: no
  link, no two names that differ only by capitals.
- **If it calls C**, at least one of Linux, macOS and Windows must build it.

You can try all of this first. From an empty folder holding any `main.hero`:

```
heroes add https://example.org/you/kit --tag v1.0.0
```

What `heroes` refuses there, the index refuses too, in the same words.

## The line

Open a pull request that adds one line to `rebel/generators/package_index/requests.txt`:

```
<name> <publisher> git <address> <tag> <commit> <folder> <version>
```

| word | what it is |
|---|---|
| `<name>` | what programs will write, `use <kit>/...`: lowercase letters, digits and `_`, opening with a letter |
| `<publisher>` | your word, see below |
| `<address>` | your repository, `https://...`, with no name or password in it |
| `<tag>`, `<commit>` | the tag, and the whole commit it stands at: a tag that has moved is refused |
| `<folder>` | where the package's files stand in the repository, `.` for all of it |
| `<version>` | three numbers, `1.0.0` |

For example:

```
kit ana-lopez git https://example.org/ana/kit v1.0.0 0123456789abcdef0123456789abcdef01234567 . 1.0.0
```

A new version is a new line. A line already there is never changed.

## Your word

The publisher's word is one you choose once and use for every package of yours: 2 to 64 lowercase letters,
digits and `-`. **The first request for a name decides whose it is**: that word is written into a signed log
that never forgets, and a request for the same name under another word is refused.

The word proves nothing about who you are. It is not your account on any site, and nobody checks that it is
your name. It only says that two packages have the same publisher.

## What cannot be undone

- **A version is for ever.** Its files never change, and it is never taken out. A mistake is repaired by the
  next version.
- **You can withdraw a version**: open an issue from the account that asked for it. New installs then skip
  it, and programs that already use it go on working and are told.
- **If a court or a law asks for the files to go**, they go. The line in the log stays, and `heroes` tells
  whoever asks for that package why it stopped.
- **Your forge may not serve `heroes`.** Your repository is asked once for the version's files, as a program
  installing it would ask; where it does not give them, as Azure DevOps did not on 2026-12-25, your package is
  published all the same, from our copy alone.
- **We keep a copy of your files**, up to 1,000 served files for each package. Past that, a new version waits
  until we have agreed with you where its files stand.

Your files are built before they enter, on machines that hold no key of the index. They are never run.
