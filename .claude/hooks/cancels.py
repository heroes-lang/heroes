#!/usr/bin/env python3
"""A push to `main` that would start ci.yml while a run of it stands open, told before it cancels that run.

Why this exists. The author's *C* of 2026-12-10. `ci.yml`'s `concurrency`
group cancels the run in progress when a push starts a new one
(`cancel-in-progress: true`, kept by the author's choice that day, since the
newer commit holds the older and its run judges both). Measured that day from
GitHub's list of the workflow's push runs on `main`, 2026-10-05 to 2026-12-10:
199 runs, 73 cancelled by the next push, 5,891 minutes between their starts and
their cancellations; since texts.yml split the texts off (2026-12-02) 9, two of
them by a push that changed only `.claude/rules/` (360 minutes on 2026-12-06,
42 that morning). Two sessions push to one trunk, and neither saw the run the
other's push would end. The author's *B* the same day made `.claude/rules/`,
`.claude/skills/` and `.claude/agents/` texts, so such a push starts texts.yml
alone; this check is for the rest.

WHAT IT ASKS. A `git push` whose refspecs update `main` on the project's
repository on GitHub (`REPOSITORY`, through any remote whose URL names it;
the box, `win`, is never judged) is read for what it carries: the paths
between GitHub's `main` and what is pushed, `git diff --name-only`, against
`ci.yml`'s `paths-ignore` read from the tree's own workflow file. Where a path
stands outside it, the push starts ci.yml, and GitHub is asked for the runs of
ci.yml on `main` that have not completed. Each is named, with its head, the
minutes since it started and its jobs done of their total, and the push is
refused unless its command names every such run in `HEROES_CANCELS_RUN`
(`HEROES_CANCELS_RUN=48489630650 git push origin main`, several by commas),
an acknowledgement of that run and of no other. Where GitHub cannot be asked,
or the workflow file cannot be read, it refuses and says so, and
`HEROES_CANCELS_RUN=unasked` pushes without the check: a cancelled run is
recovered by running it again, so the refusal is loud and cheap to pass.

WHAT IT CANNOT SEE: a push configured to update `main` without naming it
(`remote.<name>.push`); a run another workflow's push starts; a path filter
pattern other than an exact path, `dir/**` or a `*` inside one part, which it
reads as starting ci.yml, the loud direction. A tripwire, not a sandbox.
"""

import fnmatch
import os
import re
import shutil
import subprocess

import trees

REPOSITORY = "heroes-lang/heroes"
WORKFLOW = os.path.join(".github", "workflows", "ci.yml")
BRANCH = "main"
ACK = "HEROES_CANCELS_RUN"
UNASKED = "unasked"
# Seconds each request to GitHub or git may take; the settings give this hook 120.
LIMIT = 20
# The options of `git push` that take the next word as their value.
VALUED = frozenset({"-o", "--push-option", "--receive-pack", "--exec", "--repo"})
RULE = "the author's C of 2026-12-10, `.claude/rules/verification.md` § The texts have a workflow of their own"


def run(argv, cwd):
    """`argv`'s standard output, or None where it failed or ran past `LIMIT`."""
    try:
        done = subprocess.run(argv, cwd=cwd, capture_output=True, timeout=LIMIT)
    except (OSError, subprocess.TimeoutExpired):
        return None
    if done.returncode != 0:
        return None
    return done.stdout.decode("utf-8", errors="replace")


def destination(spec):
    """The branch a refspec's destination names, or None for a deletion
    (`:main`, an empty source) or an empty destination."""
    sides = spec.lstrip("+").split(":", 1)
    if len(sides) == 2 and sides[0] == "":
        return None
    target = sides[-1]
    if target == "":
        return None
    return target[len("refs/heads/"):] if target.startswith("refs/heads/") else target


def source(spec):
    """The local side of a refspec, `HEAD` where it names none."""
    side = spec.lstrip("+").split(":", 1)[0]
    return side or None


def pushed_to_main(rest, current):
    """The remote and the local ref a `git push <rest>` puts on `main`, or None.
    `current` is the branch the tree stands on. A dry run is not judged."""
    words = []
    repo = None
    every = False
    i = 0
    while i < len(rest):
        word = rest[i]
        if word == "--":
            words.extend(rest[i + 1:])
            break
        if word in ("-n", "--dry-run", "--delete", "-d"):
            return None
        if word == "--all" or word == "--branches" or word == "--mirror":
            every = True
        if word in VALUED:
            if word == "--repo" and i + 1 < len(rest):
                repo = rest[i + 1]
            i += 2
            continue
        if word.startswith("--repo="):
            repo = word[len("--repo="):]
        elif not word.startswith("-"):
            words.append(word)
        i += 1
    if repo is None and words:
        repo, words = words[0], words[1:]
    repo = repo or "origin"
    if every:
        return (repo, BRANCH)
    if not words:
        return (repo, "HEAD") if current == BRANCH else None
    for spec in words:
        if ":" not in spec.lstrip("+"):
            name = spec.lstrip("+")
            if name == "HEAD" and current == BRANCH:
                return (repo, "HEAD")
            if destination(spec) == BRANCH:
                return (repo, name)
            continue
        if destination(spec) == BRANCH:
            return (repo, source(spec) or "HEAD")
    return None


def is_ours(repo, tree):
    """Whether `repo`, a remote's name or a URL, is the project's repository on GitHub."""
    url = repo if ("/" in repo or ":" in repo) else run(["git", "remote", "get-url", repo], tree)
    if url is None:
        return False
    url = url.strip()
    return "github.com" in url and re.search(r"[/:]" + re.escape(REPOSITORY) + r"(\.git)?/?$", url) is not None


def ignored(workflow_text):
    """`on.push.paths-ignore` of a workflow's text, or None where it holds none."""
    lines = workflow_text.splitlines()
    out = None
    depth = None
    for line in lines:
        stripped = line.strip()
        if out is None:
            if stripped == "paths-ignore:":
                out, depth = [], len(line) - len(line.lstrip())
            continue
        if stripped == "" or stripped.startswith("#"):
            continue
        if len(line) - len(line.lstrip()) <= depth:
            break
        if stripped.startswith("- "):
            out.append(stripped[2:].strip().strip("'\""))
    return out


def covered(path, pattern):
    """Whether one of GitHub's path patterns, as `paths-ignore` writes them, covers `path`;
    a shape this reads no further is never a cover, so the push reads as starting ci.yml."""
    if pattern.endswith("/**"):
        head = pattern[:-3]
        return ("*" not in head) and (path == head or path.startswith(head + "/"))
    if "**" in pattern or "[" in pattern or "?" in pattern:
        return False
    if "*" in pattern:
        parts, mine = pattern.split("/"), path.split("/")
        return len(parts) == len(mine) and all(fnmatch.fnmatchcase(a, b) for a, b in zip(mine, parts))
    return path == pattern


def starting(paths, patterns):
    """The paths a push carries that `paths-ignore` does not cover: ci.yml runs where any is."""
    return [p for p in paths if not any(covered(p, pat) for pat in patterns)]


def github(path, jq, tree):
    """`gh api <path> --jq <jq>`'s output, or None."""
    gh = shutil.which("gh")
    if gh is None:
        return None
    return run([gh, "api", path, "--jq", jq], tree)


def main_tip(tree):
    """The commit GitHub's `main` stands on, or None."""
    out = github("repos/" + REPOSITORY + "/branches/" + BRANCH, ".commit.sha", tree)
    return out.strip() if out and re.fullmatch(r"[0-9a-f]{40}\s*", out) else None


# The two lists of ci.yml's runs asked, each read for the runs on `main` that
# have not completed. GitHub's list filtered by branch left out run
# 49297486016, open on `main` for five hours on 2026-12-14, its record standing
# as it was created, while the unfiltered list held it (defect 3314): so the
# unfiltered newest hundred are asked too, the branch read from each run, and
# the filtered list stays for an open run older than those hundred.
LISTS = (
    "/actions/workflows/ci.yml/runs?branch=" + BRANCH + "&per_page=20",
    "/actions/workflows/ci.yml/runs?per_page=100",
)
OPEN_ON_MAIN = (
    '.workflow_runs[] | select(.status != "completed" and .head_branch == "' + BRANCH + '")'
    " | [.id, .head_sha, (.run_started_at // .created_at)] | @tsv"
)


def open_runs(tree):
    """The runs of ci.yml on `main` that have not completed, as (id, head, started, done, total), or None
    where either list cannot be read."""
    rows = []
    for path in LISTS:
        listed = github("repos/" + REPOSITORY + path, OPEN_ON_MAIN, tree)
        if listed is None:
            return None
        rows.extend(line.split("\t") for line in listed.splitlines())
    out, seen = [], set()
    for fields in rows:
        if len(fields) != 3:
            return None
        if fields[0] in seen:
            continue
        seen.add(fields[0])
        counted = github(
            "repos/" + REPOSITORY + "/actions/runs/" + fields[0] + "/jobs?per_page=100",
            '[.total_count, ([.jobs[] | select(.status == "completed")] | length)] | @tsv',
            tree,
        )
        total, done = (counted.split() + ["?", "?"])[:2] if counted else ("?", "?")
        out.append((fields[0], fields[1], fields[2], done, total))
    return out


def minutes_since(stamp):
    """Whole minutes from an ISO time GitHub wrote to now, or `?`."""
    import datetime

    try:
        then = datetime.datetime.fromisoformat(stamp.replace("Z", "+00:00"))
    except ValueError:
        return "?"
    return str(int((datetime.datetime.now(datetime.timezone.utc) - then).total_seconds() // 60))


def verdict(rest, where, env):
    """The refusal of `git push <rest>` from `where`, or None where it starts no
    ci.yml run that would cancel one standing open, or names each it cancels."""
    tree = trees.tree_of(where) if where is not None else None
    if tree is None:
        return None
    current = (run(["git", "rev-parse", "--abbrev-ref", "HEAD"], where) or "").strip()
    pushed = pushed_to_main(rest, current)
    if pushed is None or not is_ours(pushed[0], tree):
        return None
    said = env.get(ACK, "")
    acked = {w.strip() for w in said.split(",") if w.strip()}
    if UNASKED in acked:
        return None
    unasked = (
        " Push with `" + ACK + "=" + UNASKED + "` in front of the command to go without this check.\n" + RULE
    )
    try:
        with open(os.path.join(tree, WORKFLOW), encoding="utf-8") as handle:
            patterns = ignored(handle.read())
    except OSError:
        patterns = None
    if patterns is None:
        return "refused: this push updates `main`, and " + WORKFLOW + "'s `paths-ignore` could not be read in " + tree + "." + unasked
    tip = main_tip(tree)
    base = tip if tip and run(["git", "cat-file", "-e", tip + "^{commit}"], where) is not None else "origin/" + BRANCH
    listed = run(["git", "diff", "--name-only", base, pushed[1]], where)
    if listed is None:
        return "refused: this push updates `main`, and `git diff --name-only " + base + " " + pushed[1] + "` could not say what it carries." + unasked
    outside = starting([p for p in listed.splitlines() if p], patterns)
    if not outside:
        return None
    runs = open_runs(tree)
    if runs is None:
        return (
            "refused: this push starts ci.yml (" + outside[0] + " stands outside its `paths-ignore`), and GitHub "
            "could not be asked which run of ci.yml on `main` it would cancel." + unasked
        )
    standing = [r for r in runs if r[0] not in acked]
    if not standing:
        return None
    named = "\n    ".join(
        "run " + r[0] + " on " + r[1][:9] + ", started " + minutes_since(r[2]) + " min ago, jobs done " + r[3] + " of " + r[4]
        + ", https://github.com/" + REPOSITORY + "/actions/runs/" + r[0]
        for r in standing
    )
    return (
        "refused: this push starts ci.yml, " + str(len(outside)) + " path(s) outside its `paths-ignore` (the first "
        + outside[0] + "), and its `concurrency` group cancels what stands open on `main`:\n    " + named + "\n"
        "Wait for it, or tell the open sessions and push naming what it cancels: `" + ACK + "="
        + ",".join(r[0] for r in standing) + " git push ...`.\n" + RULE
    )
