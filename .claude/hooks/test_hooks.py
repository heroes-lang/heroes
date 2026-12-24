#!/usr/bin/env python3
"""The hooks' own tests.

Run from the repository's root:

    python3 -I -m unittest discover -s .claude/hooks -t .claude/hooks

Why a file of its own. Until 2026-10-07 no test read a hook: a hook was judged
by the session it guarded, which is the trunk's copy, so a hook edited in a lane
was tested by nothing until it reached the trunk. These tests run the hooks as
the settings do, `fmt_check.py` as a process given its event on stdin and
`guard_bash.verdict` on a command line, over trees built for the test.

A TREE here is what `trees.py` recognises: `seed/heroes.c`, a `.git` entry,
`compiler/main.hero`, `runtime/runtime.c`, and a stand-in compiler, `heroes`, a
shell script that answers `fmt`, `check` and the harness's `run` as the test
arranges and writes every call it receives into `calls.log` beside it, so a
test asks WHICH compiler judged and with what; `fmt /dev/stdin` reads its text
as the real one does, kept beside it as `stdin.<pid>`. Its words: a file holding
`BROKEN` does not parse, one holding `UNCANONICAL` is not canonical, one
holding `SPLIT` is not canonical and its canonical form holds that line twice,
a `compiler/` holding `UNCHECKED` does not check; `run ... -- <c> <suite> <pick>`
prints `answer-<suite>` and exits with `answer-<suite>.code`, or exits 2 when
the test wrote none, as the harness does for a filter that selects nothing.

Nothing is removed afterwards: the batch's rule is never to `rm`, in a script
either, and every directory here is a few kilobytes under the system's
temporary folder.
"""

import json
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from unittest import mock

HOOKS = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HOOKS)

import guard_bash  # noqa: E402
import marks  # noqa: E402
import provenance  # noqa: E402
import runs as what_runs  # noqa: E402
import sweep  # noqa: E402
import cancels  # noqa: E402
import tagged  # noqa: E402
import trees  # noqa: E402

FAKE = r"""#!/bin/sh
here=$(cd "$(dirname "$0")" && pwd)
echo "$PWD|$*" >> "$here/calls.log"
case "$1" in
--version)
    echo "heroes 0.0.0"
    if [ -f "$here/sources" ]; then echo "sources $(cat "$here/sources")"; fi
    exit 0 ;;
fmt)
    src=$2
    if [ "$src" = /dev/stdin ]; then src="$here/stdin.$$"; cat > "$src"; fi
    if grep -q BROKEN "$src"; then echo "error[broken]: $2 holds BROKEN" >&2; exit 1; fi
    if grep -q UNCANONICAL "$src"; then sed 's/UNCANONICAL/canonical/' "$src"; exit 0; fi
    if grep -q SPLIT "$src"; then awk '/SPLIT/ { print "split"; print "split"; next } { print }' "$src"; exit 0; fi
    cat "$src"; exit 0 ;;
check)
    if [ "$2" = compiler/main.hero ]; then
        if grep -rq UNCHECKED compiler; then echo "error[unchecked]: compiler holds UNCHECKED" >&2; exit 1; fi
    elif grep -q UNCHECKED "$2"; then echo "error[unchecked]: $2 holds UNCHECKED" >&2; exit 1; fi
    exit 0 ;;
run)
    suite=$5
    if [ -f "$here/answer-$suite" ]; then cat "$here/answer-$suite"; exit "$(cat "$here/answer-$suite.code")"; fi
    echo "harness: no case matches"; exit 2 ;;
esac
exit 0
"""

# **No git run here reads the machine it runs on** (2026-12-24), the tests'
# own nor the guard's, the write hook's and the sweep's, which take this
# process's environment: until then that was said to the first alone, so the
# guard's `git diff` ran a `post-index-change` hook of the person's in a
# test's repository. Every `GIT_*` of the session goes, a count of settings
# (`GIT_CONFIG_COUNT`), an outer git's `-c` and a repository named by
# `GIT_DIR` among them. The user's file and the system's are unread, since
# git runs the hooks either names, `core.hooksPath`'s and, since 2.54.0, each
# `hook.<name>.command`. And a repository is made from no template, whose
# `hooks/` is copied into it.
for name in [name for name in os.environ if name.startswith("GIT_")]:
    del os.environ[name]
os.environ.update(GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM="1", GIT_TEMPLATE_DIR="")

GIT_ENV = dict(
    os.environ,
    GIT_AUTHOR_NAME="t",
    GIT_AUTHOR_EMAIL="t@t",
    GIT_COMMITTER_NAME="t",
    GIT_COMMITTER_EMAIL="t@t",
)

# A day the sources are dated to, so a test sets a compiler before or after it.
T0 = 1_800_000_000

# A tree's library, as `compiler/library_source.hero` holds it: the shape the
# digest's mirror reads.
LIBRARY = 'constant LINES: [str]\n    [\n        "# the library"\n        "function x()"\n    ]\n'


def write(path, text, at=None):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    if at is not None:
        os.utime(path, (at, at))
    return path


def date(path, at):
    os.utime(path, (at, at))


def git(cwd, *args, check=True):
    return subprocess.run(["git"] + list(args), cwd=cwd, env=GIT_ENV, capture_output=True, text=True, check=check)


def make_tree(root, compiler=True, built=T0 + 100, repo=False):
    """A tree at `root`: its sources dated `T0`, its compiler built at `built`.
    `repo` makes `.git` a repository with the sources committed; otherwise it
    is a worktree's `.git` file, which is all a tree's recognition reads."""
    write(os.path.join(root, "seed", "heroes.c"), "/* seed */\n", T0)
    write(os.path.join(root, "compiler", "main.hero"), "function main()\n    return\n", T0)
    write(os.path.join(root, "runtime", "runtime.c"), "/* runtime */\n", T0)
    write(os.path.join(root, "compiler", "library_source.hero"), LIBRARY, T0)
    if repo:
        git(root, "init", "-q", "-b", "main", ".")
        git(root, "add", "seed", "compiler", "runtime")
        git(root, "commit", "-q", "-m", "base", "--", "seed", "compiler", "runtime")
    else:
        write(os.path.join(root, ".git"), "gitdir: /nowhere\n")
    if compiler:
        heroes = write(os.path.join(root, "heroes"), FAKE)
        os.chmod(heroes, 0o755)
        date(heroes, built)
        built_from(root)
    return root


def built_from(tree):
    """The stand-in in `tree` made to say it was compiled from the tree's
    sources as they stand (panel 222's digest, `provenance.py`)."""
    write(os.path.join(tree, "sources"), provenance.tree_sources(tree) + "\n")


def fresh(prefix):
    """A new directory for one test, by its real path: the stand-in reports
    the directory it runs in as the system resolves it, `/private/var/...` on
    macOS for a `/var/...` it was given."""
    return os.path.realpath(tempfile.mkdtemp(prefix=prefix))


def make_lane(trunk, name, built=T0 + 100):
    """A worktree of the repository `trunk` under `.claude/worktrees/<name>`,
    as a lane is made, with a compiler of its own built at `built`."""
    lane = os.path.join(trunk, ".claude", "worktrees", name)
    git(trunk, "worktree", "add", "-q", "-b", "lane-" + name, lane)
    for part in ("seed/heroes.c", "compiler/main.hero", "runtime/runtime.c"):
        date(os.path.join(lane, part), T0)
    heroes = write(os.path.join(lane, "heroes"), FAKE)
    os.chmod(heroes, 0o755)
    date(heroes, built)
    built_from(lane)
    return lane


def staged(tree, rel, text, at=None):
    """`rel` written in `tree` and staged in that tree's index."""
    path = write(os.path.join(tree, rel), text, at)
    git(tree, "add", "--", rel)
    return path


def calls(tree):
    try:
        with open(os.path.join(tree, "calls.log"), encoding="utf-8") as handle:
            return handle.read().splitlines()
    except OSError:
        return []


def written(session, path):
    """`fmt_check.py` run as the settings run it, on a write of `path` by a
    session whose directory is `session`: (exit, stderr)."""
    event = json.dumps({"cwd": session, "tool_input": {"file_path": path}})
    done = subprocess.run(
        [sys.executable, os.path.join(HOOKS, "fmt_check.py")],
        input=event, capture_output=True, text=True, timeout=60,
    )
    return done.returncode, done.stderr


class Isolated(unittest.TestCase):
    """The hooks run under `python3 -I` too, which leaves their directory off
    `sys.path`: both failed at their first import of a module beside them."""

    def test_the_guard_refuses_under_an_isolated_python(self):
        event = json.dumps({"cwd": HOOKS, "tool_input": {"command": "git add -A"}})
        done = subprocess.run(
            [sys.executable, "-I", os.path.join(HOOKS, "guard_bash.py")],
            input=event, capture_output=True, text=True, timeout=60,
        )
        self.assertEqual(done.returncode, 2, done.stderr)
        self.assertIn("git add", done.stderr)

    def test_the_write_hook_runs_under_an_isolated_python(self):
        event = json.dumps({"cwd": HOOKS, "tool_input": {"file_path": os.path.join(HOOKS, "absent.hero")}})
        done = subprocess.run(
            [sys.executable, "-I", os.path.join(HOOKS, "fmt_check.py")],
            input=event, capture_output=True, text=True, timeout=60,
        )
        self.assertEqual(done.returncode, 0, done.stderr)
        self.assertEqual(done.stderr, "")


class NoStranger(unittest.TestCase):
    """No hook of the machine's runs in a repository these tests make
    (2026-12-24): three of them run in a process of their own, on a machine
    whose configuration names one for every event a commit reaches, by the
    user's file, by the system's and by the environment, and on one whose
    template holds them; each hook writes who named it into one file."""

    EVENTS = ("pre-commit", "commit-msg", "post-commit", "post-index-change", "reference-transaction", "post-checkout")
    RUN = ("CommitTree.test_a_canonical_staged_file_passes", "CommitWords.test_a_path_ahead_of", "Carried.test_a_merge_concluded")

    def setUp(self):
        self.top = fresh("hooks-stranger-")
        self.log = os.path.join(self.top, "ran.txt")

    def folder(self, name, who):
        """A folder of hooks, one an event."""
        for event in self.EVENTS:
            path = write(os.path.join(self.top, name, event), "#!/bin/sh\necho '" + who + "' " + event + " >> '" + self.log + "'\n")
            os.chmod(path, 0o755)
        return os.path.join(self.top, name)

    def named(self, who):
        """The settings that name a hook an event, as (key, value) pairs."""
        out = []
        for event in self.EVENTS:
            out += [("hook." + who + "-" + event + ".event", event), ("hook." + who + "-" + event + ".command", "echo " + who + " " + event + " >> '" + self.log + "'; true")]
        return out

    def ran(self, **machine):
        """What the hooks wrote while the tests `RUN` names ran on a machine
        whose environment holds `machine`, those tests having passed."""
        env = {name: value for name, value in os.environ.items() if not name.startswith("GIT_")}
        env.update(machine)
        done = subprocess.run(
            [sys.executable, "-I", "-m", "unittest", "discover", "-s", HOOKS, "-t", HOOKS] + [word for name in self.RUN for word in ("-k", "test_hooks." + name)],
            env=env, cwd=self.top, capture_output=True, text=True, timeout=300,
        )
        self.assertEqual(done.returncode, 0, done.stderr)
        self.assertIn("Ran 3 tests", done.stderr)
        return sorted(set(read(self.log).split("\n"))) if os.path.exists(self.log) else []

    def test_no_hook_a_configuration_names_runs(self):
        for name, who in (("home/.gitconfig", "user"), ("system", "system")):
            rows = [("core.hooksPath", self.folder("path", "path"))] + self.named(who)
            write(os.path.join(self.top, name), "")
            for key, value in rows:
                git(self.top, "config", "--file", os.path.join(self.top, name), key, value)
        given = self.named("counted")
        machine = {"GIT_CONFIG_COUNT": str(len(given))}
        for at, (key, value) in enumerate(given):
            machine.update({"GIT_CONFIG_KEY_" + str(at): key, "GIT_CONFIG_VALUE_" + str(at): value})
        said = self.ran(HOME=os.path.join(self.top, "home"), GIT_CONFIG_SYSTEM=os.path.join(self.top, "system"), **machine)
        self.assertEqual(said, [])

    def test_no_hook_of_a_template_runs(self):
        self.folder(os.path.join("template", "hooks"), "template")
        self.assertEqual(self.ran(GIT_TEMPLATE_DIR=os.path.join(self.top, "template")), [])
        self.assertFalse(os.path.exists(os.path.join(make_tree(os.path.join(self.top, "tree"), repo=True), ".git", "hooks")))


class Place(unittest.TestCase):
    """Defect 254: a written file is judged in the tree it stands in."""

    def setUp(self):
        self.top = fresh("hooks-254-")
        self.trunk = make_tree(os.path.join(self.top, "trunk"))
        self.lane = make_tree(os.path.join(self.trunk, ".claude", "worktrees", "lane"))

    def test_a_lane_file_written_by_a_trunk_session_is_judged_by_the_lane(self):
        module = write(os.path.join(self.lane, "compiler", "parse", "x.hero"), "UNCHECKED\n")
        code, said = written(self.trunk, module)
        self.assertEqual(code, 2, said)
        self.assertIn("does not check", said)
        self.assertIn(self.lane + "|check compiler/main.hero", calls(self.lane))
        self.assertEqual(calls(self.trunk), [])

    def test_a_lane_file_over_its_ceiling_is_told_so(self):
        module = write(os.path.join(self.lane, "compiler", "big.hero"), "x\n" * 301)
        code, said = written(self.trunk, module)
        self.assertEqual(code, 2, said)
        self.assertIn("compiler/big.hero: 301 lines of code", said)

    def test_a_trunk_file_written_by_a_lane_session_is_judged_by_the_trunk(self):
        module = write(os.path.join(self.trunk, "compiler", "y.hero"), "UNCHECKED\n")
        code, said = written(self.lane, module)
        self.assertEqual(code, 2, said)
        self.assertIn(self.trunk + "|check compiler/main.hero", calls(self.trunk))
        self.assertEqual(calls(self.lane), [])

    def test_a_trunk_file_written_by_a_trunk_session_is_named_as_the_tree_reads_it(self):
        module = write(os.path.join(self.trunk, "compiler", "z.hero"), "BROKEN\n")
        code, said = written(self.trunk, module)
        self.assertEqual(code, 2, said)
        self.assertTrue(said.startswith("compiler/z.hero does not parse"), said)

    def test_a_file_outside_every_tree_is_formatted_by_the_session_tree(self):
        loose = write(os.path.join(self.top, "scratch", "probe.hero"), "BROKEN\n")
        code, said = written(self.trunk, loose)
        self.assertEqual(code, 2, said)
        self.assertIn("does not parse", said)
        self.assertEqual([c.split("|")[1] for c in calls(self.trunk)], ["fmt " + loose])

    def test_a_lane_with_no_compiler_says_the_file_was_not_judged(self):
        bare = make_tree(os.path.join(self.trunk, ".claude", "worktrees", "bare"), compiler=False)
        module = write(os.path.join(bare, "compiler", "w.hero"), "BROKEN\n")
        code, said = written(self.trunk, module)
        self.assertEqual(code, 2, said)
        self.assertIn("not judged", said)
        self.assertIn(bare, said)
        self.assertEqual(calls(self.trunk), [])

    def test_a_directory_with_a_seed_and_no_git_is_not_a_tree(self):
        loose = os.path.join(self.top, "copy")
        write(os.path.join(loose, "seed", "heroes.c"), "/* a copy */\n")
        module = write(os.path.join(loose, "compiler", "v.hero"), "UNCHECKED\n")
        code, said = written(self.trunk, module)
        self.assertEqual(code, 0, said)
        self.assertEqual([c.split("|")[1] for c in calls(self.trunk)], ["fmt " + module])


class Age(unittest.TestCase):
    """Defect 384: a compiler older than its tree is told as that, never as the
    file's fault, and only where it refused something."""

    def setUp(self):
        self.top = fresh("hooks-384-")

    def stale(self, newer="compiler/lexer.hero"):
        """A tree whose compiler was built before `newer` was written."""
        tree = make_tree(os.path.join(self.top, "tree"))
        write(os.path.join(tree, newer), "# moved\n", T0 + 200)
        return tree

    def test_an_older_compiler_refusing_a_file_is_told_as_its_age(self):
        tree = self.stale()
        case = write(os.path.join(tree, "tests", "harness", "suite_x.hero"), "BROKEN\n")
        code, said = written(tree, case)
        self.assertEqual(code, 2, said)
        self.assertNotIn("does not parse", said)
        self.assertIn("older than its tree", said)
        self.assertIn("compiler/lexer.hero", said)
        self.assertIn("./heroes build compiler/main.hero -o heroes", said)
        self.assertIn("holds BROKEN", said)

    def test_a_seed_newer_than_the_compiler_names_the_seed_and_the_build_from_it(self):
        tree = self.stale(newer="seed/heroes.c")
        case = write(os.path.join(tree, "examples", "e.hero"), "BROKEN\n")
        code, said = written(tree, case)
        self.assertEqual(code, 2, said)
        self.assertIn("seed/heroes.c", said)
        self.assertIn("clang -I runtime seed/heroes.c runtime/runtime.c -o heroes", said)

    def test_an_older_compiler_finding_a_file_not_canonical_is_told_as_its_age(self):
        tree = self.stale()
        case = write(os.path.join(tree, "examples", "e.hero"), "UNCANONICAL\n")
        code, said = written(tree, case)
        self.assertEqual(code, 2, said)
        self.assertNotIn("is not canonical", said)
        self.assertIn("older than its tree", said)

    def test_an_older_compiler_failing_the_whole_check_is_told_as_its_age(self):
        tree = self.stale()
        module = write(os.path.join(tree, "compiler", "y.hero"), "UNCHECKED\n")
        code, said = written(tree, module)
        self.assertEqual(code, 2, said)
        self.assertNotIn("does not check", said)
        self.assertIn("older than its tree", said)

    def test_the_file_written_is_not_the_age_it_is_the_subject(self):
        tree = make_tree(os.path.join(self.top, "tree"))
        module = write(os.path.join(tree, "compiler", "y.hero"), "BROKEN\n", T0 + 200)
        code, said = written(tree, module)
        self.assertEqual(code, 2, said)
        self.assertTrue(said.startswith("compiler/y.hero does not parse"), said)

    def test_a_compiler_newer_than_its_tree_is_read_as_its_verdict(self):
        tree = make_tree(os.path.join(self.top, "tree"), built=T0 + 900)
        write(os.path.join(tree, "compiler", "lexer.hero"), "# moved\n", T0 + 200)
        case = write(os.path.join(tree, "examples", "e.hero"), "BROKEN\n")
        code, said = written(tree, case)
        self.assertEqual(code, 2, said)
        self.assertIn("does not parse", said)
        self.assertNotIn("older than its tree", said)

    def test_an_older_compiler_accepting_a_file_says_nothing(self):
        tree = self.stale()
        case = write(os.path.join(tree, "examples", "e.hero"), "fine\n")
        code, said = written(tree, case)
        self.assertEqual(code, 0, said)
        self.assertEqual(said, "")


class HarnessTree(unittest.TestCase):
    """Defect 348: a harness run's compiler is judged against the tree the run
    stands in, found from the command's own `cd`, never the session's."""

    def setUp(self):
        self.top = fresh("hooks-348-")
        self.trunk = make_tree(os.path.join(self.top, "trunk"))
        self.lane = make_tree(os.path.join(self.trunk, ".claude", "worktrees", "lane"))

    def age(self, tree):
        """`tree`'s compiler made one built from other sources than the tree's:
        its root moved after it was built (panel 222's digest)."""
        write(os.path.join(tree, "compiler", "main.hero"), "function main()\n    return\n# moved\n", T0 + 200)

    def test_a_lane_run_from_a_trunk_session_is_judged_by_the_lane(self):
        self.age(self.trunk)
        said = guard_bash.verdict("cd " + self.lane + " && ./heroes run tests/harness/main.hero -- ./heroes records", self.trunk)
        self.assertIsNone(said)

    def test_an_old_lane_compiler_is_refused_from_a_trunk_session(self):
        self.age(self.lane)
        said = guard_bash.verdict("cd " + self.lane + " && ./heroes run tests/harness/main.hero -- ./heroes records", self.trunk)
        self.assertIsNotNone(said)
        self.assertIn(provenance.tree_sources(self.lane), said)
        self.assertIn(self.lane, said)

    def test_a_relative_cd_moves_the_tree_too(self):
        self.age(self.lane)
        said = guard_bash.verdict("cd .claude/worktrees/lane && ./heroes run tests/harness/main.hero -- ./heroes", self.trunk)
        self.assertIsNotNone(said)

    def test_an_absolute_compiler_is_judged_against_the_tree_the_run_stands_in(self):
        self.age(self.lane)
        heroes = os.path.join(self.lane, "heroes")
        said = guard_bash.verdict("cd " + self.lane + " && " + heroes + " run tests/harness/main.hero -- " + heroes, self.trunk)
        self.assertIsNotNone(said)

    def test_a_harness_named_by_its_absolute_path_is_a_harness_run(self):
        self.age(self.lane)
        harness = os.path.join(self.lane, "tests", "harness", "main.hero")
        said = guard_bash.verdict("./heroes run " + harness + " -- ./heroes", self.lane)
        self.assertIsNotNone(said)

    def test_a_directory_the_text_cannot_tell_gives_no_opinion(self):
        self.age(self.trunk)
        said = guard_bash.verdict('cd "$NOWHERE_SET_348" && ./heroes run tests/harness/main.hero -- ./heroes', self.trunk)
        self.assertIsNone(said)

    def test_a_compiler_newer_than_its_tree_passes(self):
        said = guard_bash.verdict("cd " + self.lane + " && ./heroes run tests/harness/main.hero -- ./heroes", self.trunk)
        self.assertIsNone(said)

    def test_an_old_compiler_in_the_session_tree_is_still_refused(self):
        self.age(self.trunk)
        said = guard_bash.verdict("./heroes run tests/harness/main.hero -- ./heroes", self.trunk)
        self.assertIsNotNone(said)


class Provenance(unittest.TestCase):
    """Panel 222: a harness run's compiler is judged by what it says it was
    compiled from, against the tree's key, never by its file's date. Each test
    is one of the sitting's measured cases, or a coverage it ratified."""

    def setUp(self):
        self.tree = make_tree(os.path.join(fresh("hooks-222-"), "tree"))
        self.run = "./heroes run tests/harness/main.hero -- ./heroes records"

    def test_a_copy_built_before_an_edit_is_refused_whatever_its_date(self):
        write(os.path.join(self.tree, "compiler", "main.hero"), "function main()\n    print(1)\n", T0 + 50)
        date(os.path.join(self.tree, "heroes"), T0 + 10_000)
        said = guard_bash.verdict(self.run, self.tree)
        self.assertIsNotNone(said)
        self.assertIn("keys " + provenance.tree_sources(self.tree), said)

    def test_sources_rewritten_with_the_same_bytes_pass(self):
        main = os.path.join(self.tree, "compiler", "main.hero")
        with open(main, encoding="utf-8") as handle:
            same = handle.read()
        write(main, same, T0 + 10_000)
        self.assertIsNone(guard_bash.verdict(self.run, self.tree))

    def test_a_compiler_that_says_no_sources_is_refused(self):
        os.remove(os.path.join(self.tree, "sources"))
        said = guard_bash.verdict(self.run, self.tree)
        self.assertIsNotNone(said)
        self.assertIn("prints no `sources` line", said)

    def test_a_runtime_edit_is_refused(self):
        write(os.path.join(self.tree, "runtime", "runtime.c"), "/* runtime, moved */\n")
        self.assertIsNotNone(guard_bash.verdict(self.run, self.tree))

    def test_a_runtime_part_edit_is_refused(self):
        write(os.path.join(self.tree, "runtime", "runtime.c"), '#include "parts/a.c"\n')
        write(os.path.join(self.tree, "runtime", "parts", "a.c"), "int a;\n")
        built_from(self.tree)
        self.assertIsNone(guard_bash.verdict(self.run, self.tree))
        write(os.path.join(self.tree, "runtime", "parts", "a.c"), "int b;\n")
        self.assertIsNotNone(guard_bash.verdict(self.run, self.tree))

    def test_a_library_edit_is_refused(self):
        write(os.path.join(self.tree, "compiler", "library_source.hero"), LIBRARY.replace("function x()", "function y()"))
        self.assertIsNotNone(guard_bash.verdict(self.run, self.tree))

    def test_a_module_the_root_reaches_is_covered_and_one_it_does_not_is_not(self):
        write(os.path.join(self.tree, "compiler", "unused.hero"), "function u()\n    return\n")
        self.assertIsNone(guard_bash.verdict(self.run, self.tree))
        write(os.path.join(self.tree, "compiler", "main.hero"), "use sub/used  # the one it reaches\n\nfunction main()\n    return\n")
        write(os.path.join(self.tree, "compiler", "sub", "used.hero"), "function v()\n    return\n")
        built_from(self.tree)
        self.assertIsNone(guard_bash.verdict(self.run, self.tree))
        write(os.path.join(self.tree, "compiler", "sub", "used.hero"), "function w()\n    return\n")
        self.assertIsNotNone(guard_bash.verdict(self.run, self.tree))

    def test_the_refusal_names_both_keys_the_stages_and_the_arbiter(self):
        said_before = provenance.compiler_said(os.path.join(self.tree, "heroes"), self.tree)[0]
        write(os.path.join(self.tree, "compiler", "main.hero"), "function main()\n    print(2)\n")
        said = guard_bash.verdict(self.run, self.tree)
        self.assertIn("compiled from sources " + said_before, said)
        self.assertIn("keys " + provenance.tree_sources(self.tree), said)
        self.assertIn("./heroes build compiler/main.hero -o heroes-next", said)
        self.assertIn("build compiler/main.hero --emit-c", said)
        self.assertIn("the mirror is the one that is wrong", said)

    def test_a_tree_the_mirror_cannot_key_is_refused_with_the_arbiter(self):
        with open(os.path.join(self.tree, "compiler", "main.hero"), "wb") as handle:
            handle.write(b"function main()\n    print(\"\xff\")\n")
        said = guard_bash.verdict(self.run, self.tree)
        self.assertIn("is not UTF-8", said)
        self.assertIn("build compiler/main.hero --emit-c", said)


class Digest(unittest.TestCase):
    """The mirror's key is `cli/digest.hero`'s, computed a chunk at a time:
    held here to the recurrence the compiler runs byte by byte."""

    @staticmethod
    def by_byte(data):
        a = b = 0
        for v in data:
            a = (a * 131 + v) % provenance.M
            b = (b * 137 + v) % provenance.M
        return "%08x%08x" % (a, b)

    def test_every_length_about_a_chunk_keys_as_the_recurrence_does(self):
        n = provenance.CHUNK
        for size in (0, 1, 2, n - 1, n, n + 1, 3 * n + 7):
            data = bytes((i * 97 + 13) % 256 for i in range(size))
            self.assertEqual(provenance.digest(data), self.by_byte(data), size)

    def test_a_use_line_is_read_as_the_compiler_reads_its_tokens(self):
        text = "use a\nuse sub/helper  # a comment\nuse x/y as z\n  use indented\nuser = 1\n# use not\nuse a / b\nuse\n"
        self.assertEqual(provenance.uses_of(text), ["a", "sub/helper", "x/y", "indented", "a"])

    def test_a_string_literal_reads_the_seven_escapes(self):
        self.assertEqual(provenance.unescaped('a\\n\\t\\r\\\\\\"\\\'\\u{e9}', "x"), "a\n\t\r\\\"'\u00e9")
        with self.assertRaises(provenance.Unmirrored):
            provenance.unescaped("\\q", "x")


class MirrorHeldToCompiler(unittest.TestCase):
    """Panel 222's R2: the mirror is held to a real compiler, this tree's own,
    over a program whose `use` lines take every spelling the language writes:
    a name, a path, a path behind a comment, a path under another name, and a
    nested module's own `use`, resolved from the root's directory."""

    PROGRAM = {
        "main.hero": "use a\nuse sub/helper  # the helper\nuse sub/x as y\n\nfunction main()\n    print(a.one() + helper.two() + y.three())\n",
        "a.hero": "function one() -> i64\n    return 1\n",
        "sub/helper.hero": "use sub/deep\n\nfunction two() -> i64\n    return deep.four() - 2\n",
        "sub/deep.hero": "function four() -> i64\n    return 4\n",
        "sub/x.hero": "function three() -> i64\n    return 3\n",
    }

    def test_the_mirror_keys_a_program_as_the_compiler_writes_it(self):
        tree = os.path.dirname(os.path.dirname(HOOKS))
        compiler = os.path.join(tree, "heroes")
        if not os.access(compiler, os.X_OK) or provenance.compiler_said(compiler, tree)[0] is None:
            self.skipTest("no compiler of this tree that prints its sources: build it to hold the mirror to it")
        top = fresh("hooks-222-held-")
        for rel, text in self.PROGRAM.items():
            write(os.path.join(top, rel), text)
        env = dict(os.environ, HEROES_RUNTIME=os.path.join(tree, "runtime"))
        done = subprocess.run([compiler, "build", "main.hero", "--emit-c"], cwd=top, env=env, capture_output=True, text=True, timeout=300)
        self.assertEqual(done.returncode, 0, done.stderr)
        head = 'hero_program_sources(void) { return hero_str_from_bytes("'
        at = done.stdout.find(head)
        self.assertGreaterEqual(at, 0, "the program's C carries no key")
        written = done.stdout[at + len(head):at + len(head) + 16]
        mirrored = provenance.sources_key(
            os.path.join(top, "main.hero"),
            os.path.join(tree, provenance.trees.compiler_dir(tree), "library_source.hero"),
            os.path.join(tree, "runtime"),
        )
        self.assertEqual(
            mirrored, written,
            "the mirror and " + compiler + " key one program apart; the compiler is the arbiter, unless it "
            "was built from another library than the tree's (`--version`'s line against its own `--emit-c`)",
        )


class CommitTree(unittest.TestCase):
    """Defect 287: the staged-file check reads the index of the tree the commit
    runs in, `git -C` or the command's `cd`, never the session's."""

    def setUp(self):
        self.top = fresh("hooks-287-")
        self.trunk = make_tree(os.path.join(self.top, "trunk"), repo=True)
        self.lane = make_lane(self.trunk, "lane")

    def test_a_lane_commit_after_cd_reads_the_lane_index(self):
        staged(self.lane, "examples/x.hero", "BROKEN\n")
        said = guard_bash.verdict("cd " + self.lane + " && git commit -F m -- examples/x.hero", self.trunk)
        self.assertIsNotNone(said)
        self.assertIn("examples/x.hero does not parse", said)
        self.assertIn(self.lane + "|fmt examples/x.hero", calls(self.lane))
        self.assertEqual(calls(self.trunk), [])

    def test_a_lane_commit_by_git_c_reads_the_lane_index(self):
        staged(self.lane, "examples/x.hero", "UNCANONICAL\n")
        said = guard_bash.verdict("git -C " + self.lane + " commit -F m -- examples/x.hero", self.trunk)
        self.assertIsNotNone(said)
        self.assertIn("examples/x.hero is not canonical", said)

    def test_the_session_index_does_not_refuse_a_lane_commit(self):
        staged(self.trunk, "examples/t.hero", "BROKEN\n")
        said = guard_bash.verdict("cd " + self.lane + " && git commit -F m -- examples/y.hero", self.trunk)
        self.assertIsNone(said)

    def test_a_commit_from_a_subdirectory_reads_the_whole_index(self):
        staged(self.lane, "compiler/x.hero", "BROKEN\n")
        staged(self.lane, "examples/z.hero", "BROKEN\n")
        said = guard_bash.verdict("cd " + os.path.join(self.lane, "compiler") + " && git commit -F m -- x.hero", self.trunk)
        self.assertIsNotNone(said)
        self.assertIn("compiler/x.hero does not parse", said)
        self.assertIn("examples/z.hero does not parse", said)

    def test_an_older_compiler_refusing_a_staged_file_is_told_as_its_age(self):
        write(os.path.join(self.lane, "compiler", "lexer.hero"), "# moved\n", T0 + 200)
        staged(self.lane, "examples/x.hero", "BROKEN\n")
        said = guard_bash.verdict("cd " + self.lane + " && git commit -F m -- examples/x.hero", self.trunk)
        self.assertIsNotNone(said)
        self.assertNotIn("does not parse", said)
        self.assertIn("older than", said)
        self.assertIn("compiler/lexer.hero", said)

    def test_a_canonical_staged_file_passes(self):
        staged(self.lane, "examples/x.hero", "fine\n")
        said = guard_bash.verdict("cd " + self.lane + " && git commit -F m -- examples/x.hero", self.trunk)
        self.assertIsNone(said)


class Carried(unittest.TestCase):
    """Defect 515: what a commit carries is judged, not the index's list. A
    pathspec commit takes each named file as the working tree holds it,
    staged or not; a commit of the whole index takes each file as the index
    holds it; each witnessed against what git then commits."""

    def setUp(self):
        self.top = fresh("hooks-515-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        staged(self.tree, "examples/x.hero", "fine\n")
        staged(self.tree, "compiler/big.hero", "x\n" * 10)
        git(self.tree, "commit", "-q", "-m", "x", "--", "examples/x.hero", "compiler/big.hero")

    def said(self, command, cwd=None):
        return guard_bash.verdict(command, cwd or self.tree)

    def test_a_file_never_staged_is_judged_when_its_path_is_committed(self):
        write(os.path.join(self.tree, "examples", "x.hero"), "BROKEN\n")
        for command in ("git commit -F m -- examples/x.hero", "git commit -F m -- examples", "git commit -F m -- 'examples/*.hero'",
                        "git commit -F m -- examples/*.hero", "git commit -F m -- examples/x.hero $more", "cd examples && git commit -F m -- x.hero",
                        "git commit --amend -F m -- examples/x.hero"):
            said = self.said(command)
            self.assertIsNotNone(said, command)
            self.assertIn("examples/x.hero does not parse", said)
            self.assertNotIn("as the index holds it", said)
        self.assertIsNone(self.said("git commit -F m -- compiler"))

    def test_a_module_over_its_ceiling_and_never_staged_is_told_so(self):
        write(os.path.join(self.tree, "compiler", "big.hero"), "x\n" * 301)
        said = self.said("git commit -F m -- compiler/big.hero")
        self.assertIsNotNone(said)
        self.assertIn("compiler/big.hero: 301 lines of code", said)
        self.assertIsNotNone(self.said("cd compiler && git commit -F m -- big.hero"))

    def test_a_path_committed_is_judged_as_the_working_tree_holds_it(self):
        staged(self.tree, "examples/x.hero", "BROKEN\n")
        write(os.path.join(self.tree, "examples", "x.hero"), "fine again\n")
        self.assertIsNone(self.said("git commit -F m -- examples/x.hero"))
        git(self.tree, "commit", "-q", "-m", "x", "--", "examples/x.hero")
        self.assertEqual(git(self.tree, "show", "HEAD:examples/x.hero").stdout, "fine again\n")

    def test_a_version_the_index_alone_holds_of_a_named_path_is_not_judged(self):
        """The path is named, so git takes the working tree's: HEAD's own
        text, or the file's removal, and drops what the index held."""
        x = os.path.join(self.tree, "examples", "x.hero")
        staged(self.tree, "examples/x.hero", "BROKEN\n")
        staged(self.tree, "compiler/big.hero", "x\n" * 301)
        write(x, "fine\n")
        write(os.path.join(self.tree, "compiler", "big.hero"), "x\n" * 10)
        staged(self.tree, "a.txt", "a\n")
        both = "examples/x.hero compiler/big.hero a.txt"
        for command in ("git commit -F m -- " + both, "git commit -F m -- examples compiler a.txt", "git commit --amend -F m -- " + both,
                        "git commit -F m -- 'examples/*.hero' 'compiler/*.hero' a.txt",
                        "cd examples && git commit -F m -- x.hero ../compiler/big.hero ../a.txt"):
            self.assertIsNone(self.said(command), command)
        # Not named, or named by what the shell has still to say, the
        # index's version is judged as before.
        for command in ("git commit -F m -- a.txt compiler", "git commit -F m -- a.txt compiler $more"):
            self.assertIn("examples/x.hero does not parse as the index holds it", self.said(command) or "", command)
        self.assertIn("compiler/big.hero: 301 lines of code", self.said("git commit -F m -- a.txt examples") or "")
        os.remove(x)
        self.assertIsNone(self.said("git commit -F m -- " + both))
        git(self.tree, "commit", "-q", "-m", "x", "--", *both.split())
        self.assertEqual(git(self.tree, "diff", "--name-status", "HEAD^", "HEAD").stdout.split(), ["A", "a.txt", "D", "examples/x.hero"])
        self.assertEqual(git(self.tree, "diff", "--cached", "--name-only").stdout, "")

    def test_a_file_the_index_alone_adds_is_not_judged_where_its_path_is_named(self):
        staged(self.tree, "examples/new.hero", "BROKEN\n")
        os.remove(os.path.join(self.tree, "examples", "new.hero"))
        write(os.path.join(self.tree, "examples", "x.hero"), "fine, edited\n")
        self.assertIsNone(self.said("git commit -F m -- examples"))
        git(self.tree, "commit", "-q", "-m", "x", "--", "examples")
        self.assertEqual(git(self.tree, "diff", "--name-only", "HEAD^", "HEAD").stdout.split(), ["examples/x.hero"])

    def test_a_staged_file_beside_the_paths_is_judged_as_the_index_holds_it(self):
        merging(self.tree, ("examples/y.hero", "other\n"), ("compiler/big.hero", "x\n" * 9))
        staged(self.tree, "examples/y.hero", "UNCANONICAL\n")
        write(os.path.join(self.tree, "examples", "y.hero"), "fine\n")
        said = self.said("git commit -i -F m -- compiler/big.hero")
        self.assertIsNotNone(said)
        self.assertIn("examples/y.hero is not canonical as the index holds it", said)
        staged(self.tree, "compiler/big.hero", "x\n" * 301)
        write(os.path.join(self.tree, "compiler", "big.hero"), "x\n")
        said = self.said("git commit -i -F m -- examples/x.hero")
        self.assertIn("compiler/big.hero: 301 lines of code in the version the index holds", said)
        write(os.path.join(self.tree, "examples", "x.hero"), "BROKEN\n")
        self.assertIn("examples/x.hero does not parse\n", self.said("git commit -i -F m -- examples/x.hero"))

    def test_a_merge_concluded_takes_the_index_and_is_judged_by_it(self):
        write(os.path.join(self.tree, "a.txt"), "a\n")
        git(self.tree, "add", "--", "a.txt")
        git(self.tree, "commit", "-q", "-m", "a", "--", "a.txt")
        git(self.tree, "checkout", "-q", "-b", "other")
        write(os.path.join(self.tree, "a.txt"), "a other\n")
        staged(self.tree, "examples/y.hero", "fine\n")
        git(self.tree, "commit", "-q", "-m", "o", "--", "a.txt", "examples/y.hero")
        git(self.tree, "checkout", "-q", "main")
        write(os.path.join(self.tree, "a.txt"), "a main\n")
        git(self.tree, "commit", "-q", "-m", "m", "--", "a.txt")
        self.assertNotEqual(git(self.tree, "merge", "other", check=False).returncode, 0)
        staged(self.tree, "a.txt", "a resolved\n")
        write(os.path.join(self.tree, "examples", "y.hero"), "BROKEN\n")
        self.assertIsNone(self.said("git merge --continue"))
        staged(self.tree, "examples/y.hero", "BROKEN\n")
        write(os.path.join(self.tree, "examples", "y.hero"), "fine\n")
        for command in ("git merge --continue", "git commit --no-edit"):
            self.assertIn("examples/y.hero does not parse as the index holds it", self.said(command), command)
        git(self.tree, "commit", "-q", "--no-edit")
        self.assertEqual(git(self.tree, "show", "HEAD:examples/y.hero").stdout, "BROKEN\n")

    def test_a_marked_case_staged_unlike_its_working_tree_is_left_to_the_gate(self):
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)
        staged(self.tree, "tests/golden/check/w.expected", "x\n")
        staged(self.tree, "tests/golden/check/w.hero", "BROKEN  #~ unknown_escape\n")
        write(os.path.join(self.tree, "tests", "golden", "check", "w.hero"), "BROKEN  #~ unknown_escape, edited\n")
        self.assertIsNone(self.said("git commit -F m -- examples/x.hero"))
        self.assertEqual(runs(self.tree), [])

    def test_a_path_deleted_from_the_working_tree_is_not_judged(self):
        os.remove(os.path.join(self.tree, "examples", "x.hero"))
        self.assertIsNone(self.said("git commit -F m -- examples/x.hero"))

    def test_a_first_commit_reads_what_git_knows_under_the_paths(self):
        fresh_tree = os.path.join(self.top, "first")
        for part, text in (("seed/heroes.c", "/* seed */\n"), ("compiler/main.hero", "function main()\n    return\n"), ("runtime/runtime.c", "/* runtime */\n")):
            write(os.path.join(fresh_tree, part), text, T0)
        heroes = write(os.path.join(fresh_tree, "heroes"), FAKE)
        os.chmod(heroes, 0o755)
        date(heroes, T0 + 100)
        git(fresh_tree, "init", "-q", "-b", "main", ".")
        staged(fresh_tree, "examples/z.hero", "fine\n")
        write(os.path.join(fresh_tree, "examples", "z.hero"), "BROKEN\n")
        said = guard_bash.verdict("git commit -F m -- examples/z.hero", fresh_tree)
        self.assertIsNotNone(said)
        self.assertIn("examples/z.hero does not parse", said)


class SameLine(unittest.TestCase):
    """Defect 2380: the guard reads the files and the index before the line
    runs, so a command ahead of the commit on its line that stages or writes a
    file put it into the commit unjudged. A commit is refused behind anything
    but a command that writes neither (`ahead.py`); each shape witnessed
    against what git commits when the line runs."""

    def setUp(self):
        self.top = fresh("hooks-2380-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        staged(self.tree, "examples/x.hero", "fine\n")
        git(self.tree, "commit", "-q", "-m", "x", "--", "examples/x.hero")
        write(os.path.join(self.tree, "m"), "message\n")

    def said(self, command):
        return guard_bash.verdict(command, self.tree)

    def ran(self, command):
        subprocess.run(["/bin/sh", "-c", command], cwd=self.tree, env=GIT_ENV, capture_output=True, text=True)

    def ahead_of(self, command, writer):
        said = self.said(command)
        self.assertIsNotNone(said, command)
        self.assertIn("`" + writer + "` runs before `", said)
        self.assertIn("defect 2380", said)
        return said

    def test_the_issue_s_shape_is_refused_and_would_have_committed_what_does_not_parse(self):
        write(os.path.join(self.tree, "tests", "golden", "full", "zz.case", "main.hero"), "function main()\nBROKEN (\n")
        line = "git add -- tests/golden/full/zz.case && git commit -q -F m -- tests/golden/full/zz.case"
        self.ahead_of(line, "git add -- tests/golden/full/zz.case")
        self.ran(line)
        self.assertIn("BROKEN", git(self.tree, "show", "HEAD:tests/golden/full/zz.case/main.hero").stdout)

    def test_run_as_two_commands_the_same_commit_is_judged_by_what_it_carries(self):
        write(os.path.join(self.tree, "tests", "golden", "full", "zz.case", "main.hero"), "BROKEN (\n")
        self.assertIsNone(self.said("git add -- tests/golden/full/zz.case"))
        git(self.tree, "add", "--", "tests/golden/full/zz.case")
        said = self.said("git commit -q -F m -- tests/golden/full/zz.case")
        self.assertIn("tests/golden/full/zz.case/main.hero does not parse", said)
        self.assertNotIn("defect 2380", said)

    def test_a_file_added_and_its_directory_committed(self):
        write(os.path.join(self.tree, "examples", "new", "a.hero"), "BROKEN\n")
        line = "git add -- examples/new/a.hero && git commit -q -F m -- examples/new"
        self.ahead_of(line, "git add -- examples/new/a.hero")
        self.ran(line)
        self.assertEqual(git(self.tree, "show", "HEAD:examples/new/a.hero").stdout, "BROKEN\n")

    def test_an_intent_to_add(self):
        write(os.path.join(self.tree, "examples", "n.hero"), "BROKEN\n")
        for line in ("git add -N -- examples/n.hero && git commit -q -F m -- examples/n.hero",
                     "git add --intent-to-add examples/n.hero && git commit -q -F m -- examples"):
            self.assertIn("defect 2380", self.said(line), line)
        self.ran("git add -N -- examples/n.hero && git commit -q -F m -- examples/n.hero")
        self.assertEqual(git(self.tree, "show", "HEAD:examples/n.hero").stdout, "BROKEN\n")

    def test_an_add_through_a_semicolon_an_or_a_pipe_or_a_subshell(self):
        write(os.path.join(self.tree, "examples", "s.hero"), "BROKEN\n")
        for line in ("git add -- examples/s.hero ; git commit -q -F m -- examples/s.hero",
                     "git add -- examples/s.hero || git commit -q -F m -- examples/s.hero",
                     "git add --ignore-errors -- examples/s.hero examples/u.hero || git commit -q -F m -- examples",
                     "(git add -- examples/s.hero) && git commit -q -F m -- examples/s.hero",
                     "git add -- examples/s.hero\ngit commit -q -F m -- examples/s.hero",
                     "git stage -- examples/s.hero && git commit -q -F m -- examples/s.hero",
                     "git -C examples add s.hero && git -C examples commit -q -F ../m -- s.hero",
                     "cd examples && git add -- s.hero && git commit -q -F ../m -- s.hero"):
            self.assertIn("defect 2380", self.said(line), line)
        # `--ignore-errors` stages what it can read and exits 1 on a file it
        # cannot, so `||` runs the commit with the other file staged (a path
        # that matches nothing is fatal instead, exit 128, and stages nothing).
        unreadable = write(os.path.join(self.tree, "examples", "u.hero"), "fine\n")
        os.chmod(unreadable, 0)
        self.addCleanup(os.chmod, unreadable, 0o644)
        self.ran("git add --ignore-errors -- examples/s.hero examples/u.hero || git commit -q -F m -- examples")
        self.assertEqual(git(self.tree, "show", "HEAD:examples/s.hero").stdout, "BROKEN\n")

    def test_a_commit_of_a_path_the_add_did_not_name(self):
        # Two commands judge every staged file, so one line does too.
        write(os.path.join(self.tree, "examples", "a.hero"), "BROKEN\n")
        write(os.path.join(self.tree, "examples", "b.hero"), "fine\n")
        self.assertIn("defect 2380", self.said("git add -- examples/a.hero examples/b.hero && git commit -q -F m -- examples/b.hero"))
        git(self.tree, "add", "--", "examples/a.hero", "examples/b.hero")
        self.assertIn("examples/a.hero does not parse", self.said("git commit -q -F m -- examples/b.hero"))

    def test_a_file_written_ahead_of_the_commit(self):
        write(os.path.join(self.tree, "broken.txt"), "BROKEN\n")
        for line, writer in (("printf 'BROKEN\\n' > examples/x.hero && git commit -q -F m -- examples/x.hero", "printf 'BROKEN\\n' > examples/x.hero"),
                             ("echo BROKEN >>examples/x.hero; git commit -q -F m -- examples/x.hero", "echo BROKEN >>examples/x.hero"),
                             ("cp broken.txt examples/x.hero && git commit -q -F m -- examples/x.hero", "cp broken.txt examples/x.hero"),
                             ("git checkout HEAD -- m && cp broken.txt examples/x.hero; git commit -q -F m -- examples", "git checkout HEAD -- m"),
                             ("git diff --output=examples/x.hero && git commit -q -F m -- examples", "git diff --output=examples/x.hero"),
                             ("bash -c 'cp broken.txt examples/x.hero' && git commit -q -F m -- examples", "bash -c 'cp broken.txt examples/x.hero'")):
            self.ahead_of(line, writer)
        self.ran("cp broken.txt examples/x.hero && git commit -q -F m -- examples/x.hero")
        self.assertEqual(git(self.tree, "show", "HEAD:examples/x.hero").stdout, "BROKEN\n")

    def test_what_the_commit_s_own_words_substitute_and_a_shell_s_line(self):
        write(os.path.join(self.tree, "examples", "y.hero"), "BROKEN\n")
        self.assertIn("defect 2380", self.said("git commit -q -m \"$(git add -- examples/y.hero; echo m)\" -- examples/y.hero"))
        self.assertIn("defect 2380", self.said("bash -c 'git add -- examples/y.hero && git commit -q -F m -- examples/y.hero'"))
        git(self.tree, "config", "alias.ci", "commit")
        self.assertIn("defect 2380", self.said("git add -- examples/y.hero && git ci -q -F m -- examples/y.hero"))

    def test_a_conclusion_judged_by_its_index_is_held_the_same(self):
        for line in ("git add -- a.txt && git merge --continue", "git add -- a.txt && git cherry-pick --continue",
                     "git add -- a.txt; git rebase --cont", "git add -- a.txt && git am -r"):
            self.assertIn("defect 2380", self.said(line), line)

    def test_what_writes_neither_passes(self):
        write(os.path.join(self.tree, "examples", "x.hero"), "fine, edited\n")
        for line in ("cd examples && git commit -q -F ../m -- x.hero", "pushd examples && git commit -q -F ../m -- x.hero",
                     "git status --short && git commit -q -F m -- examples/x.hero",
                     "git diff --stat -- examples && git log --oneline -1 && git commit -q -F m -- examples/x.hero",
                     "cat m | git commit -q -F - -- examples/x.hero", "printf 'm\\n' | git commit -q -F - -- examples/x.hero",
                     "echo go >/dev/null 2>&1 && git commit -q -F m -- examples/x.hero", "true; git commit -q -F m -- examples/x.hero",
                     "X=1; git commit -q -F m -- examples/x.hero", "ls examples && wc -l m >&2 && git commit -q -F m -- examples/x.hero",
                     "git commit -q -m \"$(cat <<'EOF'\nA message; with && and > inside\nEOF\n)\" -- examples/x.hero",
                     "git commit -q -F m -- examples/x.hero && git add -- examples/x.hero",
                     "echo \"a > b\" && git commit -q -F m -- examples/x.hero"):
            self.assertIsNone(self.said(line), line)

    def test_an_alias_of_a_reading_verb_is_not_read_as_one(self):
        git(self.tree, "config", "alias.st", "status")
        self.assertIn("defect 2380", self.said("git st && git commit -q -F m -- examples/x.hero"))


class StageIsAdd(unittest.TestCase):
    """Found beside defect 2380: `git stage` is git's other name for `git
    add`, and `git stage -A` and `git stage .` went past the hard stops'
    refusal of the whole tree. Witnessed against what git stages."""

    def setUp(self):
        self.top = fresh("hooks-stage-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        write(os.path.join(self.tree, "other.txt"), "a peer's work\n")

    def test_every_spelling_of_the_whole_tree_is_refused(self):
        for command in ("git stage -A", "git stage --all", "git stage -u", "git stage --update", "git stage .",
                        "env X=1 git stage -A", "git -C . stage -A", "bash -c 'git stage -A'"):
            said = guard_bash.verdict(command, self.tree)
            self.assertIsNotNone(said, command)
            self.assertIn("`git stage", said, command)
        self.assertIn("`git add` with -A", guard_bash.verdict("git add -A", self.tree))

    def test_what_git_stage_a_stages_is_the_whole_tree(self):
        git(self.tree, "stage", "-A")
        self.assertIn("other.txt", git(self.tree, "diff", "--cached", "--name-only").stdout.split())

    def test_a_file_named_to_git_stage_passes(self):
        self.assertIsNone(guard_bash.verdict("git stage -- other.txt", self.tree))


class Ahead(unittest.TestCase):
    """`ahead.redirected`: the file an output redirection writes, read outside
    quotes, a descriptor and `/dev/null` writing none."""

    def test_the_redirections_that_write_a_file(self):
        import ahead

        for segment, target in (("echo a > f", "f"), ("echo a>f", "f"), ("echo a >> log", "log"), ("echo a >| f", "f"),
                                ("echo a &>log", "log"), ("echo a 2>err", "err"), ("echo a >&out", "out"),
                                ("echo a > 'my file'", "my file"), ("cat <> f", "f"), ("tee >(cat)", ">("),
                                ("echo a 2>/dev/null > f", "f"), ("echo a >", ">")):
            self.assertEqual(ahead.redirected(segment), target, segment)

    def test_the_redirections_that_write_none(self):
        import ahead

        for segment in ("echo a", "echo 'a > b'", "echo \"a > b\"", "echo a \\> b", "echo a 2>&1", "echo a >&2",
                        "echo a 2>/dev/null", "echo a &>/dev/null", "echo a >&-", "cat <<'EOF'", "echo $((1 > 0))",
                        "cat < m"):
            self.assertIsNone(ahead.redirected(segment), segment)


def conflicted(tree, op, extra=None):
    """`tree` stopped in a conflicted `op`, `merge` or `cherry-pick`, of a
    branch that changed `a.txt` and `b.txt`, both resolved and staged; and
    `extra`, a file the operation never touched, staged beside them."""
    write(os.path.join(tree, "a.txt"), "a\n")
    write(os.path.join(tree, "b.txt"), "b\n")
    git(tree, "add", "--", "a.txt", "b.txt")
    git(tree, "commit", "-q", "-m", "ab", "--", "a.txt", "b.txt")
    git(tree, "checkout", "-q", "-b", "other")
    write(os.path.join(tree, "a.txt"), "a other\n")
    write(os.path.join(tree, "b.txt"), "b other\n")
    git(tree, "commit", "-q", "-m", "other", "--", "a.txt", "b.txt")
    git(tree, "checkout", "-q", "main")
    write(os.path.join(tree, "a.txt"), "a main\n")
    git(tree, "commit", "-q", "-m", "main", "--", "a.txt")
    stopped = git(tree, op, "other", check=False)
    assert stopped.returncode != 0, stopped.stdout + stopped.stderr
    staged(tree, "a.txt", "a resolved\n")
    git(tree, "add", "--", "b.txt")
    if extra is not None:
        staged(tree, extra, "not the operation's\n")


class Pathspec(unittest.TestCase):
    """Defect 403: a commit whose `--` limits nothing, and an operation
    concluded with the whole index, are refused; the routes that limit it are
    not."""

    def setUp(self):
        self.top = fresh("hooks-403-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)

    def refused(self, command):
        said = guard_bash.verdict(command, self.tree)
        self.assertIsNotNone(said, command)
        return said

    def passed(self, command):
        said = guard_bash.verdict(command, self.tree)
        self.assertIsNone(said, command)

    def test_a_dash_dash_with_no_path_is_refused(self):
        said = self.refused("git commit -F m --")
        self.assertIn("names no path", said)

    def test_a_path_list_of_expansions_alone_is_refused(self):
        said = self.refused('git commit -F m -- "${paths[@]}"')
        self.assertIn("expansion", said)
        self.refused("git commit -F m -- $(cat list.txt)")

    def test_a_path_list_with_a_word_in_it_passes(self):
        self.passed("git commit -F m -- examples/a.hero $more")

    def test_amending_the_message_alone_passes(self):
        self.passed("git commit --amend --only -m better --")

    def test_a_pathspec_naming_the_whole_tree_is_refused(self):
        self.assertIn("whole tree", self.refused("git commit -m x -- ."))
        self.refused("git commit -m x -- :/")
        self.refused("git commit -m x -- " + self.tree)
        self.refused("cd compiler && git commit -m x -- ..")
        self.passed("git commit -m x -- compiler/")

    def test_a_merge_concluded_with_a_file_it_did_not_bring_is_refused(self):
        conflicted(self.tree, "merge", extra="c.txt")
        said = self.refused("GIT_EDITOR=true git merge --continue")
        self.assertIn("c.txt", said)
        self.assertNotIn("a.txt", said)
        self.refused("git commit --no-edit")

    def test_a_merge_concluded_with_its_own_files_passes(self):
        conflicted(self.tree, "merge")
        self.passed("GIT_EDITOR=true git merge --continue")
        self.passed("git commit --no-edit")

    def test_a_bare_commit_outside_a_merge_is_still_refused(self):
        self.refused("git commit -m x")

    def test_a_cherry_pick_concluded_with_a_file_it_did_not_bring_is_refused(self):
        conflicted(self.tree, "cherry-pick", extra="c.txt")
        said = self.refused("git cherry-pick --continue")
        self.assertIn("c.txt", said)

    def test_a_commit_inside_a_shell_script_is_read(self):
        self.refused("bash -c 'git commit -F m --'")
        self.refused("sh -c \"cd x && git add -A\"")

    def test_a_command_behind_an_assignment_or_a_wrapper_is_read(self):
        self.refused("env X=1 git add -A")
        self.refused("caffeinate -i git add .")
        self.refused("/usr/bin/time -p git commit -m x")
        self.refused("timeout 30 git stash")

    def test_the_rules_read_on_the_words_as_written_still_fire(self):
        self.refused("UPDATE_GOLDEN=1 ./heroes run tests/harness/main.hero -- ./heroes check")
        self.refused("env")
        self.passed("env FOO=1 ls")
        self.passed("git -C . add CLAUDE.md")

    def test_the_anthropic_key_reaches_the_token_count_and_nothing_else(self):
        """Defect 670: the endpoint had only to appear somewhere in the
        segment, so a request to another one carrying its words passed."""
        count = "https://api.anthropic.com/v1/messages/count_tokens"
        self.passed("curl -s " + count + " -d @body.json")
        self.passed("curl -s '" + count + "?beta=true' -d @body.json")
        self.passed("grep -rn api.anthropic.com .claude/")
        self.refused("curl -s https://api.anthropic.com/v1/messages -d @body.json")
        self.refused("curl -s https://api.anthropic.com/v1/messages -d '{\"note\": \"/v1/messages/count_tokens\"}'")
        self.refused("curl -s https://api.anthropic.com/v1/messages " + count)
        self.refused("curl -s " + count + " https://api.anthropic.com/v1/organizations")
        self.refused("curl -s https://api.anthropic.com:443/v1/messages")
        self.refused("curl -s https://api.anthropic.com.example.org/v1/messages/count_tokens")
        self.refused("curl -s https://API.ANTHROPIC.COM/v1/messages")
        self.refused("curl -s " + count + "x")
        self.refused("python3 -c \"import urllib.request; urllib.request.urlopen('https://api.anthropic.com/v1/messages')\"")


class CommitWords(unittest.TestCase):
    """The words after `git commit` are read as git reads them
    (`commit_words.py`, 2026-12-24): a value is no option, a path ahead of the
    `--` is a path, a redirection is the shell's, and the last of two options
    that contradict each other holds. Each line is judged and then run, so
    what the guard says is held to what git carries: `a.txt` is this
    conversation's, `b.txt` a peer's, staged, and `c.txt` a peer's edit."""

    def setUp(self):
        self.top = fresh("hooks-words-")
        self.made = 0

    def tree(self):
        self.made += 1
        tree = make_tree(os.path.join(self.top, "t" + str(self.made)), repo=True)
        for name in ("a.txt", "b.txt", "c.txt"):
            staged(tree, name, name + "\n")
        git(tree, "commit", "-q", "-m", "abc", "--", "a.txt", "b.txt", "c.txt")
        write(os.path.join(tree, "a.txt"), "a mine\n")
        staged(tree, "b.txt", "a peer's, staged\n")
        write(os.path.join(tree, "c.txt"), "a peer's, unstaged\n")
        for name, text in (("m", "message\n"), ("empty", ""), ("list", "a.txt\n")):
            write(os.path.join(tree, name), text)
        return tree

    def judged(self, line):
        """(what the guard says of `line`, the files its commit carries), a
        few `y` on its standard input for a line that picks hunks."""
        tree = self.tree()
        said = guard_bash.verdict(line, tree)
        before = git(tree, "rev-parse", "HEAD").stdout.strip()
        subprocess.run(["/bin/sh", "-c", line], cwd=tree, env=dict(GIT_ENV, GIT_EDITOR="true"), input=b"y\n" * 4, capture_output=True, timeout=60)
        return said, git(tree, "diff", "--name-only", before, "HEAD").stdout.split()

    def test_a_line_that_carries_a_peer_s_file_is_refused(self):
        for line, words in (
            ("git commit . -m x -- a.txt", "names the whole tree"),
            ("git commit -F m -- 2>&1", "names no path"),
            ("git commit -F m -- > log", "names no path"),
            ("git commit -F m -- $nothing 2>&1", "is an expansion"),
            ("git commit --amend -mo --", "names no path"),
            ("git commit --amend -m --only --", "names no path"),
            ("git commit --amend -o --no-only -m x --", "names no path"),
            ("git commit -m --", "with no `--` takes the WHOLE index"),
            ("git commit -am x", "`git commit -a`"),
            ("git commit --all -m x", "`git commit -a`"),
            ("git commit --pathspec-from-file=empty -m x --", "a file this guard does not read"),
        ):
            said, carried = self.judged(line)
            self.assertTrue({"b.txt", "c.txt"} & set(carried), line)
            self.assertIn(words, said or "", line)

    def test_a_line_that_carries_its_own_path_alone_passes(self):
        for line in (
            "git commit -m x -- a.txt",
            "git commit -ma -- a.txt",
            "git commit -m'fix a thing' -- a.txt",
            "git commit -qm --all -- a.txt",
            "git commit --message -a -- a.txt",
            "git commit -m x a.txt --",
            "git commit --onl -m x -- a.txt",
            "git commit -F m -- a.txt>log",
            "git commit -F m > log 2>&1 -- a.txt",
            "git commit -uno -m x -- a.txt",
        ):
            said, carried = self.judged(line)
            self.assertEqual(carried, ["a.txt"], line)
            self.assertIsNone(said, line)

    def test_amending_the_message_alone_passes_by_any_name_git_takes(self):
        for line in ("git commit --amend -o -m x --", "git commit --am --onl -m x --", "git commit --amend --no-only -om x --"):
            said, carried = self.judged(line)
            self.assertEqual(carried, [], line)
            self.assertIsNone(said, line)

    def test_a_path_with_no_dash_dash_is_told_what_is_so(self):
        for line in ("git commit -m x a.txt", "git commit -m x --end-of-options a.txt", "git commit -m -- a.txt"):
            said, carried = self.judged(line)
            self.assertEqual(carried, ["a.txt"], line)
            self.assertIn("names a path, a.txt, with no `--` ahead of it", said or "", line)
            self.assertNotIn("WHOLE index", said, line)

    def test_a_path_ahead_of_the_dash_dash_is_judged_as_one_behind_it(self):
        tree = self.tree()
        staged(tree, "examples/x.hero", "fine\n")
        git(tree, "commit", "-q", "-m", "x", "--", "examples/x.hero")
        write(os.path.join(tree, "examples", "x.hero"), "BROKEN\n")
        for line in ("git commit examples/x.hero -m x -- a.txt", "git commit -F m -- examples/x.hero>log"):
            self.assertIn("examples/x.hero does not parse", guard_bash.verdict(line, tree) or "", line)

    def test_the_options_are_git_s_own(self):
        import commit_words

        said = git(self.tree(), "commit", "--git-completion-helper-all").stdout.split()
        said = [word[2:] for word in said if word != "--"]
        self.assertIn("include", said)
        for word in said:
            name = word.removesuffix("=")
            known = name in commit_words.LONG or name.startswith("no-") and name[3:] in commit_words.LONG
            self.assertTrue(known, word)
            self.assertEqual(word.endswith("="), name in commit_words.VALUED, word)

    def test_a_line_that_adds_its_paths_to_the_index_is_refused(self):
        for line in (
            "git commit -i -m x -- a.txt",
            "git commit -im x -- a.txt",
            "git commit -qim x -- a.txt",
            "git commit --include -m x -- a.txt",
            "git commit --inc -m x -- a.txt",
            "git commit --no-include -i -m x -- a.txt",
            "git commit --amend -i -m x -- a.txt",
            "git commit -C HEAD -i -- a.txt",
            "git commit a.txt -i -m x --",
            "git -C . commit -i -m x -- a.txt",
            "env X=1 git commit -i -m x -- a.txt",
            "sh -c 'git commit -i -m x -- a.txt'",
            "find a.txt -exec git commit -i -m x -- {} \\;",
            "git -c alias.ci='commit -i' ci -m x -- a.txt",
            "git -c alias.ci='!git commit -i -m x -- a.txt' ci",
        ):
            said, carried = self.judged(line)
            self.assertEqual(carried, ["a.txt", "b.txt"], line)
            self.assertIn("`git commit --include` (`-i`) adds the paths", said or "", line)

    def test_a_line_whose_hunks_are_picked_is_refused(self):
        for line, name in (
            ("git commit -p -m x -- a.txt", "patch"),
            ("git commit --patch -m x -- a.txt", "patch"),
            ("git commit --interactive -m x -- a.txt", "interactive"),
            ("git commit -vp -m x -- a.txt", "patch"),
        ):
            said, carried = self.judged(line)
            self.assertIn("b.txt", carried, line)
            self.assertIn("`git commit --" + name + "` commits the WHOLE index", said or "", line)

    def test_a_line_that_takes_the_option_back_or_never_gave_it_passes(self):
        for line in (
            "git commit -i --no-include -m x -- a.txt",
            "git commit -mi -- a.txt",
            "git commit -m -i -- a.txt",
            "git commit -m --include -- a.txt",
            "git commit --only -m x -- a.txt",
            "git commit -om x -- a.txt",
            "git commit -p --no-patch -m x -- a.txt",
        ):
            said, carried = self.judged(line)
            self.assertEqual(carried, ["a.txt"], line)
            self.assertIsNone(said, line)

    def test_paths_added_to_a_merge_s_index_are_held_to_what_it_brings(self):
        """git takes no other pathspec while a merge stands, and its
        conclusion takes the index anyway."""
        tree = make_tree(os.path.join(self.top, "merge"), repo=True)
        merging(tree, ("b.txt", "b other\n"))
        self.assertIsNone(guard_bash.verdict("git commit -i -m x -- a.txt", tree))
        self.assertIn("names the whole tree", guard_bash.verdict("git commit -i -m x -- .", tree) or "")
        self.assertIn("commits the WHOLE index", guard_bash.verdict("git commit -p -m x", tree) or "")
        staged(tree, "c.txt", "a peer's\n")
        self.assertIn("did not bring: c.txt", guard_bash.verdict("git commit -i -m x -- a.txt", tree) or "")
        git(tree, "commit", "-q", "-i", "-m", "x", "--", "a.txt")
        self.assertEqual(git(tree, "diff", "--name-only", "HEAD^", "HEAD").stdout.split(), ["a.txt", "b.txt", "c.txt"])

    def test_a_beginning_several_options_share_is_read_as_each(self):
        import commit_words

        self.assertEqual(commit_words.read(["--int"]).options, {"interactive", "inter-hunk-context"})
        self.assertEqual(commit_words.read(["--patch", "--no-pa"]).options, {"patch"})
        self.assertEqual(commit_words.read(["-i", "--no-inc", "--", "x"]).options, set())


def merging(tree, *brought):
    """`tree` in a merge stopped on a conflict in `a.txt`, resolved, that
    brings what `brought` hold, each a path and its text, "" for a removal."""
    staged(tree, "a.txt", "a\n")
    git(tree, "commit", "-q", "-m", "a", "--", "a.txt")
    git(tree, "checkout", "-q", "-b", "other")
    staged(tree, "a.txt", "a other\n")
    for rel, text in brought:
        if text:
            staged(tree, rel, text)
        else:
            git(tree, "rm", "-q", "--", rel)
    git(tree, "commit", "-q", "-m", "o", "--", "a.txt", *[rel for rel, _text in brought])
    git(tree, "checkout", "-q", "main")
    staged(tree, "a.txt", "a main\n")
    git(tree, "commit", "-q", "-m", "m", "--", "a.txt")
    assert git(tree, "merge", "other", check=False).returncode != 0
    staged(tree, "a.txt", "a resolved\n")


def branched(tree, side_file="a.txt"):
    """`tree` holding `a.txt` and `b.txt`, a branch `other` that changes
    `a.txt` then `b.txt` in two commits, and `main` changing `side_file`, so a
    rebase of `other` onto `main` stops at its first pick when `side_file` is
    `a.txt`. `main` is checked out."""
    write(os.path.join(tree, "a.txt"), "a\n")
    write(os.path.join(tree, "b.txt"), "b\n")
    git(tree, "add", "--", "a.txt", "b.txt")
    git(tree, "commit", "-q", "-m", "ab", "--", "a.txt", "b.txt")
    git(tree, "checkout", "-q", "-b", "other")
    write(os.path.join(tree, "a.txt"), "a other\n")
    git(tree, "commit", "-q", "-m", "other1", "--", "a.txt")
    write(os.path.join(tree, "b.txt"), "b other\n")
    git(tree, "commit", "-q", "-m", "other2", "--", "b.txt")
    git(tree, "checkout", "-q", "main")
    write(os.path.join(tree, side_file), side_file + " main\n")
    git(tree, "add", "--", side_file)
    git(tree, "commit", "-q", "-m", "main1", "--", side_file)


def stopped(tree, how, extra=None):
    """`tree` stopped in `how`, its conflict resolved and staged, and `extra`,
    a file the stop never brought, staged beside it: `rebase` and
    `rebase-apply` (each backend) stop on `other`'s first pick, `am` on the
    first of `other`'s patches, `edit` at an `edit` of that pick."""
    branched(tree)
    if how == "am":
        patches = os.path.join(os.path.dirname(tree), os.path.basename(tree) + "-patches")
        git(tree, "format-patch", "-q", "-2", "-o", patches, "other")
        names = sorted(os.listdir(patches))
        done = git(tree, "am", *[os.path.join(patches, n) for n in names], check=False)
        assert done.returncode != 0, done.stdout + done.stderr
        staged(tree, "a.txt", "a other\n")
    elif how == "edit":
        git(tree, "checkout", "-q", "other")
        env = dict(GIT_ENV, GIT_SEQUENCE_EDITOR="sed -i.bak 's/^pick \\(.* other1\\)$/edit \\1/'")
        done = subprocess.run(["git", "rebase", "-i", "HEAD~2"], cwd=tree, env=env, capture_output=True, text=True)
        assert done.returncode == 0 and os.path.isdir(os.path.join(tree, ".git", "rebase-merge")), done.stderr
    else:
        git(tree, "checkout", "-q", "other")
        backend = ["--apply"] if how == "rebase-apply" else []
        done = git(tree, "rebase", *backend, "main", check=False)
        assert done.returncode != 0, done.stdout + done.stderr
        staged(tree, "a.txt", "a resolved\n")
    if extra is not None:
        staged(tree, extra, "not the stop's\n")


class Sequences(unittest.TestCase):
    """Defect 487: a rebase or an am concluded by `--continue` commits the
    whole index, so it is refused when the index holds a file it did not
    bring; and every spelling git reads as `--continue` is read."""

    def setUp(self):
        self.top = fresh("hooks-487-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)

    def refused(self, command):
        said = guard_bash.verdict(command, self.tree)
        self.assertIsNotNone(said, command)
        return said

    def passed(self, command):
        said = guard_bash.verdict(command, self.tree)
        self.assertIsNone(said, command)

    def test_a_rebase_continued_with_a_file_it_did_not_bring_is_refused(self):
        stopped(self.tree, "rebase", extra="c.txt")
        said = self.refused("GIT_EDITOR=true git rebase --continue")
        self.assertIn("this rebase", said)
        self.assertIn("c.txt", said)
        self.assertNotIn("a.txt", said)
        self.assertIn("git commit -- <paths>", said)

    def test_a_rebase_continued_with_its_own_files_passes(self):
        stopped(self.tree, "rebase")
        self.passed("GIT_EDITOR=true git rebase --continue")

    def test_a_rebase_by_the_apply_backend_is_read_by_its_patch(self):
        stopped(self.tree, "rebase-apply", extra="c.txt")
        self.assertIn("c.txt", self.refused("git rebase --continue"))
        self.refused("git am --continue")

    def test_an_edit_stop_continued_over_a_staged_file_is_refused(self):
        stopped(self.tree, "edit", extra="c.txt")
        said = self.refused("git rebase --continue")
        self.assertIn("--amend", said)
        self.passed("git commit --amend -F m -- c.txt")

    def test_an_am_continued_with_a_file_it_did_not_bring_is_refused_by_every_spelling(self):
        stopped(self.tree, "am", extra="c.txt")
        for spelling in ("--continue", "--resolved", "-r", "-qr", "--cont"):
            said = self.refused("git am " + spelling)
            self.assertIn("this am", said)
            self.assertIn("c.txt", said)
        self.passed("git am -p1r --continue-not")

    def test_an_am_continued_with_its_own_files_passes(self):
        stopped(self.tree, "am")
        self.passed("git am --continue")
        self.passed("git am -r")

    def test_a_patch_renaming_a_file_brings_its_old_name_and_its_new(self):
        branched(self.tree, side_file="b.txt")
        git(self.tree, "checkout", "-q", "-b", "move", "other~2")
        git(self.tree, "mv", "a.txt", "moved.txt")
        write(os.path.join(self.tree, "b.txt"), "b moved\n")
        git(self.tree, "add", "--", "b.txt")
        git(self.tree, "commit", "-q", "-m", "move", "--", "a.txt", "moved.txt", "b.txt")
        patches = os.path.join(self.top, "renames")
        git(self.tree, "format-patch", "-q", "-1", "-o", patches, "HEAD")
        git(self.tree, "checkout", "-q", "main")
        done = git(self.tree, "am", *[os.path.join(patches, n) for n in os.listdir(patches)], check=False)
        self.assertNotEqual(done.returncode, 0, done.stdout)
        # Applied by hand, as an am that stopped is: the move and b.txt.
        git(self.tree, "mv", "a.txt", "moved.txt")
        staged(self.tree, "b.txt", "b moved\n")
        held = git(self.tree, "diff", "--cached", "--name-only", "--no-renames").stdout.split()
        self.assertEqual(sorted(held), ["a.txt", "b.txt", "moved.txt"])
        self.passed("git am --continue")
        staged(self.tree, "c.txt", "not the patch's\n")
        self.assertIn("c.txt", self.refused("git am --continue"))

    def test_an_abbreviated_continue_is_read(self):
        conflicted(self.tree, "merge", extra="c.txt")
        self.assertIn("c.txt", self.refused("git merge --cont"))
        self.refused("git merge --con")

    def test_a_bare_commit_while_a_rebase_stands_keeps_its_refusal(self):
        stopped(self.tree, "rebase")
        self.assertIn("no `--`", self.refused("git commit --no-edit"))
        self.passed("git commit -F m -- a.txt")

    def test_a_continue_with_nothing_standing_gives_no_opinion(self):
        branched(self.tree)
        staged(self.tree, "c.txt", "c\n")
        self.passed("git rebase --continue")
        self.passed("git am --continue")

    def test_a_lane_rebase_is_read_from_its_own_tree(self):
        stopped(self.tree, "rebase", extra="c.txt")
        said = guard_bash.verdict("git -C " + self.tree + " rebase --continue", self.top)
        self.assertIsNotNone(said)
        self.assertIsNotNone(guard_bash.verdict("bash -c 'cd " + self.tree + " && git rebase --continue'", self.top))

    def test_a_rebase_redoing_a_merge_brings_what_the_merge_brings(self):
        write(os.path.join(self.tree, "a.txt"), "a\n")
        write(os.path.join(self.tree, "b.txt"), "b\n")
        write(os.path.join(self.tree, "d.txt"), "d\n")
        git(self.tree, "add", "--", "a.txt", "b.txt", "d.txt")
        git(self.tree, "commit", "-q", "-m", "abd", "--", "a.txt", "b.txt", "d.txt")
        git(self.tree, "checkout", "-q", "-b", "side")
        write(os.path.join(self.tree, "b.txt"), "b side\n")
        git(self.tree, "commit", "-q", "-m", "side1", "--", "b.txt")
        git(self.tree, "checkout", "-q", "-b", "other", "main")
        write(os.path.join(self.tree, "b.txt"), "b other\n")
        git(self.tree, "commit", "-q", "-m", "other1", "--", "b.txt")
        git(self.tree, "merge", "-q", "--no-edit", "side", check=False)
        staged(self.tree, "b.txt", "b merged\n")
        git(self.tree, "commit", "-q", "--no-edit")
        git(self.tree, "checkout", "-q", "main")
        write(os.path.join(self.tree, "d.txt"), "d main\n")
        git(self.tree, "commit", "-q", "-m", "main1", "--", "d.txt")
        git(self.tree, "checkout", "-q", "other")
        done = git(self.tree, "rebase", "--rebase-merges", "main", check=False)
        self.assertNotEqual(done.returncode, 0, done.stdout)
        self.assertTrue(os.path.isfile(os.path.join(self.tree, ".git", "MERGE_HEAD")))
        staged(self.tree, "b.txt", "b merged again\n")
        self.passed("GIT_EDITOR=true git rebase --continue")
        self.passed("git merge --continue")
        staged(self.tree, "c.txt", "not the merge's\n")
        self.assertIn("c.txt", self.refused("git rebase --continue"))
        self.assertIn("c.txt", self.refused("git merge --continue"))

    def test_a_root_commit_picked_brings_its_files(self):
        write(os.path.join(self.tree, "a.txt"), "a\n")
        git(self.tree, "add", "--", "a.txt")
        git(self.tree, "commit", "-q", "-m", "a", "--", "a.txt")
        git(self.tree, "checkout", "-q", "--orphan", "root")
        git(self.tree, "rm", "-q", "-r", "--cached", "--", ".")
        write(os.path.join(self.tree, "a.txt"), "a root\n")
        git(self.tree, "add", "--", "a.txt")
        git(self.tree, "commit", "-q", "-m", "root", "--", "a.txt")
        git(self.tree, "checkout", "-q", "-f", "main")
        done = git(self.tree, "cherry-pick", "root", check=False)
        self.assertNotEqual(done.returncode, 0, done.stdout)
        staged(self.tree, "a.txt", "a resolved\n")
        self.passed("git cherry-pick --continue")
        staged(self.tree, "c.txt", "not the pick's\n")
        self.assertIn("c.txt", self.refused("git cherry-pick --continue"))


def peer(tree, rel, text, stage=True):
    """Another session's change to `rel` in `tree`, staged or left unstaged."""
    path = write(os.path.join(tree, rel), text)
    if stage:
        git(tree, "add", "--", rel)
    return path


def read(path):
    try:
        with open(path, encoding="utf-8") as handle:
            return handle.read()
    except OSError:
        return None


class Discards(unittest.TestCase):
    """Defect 514: what throws work away is read as what commits it. An
    abort, a skip and a reset by `--merge` or `--hard` are refused where the
    tree holds a change they would throw away that the operation standing did
    not bring, and an autostash where the tree holds a change it would take;
    each witnessed against what git does."""

    def setUp(self):
        self.top = fresh("hooks-514-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)

    def refused(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNotNone(said, command)
        return said

    def passed(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNone(said, command)

    def test_a_merge_aborted_over_a_file_it_did_not_bring_is_refused(self):
        conflicted(self.tree, "merge", extra="c.txt")
        said = self.refused("git merge --abort")
        self.assertIn("c.txt", said)
        self.assertNotIn("a.txt", said)
        self.assertIn("the merge standing did not bring", said)
        self.assertIn("git restore --staged", said)
        for command in ("git merge --ab", "GIT_EDITOR=true git merge --abort", "git reset --merge", "git reset --hard"):
            self.assertIn("c.txt", self.refused(command))
        self.refused("git -C " + self.tree + " merge --abort", cwd=self.top)
        self.refused("bash -c 'cd " + self.tree + " && git merge --abort'", cwd=self.top)

    def test_a_merge_aborted_with_its_own_files_passes(self):
        conflicted(self.tree, "merge")
        self.passed("git merge --abort")
        self.passed("git reset --merge")
        self.passed("git reset --hard")
        self.passed("git merge --quit")

    def test_an_unstaged_change_is_left_by_an_abort_and_taken_by_a_hard_reset(self):
        conflicted(self.tree, "merge")
        kept = peer(self.tree, "runtime/runtime.c", "/* a peer's */\n", stage=False)
        self.passed("git merge --abort")
        self.passed("git reset --merge")
        self.assertIn("runtime/runtime.c", self.refused("git reset --hard"))
        git(self.tree, "merge", "--abort")
        self.assertEqual(read(kept), "/* a peer's */\n")

    def test_what_the_refusal_says_keeps_the_files_does(self):
        conflicted(self.tree, "merge", extra="c.txt")
        kept = peer(self.tree, "runtime/runtime.c", "/* a peer's */\n")
        said = self.refused("git merge --abort")
        self.assertIn("runtime/runtime.c", said)
        git(self.tree, "restore", "--staged", "--", "c.txt", "runtime/runtime.c")
        self.passed("git merge --abort")
        git(self.tree, "merge", "--abort")
        self.assertEqual(read(os.path.join(self.tree, "c.txt")), "not the operation's\n")
        self.assertEqual(read(kept), "/* a peer's */\n")

    def test_the_abort_refused_is_the_one_that_loses_the_file(self):
        conflicted(self.tree, "merge", extra="c.txt")
        self.refused("git merge --abort")
        git(self.tree, "merge", "--abort")
        self.assertIsNone(read(os.path.join(self.tree, "c.txt")))

    def test_a_pick_and_a_revert_are_ended_by_either_verb(self):
        conflicted(self.tree, "cherry-pick", extra="c.txt")
        for command in ("git cherry-pick --abort", "git cherry-pick --skip", "git revert --abort", "git revert --skip"):
            self.assertIn("c.txt", self.refused(command))
        self.passed("git merge --abort")
        self.passed("git am --abort")

    def test_a_conflicted_revert_is_read(self):
        write(os.path.join(self.tree, "a.txt"), "a\n")
        git(self.tree, "add", "--", "a.txt")
        git(self.tree, "commit", "-q", "-m", "a", "--", "a.txt")
        write(os.path.join(self.tree, "a.txt"), "a1\n")
        git(self.tree, "commit", "-q", "-m", "a1", "--", "a.txt")
        write(os.path.join(self.tree, "a.txt"), "a2\n")
        git(self.tree, "commit", "-q", "-m", "a2", "--", "a.txt")
        done = git(self.tree, "revert", "--no-edit", "HEAD~1", check=False)
        self.assertNotEqual(done.returncode, 0, done.stdout)
        staged(self.tree, "a.txt", "a resolved\n")
        self.passed("git revert --abort")
        staged(self.tree, "c.txt", "not the revert's\n")
        self.assertIn("c.txt", self.refused("git revert --abort"))
        self.assertIn("the revert standing", self.refused("git cherry-pick --skip"))

    def test_a_rebase_s_abort_and_skip_take_an_unstaged_change_too(self):
        stopped(self.tree, "rebase")
        self.passed("git rebase --abort")
        self.passed("git rebase --skip")
        kept = peer(self.tree, "runtime/runtime.c", "/* a peer's */\n", stage=False)
        said = self.refused("git rebase --abort")
        self.assertIn("runtime/runtime.c", said)
        self.assertIn("staged or not", said)
        self.assertIn("Unstaging does not keep them", said)
        self.refused("git rebase --sk")
        git(self.tree, "rebase", "--abort")
        self.assertEqual(read(kept), "/* runtime */\n")

    def test_a_rebase_by_the_apply_backend_is_ended_by_a_rebase_or_an_am(self):
        stopped(self.tree, "rebase-apply")
        peer(self.tree, "runtime/runtime.c", "/* a peer's */\n", stage=False)
        self.refused("git rebase --abort")
        self.passed("git am --abort")
        staged(self.tree, "c.txt", "not the patch's\n")
        self.assertIn("c.txt", self.refused("git am --skip"))

    def test_an_am_aborted_over_a_file_it_did_not_bring_is_refused(self):
        stopped(self.tree, "am", extra="c.txt")
        for command in ("git am --abort", "git am --skip", "git am --abo"):
            self.assertIn("c.txt", self.refused(command))
        self.passed("git rebase --abort")

    def test_with_nothing_standing_an_abort_is_git_s_to_refuse_and_a_reset_is_read(self):
        branched(self.tree)
        staged(self.tree, "c.txt", "c\n")
        for command in ("git merge --abort", "git rebase --abort", "git am --skip", "git cherry-pick --abort"):
            self.passed(command)
        for command in ("git reset --hard", "git reset --h", "git reset --merge", "git reset --me", "git reset --soft --hard", "git reset -q --hard HEAD"):
            said = self.refused(command)
            self.assertIn("c.txt", said)
            self.assertNotIn("standing did not bring", said)
        for command in ("git reset --keep", "git reset", "git reset --soft", "git reset --hard --soft", "git reset --m"):
            self.passed(command)

    def test_a_clean_tree_is_reset_freely(self):
        branched(self.tree)
        self.passed("git reset --hard")
        self.passed("git reset --hard main~1")
        self.passed("git checkout -f other")
        self.passed("git switch --discard-changes other")

    def test_a_forced_checkout_or_switch_of_the_whole_tree_is_a_hard_reset(self):
        branched(self.tree)
        staged(self.tree, "c.txt", "a peer's\n")
        kept = peer(self.tree, "runtime/runtime.c", "/* a peer's */\n", stage=False)
        for command in ("git checkout -f", "git checkout -f other", "git checkout -qf other", "git checkout --for other",
                        "git checkout -f HEAD", "git checkout -f other --", "git switch -f other", "git switch --discard-changes other",
                        "git switch --di other", "git switch -qf other"):
            said = self.refused(command)
            self.assertIn("c.txt", said, command)
            self.assertIn("runtime/runtime.c", said, command)
        for command in ("git checkout other", "git switch other", "git checkout -f runtime/runtime.c", "git checkout -f other -- a.txt",
                        "git checkout -f other a.txt", "git checkout -bfix", "git checkout -p other", "git switch --f other"):
            self.passed(command)
        git(self.tree, "checkout", "-q", "-f", "other")
        self.assertIsNone(read(os.path.join(self.tree, "c.txt")))
        self.assertEqual(read(kept), "/* runtime */\n")

    def test_an_autostash_over_a_change_is_refused_in_every_spelling(self):
        branched(self.tree)
        git(self.tree, "checkout", "-q", "other")
        staged(self.tree, "c.txt", "a peer's\n")
        said = self.refused("git rebase --autostash main")
        self.assertIn("c.txt", said)
        self.assertIn("--no-autostash", said)
        self.refused("git rebase --autost main")
        self.passed("git rebase --no-autostash main")
        self.passed("git rebase --autostash --no-autostash main")
        self.refused("git -c rebase.autoStash=true rebase main")
        self.refused("GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=rebase.autostash GIT_CONFIG_VALUE_0=true git rebase main")
        self.passed("git -c rebase.autoStash=true rebase --no-autostash main")
        self.passed("git rebase main")
        git(self.tree, "config", "rebase.autoStash", "true")
        self.assertIn("rebase.autoStash", self.refused("git rebase main"))
        self.passed("git rebase --continue")
        self.refused("git merge --autostash main")
        self.refused("git merge --au main")
        self.passed("git merge main")
        git(self.tree, "config", "merge.autoStash", "yes")
        self.refused("git merge main")
        self.passed("git merge --quit")

    def test_an_unstaged_change_is_stashed_too_and_a_clean_tree_is_not(self):
        branched(self.tree)
        git(self.tree, "checkout", "-q", "other")
        self.passed("git rebase --autostash main")
        peer(self.tree, "runtime/runtime.c", "/* a peer's */\n", stage=False)
        self.assertIn("runtime/runtime.c", self.refused("git rebase --autostash main"))

    def test_the_autostash_refused_is_the_one_that_takes_the_file(self):
        branched(self.tree)
        git(self.tree, "checkout", "-q", "other")
        staged(self.tree, "c.txt", "a peer's\n")
        self.refused("git rebase --autostash main")
        done = git(self.tree, "rebase", "--autostash", "main", check=False)
        self.assertNotEqual(done.returncode, 0, done.stdout)
        self.assertIsNone(read(os.path.join(self.tree, "c.txt")))

    def test_a_pull_reads_the_autostash_of_the_way_it_will_go(self):
        down = os.path.join(self.top, "down")
        git(self.top, "clone", "-q", self.tree, down)
        staged(down, "c.txt", "a peer's\n")
        for command in ("git pull --autostash", "git pull --au", "git -c merge.autoStash=true pull --no-rebase",
                        "git -c rebase.autoStash=true pull --rebase", "git -c rebase.autoStash=true pull -r",
                        "git -c rebase.autoStash=true pull --reb"):
            self.refused(command, cwd=down)
        for command in ("git pull", "git -c rebase.autoStash=true pull --no-rebase", "git -c merge.autoStash=true pull --rebase",
                        "git -c rebase.autoStash=true pull --rebase=false", "git pull --autostash --no-autostash"):
            self.passed(command, cwd=down)
        git(down, "config", "pull.rebase", "true")
        self.refused("git -c rebase.autoStash=true pull", cwd=down)
        git(down, "config", "branch.main.rebase", "false")
        self.passed("git -c rebase.autoStash=true pull", cwd=down)


def every_state(tree):
    """`tree` holding a path in each state a peer can leave one in, beside a
    branch `other` that changes `a.txt`, `d.txt` and `f.txt`: `a.txt` clean,
    `c.txt` a staged new file, `d.txt` a staged change, `e.txt` an unstaged
    one, `f.txt` a staged change changed again, `g.txt` a staged new file
    changed again, `h.txt` a staged deletion, `sub/s.txt` a staged change in
    a directory, and `my file.txt` a staged change with a space in its name."""
    for rel in ("a.txt", "d.txt", "e.txt", "f.txt", "h.txt", "sub/s.txt", "my file.txt"):
        write(os.path.join(tree, rel), rel + " head\n")
    git(tree, "add", "--", "a.txt", "d.txt", "e.txt", "f.txt", "h.txt", "sub/s.txt", "my file.txt")
    git(tree, "commit", "-q", "-m", "states", "--", "a.txt", "d.txt", "e.txt", "f.txt", "h.txt", "sub/s.txt", "my file.txt")
    git(tree, "checkout", "-q", "-b", "other")
    for rel in ("a.txt", "d.txt", "f.txt"):
        write(os.path.join(tree, rel), rel + " other\n")
    git(tree, "commit", "-q", "-m", "other", "--", "a.txt", "d.txt", "f.txt")
    git(tree, "checkout", "-q", "main")
    for rel in ("c.txt", "d.txt", "f.txt", "g.txt", "sub/s.txt", "my file.txt"):
        staged(tree, rel, rel + " staged\n")
    git(tree, "rm", "-q", "--", "h.txt")
    for rel in ("e.txt", "f.txt", "g.txt"):
        write(os.path.join(tree, rel), rel + " worktree\n")


def index_holds(tree, rel):
    """What the index of `tree` holds as `rel`, or None."""
    done = git(tree, "show", ":" + rel, check=False)
    return done.stdout if done.returncode == 0 else None


class Overwrites(unittest.TestCase):
    """Defect 529: the commands that write over what the index holds for the
    paths they name are refused where a path they name holds a staged change
    they would throw away, whosever: a restore of the index, a checkout from a
    commit, a forced removal or move, a reset of the index; each witnessed
    against what git does. A restore or a checkout of the working tree alone
    reaches no staged change, and is the hard stops' *asked for*."""

    def setUp(self):
        self.top = fresh("hooks-529-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        every_state(self.tree)

    def refused(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNotNone(said, command)
        self.assertIn("defect 529", said, command)
        return said

    def passed(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNone(said, command)

    def test_a_restore_of_the_index_and_the_working_tree_is_refused_in_every_spelling(self):
        said = self.refused("git restore -S -W -- c.txt d.txt e.txt a.txt")
        self.assertIn("c.txt, d.txt", said)
        self.assertNotIn("e.txt", said)
        self.assertNotIn("a.txt", said)
        for command in ("git restore --staged --worktree -- d.txt", "git restore -SW d.txt", "git restore -WS -- d.txt",
                        "git restore -qSW -- d.txt", "git restore --st --w -- d.txt", "git restore --sta --wor d.txt",
                        "git restore --source=other -S -W -- d.txt", "git restore -s other -SW -- d.txt",
                        "git restore -sother -SW -- d.txt", "git restore -SWs other -- d.txt", "git restore --so=other --staged --worktree d.txt",
                        "git restore --no-overlay -S -W -- d.txt", "git restore -S -W -- 'my file.txt'"):
            self.refused(command)
        self.assertIn("sub/s.txt", self.refused("git restore -S -W -- sub"))
        self.assertIn("sub/s.txt", self.refused("git restore -S -W -- s.txt", cwd=os.path.join(self.tree, "sub")))
        self.assertIn("d.txt", self.refused("git restore -S -W -- ../d.txt", cwd=os.path.join(self.tree, "sub")))
        for command in ("git restore -S -W .", "git restore -S -W :/", "git restore -S -W -- '*.txt'"):
            said = self.refused(command)
            for rel in ("c.txt", "d.txt", "f.txt", "g.txt", "h.txt"):
                self.assertIn(rel, said, command)
        self.refused("git -C " + self.tree + " restore -S -W -- d.txt", cwd=self.top)
        self.refused("bash -c 'cd " + self.tree + " && git restore -S -W -- d.txt'", cwd=self.top)

    def test_a_restore_git_refuses_or_that_names_no_staged_change_passes(self):
        for command in ("git restore -S -W -- a.txt e.txt", "git restore --s --w -- d.txt", "git restore -S -W --overlay -- c.txt",
                        "git restore -p -S -W -- d.txt", "git restore -S -W", "git restore -s other -SW -- a.txt"):
            self.passed(command)

    def test_a_restore_of_the_index_alone_is_refused_where_the_working_tree_holds_another_version(self):
        said = self.refused("git restore -S -- c.txt d.txt f.txt g.txt h.txt")
        self.assertIn("f.txt, g.txt", said)
        for rel in ("c.txt", "d.txt", "h.txt"):
            self.assertNotIn(rel, said)
        self.assertIn("git add --", said)
        self.refused("git restore --staged --source=other -- f.txt")
        for command in ("git restore --staged -- c.txt d.txt h.txt", "git restore --staged -- sub", "git restore -S --source=other -- d.txt"):
            self.passed(command)

    def test_a_restore_of_the_working_tree_alone_reaches_no_staged_change(self):
        for command in ("git restore -- d.txt e.txt f.txt g.txt", "git restore -W -- d.txt f.txt", "git restore --worktree .",
                        "git restore --source=HEAD -- c.txt d.txt f.txt g.txt", "git restore -s other -- d.txt f.txt", "git restore ."):
            self.passed(command)
        git(self.tree, "restore", "--", "d.txt", "f.txt", "g.txt")
        git(self.tree, "restore", "--source=HEAD", "--", "c.txt")
        for rel in ("c.txt", "d.txt", "f.txt", "g.txt"):
            self.assertEqual(index_holds(self.tree, rel), rel + " staged\n", rel)

    def test_a_checkout_from_a_commit_is_refused_over_a_staged_change(self):
        said = self.refused("git checkout HEAD -- d.txt e.txt a.txt")
        self.assertIn("d.txt", said)
        self.assertNotIn("e.txt", said)
        for command in ("git checkout HEAD d.txt", "git checkout @ -- d.txt", "git checkout main -- f.txt", "git checkout other -- d.txt f.txt",
                        "git checkout other d.txt", "git checkout -f HEAD -- d.txt", "git checkout -q HEAD -- d.txt", "git checkout HEAD -q -- d.txt",
                        "git checkout HEAD^{tree} -- d.txt", "git checkout HEAD -- h.txt"):
            self.refused(command)
        self.assertIn("sub/s.txt", self.refused("git checkout HEAD -- s.txt", cwd=os.path.join(self.tree, "sub")))
        for command in ("git checkout HEAD -- .", "git checkout HEAD ."):
            said = self.refused(command)
            self.assertIn("d.txt", said)
            self.assertNotIn("c.txt", said)
            self.assertNotIn("g.txt", said)
        said = self.refused("git checkout --no-overlay HEAD -- .")
        self.assertIn("c.txt", said)
        self.assertIn("g.txt", said)
        self.refused("git checkout --no-overl HEAD -- d.txt")

    def test_a_checkout_from_the_index_or_of_a_branch_or_that_git_refuses_passes(self):
        for command in ("git checkout -- d.txt e.txt f.txt g.txt", "git checkout -f -- d.txt f.txt", "git checkout -- .", "git checkout .",
                        "git checkout d.txt", "git checkout other", "git checkout -b fix", "git checkout -b fix HEAD",
                        "git checkout HEAD -- a.txt e.txt", "git checkout other -- a.txt", "git checkout HEAD -- c.txt",
                        "git checkout -p HEAD -- d.txt", "git checkout --ov HEAD -- d.txt", "git checkout nowhere -- d.txt",
                        "git checkout HEAD other -- d.txt", "git checkout -m -- d.txt", "git checkout --ours -- d.txt"):
            self.passed(command)

    def test_a_forced_removal_is_refused_over_a_staged_change(self):
        said = self.refused("git rm -f -- a.txt c.txt d.txt e.txt")
        self.assertIn("c.txt, d.txt", said)
        self.assertNotIn("a.txt", said)
        for command in ("git rm -q --force c.txt", "git rm --f d.txt", "git rm --fo -- d.txt", "git rm -qf d.txt", "git rm -rf sub",
                        "git rm -fr -- sub", "git rm -r --force -- '*.txt'", "git rm -f -q -- 'my file.txt'"):
            self.refused(command)
        said = self.refused("git rm --cached -f -- c.txt d.txt f.txt g.txt")
        self.assertIn("f.txt, g.txt", said)
        self.assertNotIn("c.txt", said)
        self.refused("git rm --ca --f -- f.txt")
        for command in ("git rm -- d.txt", "git rm -f -- a.txt e.txt", "git rm --cached -- c.txt d.txt f.txt", "git rm --cached -f -- c.txt d.txt",
                        "git rm -n -f -- d.txt", "git rm -f --dry-run -- d.txt", "git rm -nf d.txt", "git rm -f --no-force -- d.txt",
                        "git rm -f -- h.txt"):
            self.passed(command)

    def test_a_reset_of_the_index_is_refused_where_the_working_tree_holds_another_version(self):
        for command in ("git reset -- f.txt", "git reset f.txt", "git reset -q HEAD -- f.txt g.txt", "git reset HEAD f.txt", "git reset --mixed -- f.txt",
                        "git reset --mi -- f.txt", "git reset other -- f.txt", "git reset -N -- f.txt", "git reset", "git reset -q", "git reset --keep",
                        "git reset --ke", "git reset HEAD", "git reset other", "git reset -- :/", "git reset -- ."):
            said = self.refused(command)
            self.assertIn("f.txt", said, command)
        said = self.refused("git reset")
        self.assertIn("f.txt, g.txt", said)
        for rel in ("c.txt", "d.txt", "h.txt", "sub/s.txt"):
            self.assertNotIn(rel, said)
        for command in ("git reset -- c.txt d.txt h.txt", "git reset other -- d.txt", "git reset --soft", "git reset -p", "git reset --m",
                        "git reset -- a.txt e.txt"):
            self.passed(command)

    def test_a_forced_move_over_a_staged_change_is_refused(self):
        said = self.refused("git mv -f a.txt d.txt")
        self.assertIn("d.txt", said)
        self.assertNotIn("a.txt", said)
        self.refused("git mv --force -v a.txt f.txt")
        write(os.path.join(self.tree, "dir", "d.txt"), "dir d\n")
        git(self.tree, "add", "--", "dir/d.txt")
        git(self.tree, "commit", "-q", "-m", "dir", "--", "dir/d.txt")
        staged(self.tree, "dir/d.txt", "dir d staged\n")
        self.assertIn("dir/d.txt", self.refused("git mv -f d.txt dir"))
        for command in ("git mv a.txt d.txt", "git mv -n -f a.txt d.txt", "git mv -f d.txt z.txt", "git mv -f a.txt sub", "git mv -f a.txt"):
            self.passed(command)

    def test_the_refused_commands_are_the_ones_that_lose_the_change(self):
        cases = (
            ("git restore -S -W -- d.txt", "d.txt"), ("git restore -S -- f.txt", "f.txt"), ("git checkout HEAD -- d.txt", "d.txt"),
            ("git rm -q -f -- c.txt", "c.txt"), ("git rm -q --cached -f -- g.txt", "g.txt"), ("git reset -q -- f.txt", "f.txt"),
            ("git reset -q", "g.txt"), ("git mv -f a.txt d.txt", "d.txt"),
        )
        for at, (command, rel) in enumerate(cases):
            tree = make_tree(os.path.join(self.top, "witness-" + str(at)), repo=True)
            every_state(tree)
            self.refused(command, cwd=tree)
            subprocess.run(command, shell=True, cwd=tree, env=GIT_ENV, capture_output=True, check=True)
            self.assertNotEqual(index_holds(tree, rel), rel + " staged\n", command)
            self.assertNotEqual(read(os.path.join(tree, rel)), rel + " staged\n", command)

    def test_what_the_refusal_says_keeps_the_files_does(self):
        said = self.refused("git restore -S -W -- d.txt")
        self.assertIn("git restore --staged --", said)
        self.passed("git restore --staged -- d.txt")
        git(self.tree, "restore", "--staged", "--", "d.txt")
        self.assertEqual(read(os.path.join(self.tree, "d.txt")), "d.txt staged\n")
        said = self.refused("git reset -- f.txt")
        self.assertIn("git add --", said)
        git(self.tree, "add", "--", "f.txt")
        self.passed("git reset -- f.txt")
        git(self.tree, "reset", "-q", "--", "f.txt")
        self.assertEqual(read(os.path.join(self.tree, "f.txt")), "f.txt worktree\n")

    def test_paths_the_text_cannot_read_are_judged_as_every_path(self):
        for command in ('git restore -S -W -- "$f"', "git checkout HEAD -- $(cat list)", "git rm -f -- `cat list`",
                        "git restore -S -W -- {a,e}.txt", "git restore -S -W --pathspec-from-file=-", "git checkout HEAD -- ~/x"):
            said = self.refused(command)
            self.assertIn("every path", said, command)
        for command in ("git checkout $rev -- d.txt", "git checkout $rev d.txt", 'git reset "$rev" -- f.txt'):
            self.assertIn("cannot read", self.refused(command))
        for command in ("git checkout $rev -- a.txt", "git checkout $rev", "git reset $rev -- d.txt"):
            self.passed(command)
        self.assertIn("cannot read that commit", self.refused('git restore -S -W --source="$rev" -- d.txt'))
        # The words `xargs` adds are not in the text either.
        for command in ("printf 'a.txt\\n' | xargs git rm -f", "xargs -0 git restore -S -W --", "xargs git checkout HEAD --",
                        "xargs git reset", "xargs -I{} git rm -f {}", "xargs git mv -f a.txt"):
            self.assertIn("the words `xargs` adds", self.refused(command), command)
        for command in ("xargs git checkout --", "xargs git rm", "xargs git restore --", "xargs git rm -n -f"):
            self.passed(command)
        write(os.path.join(self.tree, "list"), "a.txt\nd.txt\n")
        self.assertIn("d.txt", self.refused("git restore -S -W --pathspec-from-file=list"))
        self.assertIn("d.txt", self.refused("git checkout --pathspec-from-file list HEAD"))
        write(os.path.join(self.tree, "list"), "a.txt\ne.txt\n")
        self.passed("git restore -S -W --pathspec-from-file=list")
        write(os.path.join(self.tree, "nul"), "a.txt\0d.txt\0")
        self.assertIn("d.txt", self.refused("git rm -f --pathspec-from-file=nul --pathspec-file-nul"))
        self.assertIn("every path", self.refused("git rm -f --pathspec-from-file=missing"))
        # A list the same command line writes is read as every path: what it
        # holds now is not what git will read.
        write(os.path.join(self.tree, "list"), "a.txt\n")
        self.assertIn("every path", self.refused("printf 'd.txt\\n' > list && git restore -S -W --pathspec-from-file=list"))

    def test_while_an_operation_stands_its_own_files_are_its_to_resolve(self):
        tree = make_tree(os.path.join(self.top, "merging"), repo=True)
        conflicted(tree, "merge", extra="c.txt")
        for command in ("git checkout other -- a.txt", "git checkout MERGE_HEAD -- a.txt b.txt", "git restore -S -W -- a.txt",
                        "git restore --source=other -SW -- a.txt", "git checkout --theirs -- a.txt", "git checkout -m -- a.txt"):
            self.passed(command, cwd=tree)
        said = self.refused("git restore -S -W -- a.txt c.txt", cwd=tree)
        self.assertIn("c.txt", said)
        self.assertNotIn("a.txt", said)
        self.assertIn("the merge standing did not bring", said)

    def test_a_first_commit_s_staged_files_are_read_with_no_head(self):
        tree = os.path.join(self.top, "unborn")
        os.makedirs(tree)
        git(tree, "init", "-q", "-b", "main", ".")
        staged(tree, "x.txt", "x staged\n")
        self.assertIn("x.txt", self.refused("git rm -f -- x.txt", cwd=tree))
        self.passed("git reset", cwd=tree)
        write(os.path.join(tree, "x.txt"), "x worktree\n")
        self.assertIn("x.txt", self.refused("git reset", cwd=tree))


class Runs(unittest.TestCase):
    """Defect 534: what a command runs that its first word does not say is
    judged as the command line it was given is: a git command a `find` runs
    for its files, and what a git alias stands for, asked of git; and, beside
    them with the same cause, a command after a shell's reserved word, inside a
    function, a `case` arm or a substitution, behind an escaped `;`, and after
    an `xargs` option that takes a value. Each witnessed against what the
    shell and git do."""

    def setUp(self):
        self.top = fresh("hooks-534-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        every_state(self.tree)

    def refused(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNotNone(said, command)
        return said

    def passed(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNone(said, command)

    def test_a_git_command_a_find_runs_is_judged(self):
        for command in ("find . -name d.txt -exec git rm -f {} \\;", "find . -name d.txt -exec git rm -f {} ';'",
                        "find . -name '*.txt' -exec git restore -S -W -- {} +", "find . -name d.txt -execdir git rm -f {} \\;",
                        "find . -name d.txt -ok git rm -f {} \\;", "find sub -name s.txt -okdir git checkout HEAD -- {} \\;",
                        "find . -name d.txt -exec env X=1 git rm -f {} \\;", "find . -type f -name 'd*' -exec git rm -f ./{} \\; -print"):
            self.assertIn("the words `find` puts for `{}`", self.refused(command), command)
        self.assertIn("`$1`", self.refused("find . -name d.txt -exec sh -c 'git rm -f \"$1\"' _ {} \\;"))
        for command in ("find . -maxdepth 0 -exec git reset --hard \\;", "find . -maxdepth 0 -exec git stash \\;",
                        "find . -maxdepth 0 -exec git commit -m x \\;", "find . -maxdepth 0 -exec git add -A \\; -print",
                        "find . -maxdepth 0 -exec true \\; -exec git add -A \\;"):
            self.refused(command)
        for command in ("find . -name '*.txt' -exec git add -- {} +", "find . -name d.txt -exec git rm -n -f {} \\;",
                        "find . -name d.txt -exec echo git rm -f {} \\;", "find . -name '*.txt' -exec grep -l staged {} +",
                        "find . -name d.txt -print", "find . -name d.txt -exec git diff -- {} +"):
            self.passed(command)

    def test_what_a_find_runs_is_what_was_refused(self):
        self.refused("find . -name d.txt -exec git rm -q -f {} \\;")
        subprocess.run("find . -name d.txt -exec git rm -q -f {} \\;", shell=True, cwd=self.tree, env=GIT_ENV, capture_output=True, check=True)
        self.assertIsNone(index_holds(self.tree, "d.txt"))
        self.assertIsNone(read(os.path.join(self.tree, "d.txt")))

    def test_a_backslash_is_read_as_the_shell_reads_it(self):
        self.assertEqual(len(guard_bash.segments("find . -exec git rm -f {} \\; -print")), 1)
        self.passed("echo a \\; git add -A")
        self.passed("git commit -m x \\\n  -- a.txt")
        self.refused("git rm -f \\\n  -- d.txt")
        self.refused("git add \\\n  -A")
        done = subprocess.run("echo a \\; git add -A", shell=True, cwd=self.tree, env=GIT_ENV, capture_output=True, text=True, check=True)
        self.assertEqual(done.stdout, "a ; git add -A\n")

    def test_xargs_reads_the_options_that_take_a_value(self):
        for command in ("printf 'd.txt\\n' | xargs -J % git rm -f %", "xargs -R 1 -I % git rm -f %", "xargs -S 255 -I % git rm -f %",
                        "xargs --max-procs 4 git rm -f", "xargs --arg-file list git rm -f", "xargs -0 -P 4 -n 1 git rm -f"):
            self.assertIn("the words `xargs` adds", self.refused(command), command)
        self.passed("xargs -J % git rm -n -f %")

    def test_a_reserved_word_a_function_a_case_or_a_substitution_runs_its_command(self):
        for command in ("if true; then git add -A; fi", "for f in d.txt; do git rm -f \"$f\"; done", "while false; do git stash; done",
                        "until true; do git stash; done", "{ git add -A; }", "f() { git reset --hard; }; f", "f () { git stash; }",
                        "function f { git stash; }", "case x in x) git add -A;; esac", "case x in y) true;; x) git stash;; esac",
                        "! git stash", "if git stash; then echo; fi", "echo $(git add -A)", "echo \"$(git stash)\"", "echo `git add -A`",
                        "x=$(git reset --hard)", "echo $(echo $(git stash))"):
            self.refused(command)
        for command in ("echo '$(git add -A)'", "echo \"\\$(git add -A)\"", "x=$((1+2)); echo $x", "echo 'if true; then git add -A; fi'",
                        "if git diff --quiet; then echo same; fi", "echo \"$(git rev-parse HEAD)\"", "echo 'a) git add -A'"):
            self.passed(command)

    def test_a_git_alias_is_judged_as_what_it_stands_for(self):
        for name, value in (("rr", "reset --hard"), ("rmf", "rm -f"), ("st", "stash"), ("ci", "commit"), ("nuke", "!git reset --hard"),
                            ("sh", "!f() { git rm -f \"$@\"; }; f"), ("a", "b"), ("b", "reset --hard"), ("p", "-p reset --hard"),
                            ("RS", "restore -S -W"), ("lg", "log --oneline")):
            git(self.tree, "config", "alias." + name, value)
        for command in ("git rr", "git RR", "git st", "git ci -m x", "git nuke", "git sh d.txt", "git a", "git p", "git rs -- d.txt",
                        "git -c alias.zz='reset --hard' zz", "GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=alias.yy GIT_CONFIG_VALUE_0='rm -f' git yy d.txt",
                        "find . -maxdepth 0 -exec git rr \\;", "xargs git rmf", "bash -c 'git rr'", "if true; then git rr; fi"):
            self.refused(command)
        said = self.refused("git rmf -- d.txt e.txt")
        self.assertIn("d.txt", said)
        self.assertNotIn("e.txt", said)
        self.refused("git -C " + self.tree + " rr", cwd=self.top)
        for command in ("git ci -m x -- a.txt", "git rmf -- a.txt", "git lg", "git rs -- a.txt e.txt"):
            self.passed(command)

    def test_an_alias_git_does_not_use_is_not_read(self):
        git(self.tree, "config", "alias.status", "reset --hard")
        git(self.tree, "config", "alias.loop", "!git loop")
        git(self.tree, "config", "alias.zap", "reset --hard")
        self.passed("git status")
        self.passed("git loop")
        self.refused("git zap")
        # A `git-<name>` on the PATH is the command git runs, never the alias.
        tools = os.path.join(self.top, "bin")
        os.makedirs(tools)
        os.chmod(write(os.path.join(tools, "git-zap"), "#!/bin/sh\nexit 0\n"), 0o755)
        with mock.patch.dict(os.environ, {"PATH": tools + os.pathsep + os.environ.get("PATH", "")}):
            self.passed("git zap")
            env = dict(GIT_ENV, PATH=os.environ["PATH"])
            subprocess.run(["git", "zap"], cwd=self.tree, env=env, capture_output=True, check=True)
        git(self.tree, "status")
        self.assertEqual(index_holds(self.tree, "c.txt"), "c.txt staged\n")

    def test_the_alias_refused_is_the_one_that_loses_the_change(self):
        git(self.tree, "config", "alias.rr", "reset --hard")
        self.refused("git rr")
        git(self.tree, "rr")
        self.assertIsNone(read(os.path.join(self.tree, "c.txt")))

    def test_a_gate_beside_a_commit_an_alias_or_a_find_runs_is_refused(self):
        git(self.tree, "config", "alias.ci", "commit")
        gate = "./heroes run tests/harness/main.hero -- ./heroes check"
        self.assertIn("a gate and a `git commit`", self.refused(gate + " && git ci -m x -- a.txt"))
        self.assertIn("a gate and a `git commit`", self.refused(gate + "; find . -maxdepth 0 -exec git commit -m x -- a.txt \\;"))

    def test_the_names_not_asked_about_are_git_s_own(self):
        # `runs.BUILTIN` is a premise about git: each name a builtin, which an
        # alias cannot replace. Asked of the git this machine runs.
        listed = git(self.tree, "--list-cmds=builtins").stdout.split()
        for name in sorted(what_runs.BUILTIN):
            self.assertIn(name, listed, name)


class Plumbing(unittest.TestCase):
    """Defect 535: `git read-tree` and `git update-index` write over a staged
    version as a reset of the index and a forced removal do, and are refused
    where one would be left nowhere, as `overwrites.py` reads those; each
    witnessed against what git does."""

    def setUp(self):
        self.top = fresh("hooks-535-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        every_state(self.tree)
        # A staged new file the disk no longer holds, the state `-m` and
        # `--remove` write over.
        staged(self.tree, "x.txt", "x.txt staged\n")
        os.remove(os.path.join(self.tree, "x.txt"))
        self.blob = git(self.tree, "rev-parse", "HEAD:a.txt").stdout.strip()

    def refused(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNotNone(said, command)
        return said

    def passed(self, command, cwd=None):
        said = guard_bash.verdict(command, cwd or self.tree)
        self.assertIsNone(said, command)

    def test_a_read_tree_writes_its_trees_over_the_index(self):
        for command in ("git read-tree HEAD", "git read-tree other", "git read-tree --reset HEAD", "git read-tree --empty",
                        "git read-tree", "git read-tree HEAD other", "git read-tree -q HEAD", "git read-tree -v HEAD",
                        "git read-tree --reset other", "git -C " + self.tree + " read-tree HEAD"):
            said = self.refused(command, cwd=self.top if " -C " in command else None)
            self.assertIn("defect 535", said, command)
            for rel in ("f.txt", "g.txt", "x.txt"):
                self.assertIn(rel, said, command)
            for rel in ("c.txt", "d.txt", "h.txt"):
                self.assertNotIn(rel, said, command)

    def test_a_read_tree_merging_one_tree_writes_over_what_the_disk_no_longer_holds(self):
        said = self.refused("git read-tree -m HEAD")
        self.assertIn("x.txt", said)
        self.assertIn("git checkout --", said)
        for rel in ("f.txt", "g.txt", "c.txt"):
            self.assertNotIn(rel, said)
        said = self.refused("git read-tree -m -u HEAD")
        for rel in ("c.txt", "d.txt", "x.txt"):
            self.assertIn(rel, said)
        said = self.refused("git read-tree --reset -u HEAD")
        self.assertIn("e.txt", said)
        self.assertIn("defect 514", said)

    def test_a_read_tree_that_loses_nothing_or_that_git_refuses_passes(self):
        for command in ("git read-tree -n HEAD", "git read-tree --index-output=alt HEAD", "git read-tree --prefix=p/ HEAD",
                        "git read-tree -m HEAD other", "git read-tree -m HEAD HEAD other", "git read-tree --reset HEAD other",
                        "git read-tree -u HEAD", "git read-tree -m --reset HEAD", "git read-tree --nonsense HEAD",
                        "git read-tree --empty HEAD", "git read-tree -m", "git read-tree --reset -u"):
            self.passed(command)

    def test_an_update_index_is_read_in_order(self):
        said = self.refused("git update-index --force-remove -- c.txt d.txt f.txt g.txt x.txt")
        for rel in ("f.txt", "g.txt", "x.txt"):
            self.assertIn(rel, said)
        for rel in ("c.txt", "d.txt"):
            self.assertNotIn(rel, said)
        self.assertNotIn("f.txt", self.refused("git update-index f.txt --force-remove g.txt"))
        for command in ("git update-index --force-rem g.txt", "git update-index --add --force-remove -- g.txt",
                        "printf 'a.txt\\n' | git update-index --force-remove --stdin", "git update-index --force-remove -z --stdin",
                        "find . -name g.txt -exec git update-index --force-remove {} +", "xargs git update-index --force-remove"):
            self.refused(command)
        said = self.refused("git update-index --remove -- x.txt f.txt g.txt")
        self.assertIn("x.txt", said)
        self.assertNotIn("f.txt", said)
        for command in ("git update-index --cacheinfo 100644," + self.blob + ",f.txt", "git update-index --cacheinfo 100644 " + self.blob + " f.txt",
                        "git update-index --cacheinfo=100644," + self.blob + ",g.txt", "git update-index --index-info"):
            self.refused(command)
        for command in ("git update-index --force-remove --no-force-remove g.txt", "git update-index -- f.txt g.txt",
                        "git update-index --add -- f.txt", "git update-index --force-remove -- c.txt d.txt h.txt",
                        "git update-index --remove -- f.txt", "git update-index --again", "git update-index -g --remove",
                        "git update-index --cacheinfo 100644," + self.blob + ",d.txt", "git update-index --refresh",
                        "git update-index --chmod=+x f.txt", "git update-index --nonsense g.txt", "git update-index --force-remove",
                        "printf 'a.txt\\n' | git update-index --stdin"):
            self.passed(command)

    def test_the_refused_plumbing_is_what_loses_the_change(self):
        cases = (
            ("git read-tree HEAD", "f.txt"), ("git read-tree -m HEAD", "x.txt"), ("git read-tree --empty", "g.txt"),
            ("git update-index --force-remove g.txt", "g.txt"), ("git update-index --remove x.txt", "x.txt"),
            ("git update-index --cacheinfo 100644," + self.blob + ",f.txt", "f.txt"),
        )
        for at, (command, rel) in enumerate(cases):
            tree = make_tree(os.path.join(self.top, "witness-" + str(at)), repo=True)
            every_state(tree)
            staged(tree, "x.txt", "x.txt staged\n")
            os.remove(os.path.join(tree, "x.txt"))
            if " -m " in command:
                # git refuses `-m` over a path the working tree holds otherwise
                # (`f.txt`, `g.txt`), and writes over the one it no longer holds.
                git(tree, "restore", "--staged", "--worktree", "--", "f.txt")
                git(tree, "rm", "-q", "--cached", "-f", "--", "g.txt")
            self.refused(command, cwd=tree)
            subprocess.run(command, shell=True, cwd=tree, env=GIT_ENV, capture_output=True, check=True)
            self.assertNotEqual(index_holds(tree, rel), rel + " staged\n", command)
            self.assertNotEqual(read(os.path.join(tree, rel)), rel + " staged\n", command)


REPO = os.path.dirname(os.path.dirname(HOOKS))
ZWSP = chr(0x200B)
RLO = chr(0x202E)
ESC = chr(0x1B)
ZWJ = chr(0x200D)


class Message(unittest.TestCase):
    """Defect 378: a commit's message is read for the characters the `unseen`
    suite refuses in a document, from that suite's own list."""

    def setUp(self):
        self.top = fresh("hooks-378-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        with open(os.path.join(REPO, "tests", "harness", "suite_unseen.hero"), encoding="utf-8") as handle:
            write(os.path.join(self.tree, "tests", "harness", "suite_unseen.hero"), handle.read())

    def said(self, command):
        return guard_bash.verdict(command, self.tree)

    def test_a_message_file_holding_a_zero_width_space_is_refused_with_its_place(self):
        write(os.path.join(self.tree, "msg.txt"), "Subject\n\nA body with" + ZWSP + " one.\n")
        said = self.said("git commit -F msg.txt -- a.hero")
        self.assertIsNotNone(said)
        self.assertIn("U+200B at line 3, column 12 of `msg.txt`", said)

    def test_a_message_given_with_m_is_read(self):
        said = self.said("git commit -m 'abc" + RLO + "def' -- a.hero")
        self.assertIsNotNone(said)
        self.assertIn("U+202E", said)
        self.assertIsNotNone(self.said("git commit --message='x" + ESC + "' -- a.hero"))
        self.assertIsNotNone(self.said("git commit -Fmsg.txt -m ok -m 'y" + ZWSP + "' -- a.hero"))

    def test_a_message_read_from_stdin_or_a_substitution_is_read_in_the_heredoc(self):
        self.assertIsNotNone(self.said("git commit -F - -- a.hero <<'EOF'\nSubject" + ZWSP + "\nEOF"))
        self.assertIsNotNone(self.said("git commit -m \"$(cat <<'EOF'\nSubject\n\nbody" + ESC + "\nEOF\n)\" -- a.hero"))

    def test_a_merge_and_a_tag_message_are_read(self):
        self.assertIsNotNone(self.said("git merge -m 'm" + ZWSP + "' lane-x"))
        self.assertIsNotNone(self.said("git tag -a v0 -m 't" + ZWSP + "'"))

    def test_a_clean_message_and_what_text_spells_with_pass(self):
        write(os.path.join(self.tree, "msg.txt"), "Subject\n\n\tA tab, a joiner " + ZWJ + " and an é.\n")
        self.assertIsNone(self.said("git commit -F msg.txt -- a.hero"))

    def test_the_list_is_the_suite_s_own(self):
        write(os.path.join(self.tree, "tests", "harness", "suite_unseen.hero"), 'constant REFUSED: [str]\n    [\n        "88 88"\n    ]\n')
        self.assertIsNotNone(self.said("git commit -m 'aXb' -- a.hero"))
        self.assertIsNone(self.said("git commit -m 'a" + ZWSP + "b' -- a.hero"))


ANNOTATIONS = '''constant DIRECTORIES: [str]
    [
        "tests/golden/check"
        "tests/golden/unsupported"
        "tests/golden/permissive"
        "tests/golden/full"
    ]

constant RUN_ROOTS: [str]
    [
        "tests/golden/fixedbugs"
        "tests/golden/surface-fixtures"
    ]
'''

CANONICAL = '''constant SOURCE_DIRS: [str]
    [
        "compiler"
        "tests/harness"
        "examples"
        "tests/golden/run"
        "tests/golden/ir"
        "tests/golden/emit"
        "tests/golden/fixedbugs"
    ]
'''


def answer(tree, suite, code, text):
    """What the stand-in's harness says when `suite` is run in `tree`."""
    write(os.path.join(tree, "answer-" + suite), text)
    write(os.path.join(tree, "answer-" + suite + ".code"), str(code) + "\n")


def runs(tree):
    """The harness runs the stand-in of `tree` was asked for, as `<suite> <word>`."""
    out = []
    for call in calls(tree):
        said = call.split("|", 1)[1].split()
        if said and said[0] == "run":
            out.append(" ".join(said[4:]))
    return out


class Marks(unittest.TestCase):
    """Defect 334: a staged golden case holding a diagnostic on purpose is
    judged by its marks, asked of the `annotations` suite once, not by `fmt`."""

    def setUp(self):
        self.top = fresh("hooks-334-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)

    def case(self, rel, marked=True, expected=True):
        staged(self.tree, rel, "BROKEN on purpose" + ("  #~ unknown_escape" if marked else "") + "\n")
        if expected:
            staged(self.tree, rel[: -len(".hero")] + ".expected", "x.hero:1:1: error[unknown_escape]: ...\n")

    def commit(self, *rels):
        return guard_bash.verdict("git commit -F m -- " + " ".join(rels), self.tree)

    def test_a_marked_case_its_suite_passes_is_committed(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-900-a): 1 passed, 0 failed\n")
        self.case("tests/golden/check/fixedbugs-900-a.hero")
        self.assertIsNone(self.commit("tests/golden/check/fixedbugs-900-a.hero"))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-900-a"])

    def test_a_marked_case_its_suite_fails_is_refused_with_the_suite_words(self):
        answer(
            self.tree, "annotations", 1,
            "FAIL annotations/fixedbugs-900-a\n  the annotations and the diagnostics disagree\n"
            "  annotations (only fixedbugs-900-a): 0 passed, 1 failed\n",
        )
        self.case("tests/golden/check/fixedbugs-900-a.hero")
        said = self.commit("tests/golden/check/fixedbugs-900-a.hero")
        self.assertIsNotNone(said)
        self.assertIn("marks and its expectation disagree", said)
        self.assertIn("the annotations and the diagnostics disagree", said)
        self.assertNotIn("does not parse", said)

    def test_several_marked_cases_are_asked_in_one_run(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-90): 2 passed, 0 failed\n")
        self.case("tests/golden/check/fixedbugs-900-a.hero")
        self.case("tests/golden/unsupported/fixedbugs-901-b.hero")
        self.assertIsNone(self.commit("tests/golden"))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-90"])

    def test_a_marked_case_in_the_run_roots_is_left_to_the_whole_suite(self):
        self.case("tests/golden/surface-fixtures/brackets/a.hero", expected=False)
        self.assertIsNone(self.commit("tests/golden/surface-fixtures/brackets/a.hero"))
        self.assertEqual(runs(self.tree), [])

    def test_an_unmarked_case_fmt_refuses_does_not_parse(self):
        self.case("tests/golden/check/plain.hero", marked=False)
        self.assertIn("tests/golden/check/plain.hero does not parse", self.commit("tests/golden/check/plain.hero"))

    def test_a_marked_program_that_must_run_keeps_the_fmt_verdict(self):
        self.case("tests/golden/run/prog.hero")
        self.assertIn("tests/golden/run/prog.hero does not parse", self.commit("tests/golden/run/prog.hero"))
        self.assertEqual(runs(self.tree), [])

    def test_a_marked_case_with_no_expectation_keeps_the_fmt_verdict(self):
        self.case("tests/golden/check/lonely.hero", expected=False)
        self.assertIn("does not parse", self.commit("tests/golden/check/lonely.hero"))

    def test_a_suite_that_cannot_answer_gives_no_opinion(self):
        self.case("tests/golden/check/fixedbugs-900-a.hero")
        self.assertIsNone(self.commit("tests/golden/check/fixedbugs-900-a.hero"))

    def test_a_run_past_its_bound_is_ended_with_its_children(self):
        import marks

        pids = os.path.join(self.top, "pids")
        script = "sleep 30 & echo $! > " + pids + "; sleep 30"
        self.assertIsNone(marks.bounded(["sh", "-c", script], self.top, limit=1.0))
        with open(pids, encoding="utf-8") as handle:
            orphan = int(handle.read().strip())
        # Ended, and reaped by whoever inherits it: a moment is allowed for that.
        import time

        for _ in range(30):
            try:
                os.kill(orphan, 0)
            except ProcessLookupError:
                break
            time.sleep(0.1)
        with self.assertRaises(ProcessLookupError):
            os.kill(orphan, 0)

    def test_the_write_hook_asks_no_run_of_a_case_the_narrowed_suite_does_not_judge(self):
        prog = write(os.path.join(self.tree, "tests", "golden", "run", "prog.hero"), "fine\n")
        write(os.path.join(self.tree, "tests", "golden", "run", "prog.expected"), "42\n")
        code, said = written(self.tree, prog)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), [])

    def test_the_write_hook_tells_a_marked_case_its_suite_fails(self):
        answer(self.tree, "annotations", 1, "FAIL annotations/w\n  disagree\n")
        write(os.path.join(self.tree, "tests", "golden", "check", "w.expected"), "x\n")
        case = write(os.path.join(self.tree, "tests", "golden", "check", "w.hero"), "BROKEN  #~ unknown_escape\n")
        code, said = written(self.tree, case)
        self.assertEqual(code, 2, said)
        self.assertIn("marks and its expectation disagree", said)
        self.assertEqual(runs(self.tree), ["annotations w"])


class NotCanonicalOnPurpose(unittest.TestCase):
    """Defect 581: a staged golden case that parses and is not canonical on
    purpose, as defect 576's two are, is judged by its marks whatever `fmt`
    answers; a case with no mark, and a program `canonical` reads, are still
    held to `fmt`."""

    def setUp(self):
        self.top = fresh("hooks-581-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)

    def case(self, rel, marked=True, expected=True):
        staged(self.tree, rel, "x: i8 @ -(-128) UNCANONICAL" + ("  #~ int_out_of_range" if marked else "") + "\n")
        if expected:
            staged(self.tree, rel[: -len(".hero")] + ".expected", "x.hero:1:9: error[int_out_of_range]: ...\n")

    def commit(self, *rels):
        return guard_bash.verdict("git commit -F m -- " + " ".join(rels), self.tree)

    def test_a_marked_case_not_canonical_its_suite_passes_is_committed(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-576-a): 1 passed, 0 failed\n")
        self.case("tests/golden/check/fixedbugs-576-a.hero")
        self.assertIsNone(self.commit("tests/golden/check/fixedbugs-576-a.hero"))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-576-a"])

    def test_a_marked_case_not_canonical_its_suite_fails_is_refused_with_the_suite_words(self):
        answer(
            self.tree, "annotations", 1,
            "FAIL annotations/fixedbugs-576-a\n  the annotations and the diagnostics disagree\n"
            "  annotations (only fixedbugs-576-a): 0 passed, 1 failed\n",
        )
        self.case("tests/golden/full/fixedbugs-576-a.hero")
        said = self.commit("tests/golden/full/fixedbugs-576-a.hero")
        self.assertIsNotNone(said)
        self.assertIn("marks and its expectation disagree", said)
        self.assertNotIn("is not canonical", said)

    def test_a_case_with_no_mark_not_canonical_is_still_refused(self):
        answer(self.tree, "annotations", 0, "  annotations (only plain): 1 passed, 0 failed\n")
        self.case("tests/golden/check/plain.hero", marked=False)
        said = self.commit("tests/golden/check/plain.hero")
        self.assertIsNotNone(said)
        self.assertIn("tests/golden/check/plain.hero is not canonical", said)
        self.assertEqual(runs(self.tree), [])

    def test_a_marked_program_not_canonical_keeps_the_fmt_verdict(self):
        for rel in ("tests/golden/run/prog.hero", "tests/golden/fixedbugs/prog.hero"):
            self.case(rel)
            self.assertIn(rel + " is not canonical", self.commit(rel))
        self.assertEqual(runs(self.tree), [])

    def test_a_marked_case_not_canonical_with_no_expectation_keeps_the_fmt_verdict(self):
        self.case("tests/golden/check/lonely.hero", expected=False)
        self.assertIn("tests/golden/check/lonely.hero is not canonical", self.commit("tests/golden/check/lonely.hero"))

    def test_a_marked_case_not_canonical_staged_unlike_its_working_tree_is_left_to_the_gate(self):
        self.case("tests/golden/check/w.hero")
        write(os.path.join(self.tree, "tests", "golden", "check", "w.hero"), "x: i8 @ -(-128) UNCANONICAL  #~ int_out_of_range, edited\n")
        staged(self.tree, "examples/x.hero", "fine\n")
        self.assertIsNone(guard_bash.verdict("git commit -F m -- examples/x.hero", self.tree))
        self.assertEqual(runs(self.tree), [])

    def test_a_merge_carrying_marked_cases_not_canonical_is_concluded(self):
        # The shape that was refused: lane b18-close's merge of a lane whose
        # two cases of defect 576 are not canonical on purpose.
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-576-): 2 passed, 0 failed\n")
        write(os.path.join(self.tree, "a.txt"), "a\n")
        git(self.tree, "add", "--", "a.txt", "tests/harness/suite_annotations.hero")
        git(self.tree, "commit", "-q", "-m", "a", "--", "a.txt", "tests/harness/suite_annotations.hero")
        git(self.tree, "checkout", "-q", "-b", "other")
        self.case("tests/golden/check/fixedbugs-576-a.hero")
        self.case("tests/golden/full/fixedbugs-576-b.hero")
        git(self.tree, "commit", "-q", "-m", "o", "--", "tests/golden")
        git(self.tree, "checkout", "-q", "main")
        write(os.path.join(self.tree, "a.txt"), "a main\n")
        git(self.tree, "commit", "-q", "-m", "m", "--", "a.txt")
        self.assertEqual(git(self.tree, "merge", "--no-commit", "--no-ff", "other", check=False).returncode, 0)
        for command in ("git commit --no-edit", "git merge --continue"):
            self.assertIsNone(guard_bash.verdict(command, self.tree), command)
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-576-"] * 2)
        unmarked = os.path.join(self.tree, "tests", "golden", "check", "fixedbugs-576-a.hero")
        staged(self.tree, "tests/golden/check/fixedbugs-576-a.hero", "x: i8 @ -(-128) UNCANONICAL\n")
        self.assertTrue(os.path.isfile(unmarked))
        said = guard_bash.verdict("git commit --no-edit", self.tree)
        self.assertIsNotNone(said)
        self.assertIn("tests/golden/check/fixedbugs-576-a.hero is not canonical", said)

    # The write-time hook, the same rule through `marks.held_to_marks`: it
    # told 576's case *not canonical* when it was written.
    def written_case(self, rel, marked=True):
        write(os.path.join(self.tree, rel[: -len(".hero")] + ".expected"), "x.hero:1:9: error[int_out_of_range]: ...\n")
        text = "x: i8 @ -(-128) UNCANONICAL" + ("  #~ int_out_of_range" if marked else "") + "\n"
        return written(self.tree, write(os.path.join(self.tree, rel), text))

    def test_the_write_hook_judges_a_marked_case_not_canonical_by_its_marks(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-576-a): 1 passed, 0 failed\n")
        code, said = self.written_case("tests/golden/check/fixedbugs-576-a.hero")
        self.assertEqual((code, said), (0, ""))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-576-a"])

    def test_the_write_hook_tells_a_marked_case_not_canonical_its_suite_fails(self):
        answer(self.tree, "annotations", 1, "FAIL annotations/fixedbugs-576-a\n  disagree\n")
        code, said = self.written_case("tests/golden/full/fixedbugs-576-a.hero")
        self.assertEqual(code, 2, said)
        self.assertIn("marks and its expectation disagree", said)
        self.assertNotIn("is not canonical", said)

    def test_the_write_hook_still_tells_an_unmarked_case_or_a_program_not_canonical(self):
        answer(self.tree, "annotations", 0, "  annotations (only plain): 1 passed, 0 failed\n")
        code, said = self.written_case("tests/golden/check/plain.hero", marked=False)
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        code, said = self.written_case("tests/golden/run/prog.hero")
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)


class FolderCases(unittest.TestCase):
    """Defect 2370: a case that is a folder, `<name>.case/` holding `main.hero`
    and `main.expected` (`tests/harness/cases.hero`), is a case of the golden
    directory above it: marked and not canonical on purpose in an exempt
    directory it is judged by its marks, under the folder's name, its modules
    in a folder inside it too; one under a directory the `canonical` suite
    reads, a flat case's module folder, and a `.case` folder deeper than the
    directory's own entries are still held to `fmt`."""

    UNCANONICAL = "use b\nuse a  UNCANONICAL  #~ module_binding_taken\n"

    def setUp(self):
        self.top = fresh("hooks-2370-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)

    def folder(self, at, name, marked=True, expected=True):
        """The folder case `<at>/<name>.case`, its `main.hero` marked and not
        canonical, staged: the path of its `main.hero`."""
        rel = at + "/" + name + ".case/main.hero"
        staged(self.tree, rel, self.UNCANONICAL if marked else "use b\nuse a  UNCANONICAL\n")
        if expected:
            staged(self.tree, at + "/" + name + ".case/main.expected", "main.hero:2:5: error[module_binding_taken]: ...\n")
        return rel

    def commit(self, *rels):
        return guard_bash.verdict("git commit -F m -- " + " ".join(rels), self.tree)

    def test_the_issue_s_reproducer_a_marked_folder_case_not_canonical_is_committed(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-2367-x): 1 passed, 0 failed\n")
        rel = self.folder("tests/golden/full", "fixedbugs-2367-x")
        self.assertIsNone(self.commit(rel))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-2367-x"])

    def test_a_marked_folder_case_its_suite_fails_is_refused_by_its_name_with_the_suite_words(self):
        answer(
            self.tree, "annotations", 1,
            "FAIL annotations/fixedbugs-2367-x\n  the annotations and the diagnostics disagree\n"
            "  annotations (only fixedbugs-2367-x): 0 passed, 1 failed\n",
        )
        rel = self.folder("tests/golden/check", "fixedbugs-2367-x")
        said = self.commit(rel)
        self.assertIsNotNone(said)
        self.assertIn(rel + "'s marks and its expectation disagree", said)
        self.assertIn("the annotations and the diagnostics disagree", said)
        self.assertNotIn("is not canonical", said)

    def test_a_marked_module_in_a_folder_inside_a_case_is_judged_by_its_case(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-2367-x): 1 passed, 0 failed\n")
        self.folder("tests/golden/full", "fixedbugs-2367-x", marked=False)
        git(self.tree, "commit", "-q", "-m", "case", "--", "tests/golden")
        for module in ("other/zeta.hero", "vendor/rebel/text/strs.hero", "zeta.hero"):
            rel = "tests/golden/full/fixedbugs-2367-x.case/" + module
            staged(self.tree, rel, self.UNCANONICAL)
            self.assertIsNone(self.commit(rel), rel)
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-2367-x"] * 3)

    def test_the_single_file_case_is_judged_as_it_was(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-2367-y): 1 passed, 0 failed\n")
        rel = "tests/golden/full/fixedbugs-2367-y.hero"
        staged(self.tree, rel, self.UNCANONICAL)
        staged(self.tree, "tests/golden/full/fixedbugs-2367-y.expected", "x\n")
        self.assertIsNone(self.commit(rel))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-2367-y"])

    def test_a_folder_case_and_a_flat_one_are_asked_in_one_run(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-2367-): 2 passed, 0 failed\n")
        one = self.folder("tests/golden/full", "fixedbugs-2367-x")
        staged(self.tree, "tests/golden/check/fixedbugs-2367-y.hero", self.UNCANONICAL)
        staged(self.tree, "tests/golden/check/fixedbugs-2367-y.expected", "x\n")
        self.assertIsNone(self.commit(one, "tests/golden/check/fixedbugs-2367-y.hero"))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-2367-"])

    def test_a_folder_case_under_a_directory_not_exempt_is_still_held_to_fmt(self):
        for at in ("tests/golden/run", "tests/golden/fixedbugs", "tests/golden/emit"):
            rel = self.folder(at, "fixedbugs-2367-x")
            self.assertIn(rel + " is not canonical", self.commit(rel))
        self.assertEqual(runs(self.tree), [])

    def test_nothing_beside_a_folder_case_widens(self):
        # A folder of a flat case's modules, a `.case` folder deeper than the
        # directory's own entries, which the harness never reads as a case, a
        # folder named `.case` alone, and a folder case with no expectation.
        for rel in (
            "tests/golden/full/fixedbugs2367/zeta.hero",
            "tests/golden/full/deeper/fixedbugs-2367-x.case/main.hero",
            "tests/golden/full/.case/main.hero",
        ):
            staged(self.tree, rel, self.UNCANONICAL)
            self.assertIn(rel + " is not canonical", self.commit(rel))
        rel = self.folder("tests/golden/full", "lonely", expected=False)
        self.assertIn(rel + " is not canonical", self.commit(rel))
        self.assertEqual(runs(self.tree), [])

    def test_a_folder_case_with_no_mark_not_canonical_is_still_refused(self):
        rel = self.folder("tests/golden/full", "plain", marked=False)
        self.assertIn(rel + " is not canonical", self.commit(rel))
        self.assertEqual(runs(self.tree), [])

    def test_the_write_hook_judges_a_marked_folder_case_by_its_marks_under_its_name(self):
        answer(self.tree, "annotations", 0, "  annotations (only fixedbugs-2367-x): 1 passed, 0 failed\n")
        rel = self.folder("tests/golden/full", "fixedbugs-2367-x")
        code, said = written(self.tree, os.path.join(self.tree, rel))
        self.assertEqual((code, said), (0, ""))
        code, said = written(self.tree, os.path.join(self.tree, rel[: -len(".hero")] + ".expected"))
        self.assertEqual((code, said), (0, ""))
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-2367-x"] * 2)

    def test_the_write_hook_tells_a_folder_case_its_suite_fails(self):
        answer(self.tree, "annotations", 1, "FAIL annotations/fixedbugs-2367-x\n  disagree\n")
        rel = self.folder("tests/golden/full", "fixedbugs-2367-x")
        code, said = written(self.tree, os.path.join(self.tree, rel))
        self.assertEqual(code, 2, said)
        self.assertIn("marks and its expectation disagree", said)
        self.assertNotIn("is not canonical", said)

    def test_the_write_hook_holds_a_folder_case_not_exempt_to_fmt(self):
        rel = self.folder("tests/golden/run", "fixedbugs-2367-x")
        code, said = written(self.tree, os.path.join(self.tree, rel))
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        self.assertEqual(runs(self.tree), [])

    def test_a_case_s_name_and_files_are_the_harness_s(self):
        dirs = ["tests/golden/check", "tests/golden/full"]
        flat = marks.case_of(dirs, "tests/golden/check/a.hero")
        self.assertEqual((flat.name, flat.source, flat.expected), ("a", "tests/golden/check/a.hero", "tests/golden/check/a.expected"))
        for inside in ("main.hero", "zeta.hero", "other/zeta.hero", "a/b/c.hero"):
            case = marks.case_of(dirs, "tests/golden/full/b.case/" + inside)
            self.assertEqual(
                (case.name, case.source, case.expected),
                ("b", "tests/golden/full/b.case/main.hero", "tests/golden/full/b.case/main.expected"),
            )
        for none in (
            "tests/golden/run/b.case/main.hero",
            "tests/golden/full/mods/zeta.hero",
            "tests/golden/full/deeper/b.case/main.hero",
            "tests/golden/full/.case/main.hero",
            "tests/golden/fullness/a.hero",
            "tests/golden/full/b.case",
        ):
            self.assertIsNone(marks.case_of(dirs, none), none)


class ProbeFixtures(unittest.TestCase):
    """Defect 603: a probe fixture under a run root the `canonical` suite does
    not read (`tests/golden/surface-fixtures/`) parses and is not canonical on
    purpose, so the commit guard leaves it to the suites that read it; a
    program of a run root that suite does read (`fixedbugs/`) and a source
    file keep `fmt`'s verdict, a fixture that does not parse is still refused,
    and without the suite's file to read the fixture is held to `fmt`, the
    loud direction."""

    def setUp(self):
        self.top = fresh("hooks-603-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)
        write(os.path.join(self.tree, "tests", "harness", "suite_canonical.hero"), CANONICAL)

    def commit(self, *rels):
        return guard_bash.verdict("git commit -F m -- " + " ".join(rels), self.tree)

    def test_an_unmarked_fixture_not_canonical_is_committed(self):
        staged(self.tree, "tests/golden/surface-fixtures/comments101/pieces.hero", "x: [i64] = a UNCANONICAL\n")
        self.assertIsNone(self.commit("tests/golden/surface-fixtures/comments101/pieces.hero"))
        self.assertEqual(runs(self.tree), [])

    def test_a_program_the_canonical_suite_reads_keeps_the_fmt_verdict(self):
        staged(self.tree, "tests/golden/fixedbugs/prog.hero", "x = 1 UNCANONICAL\n")
        self.assertIn("tests/golden/fixedbugs/prog.hero is not canonical", self.commit("tests/golden/fixedbugs/prog.hero"))
        staged(self.tree, "examples/x.hero", "UNCANONICAL\n")
        self.assertIn("examples/x.hero is not canonical", self.commit("examples/x.hero"))

    def test_a_fixture_that_does_not_parse_is_still_refused(self):
        staged(self.tree, "tests/golden/surface-fixtures/comments101/broken.hero", "BROKEN\n")
        self.assertIn("does not parse", self.commit("tests/golden/surface-fixtures/comments101/broken.hero"))

    def test_without_the_canonical_suite_a_fixture_is_held_to_fmt(self):
        os.remove(os.path.join(self.tree, "tests", "harness", "suite_canonical.hero"))
        staged(self.tree, "tests/golden/surface-fixtures/comments101/pieces.hero", "x = a UNCANONICAL\n")
        self.assertIn("is not canonical", self.commit("tests/golden/surface-fixtures/comments101/pieces.hero"))

    def test_canonical_reads_places_a_file_by_the_suites_own_list(self):
        self.assertTrue(marks.canonical_reads(self.tree, "compiler/x.hero"))
        self.assertTrue(marks.canonical_reads(self.tree, "tests/golden/run/p.hero"))
        self.assertFalse(marks.canonical_reads(self.tree, "tests/golden/surface-fixtures/a/b.hero"))
        self.assertFalse(marks.canonical_reads(self.tree, "tests/golden/check/c.hero"))


PLACED_TREES = 'constant FOLDER: str\n    "heroes.packages"\n'


class PlacedTrees(unittest.TestCase):
    """Defect 3366: a module of a tree a package fetch placed, one of whose
    folders is named exactly `heroes.packages` (`tests/harness/placed_trees.hero`),
    is no source of the `canonical` suite (`is_source`) nor a module `layout`
    counts (`modules_of`), its bytes being its fingerprint's; so the commit
    guard and the write hook hold it to no `fmt` verdict and no ceiling. A
    folder whose name only holds the word is the program's like any other, a
    placed module's marks are still asked, and with no `placed_trees.hero` to
    read nothing is placed, the loud direction."""

    # The issue's own path, as lane dt-fetch's commit carried it.
    AV = "tests/golden/run/fixedbugs-2351-two-fetched-packages-each-read-their-own-header-of-one-name.case/heroes.packages/a@1.0.0-4549c2b95c39a7b1/av.hero"

    def setUp(self):
        self.top = fresh("hooks-3366-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        write(os.path.join(self.tree, "tests", "harness", "placed_trees.hero"), PLACED_TREES)
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)
        write(os.path.join(self.tree, "tests", "harness", "suite_canonical.hero"), CANONICAL)

    def commit(self, *rels):
        return guard_bash.verdict("git commit -F m -- " + " ".join(rels), self.tree)

    def test_the_issue_s_reproducer_a_staged_placed_module_not_canonical_is_committed(self):
        staged(self.tree, self.AV, "function av() -> i64 UNCANONICAL\n")
        self.assertIsNone(self.commit(self.AV))
        self.assertIn(self.tree + "|fmt " + self.AV, calls(self.tree))
        self.assertEqual(runs(self.tree), [])

    def test_a_placed_module_is_held_to_no_fmt_verdict_at_any_depth_staged_or_beside(self):
        for rel, text in (
            ("examples/ini/heroes.packages/rebel@0.1.0-0123456789abcdef/strings.hero", "BROKEN\n"),
            ("examples/ini/heroes.packages/rebel@0.1.0-0123456789abcdef/strings/internal/scan.hero", "UNCANONICAL\n"),
            ("heroes.packages/k@1.0.0-0123456789abcdef/top.hero", "UNCANONICAL\n"),
        ):
            staged(self.tree, rel, text)
            self.assertIsNone(self.commit(rel), rel)
        staged(self.tree, "examples/x.hero", "fine\n")
        self.assertIsNone(guard_bash.verdict("git commit -F m -- examples/x.hero", self.tree))

    def test_a_folder_only_holding_the_word_is_still_refused(self):
        for rel in (
            "examples/ini/heroes.packagesx/strings.hero",
            "examples/ini/my.heroes.packages/strings.hero",
            "tests/golden/run/fixedbugs-2462-a-place-only-passing-through-heroes-packages-is-written.case/app/main.hero",
            "examples/heroes.packages.hero",
        ):
            staged(self.tree, rel, "UNCANONICAL\n")
            self.assertIn(rel + " is not canonical", self.commit(rel), rel)
        staged(self.tree, "examples/ini/heroes.packagesx/broken.hero", "BROKEN\n")
        self.assertIn("examples/ini/heroes.packagesx/broken.hero does not parse", self.commit("examples/ini/heroes.packagesx/broken.hero"))

    def test_the_write_hook_tells_a_placed_module_nothing_and_a_neighbour_its_verdict(self):
        for text in ("UNCANONICAL\n", "BROKEN\n"):
            module = write(os.path.join(self.tree, self.AV), text)
            code, said = written(self.tree, module)
            self.assertEqual(code, 0, said)
            self.assertEqual(said, "")
        beside = write(os.path.join(self.tree, "examples", "ini", "heroes.packagesx", "strings.hero"), "UNCANONICAL\n")
        code, said = written(self.tree, beside)
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)

    def test_a_placed_module_under_the_compiler_counts_against_no_ceiling(self):
        rel = "compiler/heroes.packages/k@1.0.0-0123456789abcdef/big.hero"
        staged(self.tree, rel, "x\n" * 301)
        self.assertIsNone(self.commit(rel))
        code, said = written(self.tree, os.path.join(self.tree, rel))
        self.assertEqual(code, 0, said)
        staged(self.tree, "compiler/big.hero", "x\n" * 301)
        self.assertIn("compiler/big.hero: 301 lines of code", self.commit("compiler/big.hero"))

    def test_a_placed_module_s_marks_are_still_asked(self):
        answer(
            self.tree, "annotations", 1,
            "FAIL annotations/fixedbugs-3366-x\n  the annotations and the diagnostics disagree\n"
            "  annotations (only fixedbugs-3366-x): 0 passed, 1 failed\n",
        )
        case = "tests/golden/check/fixedbugs-3366-x.case/"
        staged(self.tree, case + "main.hero", "use k\n")
        staged(self.tree, case + "main.expected", "x\n")
        rel = case + "heroes.packages/k@1.0.0-0123456789abcdef/k.hero"
        staged(self.tree, rel, "function k() UNCANONICAL  #~ unknown_function\n")
        said = self.commit(rel)
        self.assertIsNotNone(said)
        self.assertIn("marks and its expectation disagree", said)
        self.assertNotIn("is not canonical", said)
        self.assertEqual(runs(self.tree), ["annotations fixedbugs-3366-x"])

    def test_without_the_placed_trees_module_a_placed_file_is_held_to_fmt(self):
        os.remove(os.path.join(self.tree, "tests", "harness", "placed_trees.hero"))
        staged(self.tree, self.AV, "UNCANONICAL\n")
        self.assertIn(self.AV + " is not canonical", self.commit(self.AV))
        code, said = written(self.tree, os.path.join(self.tree, self.AV))
        self.assertEqual(code, 2, said)

    def test_the_folder_s_name_is_read_from_the_tree_and_the_net_s_own_is_heroes_packages(self):
        self.assertEqual(trees.placed_folder(REPO), "heroes.packages")
        write(os.path.join(self.tree, "tests", "harness", "placed_trees.hero"), 'constant FOLDER: str\n    "vendor.trees"\n')
        self.assertTrue(trees.placed(self.tree, "examples/vendor.trees/k/x.hero"))
        self.assertFalse(trees.placed(self.tree, self.AV))
        for broken in ('constant FOLDER: str\n    "a/b"\n', 'constant FOLDER: str\n    heroes.packages\n', 'constant OTHER: str\n    "heroes.packages"\n'):
            write(os.path.join(self.tree, "tests", "harness", "placed_trees.hero"), broken)
            self.assertIsNone(trees.placed_folder(self.tree), broken)
            self.assertFalse(trees.placed(self.tree, self.AV))


class Renamed(unittest.TestCase):
    """Defect 3367: `git diff` pairs a file staged under a new name with the
    one it left and lists it as `R`, or as `C` where `diff.renames` is
    `copies`, so a filter of added and changed files left it out and the file
    rode into the commit unjudged. What the index adds is asked with no
    pairing, `named_hero_files`' own `--no-renames`; each shape witnessed
    against what git calls the entry, or against what it then commits."""

    # Long enough that git reads a file moved with one line added as the same.
    BODY = "".join("line %d\n" % n for n in range(40))

    def setUp(self):
        self.top = fresh("hooks-3367-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        staged(self.tree, "examples/a.hero", self.BODY)
        staged(self.tree, "examples/other.hero", "fine\n")
        git(self.tree, "commit", "-q", "-m", "a", "--", "examples/a.hero", "examples/other.hero")

    def said(self, command):
        return guard_bash.verdict(command, self.tree)

    def refused(self, command):
        said = self.said(command)
        self.assertIsNotNone(said, command)
        return said

    def moved(self, old, new, added=None):
        """`old` moved to `new` in the index, with `added` at its end where
        one is given, staged too."""
        os.makedirs(os.path.dirname(os.path.join(self.tree, new)), exist_ok=True)
        git(self.tree, "mv", "--", old, new)
        if added is not None:
            with open(os.path.join(self.tree, new), "a", encoding="utf-8") as handle:
                handle.write(added)
            git(self.tree, "add", "--", new)

    def called(self):
        """What git calls each staged entry, its letter and its paths."""
        out = git(self.tree, "diff", "--cached", "--name-status").stdout
        return [(row.split("\t")[0][:1], *row.split("\t")[1:]) for row in out.splitlines()]

    def test_the_issue_s_reproducer_a_file_moved_and_edited_beside_the_path_named(self):
        self.moved("examples/a.hero", "examples/b.hero", "UNCANONICAL\n")
        self.assertEqual(self.called(), [("R", "examples/a.hero", "examples/b.hero")])
        said = self.refused("git commit -F m -- examples/other.hero")
        self.assertIn("examples/b.hero is not canonical", said)
        self.assertNotIn("examples/a.hero", said)

    def test_a_file_moved_and_not_edited_is_judged_and_a_canonical_one_passes(self):
        self.moved("examples/a.hero", "examples/b.hero")
        self.assertIsNone(self.said("git commit -F m -- examples/other.hero"))
        self.assertIn(self.tree + "|fmt examples/b.hero", calls(self.tree))
        staged(self.tree, "examples/c.hero", self.BODY + "BROKEN\n")
        git(self.tree, "commit", "-q", "-m", "c", "--", "examples/c.hero")
        self.moved("examples/c.hero", "examples/d.hero")
        self.assertIn("examples/d.hero does not parse", self.refused("git commit -F m -- examples/other.hero"))

    def test_the_index_s_version_of_a_moved_file_is_the_one_judged(self):
        self.moved("examples/a.hero", "examples/b.hero", "BROKEN\n")
        write(os.path.join(self.tree, "examples", "b.hero"), "fine\n")
        self.assertIn("examples/b.hero does not parse as the index holds it", self.refused("git commit -F m -- examples/other.hero"))

    def test_a_copy_where_git_is_told_to_find_copies(self):
        git(self.tree, "config", "diff.renames", "copies")
        staged(self.tree, "examples/copy.hero", self.BODY + "BROKEN\n")
        staged(self.tree, "examples/a.hero", self.BODY + "edited\n")
        self.assertIn(("C", "examples/a.hero", "examples/copy.hero"), self.called())
        self.assertIn("examples/copy.hero does not parse", self.refused("git commit -F m -- examples/other.hero"))

    def test_a_link_made_a_file_is_judged_staged_or_named(self):
        os.symlink("a.hero", os.path.join(self.tree, "examples", "link.hero"))
        git(self.tree, "add", "--", "examples/link.hero")
        git(self.tree, "commit", "-q", "-m", "l", "--", "examples/link.hero")
        os.remove(os.path.join(self.tree, "examples", "link.hero"))
        staged(self.tree, "examples/link.hero", "BROKEN\n")
        self.assertEqual(self.called(), [("T", "examples/link.hero")])
        for command in ("git commit -F m -- examples/other.hero", "git commit -F m -- examples/link.hero"):
            self.assertIn("examples/link.hero does not parse", self.refused(command))

    def test_a_file_made_a_link_is_read_through_it_and_never_as_the_path_it_holds(self):
        staged(self.tree, "examples/UNCANONICAL.hero", "fine\n")
        os.remove(os.path.join(self.tree, "examples", "other.hero"))
        os.symlink("UNCANONICAL.hero", os.path.join(self.tree, "examples", "other.hero"))
        git(self.tree, "add", "--", "examples/other.hero")
        self.assertIn(("T", "examples/other.hero"), self.called())
        self.assertIsNone(self.said("git commit -F m -- examples/a.hero"))
        os.remove(os.path.join(self.tree, "examples", "other.hero"))
        write(os.path.join(self.tree, "examples", "other.hero"), "fine, a file again\n")
        self.assertIsNone(self.said("git commit -F m -- examples/a.hero"))

    def test_a_file_moved_into_and_out_of_a_folder_with_a_rule_of_its_own(self):
        staged(self.tree, "examples/big.hero", "x\n" * 301)
        staged(self.tree, "compiler/large.hero", "y\n" * 301)
        git(self.tree, "commit", "-q", "-m", "b", "--", "examples/big.hero", "compiler/large.hero")
        self.moved("compiler/large.hero", "examples/large.hero")
        self.assertIsNone(self.said("git commit -F m -- examples/other.hero"))
        self.moved("examples/big.hero", "compiler/big.hero")
        said = self.refused("git commit -F m -- examples/other.hero")
        self.assertIn("compiler/big.hero: 301 lines of code", said)
        self.assertNotIn("large.hero", said)

    def test_a_file_moved_into_and_out_of_a_placed_tree(self):
        write(os.path.join(self.tree, "tests", "harness", "placed_trees.hero"), PLACED_TREES)
        module = "examples/ini/heroes.packages/k@1.0.0-0123456789abcdef/k.hero"
        self.moved("examples/a.hero", module, "UNCANONICAL\n")
        self.assertIsNone(self.said("git commit -F m -- examples/other.hero"))
        git(self.tree, "commit", "-q", "-m", "p", "--", "examples/a.hero", module)
        self.moved(module, "examples/k.hero")
        self.assertIn("examples/k.hero is not canonical", self.refused("git commit -F m -- examples/other.hero"))

    def test_a_move_named_by_both_its_names_by_the_new_or_by_the_old_alone(self):
        self.moved("examples/a.hero", "examples/b.hero", "BROKEN\n")
        for paths in ("examples/a.hero examples/b.hero", "examples/b.hero", "examples/a.hero", "examples"):
            self.assertEqual(self.refused("git commit -F m -- " + paths).count("examples/b.hero does not parse"), 1, paths)
        git(self.tree, "commit", "-q", "-m", "n", "--", "examples/b.hero")
        self.assertIn("BROKEN", git(self.tree, "show", "HEAD:examples/b.hero").stdout)
        self.assertEqual(self.called(), [("D", "examples/a.hero")])
        self.assertIsNone(self.said("git commit -F m -- examples/a.hero"))

    def test_a_move_named_and_repaired_in_the_working_tree_is_judged_as_git_takes_it(self):
        self.moved("examples/a.hero", "examples/b.hero", "BROKEN\n")
        write(os.path.join(self.tree, "examples", "b.hero"), self.BODY + "fine\n")
        self.assertIsNone(self.said("git commit -F m -- examples/a.hero examples/b.hero"))
        git(self.tree, "commit", "-q", "-m", "n", "--", "examples/a.hero", "examples/b.hero")
        self.assertNotIn("BROKEN", git(self.tree, "show", "HEAD:examples/b.hero").stdout)

    def test_a_move_a_merge_brings_is_judged_by_the_index_it_concludes(self):
        staged(self.tree, "a.txt", "a\n")
        git(self.tree, "commit", "-q", "-m", "t", "--", "a.txt")
        git(self.tree, "checkout", "-q", "-b", "other")
        self.moved("examples/a.hero", "examples/b.hero", "BROKEN\n")
        staged(self.tree, "a.txt", "a other\n")
        git(self.tree, "commit", "-q", "-m", "o", "--", "a.txt", "examples/a.hero", "examples/b.hero")
        git(self.tree, "checkout", "-q", "main")
        staged(self.tree, "a.txt", "a main\n")
        git(self.tree, "commit", "-q", "-m", "m", "--", "a.txt")
        self.assertNotEqual(git(self.tree, "merge", "other", check=False).returncode, 0)
        staged(self.tree, "a.txt", "a resolved\n")
        self.assertIn(("R", "examples/a.hero", "examples/b.hero"), self.called())
        for command in ("git merge --continue", "git commit --no-edit"):
            self.assertIn("examples/b.hero does not parse", self.refused(command))
        git(self.tree, "commit", "-q", "--no-edit")
        self.assertIn("BROKEN", git(self.tree, "show", "HEAD:examples/b.hero").stdout)

    def test_a_name_git_prints_quoted_is_judged(self):
        # Without `-z` git prints "examples/perch\303\251.hero", in quotes,
        # which names no file, so the entry was passed over as a missing one.
        staged(self.tree, "examples/perch\u00e9.hero", "BROKEN\n")
        self.assertIn("examples/perch\u00e9.hero does not parse", self.refused("git commit -F m -- examples/other.hero"))


class Growth(unittest.TestCase):
    """Defect 215: a written `compiler/` module that might grow a text by `+`
    is asked of `layout` narrowed to it; one that cannot asks nothing."""

    GROWN = 'function f(xs: [str]) -> str\n    beside: str @ ""\n\n    for ch in xs\n        beside @ beside + ch\n\n    return beside\n'

    def setUp(self):
        self.top = fresh("hooks-215-")
        self.tree = make_tree(os.path.join(self.top, "tree"))

    def test_a_module_growing_a_text_is_refused_with_the_suite_words(self):
        answer(self.tree, "layout", 1, "FAIL layout/concat\n  a text is grown by pushing\n    compiler/g.hero:5: beside @ beside + ch\n")
        module = write(os.path.join(self.tree, "compiler", "g.hero"), self.GROWN)
        code, said = written(self.tree, module)
        self.assertEqual(code, 2, said)
        self.assertIn("FAIL layout/concat", said)
        self.assertIn("compiler/g.hero:5: beside @ beside + ch", said)
        self.assertEqual(runs(self.tree), ["layout compiler/g.hero"])

    def test_a_module_the_suite_passes_is_quiet(self):
        answer(self.tree, "layout", 0, "  layout (only compiler/g.hero): 3 passed, 0 failed\n")
        module = write(os.path.join(self.tree, "compiler", "g.hero"), self.GROWN)
        code, said = written(self.tree, module)
        self.assertEqual(code, 0, said)

    def test_a_module_that_cannot_grow_a_text_asks_no_run(self):
        module = write(os.path.join(self.tree, "compiler", "n.hero"), "function f(n: i64) -> i64\n    at: i64 @ 0\n    at @ at + 1\n    return at\n")
        code, said = written(self.tree, module)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), [])

    def test_the_prefilter_holds_every_shape_the_suite_refuses(self):
        import ceiling

        appends = ["l.tokens @ l.tokens.push("]
        for text in (
            self.GROWN,
            "function f(@out: str)\n    out @ out + \"x\"\n",
            '    p.page @ p.page + "line\\n"\n',
            "    l.tokens @ l.tokens.push(t)\n",
            "    c.tokens[i] @ t\n",
            "    c.tokens[i].kind @ .newline\n",
            "    kept(@c.tokens, 1)\n",
            "    r.out.diagnostics @ r.out.diagnostics.push(d)\n",
            'function f() -> str\n    out: str @ ""\n    match k\n        .a => out @ out + "a"\n',
        ):
            self.assertTrue(ceiling.might_grow(text, appends), text)
        for text in (
            "    at @ at + 1\n",
            "    p.page @ p.page + word\n",
            "    r.items @ r.items.push(x)\n",
            "    n = c.tokens.len()\n",
            "    t = c.tokens[i]\n",
        ):
            self.assertFalse(ceiling.might_grow(text, appends), text)


class EveryAnswer(unittest.TestCase):
    """Defect 493: a write is asked every question the hook can answer, and
    told every answer; a refusal never hides the ceiling, nor the questions
    after it, since the `heroes fmt --in-place` that answers *not canonical*
    is a shell command and runs no write hook."""

    def setUp(self):
        self.top = fresh("hooks-493-")
        self.tree = make_tree(os.path.join(self.top, "tree"))

    def module(self, name, last, lines=300):
        """A `compiler/` module of `lines` lines of code then `last`."""
        return write(os.path.join(self.tree, "compiler", name), "x\n" * lines + last + "\n")

    def test_a_module_not_canonical_is_told_its_ceiling_too(self):
        code, said = written(self.tree, self.module("big.hero", "UNCANONICAL"))
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        self.assertIn("compiler/big.hero: 301 lines of code in its canonical form", said)

    def test_the_canonical_form_is_counted_not_the_text_as_written(self):
        code, said = written(self.tree, self.module("split.hero", "SPLIT", lines=299))
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        self.assertIn("301 lines of code in its canonical form", said)

    def test_a_module_that_does_not_check_is_told_its_ceiling_too(self):
        code, said = written(self.tree, self.module("big.hero", "UNCHECKED"))
        self.assertEqual(code, 2, said)
        self.assertIn("does not check", said)
        self.assertIn("compiler/big.hero: 301 lines of code", said)

    def test_a_module_that_does_not_parse_is_told_its_ceiling_as_written(self):
        code, said = written(self.tree, self.module("big.hero", "BROKEN"))
        self.assertEqual(code, 2, said)
        self.assertIn("does not parse", said)
        self.assertIn("301 lines of code in the text as written", said)
        self.assertNotIn("check compiler/main.hero", " ".join(calls(self.tree)))

    def test_a_module_refused_by_an_older_compiler_is_told_its_ceiling_too(self):
        write(os.path.join(self.tree, "compiler", "lexer.hero"), "# moved\n", T0 + 200)
        code, said = written(self.tree, self.module("big.hero", "UNCANONICAL"))
        self.assertEqual(code, 2, said)
        self.assertIn("older than its tree", said)
        self.assertIn("compiler/big.hero: 301 lines of code", said)

    def test_a_module_not_canonical_is_still_checked(self):
        code, said = written(self.tree, self.module("small.hero", "UNCANONICAL UNCHECKED", lines=3))
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        self.assertIn("does not check", said)
        self.assertIn(self.tree + "|check compiler/main.hero", calls(self.tree))

    def test_a_module_not_canonical_is_still_asked_its_growth(self):
        answer(self.tree, "layout", 1, "FAIL layout/concat\n  a text is grown by pushing\n")
        module = write(os.path.join(self.tree, "compiler", "g.hero"), Growth.GROWN + "# UNCANONICAL\n")
        code, said = written(self.tree, module)
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        self.assertIn("FAIL layout/concat", said)

    def test_a_case_not_canonical_is_still_asked_its_marks(self):
        write(os.path.join(self.tree, "tests", "harness", "suite_annotations.hero"), ANNOTATIONS)
        answer(self.tree, "annotations", 1, "FAIL annotations/w\n  disagree\n")
        write(os.path.join(self.tree, "tests", "golden", "check", "w.expected"), "x\n")
        case = write(os.path.join(self.tree, "tests", "golden", "check", "w.hero"), "UNCANONICAL\n")
        code, said = written(self.tree, case)
        self.assertEqual(code, 2, said)
        self.assertIn("is not canonical", said)
        self.assertIn("marks and its expectation disagree", said)

    def test_a_module_under_its_ceiling_and_canonical_is_quiet(self):
        code, said = written(self.tree, self.module("fine.hero", "y", lines=299))
        self.assertEqual((code, said), (0, ""))

    def test_a_spent_budget_asks_no_slow_question(self):
        import fmt_check
        import time

        kept = fmt_check.STARTED
        try:
            fmt_check.STARTED = time.monotonic() - fmt_check.marks.LIMIT
            self.assertIsNone(fmt_check.left())
            self.assertIsNone(fmt_check.ask("/bin/sleep", ["30"], self.top))
            fmt_check.STARTED = time.monotonic() - fmt_check.marks.LIMIT + fmt_check.FLOOR + 1
            started = time.monotonic()
            self.assertIsNone(fmt_check.ask("/bin/sleep", ["30"], self.top))
            self.assertLess(time.monotonic() - started, 20)
        finally:
            fmt_check.STARTED = kept


class GithubWrites(unittest.TestCase):
    """Defects 671 and 672, panel 212: a GitHub write, and the credential
    itself, are refused in the assistant's shell, whatever the permission
    files allow; a read is not."""

    def setUp(self):
        self.top = fresh("hooks-671-")
        self.tree = make_tree(os.path.join(self.top, "tree"))

    def said(self, command):
        return guard_bash.verdict(command, self.tree)

    def test_gh_api_with_a_field_is_a_post_and_is_refused(self):
        said = self.said("gh api repos/heroes-lang/heroes/issues -f title=x")
        self.assertIsNotNone(said)
        self.assertIn("POST", said)
        self.assertIn("a field or an input switches it to POST", said)
        self.assertIsNotNone(self.said("gh api repos/heroes-lang/heroes/issues -F title=x"))
        self.assertIsNotNone(self.said("gh api repos/heroes-lang/heroes/issues --raw-field title=x"))
        self.assertIsNotNone(self.said("gh api repos/heroes-lang/heroes/issues --input body.json"))
        self.assertIsNotNone(self.said("gh api -i repos/heroes-lang/heroes/issues --input -"))

    def test_gh_api_with_a_writing_method_is_refused_in_every_spelling(self):
        for spelling in ("-X POST", "-XPOST", "--method POST", "--method=patch", "-X DELETE", "-X PUT", "-X patch"):
            self.assertIsNotNone(self.said("gh api " + spelling + " repos/heroes-lang/heroes/issues/1"), spelling)
        self.assertIsNotNone(self.said("gh api repos/heroes-lang/heroes/labels/x -X DELETE"))

    def test_gh_api_reads_pass(self):
        self.assertIsNone(self.said("gh api repos/heroes-lang/heroes"))
        self.assertIsNone(self.said("gh api -i repos/heroes-lang/heroes --jq .full_name"))
        self.assertIsNone(self.said("gh api -X GET repos/heroes-lang/heroes/issues -f per_page=1"))
        self.assertIsNone(self.said("gh api --paginate repos/heroes-lang/heroes/issues?state=all"))
        self.assertIsNone(self.said("gh api rate_limit --jq '.resources.core'"))
        self.assertIsNone(self.said("gh api -H 'Accept: application/json' orgs/heroes-lang/issue-fields"))

    def test_the_markdown_renderer_and_a_graphql_query_write_nothing_and_pass(self):
        self.assertIsNone(self.said("gh api markdown -f text='#1 and @x' -f mode=gfm -f context=heroes-lang/heroes"))
        self.assertIsNone(self.said("gh api /markdown -X POST -f text=hi"))
        self.assertIsNone(self.said("gh api graphql -f query='{ viewer { login } }'"))
        self.assertIsNone(self.said("gh api graphql -i --input query.json"))

    def test_a_graphql_mutation_is_refused_however_it_is_spelled(self):
        self.assertIsNotNone(self.said("gh api graphql -f query='mutation { addComment(input: {}) { clientMutationId } }'"))
        self.assertIsNotNone(self.said("gh api graphql -f query='MUTATION { x }'"))

    def test_the_write_subcommands_are_refused_and_the_reads_pass(self):
        for write in ("issue create -t x", "issue edit 1", "issue close 1", "issue comment 1 -b x", "issue delete 1",
                      "label create x", "label delete x --yes", "repo delete heroes-lang/heroes --yes",
                      "repo create x", "repo edit --enable-issues=false", "run rerun 1", "run cancel 1",
                      "run delete 1", "release create v1", "release delete v1", "pr merge 1", "milestone create",
                      "workflow run ci.yml", "secret set X", "gist create f"):
            self.assertIsNotNone(self.said("gh " + write), write)
        for read in ("issue list", "issue view 1", "pr list", "pr checks 1", "pr diff 1", "run view 1", "run list",
                     "run watch 1", "release view v1", "label list", "repo view heroes-lang/heroes",
                     "repo clone heroes-lang/heroes", "search issues x", "auth status", "--version", "help"):
            self.assertIsNone(self.said("gh " + read), read)

    def test_the_credential_is_never_printed_and_auth_changes_are_the_authors(self):
        said = self.said("gh auth token")
        self.assertIsNotNone(said)
        self.assertIn("leaked secret", said)
        self.assertIsNotNone(self.said("gh auth token --hostname github.com"))
        self.assertIsNotNone(self.said("gh auth refresh -s admin:org"))
        self.assertIsNotNone(self.said("gh auth login"))
        self.assertIsNotNone(self.said("gh auth logout"))
        self.assertIsNone(self.said("gh auth status"))

    def test_a_wrapper_or_a_shell_or_a_global_flag_does_not_hide_the_command(self):
        self.assertIsNotNone(self.said("caffeinate -i gh issue create -t x"))
        self.assertIsNotNone(self.said("env GH_HOST=github.com gh api -f a=b repos/heroes-lang/heroes/issues"))
        self.assertIsNotNone(self.said("/usr/bin/time -p gh issue close 1"))
        self.assertIsNotNone(self.said("sh -c 'gh issue close 1'"))
        self.assertIsNotNone(self.said("gh -R heroes-lang/heroes issue create -t x"))
        self.assertIsNotNone(self.said("gh issue create -R heroes-lang/heroes -t x"))
        self.assertIsNone(self.said("gh -R heroes-lang/heroes issue list"))
        self.assertIsNotNone(self.said("cd /tmp && gh label delete x"))
        self.assertIsNotNone(self.said("true; gh api repos/a/b -X DELETE"))

    def test_a_word_that_only_mentions_gh_is_not_a_command(self):
        self.assertIsNone(self.said("echo gh issue create"))
        self.assertIsNone(self.said("grep -rn 'gh api' .claude/"))
        self.assertIsNone(self.said("git log --oneline --grep='gh issue create'"))


class HeldOut(unittest.TestCase):
    """Issue 2156, 2026-10-21: a held-out task in clear is read by no model, so
    a command naming `held-out-draft/` or `build/opened/` is refused in the
    assistant's shell, save the thesis instrument's words that print no word
    of a task; and the file tools are denied the same folders by the
    settings."""

    def setUp(self):
        self.top = fresh("hooks-2156-")
        self.tree = make_tree(os.path.join(self.top, "tree"))

    def said(self, command):
        return guard_bash.verdict(command, self.tree)

    def test_a_reader_a_walk_or_a_move_into_either_folder_is_refused(self):
        for command in ("cat held-out-draft/suite/01/task.md", "ls held-out-draft", "ls ./held-out-draft/",
                        "cd held-out-draft && ls", "head -n 3 build/opened/03/cases/1.expected",
                        "grep -rn x held-out-draft/", "cp -R build/opened /tmp/x",
                        "find /Users/x/repo/held-out-draft -name '*.md'", "sed -n 1,9p held-out-draft/suite/07/reference.hero",
                        "python3 -I -c 'print(1)' --path=held-out-draft/suite"):
            said = self.said(command)
            self.assertIsNotNone(said, command)
            self.assertIn("held out no longer", said)

    def test_a_wrapper_or_a_shell_does_not_hide_it(self):
        self.assertIsNotNone(self.said("caffeinate -i cat held-out-draft/suite/01/task.md"))
        self.assertIsNotNone(self.said("sh -c 'cat held-out-draft/suite/01/task.md'"))
        self.assertIsNotNone(self.said("true; less build/opened/02/task.md"))

    def test_the_instruments_words_that_print_no_task_pass_and_the_others_are_refused(self):
        start = "./heroes-next run tests/harness/thesis.hero -- "
        for word in ("lint held-out-draft/suite", "tasks held-out-draft/suite --label held-out",
                     "seal held-out-draft/suite -o tests/thesis/held-out/suite.enc --key HEROES_TASKS_KEY",
                     "canary held-out-draft/suite", "scaffold held-out-draft/suite 07",
                     "unseal --sealed tests/thesis/held-out/suite.enc --into build/opened",
                     "dry held-out-draft/suite --mute", "dry build/opened --arm control --mute --compiler ./heroes-next"):
            self.assertIsNone(self.said(start + word), word)
            self.assertIsNone(self.said("caffeinate -i " + start + word), word)
        for word in ("dry held-out-draft/suite", "grade x.hero --task held-out-draft/suite/01",
                     "plan held-out-draft/suite --model claude-sonnet-5-5", "report build/opened"):
            self.assertIsNotNone(self.said(start + word), word)

    def test_a_word_that_only_mentions_a_folder_is_not_a_path_into_it(self):
        self.assertIsNone(self.said("git commit -m 'the kit: lint reads held-out-draft/suite' -- .gitignore"))
        self.assertIsNone(self.said("grep -n held-out .gitignore"))
        self.assertIsNone(self.said("ls tests/thesis/held-out"))
        self.assertIsNone(self.said("ls build/thesis-1234/opened-not"))
        self.assertIsNone(self.said("cat docs/metrics/writing-a-held-out-task.md"))

    def test_the_settings_deny_the_file_tools_both_folders(self):
        with open(os.path.join(os.path.dirname(HOOKS), "settings.json"), encoding="utf-8") as f:
            deny = json.load(f)["permissions"]["deny"]
        for tool in ("Read", "Edit"):
            for folder in ("held-out-draft", "build/opened"):
                self.assertIn(tool + "(/" + folder + "/**)", deny)
                self.assertIn(tool + "(**/" + folder + "/**)", deny)


class Credit(unittest.TestCase):
    """CL-083, 2026-10-11: a file the code cites a defect in is asked of the
    `records` suite narrowed to it. Since the author's seven answers of
    2026-10-12 the issues are GitHub's, so an issue file of `issues/` is asked
    nothing, and the narrowed run reads the defects' names from the copy the
    last full run kept, skipping, and so saying nothing, where there is none."""

    def setUp(self):
        self.top = fresh("hooks-credit-")
        self.tree = make_tree(os.path.join(self.top, "tree"))
        self.issue = os.path.join("issues", "2026-10", "11", "2026-10-11-1501-x.md")

    def test_an_issue_file_is_asked_nothing(self):
        answer(self.tree, "records", 1, "FAIL records/prior-art\n  a refusal no run may give\n")
        issue = write(os.path.join(self.tree, self.issue), "---\nkind: task\n---\n\ndefect 9\n")
        code, said = written(self.tree, issue)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), [])

    def test_a_cited_file_whose_register_copy_is_absent_says_nothing(self):
        answer(
            self.tree, "records", 0,
            "SKIP records/defects-cited\n  no copy of the defects' names at build/defect-register\n"
            "  records: 0 passed, 0 failed\nharness: 0 passed, 0 failed\n",
        )
        cites = write(os.path.join(self.tree, "runtime", "x.c"), "/* Defect 9 */\n")
        code, said = written(self.tree, cites)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), ["records runtime/x.c"])

    def test_a_document_outside_issues_is_not_asked(self):
        doc = write(os.path.join(self.tree, "docs", "x.md"), "defect 9\n")
        code, said = written(self.tree, doc)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), [])

    def test_a_c_file_citing_a_defect_is_asked_and_one_citing_none_is_not(self):
        answer(self.tree, "records", 1, "FAIL records/defects-cited\n  runtime/x.c:1: defect 9 names no defect the copy of GitHub's names at build/defect-register holds\n")
        cites = write(os.path.join(self.tree, "runtime", "x.c"), "/* Defect 9 */\n")
        code, said = written(self.tree, cites)
        self.assertEqual(code, 2, said)
        self.assertIn("defect 9 names no defect", said)
        self.assertEqual(runs(self.tree), ["records runtime/x.c"])
        quiet = write(os.path.join(self.tree, "runtime", "y.c"), "/* no number, and defect_register is a name */\n")
        code, said = written(self.tree, quiet)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), ["records runtime/x.c"])

    def test_a_harness_module_citing_a_defect_is_asked_beside_its_check(self):
        answer(self.tree, "records", 0, "  records: 1 passed, 0 failed\n")
        module = write(os.path.join(self.tree, "tests", "harness", "m.hero"), "# defects 9 and 10\n")
        code, said = written(self.tree, module)
        self.assertEqual(code, 0, said)
        self.assertEqual(runs(self.tree), ["records tests/harness/m.hero"])
        self.assertIn(self.tree + "|check tests/harness/m.hero", calls(self.tree))

    def test_a_cited_file_in_a_tree_with_no_compiler_is_told_so(self):
        bare = make_tree(os.path.join(self.top, "bare"), compiler=False)
        cites = write(os.path.join(bare, "runtime", "x.c"), "/* defect 9 */\n")
        code, said = written(bare, cites)
        self.assertEqual(code, 2, said)
        self.assertIn("not judged", said)
        self.assertIn("`records` suite", said)


class TrackedAsks(unittest.TestCase):
    """Panel 212's R7, the guard's other half, as the author's seven answers of
    2026-10-12 amended it: opening, commenting on, closing and correcting an
    issue through the transcription program is asked once, by that answer, so
    `push`, `repair` and the words of the issues on GitHub, `file`, `close`,
    `comment`, `edit` and `open`, are asked nothing; a milestone, a label and an
    interaction limit stay asked every time, so `prepare` and `finish`, which
    write them from a `gh` they spawn and no rule of the shell guard can see,
    are asked before every run, however each is spelled. A rule is read as the
    harness reads one, `*` standing for any text; that an `ask` outranks an
    `allow` is the harness's order."""

    def setUp(self):
        with open(os.path.join(os.path.dirname(HOOKS), "settings.json"), encoding="utf-8") as f:
            self.permissions = json.load(f)["permissions"]

    def matched(self, kind, command):
        import fnmatch

        return [rule for rule in self.permissions.get(kind, [])
                if rule.startswith("Bash(") and rule.endswith(")")
                and fnmatch.fnmatchcase(command, rule[len("Bash("):-1])]

    # The push rule as the author's answer of 2026-11-09 narrowed it
    # (`ce9c288c3`): every form that reaches GitHub is asked, a push to the
    # Windows box never is. Until defect 2412 this test pinned the one rule
    # that commit replaced, and was red from that commit on.
    ASKED = ["Bash(git push)", "Bash(git push -*)", "Bash(git push origin*)",
             "Bash(git push git@*)", "Bash(git push https*)"]

    def test_the_program_asks_nothing_and_a_push_is_still_asked(self):
        # The transcription's prepare and finish, asked every time, left with
        # the folder of issue files on 2026-10-12, and so did their asks.
        self.assertEqual(self.permissions.get("ask", []), self.ASKED)
        for command in ("git push", "git push origin HEAD:main", "git push --tags", "git push -u origin main",
                        "git push git@github.com:heroes-lang/heroes.git main",
                        "git push https://github.com/heroes-lang/heroes.git main"):
            self.assertTrue(self.matched("ask", command), command)

    def test_a_push_to_the_box_is_never_asked_and_a_force_push_is_still_refused(self):
        for command in ("git push win main", "git push win HEAD:refs/heads/lane"):
            self.assertFalse(self.matched("ask", command), command)
            self.assertFalse(self.matched("deny", command), command)
        for command in ("git push -f origin main", "git push --force origin main", "git push --force-with-lease"):
            self.assertTrue(self.matched("deny", command), command)

    def test_the_writes_asked_once_ask_nothing_and_none_is_denied(self):
        for word in ("file /tmp/x/2026-10-12-1800-a.md", "close 2031 /tmp/x/closing.md",
                     "comment 2031 /tmp/x/text.md", "edit 2031 /tmp/x/2026-10-12-1800-a.md",
                     "open --kind defect --json"):
            for start in ("./heroes", "caffeinate -i ./heroes"):
                command = start + " run tests/harness/issues.hero -- " + word
                self.assertFalse(self.matched("ask", command), command)
                self.assertFalse(self.matched("deny", command), command)
            self.assertTrue(self.matched("allow", "./heroes run tests/harness/issues.hero -- " + word), word)

    def test_the_reads_ask_nothing(self):
        for command in ("./heroes run tests/harness/issues.hero -- draft /tmp/x/2026-10-12-1800-a.md",
                        "./heroes run tests/harness/issues.hero -- open",
                        "./heroes run tests/harness/main.hero -- ./heroes records"):
            self.assertFalse(self.matched("ask", command), command)
            self.assertTrue(self.matched("allow", command), command)


class TaggedPush(unittest.TestCase):
    """Defect 2198: a push that can carry an `m-*` tag is judged by
    `records/tagged` with the tag placed, and goes through on a pass alone; a
    branch's push is not judged."""

    CARRY = ("git push origin main m-rechecked-issues", "git push origin --tags", "git push --follow-tags origin main",
             "git push origin refs/tags/m-x", "git push origin +m-x", "git push origin m-x:refs/tags/m-x",
             "git push origin tag m-x", "git push --mirror origin", "git push --repo=origin m-x",
             "git push --repo origin m-x", "git push -o ci.skip origin m-x", "git push origin -- m-x",
             "git -C . push origin main m-x")
    BRANCH = ("git push origin main", "git push", "git push origin", "git push m-remote main", "git push origin main:main",
              "git push origin v1.0.0", "git push -o m-x origin main", "git push --dry-run origin main",
              "git push origin tag v1.0.0", "git push origin refs/heads/m-branch-is-a-branch-only-when-named-so:refs/heads/x")

    def setUp(self):
        self.top = fresh("hooks-2198-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)

    def said(self, command, cwd=None):
        return guard_bash.verdict(command, cwd or self.tree)

    def test_which_pushes_can_carry_a_milestone_tag(self):
        for command in self.CARRY:
            words = command.split()
            rest = words[words.index("push") + 1:]
            self.assertTrue(tagged.carries_tag(rest), command)
        for command in self.BRANCH:
            words = command.split()
            self.assertFalse(tagged.carries_tag(words[words.index("push") + 1:]), command)

    def test_a_branch_push_asks_nothing(self):
        for command in self.BRANCH:
            self.assertIsNone(self.said(command), command)
        self.assertEqual(runs(self.tree), [])

    def test_a_tag_push_goes_through_on_a_pass_and_asks_the_tag_check_alone(self):
        answer(self.tree, "records", 0, "  records: 1 passed, 0 failed\nharness: 1 passed, 0 failed\n")
        for command in self.CARRY:
            self.assertIsNone(self.said(command), command)
        self.assertEqual(set(runs(self.tree)), {"records records/tagged"})
        self.assertEqual(len(runs(self.tree)), len(self.CARRY))

    def test_a_red_tag_check_refuses_with_its_own_words(self):
        answer(self.tree, "records", 1, "FAIL records/tagged\n  m-x was placed over 1 open defect(s) that count against a tag:\n    2139\n  records: 0 passed, 1 failed\n")
        said = self.said("git push origin main m-x")
        self.assertIsNotNone(said)
        self.assertIn("did not pass (exit 1)", said)
        self.assertIn("m-x was placed over 1 open defect(s)", said)
        self.assertIn("git tag -d", said)

    def test_a_skip_is_not_a_pass(self):
        answer(self.tree, "records", 0, "SKIP records/tagged\n  GitHub could not be asked, so this check judged nothing: offline\n  records: 0 passed, 0 failed\n")
        said = self.said("git push origin --tags")
        self.assertIsNotNone(said)
        self.assertIn("GitHub could not be asked", said)

    def test_a_harness_that_selects_nothing_refuses(self):
        said = self.said("git push origin m-x")
        self.assertIsNotNone(said)
        self.assertIn("did not pass (exit 2)", said)

    def test_a_check_that_does_not_answer_in_time_refuses(self):
        with mock.patch.object(marks, "bounded", return_value=None):
            said = self.said("git push origin m-x")
        self.assertIsNotNone(said)
        self.assertIn("did not answer within", said)

    def test_a_tree_with_no_compiler_built_refuses(self):
        bare = make_tree(os.path.join(self.top, "bare"), compiler=False, repo=True)
        said = self.said("git push origin m-x", cwd=bare)
        self.assertIsNotNone(said)
        self.assertIn("has not built", said)

    def test_a_push_outside_every_tree_is_not_judged(self):
        elsewhere = fresh("hooks-2198-elsewhere-")
        self.assertIsNone(self.said("git push origin m-x", cwd=elsewhere))

    def test_the_word_is_the_harness_own(self):
        suite = os.path.join(HOOKS, "..", "..", "tests", "harness", "suite_records.hero")
        with open(suite, encoding="utf-8") as handle:
            held = re.search(r'^constant TAG_CHECK: str\n    "([^"]+)"$', handle.read(), re.MULTILINE)
        self.assertIsNotNone(held, "suite_records.hero no longer holds `constant TAG_CHECK: str`")
        self.assertEqual(held.group(1), tagged.TAG_CHECK)



class CancelsPush(unittest.TestCase):
    """The author's C of 2026-12-10: a push to `main` that starts ci.yml while a
    run of it stands open on `main` is refused, naming the run, unless its
    command names that run in `HEROES_CANCELS_RUN`; a push of texts alone, a
    branch's push and a push to another repository ask GitHub nothing."""

    WORKFLOW = (
        "on:\n  push:\n    branches: [main]\n    paths-ignore:\n      - 'site/**'\n      - 'docs/**'\n"
        "      # a comment between the lines\n      - 'CLAUDE.md'\n      - '.claude/rules/**'\n  pull_request:\n"
    )
    OPEN = [("48489630650", "57364567a" + "0" * 31, "2026-12-10T06:01:00Z", "12", "58")]

    def setUp(self):
        self.top = fresh("hooks-cancels-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        self.base = git(self.tree, "rev-parse", "HEAD").stdout.strip()
        write(os.path.join(self.tree, ".github", "workflows", "ci.yml"), self.WORKFLOW)
        self.asked = []

    def commit(self, path):
        write(os.path.join(self.tree, path), "x\n")
        git(self.tree, "add", "--", path)
        git(self.tree, "commit", "-q", "-m", "change", "--", path)

    def said(self, command, runs=OPEN, ours=True):
        def listed(tree):
            self.asked.append(tree)
            return runs
        with mock.patch.object(cancels, "is_ours", return_value=ours), \
                mock.patch.object(cancels, "main_tip", return_value=self.base), \
                mock.patch.object(cancels, "open_runs", side_effect=listed):
            return guard_bash.verdict(command, self.tree)

    def test_which_pushes_put_a_ref_on_main(self):
        on = {"": "HEAD", "origin": "HEAD", "origin main": "main", "origin HEAD": "HEAD", "origin HEAD:main": "HEAD",
              "origin abc123:refs/heads/main": "abc123", "origin +main": "main", "--all origin": "main",
              "--repo=origin main": "main", "-o ci.skip origin main": "main"}
        for words, ref in on.items():
            self.assertEqual(cancels.pushed_to_main(words.split(), "main"), ("origin", ref), words)
        off = ("origin c-push", "origin main:other", "--dry-run origin main", "-n origin main", "origin :main",
               "--delete origin main", "origin v1.0.0")
        for words in off:
            self.assertIsNone(cancels.pushed_to_main(words.split(), "main"), words)
        self.assertIsNone(cancels.pushed_to_main([], "c-push"))
        self.assertIsNone(cancels.pushed_to_main(["origin", "HEAD"], "c-push"))
        self.assertEqual(cancels.pushed_to_main(["win", "main"], "main"), ("win", "main"))

    def test_the_project_repository_is_read_from_the_remote_url(self):
        self.assertTrue(cancels.is_ours("git@github.com:heroes-lang/heroes.git", self.tree))
        self.assertTrue(cancels.is_ours("https://github.com/heroes-lang/heroes", self.tree))
        self.assertFalse(cancels.is_ours("git@github.com:heroes-lang/heroes-site.git", self.tree))
        self.assertFalse(cancels.is_ours("ssh://win/heroes.git", self.tree))
        self.assertFalse(cancels.is_ours("no-such-remote", self.tree))

    def test_paths_ignore_is_read_and_its_shapes_cover(self):
        patterns = cancels.ignored(self.WORKFLOW)
        self.assertEqual(patterns, ["site/**", "docs/**", "CLAUDE.md", ".claude/rules/**"])
        self.assertEqual(cancels.starting(["docs/a.md", "CLAUDE.md", ".claude/rules/x.md", "site/p/q.ts"], patterns), [])
        self.assertEqual(cancels.starting(["compiler/main.hero", "docs2/a.md", "CLAUDE.mdx", ".claude/hooks/x.py"], patterns),
                         ["compiler/main.hero", "docs2/a.md", "CLAUDE.mdx", ".claude/hooks/x.py"])
        self.assertTrue(cancels.covered("docs/a/b.md", "docs/*/b.md"))
        self.assertFalse(cancels.covered("docs/a/b.md", "docs/**/b.md"), "an unread shape covers nothing, the loud direction")
        self.assertIsNone(cancels.ignored("on:\n  push:\n    branches: [main]\n"))

    def test_the_tree_s_own_workflow_ignores_the_texts(self):
        with open(os.path.join(HOOKS, "..", "..", ".github", "workflows", "ci.yml"), encoding="utf-8") as handle:
            patterns = cancels.ignored(handle.read())
        self.assertIsNotNone(patterns, "ci.yml no longer holds an `on.push.paths-ignore` this check reads")
        for text in ("docs/design.md", "docs/panel/x.md", "CLAUDE.md", ".claude/rules/records.md", ".claude/skills/step/SKILL.md", ".claude/agents/historian.md"):
            self.assertEqual(cancels.starting([text], patterns), [], text)
        # `docs/` is named entry by entry since 2026-12-22, `docs/metrics/first-try.md` left out: a program a step runs reads it.
        for code in ("compiler/main.hero", ".claude/hooks/guard_bash.py", ".github/workflows/ci.yml", "docs/metrics/first-try.md"):
            self.assertEqual(cancels.starting([code], patterns), [code], code)

    def test_a_push_of_texts_alone_asks_github_nothing(self):
        self.commit("docs/note.md")
        self.commit(".claude/rules/x.md")
        self.assertIsNone(self.said("git push origin main"))
        self.assertEqual(self.asked, [])

    def test_a_push_of_code_over_an_open_run_is_refused_naming_it(self):
        self.commit("compiler/x.hero")
        said = self.said("git push origin main")
        self.assertIsNotNone(said)
        self.assertIn("run 48489630650 on 57364567a", said)
        self.assertIn("jobs done 12 of 58", said)
        self.assertIn("compiler/x.hero", said)
        self.assertIn("HEROES_CANCELS_RUN=48489630650 git push", said)

    def test_naming_the_run_pushes_and_naming_another_does_not(self):
        self.commit("compiler/x.hero")
        self.assertIsNone(self.said("HEROES_CANCELS_RUN=48489630650 git push origin main"))
        self.assertIsNotNone(self.said("HEROES_CANCELS_RUN=1 git push origin main"))
        two = self.OPEN + [("2", "a" * 40, "2026-12-10T07:00:00Z", "0", "58")]
        self.assertIn("48489630650,2", self.said("git push origin main", runs=two))
        self.assertIsNone(self.said("HEROES_CANCELS_RUN=48489630650,2 git push origin main", runs=two))

    def test_nothing_open_pushes(self):
        self.commit("compiler/x.hero")
        self.assertIsNone(self.said("git push origin main", runs=[]))

    def test_github_unasked_refuses_and_unasked_passes(self):
        self.commit("compiler/x.hero")
        said = self.said("git push origin main", runs=None)
        self.assertIsNotNone(said)
        self.assertIn("could not be asked", said)
        self.assertIn("HEROES_CANCELS_RUN=unasked", said)
        self.assertIsNone(self.said("HEROES_CANCELS_RUN=unasked git push origin main", runs=None))

    def test_a_workflow_it_cannot_read_refuses(self):
        os.remove(os.path.join(self.tree, ".github", "workflows", "ci.yml"))
        self.commit("compiler/x.hero")
        said = self.said("git push origin main")
        self.assertIsNotNone(said)
        self.assertIn("could not be read", said)

    def test_another_repository_and_a_branch_are_not_judged(self):
        self.commit("compiler/x.hero")
        self.assertIsNone(self.said("git push win main", ours=False))
        self.assertIsNone(self.said("git push origin main:lane"))
        self.assertEqual(self.asked, [])

    # GitHub's answers on 2026-12-14 (defect 3314): run 49297486016, open on
    # `main` since 13:29:22Z with 24 of its 58 jobs done, stood in the
    # unfiltered list of ci.yml's runs and in no list filtered by branch.
    STUCK = {"id": 49297486016, "status": "queued", "head_branch": "main",
             "head_sha": "1b861804b9e346cdc45a286bde883f70f776fef5", "run_started_at": "2026-12-14T13:29:22Z"}
    UNFILTERED = {"total_count": 759, "workflow_runs": [
        STUCK,
        {"id": 49297400001, "status": "in_progress", "head_branch": "lane", "head_sha": "a" * 40,
         "run_started_at": "2026-12-14T13:00:00Z"},
        {"id": 49191363094, "status": "completed", "head_branch": "main", "head_sha": "6b5b9c187" + "0" * 31,
         "run_started_at": "2026-12-14T01:23:17Z"},
    ]}
    JOBS = {"total_count": 58, "jobs": [{"status": "completed"}] * 24 + [{"status": "queued"}] * 34}

    def listed_by(self, answers):
        """`open_runs` over GitHub's answers by path, each read through the
        hook's own `--jq` filter by `jq -r`, as `gh api --jq` prints it; an
        answer of None is a list GitHub did not give."""
        jq = shutil.which("jq")
        self.assertIsNotNone(jq, "the hook's filter is run by jq, which macOS carries at /usr/bin/jq")

        def github(path, expression, tree):
            matched = [answer for tail, answer in answers.items() if path.endswith(tail)]
            self.assertEqual(len(matched), 1, path)
            if matched[0] is None:
                return None
            return subprocess.run([jq, "-r", expression], input=json.dumps(matched[0]), capture_output=True,
                                  text=True, check=True).stdout

        with mock.patch.object(cancels, "github", side_effect=github):
            return cancels.open_runs(self.tree)

    def test_a_run_the_filtered_list_leaves_out_is_found_in_the_unfiltered_one(self):
        runs = self.listed_by({"?branch=main&per_page=20": {"total_count": 0, "workflow_runs": []},
                               "/ci.yml/runs?per_page=100": self.UNFILTERED,
                               "/runs/49297486016/jobs?per_page=100": self.JOBS})
        self.assertEqual(runs, [("49297486016", self.STUCK["head_sha"], "2026-12-14T13:29:22Z", "24", "58")],
                         "an open run on main, never a lane's open run nor main's completed one")

    def test_a_run_both_lists_hold_is_named_once(self):
        runs = self.listed_by({"?branch=main&per_page=20": {"total_count": 1, "workflow_runs": [self.STUCK]},
                               "/ci.yml/runs?per_page=100": self.UNFILTERED,
                               "/runs/49297486016/jobs?per_page=100": self.JOBS})
        self.assertEqual([run[0] for run in runs], ["49297486016"])

    def test_either_list_unread_is_github_not_asked(self):
        for unread in ("?branch=main&per_page=20", "/ci.yml/runs?per_page=100"):
            answers = {"?branch=main&per_page=20": {"total_count": 0, "workflow_runs": []},
                       "/ci.yml/runs?per_page=100": self.UNFILTERED,
                       "/runs/49297486016/jobs?per_page=100": self.JOBS}
            answers[unread] = None
            self.assertIsNone(self.listed_by(answers), unread)


# ---------------------------------------------------------------- the sweep

def aged(path, hours=7):
    """Everything at and under `path` dated `hours` ago, links themselves."""
    import time

    then = time.time() - hours * 3600
    if os.path.isfile(path) or os.path.islink(path):
        os.utime(path, (then, then), follow_symlinks=False)
        return path
    for base, _dirs, files in os.walk(path, topdown=False):
        for name in files:
            os.utime(os.path.join(base, name), (then, then), follow_symlinks=False)
        os.utime(base, (then, then))
    return path


def sweep_repository(prefix):
    """A repository that is a tree of this project, its main checkout on
    `main`, with `.claude/worktrees/` made: (its root, that folder)."""
    root = make_tree(os.path.join(fresh(prefix), "repo"), compiler=False, repo=True)
    # What the repository's own `.gitignore` leaves out of a lane's status.
    commit_in(root, ".gitignore", "/build\n/heroes\n/heroes-next\n.claude/worktrees/\n")
    folder = os.path.join(root, ".claude", "worktrees")
    os.makedirs(folder)
    return root, folder


def sweep_lane(root, name, branch=None):
    """A worktree under `.claude/worktrees/<name>` on a new branch, as the
    lanes are made: clean and holding no commit of its own."""
    path = os.path.join(root, ".claude", "worktrees", name)
    git(root, "worktree", "add", "-q", "-b", branch or name, path)
    return path


def quiet_branch(root, branch):
    """The branch's reflog dated seven hours ago, as a branch nothing moved."""
    aged(os.path.join(root, ".git", "logs", "refs", "heads", branch))


def commit_in(tree, rel, text):
    write(os.path.join(tree, rel), text)
    git(tree, "add", "--", rel)
    git(tree, "commit", "-q", "-m", "x", "--", rel)


def branch_names(root):
    return git(root, "for-each-ref", "--format=%(refname:short)", "refs/heads").stdout.split()


class Sweep(unittest.TestCase):
    """The author's instruction of 2026-11-21: what finished lanes leave under
    `.claude/worktrees/` is swept, each thing only where every condition of
    `sweep.py`'s docstring holds."""

    def setUp(self):
        self.root, self.folder = sweep_repository("hooks-sweep-")

    def run_sweep(self, dry=False):
        return sweep.sweep(self.root, dry=dry)

    def test_a_lane_just_made_survives(self):
        """Clean and holding no commit of its own, a fresh lane is "merged":
        the age is what keeps it."""
        lane = sweep_lane(self.root, "lane-new")
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(lane), said)
        self.assertIn("lane-new", branch_names(self.root))
        self.assertIn("in use", said)
        self.assertIn("lane-new", said.split("in use")[1])
        self.assertIn("removed 0 worktrees", said)

    def test_a_quiet_merged_clean_lane_goes_with_its_branch(self):
        lane = aged(sweep_lane(self.root, "lane-done"))
        quiet_branch(self.root, "lane-done")
        dry = self.run_sweep(dry=True)
        self.assertIn("would remove worktree lane-done", dry)
        self.assertIn("would delete branch lane-done", dry)
        self.assertTrue(os.path.isdir(lane))
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        self.assertNotIn("lane-done", branch_names(self.root))
        self.assertIn("removed worktree lane-done", said)
        self.assertIn("deleted branch lane-done", said)
        self.assertIn("removed 1 worktree and 0 folders, deleted 1 branch", said)

    def test_a_change_in_build_alone_does_not_keep_it_and_one_elsewhere_does(self):
        """`build/` made by the lane's first build, long ago, then written
        again now: the folder's own date moved when `build/` was made, never
        since."""
        lane = sweep_lane(self.root, "lane-built")
        write(os.path.join(lane, "build", "old.o"), "object\n")
        aged(lane)
        quiet_branch(self.root, "lane-built")
        write(os.path.join(lane, "build", "x.o"), "object\n")
        self.assertIn("would remove worktree lane-built", self.run_sweep(dry=True))
        write(os.path.join(lane, "compiler", "notes.txt"), "fresh\n")
        git(lane, "update-index", "--refresh", check=False)
        said = self.run_sweep(dry=True)
        self.assertNotIn("would remove worktree lane-built", said)

    def test_a_process_working_inside_keeps_it(self):
        lane = aged(sweep_lane(self.root, "lane-busy"))
        quiet_branch(self.root, "lane-busy")
        inside = subprocess.Popen(["sleep", "60"], cwd=os.path.join(lane, "compiler"))
        try:
            said = self.run_sweep()
        finally:
            inside.kill()
            inside.wait()
        self.assertTrue(os.path.isdir(lane), said)
        self.assertIn("lane-busy", said.split("in use")[1])

    def test_a_process_naming_it_keeps_it(self):
        lane = aged(sweep_lane(self.root, "lane-named"))
        quiet_branch(self.root, "lane-named")
        naming = subprocess.Popen(["/bin/sh", "-c", "sleep 60; : " + lane + "/log"], cwd=fresh("hooks-sweep-elsewhere-"))
        try:
            said = self.run_sweep()
        finally:
            naming.kill()
            naming.wait()
        self.assertTrue(os.path.isdir(lane), said)

    def test_a_dirty_worktree_is_kept_and_says_what_it_holds(self):
        lane = sweep_lane(self.root, "lane-dirty")
        write(os.path.join(lane, "compiler", "main.hero"), "function main()\n    return 1\n")
        write(os.path.join(lane, "new.txt"), "untracked\n")
        aged(lane)
        quiet_branch(self.root, "lane-dirty")
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(lane))
        self.assertIn("worktree lane-dirty: uncommitted work in 2 paths (compiler/main.hero, new.txt)", said)
        self.assertIn("lane-dirty", branch_names(self.root))

    def test_a_worktree_with_commits_of_its_own_is_kept_and_counts_them(self):
        lane = sweep_lane(self.root, "lane-ahead")
        commit_in(lane, "a.txt", "1\n")
        commit_in(lane, "b.txt", "2\n")
        aged(lane)
        quiet_branch(self.root, "lane-ahead")
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(lane))
        self.assertIn("worktree lane-ahead: 2 commits on no other local branch nor origin/main", said)
        self.assertIn("lane-ahead", branch_names(self.root))

    def test_a_worktree_merged_into_another_branch_goes_its_branch_with_it(self):
        lane = sweep_lane(self.root, "lane-merged")
        commit_in(lane, "a.txt", "1\n")
        git(self.root, "branch", "round", "lane-merged")
        holder = sweep_lane(self.root, "round-tree", branch="round-holder")
        git(holder, "merge", "-q", "--ff-only", "round")
        aged(lane)
        quiet_branch(self.root, "lane-merged")
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        # `round` holds it and no checkout's HEAD but `round-tree`'s does.
        self.assertIn("deleted branch lane-merged", said)
        self.assertTrue(os.path.isdir(holder))

    def test_a_locked_worktree_is_kept(self):
        lane = sweep_lane(self.root, "lane-locked")
        git(self.root, "worktree", "lock", lane)
        aged(lane)
        quiet_branch(self.root, "lane-locked")
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(lane))
        self.assertIn("worktree lane-locked: it is locked", said)

    def test_a_worktree_elsewhere_and_the_main_checkout_are_never_judged(self):
        elsewhere = os.path.join(os.path.dirname(self.root), "beside")
        git(self.root, "worktree", "add", "-q", "-b", "beside", elsewhere)
        aged(elsewhere)
        quiet_branch(self.root, "beside")
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(elsewhere))
        self.assertTrue(os.path.isfile(os.path.join(self.root, "seed", "heroes.c")))
        self.assertNotIn("beside", said)
        self.assertIn("beside", branch_names(self.root))

    def test_a_record_whose_folder_is_gone_is_reported(self):
        lane = sweep_lane(self.root, "lane-gone")
        subprocess.run(["rm", "-rf", lane], check=True)
        said = self.run_sweep()
        self.assertIn("worktree record lane-gone: its folder is gone", said)
        self.assertIn("lane-gone", branch_names(self.root))

    def test_a_quiet_scratch_folder_goes(self):
        scratch = os.path.join(self.folder, "lane-old-scratch")
        write(os.path.join(scratch, "logs", "run.log"), "x" * 4096)
        aged(scratch)
        dry = self.run_sweep(dry=True)
        self.assertIn("would remove folder lane-old-scratch", dry)
        self.assertTrue(os.path.isdir(scratch))
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(scratch), said)
        self.assertIn("removed folder lane-old-scratch", said)

    def test_the_scratch_of_a_standing_lane_is_kept(self):
        sweep_lane(self.root, "lane-live")
        scratch = aged(write(os.path.join(self.folder, "lane-live-scratch", "a"), "a\n"))
        aged(os.path.dirname(scratch))
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(os.path.dirname(scratch)))
        self.assertIn("lane-live-scratch", said.split("in use")[1])

    def test_a_recent_scratch_folder_is_kept(self):
        scratch = os.path.join(self.folder, "fresh-scratch")
        write(os.path.join(scratch, "a"), "a\n")
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(scratch))
        self.assertIn("fresh-scratch", said.split("in use")[1])

    def test_a_scratch_folder_a_tracked_file_names_is_kept_and_reported(self):
        commit_in(self.root, "docs/panel/999-x.md", "the copies stand in .claude/worktrees/p999-scratch/\n")
        scratch = aged(os.path.dirname(write(os.path.join(self.folder, "p999-scratch", "copy.md"), "x\n")))
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(scratch))
        self.assertIn("folder p999-scratch: a tracked file names it (docs/panel/999-x.md)", said)

    def test_a_name_held_only_by_another_branch_keeps_the_folder(self):
        lane = sweep_lane(self.root, "lane-cites")
        commit_in(lane, "docs/note.md", "see p77-scratch\n")
        scratch = aged(os.path.dirname(write(os.path.join(self.folder, "p77-scratch", "a"), "a\n")))
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(scratch))
        self.assertIn("folder p77-scratch: a tracked file names it (docs/note.md)", said)

    def test_a_scratch_folder_holding_a_repository_is_kept(self):
        scratch = os.path.join(self.folder, "clone-scratch")
        git(fresh("hooks-sweep-init-"), "init", "-q", os.path.join(scratch, "inner"))
        aged(scratch)
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(scratch))
        self.assertIn("folder clone-scratch: it holds a git repository of its own (inner/.git)", said)

    def test_a_process_inside_a_scratch_folder_keeps_it(self):
        scratch = os.path.join(self.folder, "held-scratch")
        write(os.path.join(scratch, "a"), "a\n")
        aged(scratch)
        inside = subprocess.Popen(["sleep", "60"], cwd=scratch)
        try:
            said = self.run_sweep()
        finally:
            inside.kill()
            inside.wait()
        self.assertTrue(os.path.isdir(scratch), said)

    def entering_after(self, removing, enter):
        """The sweep run with `enter()` called just after the first time
        `removing` (`"git"` for a worktree, `"ask"` for a folder's `rm -rf`)
        removes something: after every question the sweep asked before its
        first removal, as a process entered `r-3283` on 2026-12-13 (defect
        3288). (its report, what `enter` returned)."""
        real = getattr(sweep, removing)
        made = []

        def removed_then_enter(*args):
            asked = real(*args)
            words = args[1:] if removing == "git" else args[0]
            if not made and list(words[:2]) in (["worktree", "remove"], ["rm", "-rf"]):
                made.append(enter())
            return asked

        with mock.patch.object(sweep, removing, removed_then_enter):
            said = self.run_sweep()
        return said, made

    def test_a_process_entering_the_second_worktree_after_the_first_is_removed_keeps_it(self):
        """Defect 3288: the processes were asked once, before a loop that
        removed one worktree after another, so the second went with a process
        working in it."""
        first = aged(sweep_lane(self.root, "lane-a-first"))
        second = aged(sweep_lane(self.root, "lane-b-second"))
        for name in ("lane-a-first", "lane-b-second"):
            quiet_branch(self.root, name)
        self.assertIn("would remove worktree lane-b-second", self.run_sweep(dry=True))
        said, made = self.entering_after(
            "git", lambda: subprocess.Popen(["sleep", "60"], cwd=os.path.join(second, "compiler")))
        for inside in made:
            inside.kill()
            inside.wait()
        self.assertEqual(len(made), 1, said)
        self.assertFalse(os.path.lexists(first), said)
        self.assertTrue(os.path.isdir(os.path.join(second, "compiler")), said)
        self.assertIn("removed worktree lane-a-first", said)
        self.assertNotIn("worktree lane-b-second,", said)
        self.assertIn("lane-b-second", said.split("in use")[1])
        self.assertIn("lane-b-second", branch_names(self.root))

    def test_a_scratch_folder_entered_or_written_after_the_first_removal_is_kept(self):
        """The shape beside defect 3288: the folders shared the one question.
        A process enters the second folder and a file is written into the
        third, a write no process is left to show, while the first goes."""
        folders = [os.path.join(self.folder, name) for name in ("a-old-scratch", "b-old-scratch", "c-old-scratch")]
        for one in folders:
            aged(os.path.dirname(write(os.path.join(one, "a"), "a\n")))

        def enter():
            write(os.path.join(folders[2], "late.log"), "written after the question\n")
            return subprocess.Popen(["sleep", "60"], cwd=folders[1])

        said, made = self.entering_after("ask", enter)
        for inside in made:
            inside.kill()
            inside.wait()
        self.assertEqual(len(made), 1, said)
        self.assertFalse(os.path.lexists(folders[0]), said)
        self.assertTrue(os.path.isdir(folders[1]), said)
        self.assertTrue(os.path.isfile(os.path.join(folders[2], "late.log")), said)
        self.assertIn("removed folder a-old-scratch", said)
        self.assertIn("b-old-scratch", said.split("in use")[1])
        self.assertIn("c-old-scratch", said.split("in use")[1])
        self.assertIn("removed 0 worktrees and 1 folder", said)

    def test_no_process_known_at_a_removal_keeps_everything_not_yet_removed(self):
        """Where `ps` or `lsof` cannot be asked before a removal, that removal
        and every later one is kept, the folders' and the loops' included:
        the sweep's promise that a question the system does not answer keeps
        the thing asked about."""
        first = aged(sweep_lane(self.root, "lane-a-first"))
        second = aged(sweep_lane(self.root, "lane-b-second"))
        for name in ("lane-a-first", "lane-b-second"):
            quiet_branch(self.root, name)
        scratch = os.path.join(self.folder, "z-old-scratch")
        aged(os.path.dirname(write(os.path.join(scratch, "a"), "a\n")))
        real = sweep.snapshot
        removals = []
        real_git = sweep.git

        def counting(*args):
            if list(args[1:3]) == ["worktree", "remove"]:
                removals.append(args[3])
            return real_git(*args)

        def blind_after_one():
            return sweep.Snapshot(None, None) if removals else real()

        with mock.patch.object(sweep, "git", counting), mock.patch.object(sweep, "snapshot", blind_after_one):
            said = self.run_sweep()
        self.assertEqual(removals, [first], said)
        self.assertFalse(os.path.lexists(first), said)
        self.assertTrue(os.path.isdir(second), said)
        self.assertTrue(os.path.isdir(scratch), said)
        self.assertIn("everything not yet removed: `ps` or `lsof` could not be asked again before removing "
                      "lane-b-second", said)
        self.assertIn("kept so, with nothing asked of them: worktree lane-b-second, folder z-old-scratch", said)
        self.assertIn("removed 1 worktree and 0 folders", said)

    def test_a_merged_branch_with_no_worktree_is_deleted_and_an_unmerged_one_kept(self):
        git(self.root, "branch", "merged-one")
        git(self.root, "checkout", "-q", "-b", "unmerged-one")
        commit_in(self.root, "u.txt", "u\n")
        git(self.root, "checkout", "-q", "main")
        for name in ("merged-one", "unmerged-one"):
            quiet_branch(self.root, name)
        said = self.run_sweep()
        self.assertIn("deleted branch merged-one", said)
        self.assertIn("branch unmerged-one: no checkout's HEAD holds it", said)
        self.assertEqual(sorted(branch_names(self.root)), ["main", "unmerged-one"])

    def test_a_branch_moved_within_six_hours_is_kept_and_main_never_goes(self):
        git(self.root, "branch", "just-made")
        said = self.run_sweep()
        self.assertIn("just-made", branch_names(self.root))
        self.assertIn("branch just-made", said.split("in use")[1])
        self.assertIn("main", branch_names(self.root))

    def test_an_unmerged_branch_git_refuses_is_reported_never_forced(self):
        """The dry run's judgement is git's own: an unmerged branch is not even
        put to `git branch -d`, and nothing runs `-D`."""
        git(self.root, "checkout", "-q", "-b", "own-work")
        commit_in(self.root, "w.txt", "w\n")
        git(self.root, "checkout", "-q", "main")
        quiet_branch(self.root, "own-work")
        with open(os.path.join(HOOKS, "sweep.py"), encoding="utf-8") as handle:
            source = handle.read()
        self.assertNotIn('"-D"', source)
        self.assertNotIn('"--force"', source)
        self.run_sweep()
        self.assertIn("own-work", branch_names(self.root))

    def test_a_held_lock_stops_a_second_sweep_and_a_dead_one_is_taken(self):
        lock = os.path.join(self.folder, sweep.LOCK)
        os.mkdir(lock)
        lane = aged(sweep_lane(self.root, "lane-wait"))
        quiet_branch(self.root, "lane-wait")
        self.assertEqual(self.run_sweep(), sweep.HELD)
        self.assertIn("another sweep holds", sweep.by_hand(self.root, dry=True))
        self.assertTrue(os.path.isdir(lane))
        aged(lock, hours=1)
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        self.assertFalse(os.path.lexists(lock))

    def holder(self):
        """A process that takes the sweep's lock as a sweep does, says so, and
        stops itself, as the machine's sleep suspends a sweep."""
        child = subprocess.Popen(
            [sys.executable, "-I", "-c",
             "import os, signal, sys; sys.path.insert(0, sys.argv[1]); import sweep; "
             "held = sweep.take(sys.argv[2]); print('held' if held is not None else 'refused', flush=True); "
             "os.kill(os.getpid(), signal.SIGSTOP)", HOOKS, self.folder],
            stdout=subprocess.PIPE, text=True)
        self.addCleanup(lambda: (child.poll() is None and child.kill(), child.wait(), child.stdout.close()))
        self.assertEqual(child.stdout.readline().strip(), "held")
        return child

    def test_a_suspended_sweep_holds_its_lock_past_thirty_minutes(self):
        """Defect 3080: a sweep the machine's sleep suspended is alive when it
        wakes, so its lock is held whatever its age; the system lets it go
        when the process ends, and the folder it left is taken at once."""
        lane = aged(sweep_lane(self.root, "lane-sleep"))
        quiet_branch(self.root, "lane-sleep")
        child = self.holder()
        lock = os.path.join(self.folder, sweep.LOCK)
        self.assertTrue(os.path.isfile(os.path.join(lock, sweep.HOLDER)))
        aged(lock, hours=1)
        self.assertEqual(self.run_sweep(), sweep.HELD)
        self.assertIn("another sweep holds the lock", sweep.by_hand(self.root, dry=True))
        self.assertTrue(os.path.isdir(lane))
        child.kill()
        child.wait()
        self.assertTrue(os.path.isdir(lock))
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        self.assertFalse(os.path.lexists(lock))
        self.assertTrue(os.path.isfile(os.path.join(self.folder, sweep.HOLD)))

    def test_a_dead_sweeps_folder_with_its_id_is_taken_young_and_an_older_sweeps_is_not(self):
        """The folder alone, as a sweep older than defect 3080's repair takes
        it: with a process id inside, its maker held the file's lock and no
        longer does, so it died; with none, an older sweep's, kept until 30
        minutes as that sweep keeps it."""
        lock = os.path.join(self.folder, sweep.LOCK)
        os.mkdir(lock)
        write(os.path.join(lock, sweep.HOLDER), "1\n")
        self.assertNotEqual(sweep.sweep(self.root, dry=True), sweep.HELD)
        self.assertFalse(os.path.lexists(lock))
        os.mkdir(lock)
        self.assertEqual(sweep.sweep(self.root, dry=True), sweep.HELD)
        self.assertTrue(os.path.isdir(lock))

    def test_a_second_take_beside_a_live_one_is_refused_and_takes_after_its_release(self):
        held = sweep.take(self.folder)
        self.assertIsNotNone(held)
        self.assertIsNone(sweep.take(self.folder))
        sweep.release(held, os.path.join(self.folder, sweep.LOCK))
        again = sweep.take(self.folder)
        self.assertIsNotNone(again)
        sweep.release(again, os.path.join(self.folder, sweep.LOCK))

    def test_outside_every_tree_nothing_is_judged(self):
        self.assertIsNone(sweep.sweep(fresh("hooks-sweep-none-"), dry=True))
        self.assertIn("nothing was judged", sweep.by_hand(fresh("hooks-sweep-none-"), dry=True))

    def test_a_session_in_a_lane_sweeps_the_main_checkouts_folder(self):
        lane = sweep_lane(self.root, "lane-here")
        self.assertEqual(sweep.repository_root(lane), self.root)
        self.assertEqual(sweep.repository_root(os.path.join(lane, "compiler")), self.root)
        self.assertEqual(sweep.repository_root(self.root), self.root)
        said = sweep.sweep(os.path.join(lane, "compiler"), dry=True)
        self.assertTrue(said.startswith("sweep, dry run, of " + self.folder + ":"), said)


def gone(pid):
    """Whether the process `pid` ended, waited for or not."""
    said = subprocess.run(["ps", "-o", "stat=", "-p", str(pid)], capture_output=True, text=True).stdout.strip()
    return said == "" or said.startswith("Z")


@unittest.skipUnless(sys.platform == "darwin", "what a git fsmonitor daemon holds open was measured on macOS alone")
class SweepDaemons(unittest.TestCase):
    """Task 3375: on 2026-12-22 a removal crashed the `git fsmonitor--daemon`
    Claude Code had left on the folder. The daemons here are git's own, on the
    test's own folders, with no variable of the session in their environment.
    No test removes a folder under a live daemon, the sweep without the repair
    included: `run_sweep` looks at each removal's own moment and ends what is
    still there, so a red run writes no crash report."""

    def setUp(self):
        self.root, self.folder = sweep_repository("hooks-sweep-")
        self.started = []
        self.where = {}
        self.at_removal = {}

    def tearDown(self):
        for one in self.started:
            if one.poll() is None:
                one.kill()
            one.wait()

    def watch(self, folder, directory=None):
        """A daemon on `folder` as Claude Code starts one: a private git
        directory (`directory` where given), the folder as its work tree."""
        if directory is None:
            directory = os.path.join(fresh("hooks-sweep-private-"), "id")
            git(self.root, "init", "-q", "--bare", directory)
        env = {"PATH": os.environ["PATH"], "HOME": os.environ["HOME"], "GIT_CONFIG_GLOBAL": os.devnull, "GIT_CONFIG_NOSYSTEM": "1",
               "GIT_DIR": directory, "GIT_WORK_TREE": folder}
        one = subprocess.Popen(["git", "-c", "core.fsmonitor=", "fsmonitor--daemon", "run"], cwd=self.root, env=env,
                               stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        self.started.append(one)
        self.where[one.pid] = folder
        for _ in range(100):
            opened = subprocess.run(["lsof", "-a", "-p", str(one.pid), "-F", "n"], capture_output=True, text=True)
            if "n" + folder in opened.stdout.split("\n") and "fsmonitor--daemon.ipc" in opened.stdout:
                return one
            time.sleep(0.05)
        self.fail("the daemon on " + folder + " never opened it: " + opened.stdout)

    def run_sweep(self, dry=False):
        """The sweep, each removal's daemons read at its own moment into
        `at_removal`: the process ids started here still running then, which
        are ended before the removal where they watch what it takes."""
        real_git, real_ask = sweep.git, sweep.ask

        def look(path):
            self.at_removal[os.path.basename(path)] = [one.pid for one in self.started if not gone(one.pid)]
            for one in self.started:
                if one.poll() is None and sweep.under(self.where[one.pid], path):
                    one.kill()
                    one.wait()

        def seen_git(*args):
            if list(args[1:3]) == ["worktree", "remove"]:
                look(args[3])
            return real_git(*args)

        def seen_ask(words, *rest):
            if list(words[:2]) == ["rm", "-rf"] and not os.path.basename(words[2]).startswith("."):
                look(words[2])
            return real_ask(words, *rest)

        with mock.patch.object(sweep, "git", seen_git), mock.patch.object(sweep, "ask", seen_ask):
            return sweep.sweep(self.root, dry=dry)

    def quiet_lane(self, name):
        lane = aged(sweep_lane(self.root, name))
        quiet_branch(self.root, name)
        return lane

    def quiet_folder(self, name):
        folder = os.path.join(self.folder, name)
        write(os.path.join(folder, "logs", "run.log"), "x\n")
        return aged(folder)

    def test_the_daemon_on_a_worktree_ends_by_its_own_stop_before_the_removal(self):
        lane = self.quiet_lane("lane-watched")
        one = self.watch(lane)
        dry = self.run_sweep(dry=True)
        self.assertIsNone(one.poll(), "a dry run stops nothing")
        self.assertIn("would remove worktree lane-watched", dry)
        self.assertIn("the git fsmonitor daemon " + str(one.pid) + " watching it stopped first", dry)
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        self.assertEqual(self.at_removal, {"lane-watched": []}, said)
        self.assertEqual(one.wait(), 0, "ended by its own `stop`, by no signal")
        self.assertIn("removed worktree lane-watched", said)
        self.assertIn("the git fsmonitor daemon " + str(one.pid) + " watching it stopped first", said)

    def test_a_worktrees_own_daemon_and_two_on_one_folder_all_end_first(self):
        """The daemon of `core.fsmonitor`, whose git directory is the
        worktree's own, and two daemons with a directory each on one folder."""
        lane = self.quiet_lane("lane-own")
        own = self.watch(lane, os.path.join(self.root, ".git", "worktrees", "lane-own"))
        scratch = self.quiet_folder("two-old-scratch")
        pair = [self.watch(scratch), self.watch(scratch)]
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        self.assertFalse(os.path.lexists(scratch), said)
        self.assertNotIn(own.pid, self.at_removal["lane-own"], said)
        self.assertEqual(self.at_removal["two-old-scratch"], [], said)
        self.assertEqual([one.wait() for one in [own] + pair], [0, 0, 0])

    def test_a_daemon_on_anything_else_is_never_touched(self):
        """The main checkout's, a kept worktree's, another project's, and one
        on a folder whose name the removed one's opens: every one of the first
        three holds open a folder above the removed one or beside it."""
        lane = self.quiet_lane("lane-a")
        beside = sweep_lane(self.root, "lane-ab")
        project = fresh("hooks-sweep-project-")
        kept = [self.watch(one) for one in (self.root, beside, project)]
        said = self.run_sweep()
        self.assertFalse(os.path.lexists(lane), said)
        self.assertTrue(os.path.isdir(beside), said)
        self.assertEqual([one.poll() for one in kept], [None, None, None], said)
        self.assertNotIn("fsmonitor", said)

    def test_a_daemon_that_does_not_end_keeps_the_folder(self):
        lane = self.quiet_lane("lane-hung")
        one = self.watch(lane)
        os.kill(one.pid, signal.SIGSTOP)
        with mock.patch.object(sweep, "STOPPING", 1, create=True):
            said = self.run_sweep()
        self.assertTrue(os.path.isdir(lane), said)
        self.assertEqual(self.at_removal, {}, said)
        self.assertIn("worktree lane-hung: the git fsmonitor daemon " + str(one.pid)
                      + " watching it did not end within 1 seconds of its `stop`", said)
        self.assertIn("lane-hung", branch_names(self.root))

    def test_a_daemon_on_a_folder_inside_keeps_it_and_goes_on(self):
        lane = self.quiet_lane("lane-inner")
        one = self.watch(os.path.join(lane, "compiler"))
        said = self.run_sweep()
        self.assertTrue(os.path.isdir(lane), said)
        self.assertIsNone(one.poll(), said)
        self.assertIn("worktree lane-inner: the git fsmonitor daemon " + str(one.pid)
                      + " watches a folder inside it (compiler)", said)

    def test_a_process_entering_while_the_daemon_ends_keeps_the_folder(self):
        lane = self.quiet_lane("lane-entered")
        one = self.watch(lane)
        real = sweep.let_go
        entered = []

        def ended_then_enter(*args):
            answer = real(*args)
            entered.append(subprocess.Popen(["sleep", "60"], cwd=lane))
            return answer

        with mock.patch.object(sweep, "let_go", ended_then_enter):
            said = self.run_sweep()
        for inside in entered:
            inside.kill()
            inside.wait()
        self.assertTrue(os.path.isdir(lane), said)
        self.assertIn("worktree lane-entered: it came into use, the git fsmonitor daemon " + str(one.pid)
                      + " watching it stopped first", said)

    def test_no_answer_keeps_the_folder_and_says_why(self):
        """`lsof` unasked; a daemon whose open files say nothing, as another
        user's do; and one whose git directory nothing names."""
        lane = self.quiet_lane("lane-asked")
        with mock.patch.object(sweep, "daemons", lambda: None):
            said = self.run_sweep()
        self.assertIn("everything not yet removed: `ps` or `lsof` could not be asked for git's fsmonitor daemons "
                      "before removing lane-asked", said)
        with mock.patch.object(sweep, "daemons", lambda: [sweep.Daemon(77)]):
            said = self.run_sweep()
        self.assertIn("worktree lane-asked: what the git fsmonitor daemon 77 watches could not be told", said)
        seen = os.stat(lane)
        bare = sweep.Daemon(78)
        bare.folders = [(hex(seen.st_dev), str(seen.st_ino), lane), ("0x1", "2", "/System/Volumes/Data")]
        with mock.patch.object(sweep, "daemons", lambda: [bare]):
            said = self.run_sweep()
        self.assertIn("the git fsmonitor daemon 78 watches it, and the git directory it was started with could not "
                      "be told", said)
        self.assertTrue(os.path.isdir(lane))
        self.assertEqual(self.at_removal, {})

    def test_the_sweep_starts_no_daemon_where_the_repository_asks_for_one(self):
        """`core.fsmonitor` on: `git status` starts a daemon on the worktree
        it reads, and `git worktree remove` on the one it removes."""
        lane = self.quiet_lane("lane-set")
        git(self.root, "config", "core.fsmonitor", "true")
        trace = os.path.join(fresh("hooks-sweep-trace-"), "trace")
        with mock.patch.dict(os.environ, {"GIT_TRACE": trace}):
            self.run_sweep(dry=True)
        git(lane, "-c", "core.fsmonitor=false", "fsmonitor--daemon", "stop", check=False)
        with open(trace, encoding="utf-8") as handle:
            heard = handle.read()
        self.assertIn("status --porcelain", heard)
        self.assertNotIn("fsmonitor--daemon", heard)


class SweepHook(unittest.TestCase):
    """The hook's two events: a session's start sweeps, a prompt sweeps once
    an hour by the stamp, and the answer is the session's context."""

    def setUp(self):
        self.root, self.folder = sweep_repository("hooks-sweep-hook-")
        self.stamp = os.path.join(self.folder, sweep.STAMP)

    def event(self, name):
        return json.dumps({"hook_event_name": name, "cwd": self.root, "session_id": "s"})

    def test_a_session_start_sweeps_and_answers_with_context(self):
        out = sweep.as_hook(self.event("SessionStart"))
        answer = json.loads(out)
        self.assertEqual(answer["hookSpecificOutput"]["hookEventName"], "SessionStart")
        self.assertIn("sweep of " + self.folder, answer["hookSpecificOutput"]["additionalContext"])
        self.assertTrue(os.path.isfile(self.stamp))

    def test_a_prompt_sweeps_once_an_hour(self):
        out = sweep.as_hook(self.event("UserPromptSubmit"))
        self.assertIn("UserPromptSubmit", out)
        self.assertEqual(sweep.as_hook(self.event("UserPromptSubmit")), "")
        aged(self.stamp, hours=2)
        self.assertIn("additionalContext", sweep.as_hook(self.event("UserPromptSubmit")))

    def test_another_event_and_a_folder_outside_every_tree_say_nothing(self):
        self.assertEqual(sweep.as_hook(json.dumps({"hook_event_name": "Stop", "cwd": self.root})), "")
        self.assertEqual(sweep.as_hook(json.dumps({"hook_event_name": "SessionStart",
                                                   "cwd": fresh("hooks-sweep-out-")})), "")
        self.assertEqual(sweep.as_hook("not json"), "")
        self.assertEqual(sweep.as_hook("[1]"), "")

    def test_the_hook_runs_under_an_isolated_python_and_exits_zero(self):
        done = subprocess.run([sys.executable, "-I", os.path.join(HOOKS, "sweep.py")],
                              input=self.event("SessionStart"), capture_output=True, text=True, timeout=120)
        self.assertEqual(done.returncode, 0, done.stderr)
        self.assertIn("additionalContext", done.stdout)
        by_hand = subprocess.run([sys.executable, "-I", os.path.join(HOOKS, "sweep.py"), "--dry-run"],
                                 cwd=self.root, capture_output=True, text=True, timeout=120)
        self.assertEqual(by_hand.returncode, 0, by_hand.stderr)
        self.assertTrue(by_hand.stdout.startswith("sweep, dry run, of " + self.folder), by_hand.stdout)
        wrong = subprocess.run([sys.executable, "-I", os.path.join(HOOKS, "sweep.py"), "--bogus"],
                               cwd=self.root, capture_output=True, text=True, timeout=120)
        self.assertEqual(wrong.returncode, 2)

    def test_the_settings_run_it_async_on_both_events(self):
        with open(os.path.join(os.path.dirname(HOOKS), "settings.json"), encoding="utf-8") as f:
            hooks = json.load(f)["hooks"]
        for event_name in ("SessionStart", "UserPromptSubmit"):
            entries = [h for group in hooks[event_name] for h in group["hooks"]]
            ran = [h for h in entries if h.get("command", "").endswith("run.sh\" sweep.py")]
            self.assertEqual(len(ran), 1, event_name)
            self.assertIs(ran[0].get("async"), True, event_name)


# A wait loop's script as Claude Code's Bash tool runs it, read off `ps`.
CLAUDE_SHELL = ("/bin/zsh -c source /Users/u/.claude/shell-snapshots/snapshot-zsh-1-x.sh 2>/dev/null || true "
                "&& \\builtin setopt NO_EXTENDED_GLOB 2>/dev/null || true && eval '{}' < /dev/null "
                "&& pwd -P >| /tmp/claude-a9f7-cwd")


class SweepLoops(unittest.TestCase):
    """Which processes are wait loops, and what keeps one: read on the text
    `ps` prints, then on a loop running under a stand-in Claude Code."""

    def loop(self, script):
        return sweep.wait_loop(sweep.shell_script(CLAUDE_SHELL.format(script.replace("'", "'\\''"))))

    def test_the_elapsed_times_and_lines_ps_prints(self):
        self.assertEqual(sweep.elapsed("00:05"), 5)
        self.assertEqual(sweep.elapsed("01:02:03"), 3723)
        self.assertEqual(sweep.elapsed("11-04:38:17"), 11 * 86400 + 4 * 3600 + 38 * 60 + 17)
        for bad in ("", "5", "a:b", "1-", "1:2:3:4"):
            self.assertEqual(sweep.elapsed(bad), -1, bad)
        one = sweep.ps_line(" 9337  9120       08:10 sh -c x y")
        self.assertEqual((one.pid, one.ppid, one.age, one.command), (9337, 9120, 490, "sh -c x y"))
        self.assertIsNone(sweep.ps_line("  12"))
        self.assertEqual(sweep.hours(7 * 3600 + 5 * 60), "7h05m")

    def test_claude_and_the_names_of_a_command(self):
        self.assertTrue(sweep.names_claude("/x/native-binary/claude --output-format stream-json"))
        self.assertTrue(sweep.names_claude("node /usr/lib/node_modules/@anthropic-ai/claude-code/cli.js"))
        self.assertFalse(sweep.names_claude("/Applications/Claude.app/Contents/MacOS/Claude"))
        self.assertFalse(sweep.names_claude("bash claude.sh"))
        self.assertTrue(sweep.names("tail ../rebel-scratch/logs/a.log", "rebel-scratch"))
        self.assertTrue(sweep.names("cd /r/.claude/worktrees/lane-a", "lane-a"))
        self.assertFalse(sweep.names("tail ../logs/lane-apps-build.log", "lane-apps"))
        self.assertFalse(sweep.names("make lane-a", "lane-a"))

    def test_the_shapes_that_are_wait_loops(self):
        found = self.loop("until [ -f /w/done ]; do sleep 30; done; tail -3 /w/log")
        self.assertIsNotNone(found)
        self.assertEqual(found.condition, [["[", "-f", "/w/done", "]"]])
        self.assertEqual(found.text, "until [ -f /w/done ]; do sleep 30; done")
        self.assertEqual(self.loop("until [ -f /w/done ]; do sleep 30; done").text,
                         "until [ -f /w/done ]; do sleep 30; done < /dev/null")
        self.assertIsNotNone(self.loop("S=/w; while ! grep -q 'harness:' \"$S/log\"\ndo\n  echo waiting\n  sleep 20\ndone"))
        self.assertIsNotNone(sweep.wait_loop(sweep.shell_script("/bin/sh -c X=1\\012until [ -f x ]; do sleep 3; done")))
        self.assertIsNotNone(sweep.wait_loop(sweep.shell_script("bash -lc while true; do sleep 60; done")))

    def test_the_shapes_that_are_not(self):
        for script in ("while true; do ./heroes test x.hero; sleep 60; done",
                       "until [ -f a ]; do echo no; done",
                       "for i in 1 2; do sleep 1; done",
                       "until [ -f a ]; do sleep 1; done; until [ -f b ]; do sleep 1; done",
                       "while [ -f a ]; do if true; then sleep 1; fi; done",
                       "until [ -f a ]; do sleep 1",
                       "sleep 600"):
            self.assertIsNone(self.loop(script), script)
        runtime_reaper = ("sh -c trap '' INT HUP QUIT PIPE\\012held=' '\\012while read -r op pid; do\\012  case $op in"
                          "\\012    h) held=x ;;\\012  esac\\012done\\012for pid in $held; do kill -KILL $pid; done\\012")
        self.assertIsNone(sweep.wait_loop(sweep.shell_script(runtime_reaper)))
        self.assertIsNone(sweep.shell_script("/usr/bin/python3 -c while True: pass"))
        self.assertIsNone(sweep.shell_script("bash script.sh"))

    def test_what_a_condition_keeps(self):
        home = "/h"
        quiet = fresh("hooks-sweep-quiet-")
        write(os.path.join(quiet, "log"), "running\n")
        aged(quiet, hours=2)
        busy = fresh("hooks-sweep-busy-")
        write(os.path.join(busy, "log"), "running\n")

        def why(script, cwd=quiet):
            return sweep.watch(self.loop(script), cwd, home)

        self.assertEqual(why("until [ -f " + quiet + "/done ]; do sleep 30; done"), "")
        self.assertEqual(why("until grep -q 'harness:' log; do sleep 30; done"), "")
        self.assertEqual(why("L=" + quiet + "/log; until grep -q passed \"$L\" 2>/dev/null; do sleep 9; done"), "")
        self.assertEqual(why("while true; do sleep 60; done"), "")
        self.assertIn("changed within the hour", why("until grep -q x " + busy + "/log; do sleep 9; done"))
        self.assertIn("which would hold", why("until [ -f " + busy + "/done ]; do sleep 9; done"))
        self.assertIn("watches a process", why("while kill -0 123; do sleep 30; done"))
        self.assertIn("watches a process", why("while pgrep -f heroes >/dev/null; do sleep 30; done"))
        self.assertIn("runs `heroes`", why("until ./heroes run x | grep -q ok; do sleep 30; done"))
        self.assertIn("through a variable", why("until [ -f \"$OUT/done\" ]; do sleep 30; done"))
        self.assertIn("through a variable", why("until [ \"$(cat x)\" = done ]; do sleep 30; done"))
        self.assertIn("folder is unknown", why("until [ -f done ]; do sleep 30; done", cwd=""))
        self.assertEqual(sweep.expanded("~/x", {}, home), "/h/x")
        self.assertEqual(sweep.expanded("$HOME/x${A}", {"A": "y"}, home), "/h/xy")
        self.assertIsNone(sweep.expanded("$AB", {"A": "y"}, home))
        self.assertEqual(sweep.known_values([("A", "/a"), ("B", "$A/b"), ("C", "$Z")], home),
                         {"A": "/a", "B": "/a/b", "C": None})
        self.assertEqual(sweep.operands(["grep", "-q", "-e", "pat", "f", "2>/dev/null"]), ["f"])
        self.assertEqual(sweep.operands(["grep", "-f", "pats", "f", ">", "out"]), ["pats", "f"])
        self.assertEqual(sweep.operands(["[", "-f", "a", "]", "&&", "[", "1", "-lt", "2", "]"]), ["a", "["])

    def test_a_long_text_is_cut_on_a_character(self):
        self.assertEqual(sweep.quoted("a" * 160), "a" * 160)
        cut = sweep.quoted("a" * 159 + "é" + "b")
        self.assertEqual(cut, "a" * 159 + "...")
        self.assertEqual(sweep.decoded("a\\012b\\\\c\\101"), "a\nb\\\\c\\101")


def stand_in_claude(cwd, script):
    """A process whose command line names `claude`, running `script` in a
    shell of its own beside it, both in `cwd`: (the stand-in, the loop's pid)."""
    import time

    parent = subprocess.Popen(["claude", "-c", "/bin/sh -c '" + script + "' & echo $! ; wait"],
                              executable="/bin/sh", cwd=cwd, stdout=subprocess.PIPE,
                              stderr=subprocess.DEVNULL, text=True)
    pid = int(parent.stdout.readline())
    parent.stdout.close()
    time.sleep(0.5)
    return parent, pid


def alive(pid):
    try:
        os.kill(pid, 0)
    except OSError:
        return False
    done = subprocess.run(["ps", "-o", "stat=", "-p", str(pid)], capture_output=True, text=True)
    return done.returncode == 0 and not done.stdout.strip().startswith("Z")


class SweepStopsALoop(unittest.TestCase):
    """A wait loop under a stand-in Claude Code, inside the repository, its
    age bar lowered to none for the test: stopped where what it watches is
    quiet, kept where it is not, never one working outside the repository."""

    def setUp(self):
        self.root, self.folder = sweep_repository("hooks-sweep-loop-")
        self.watched = os.path.join(self.root, "watched")
        write(os.path.join(self.watched, "log"), "x\n")
        self.started = []

    def tearDown(self):
        for parent, pid in self.started:
            for one in (pid, parent.pid):
                try:
                    os.kill(one, 9)
                except OSError:
                    pass
            parent.wait()

    def loop(self, cwd, script):
        got = stand_in_claude(cwd, script)
        self.started.append(got)
        return got[1]

    def test_a_quiet_loop_is_stopped(self):
        aged(self.watched, hours=2)
        pid = self.loop(self.root, "until [ -f " + self.watched + "/done ]; do sleep 1; done")
        with mock.patch.object(sweep, "LOOP_AGE", 0):
            dry = sweep.sweep(self.root, dry=True)
            self.assertIn("would stop wait loop " + str(pid), dry)
            self.assertTrue(alive(pid))
            said = sweep.sweep(self.root, dry=False)
        self.assertIn("stopped wait loop " + str(pid), said)
        import time

        time.sleep(0.3)
        self.assertFalse(alive(pid))

    def test_a_child_that_has_exited_runs_nothing_and_a_live_one_keeps_its_loop(self):
        """Defect 3201: a loop sampled between two sleeps has a `sleep` that
        exited and is not reaped, `(sleep)` in macOS's `ps`; it runs nothing,
        so the loop is judged on its condition, while a child still running
        keeps it whatever its name."""
        import time

        aged(self.watched, hours=2)
        script = "until [ -f " + self.watched + "/done ]; do sleep 1; done"
        ended = subprocess.Popen(["sleep", "0"])
        time.sleep(0.5)
        self.assertTrue(sweep.exited(ended.pid))
        running = subprocess.Popen(["sleep", "30"])
        try:
            self.assertFalse(sweep.exited(running.pid))
            for child, kept in ((ended.pid, ""), (running.pid, "it runs `(grep)` now")):
                shot = sweep.Snapshot(
                    [sweep.Process(4000001, 4000000, 99999, "/bin/sh -c " + script),
                     sweep.Process(4000000, 1, 99999, "claude"),
                     sweep.Process(child, 4000001, 0, "(grep)" if kept else "(sleep)")],
                    {4000001: self.root})
                with mock.patch.object(sweep, "LOOP_AGE", 0):
                    got = sweep.waiting(shot, self.root, "/h")
                self.assertEqual(len(got), 1)
                self.assertEqual(got[0].why, kept)
        finally:
            running.kill()
            running.wait()
            ended.wait()

    def test_a_loop_whose_folder_moves_is_kept_and_said(self):
        pid = self.loop(self.root, "until [ -f " + self.watched + "/done ]; do sleep 1; done")
        with mock.patch.object(sweep, "LOOP_AGE", 0):
            said = sweep.sweep(self.root, dry=False)
        self.assertIn("wait loop " + str(pid), said)
        self.assertIn("changed within the hour", said)
        self.assertTrue(alive(pid))

    def test_a_young_loop_and_one_outside_the_repository_are_not_touched(self):
        aged(self.watched, hours=2)
        young = self.loop(self.root, "until [ -f " + self.watched + "/done ]; do sleep 1; done")
        said = sweep.sweep(self.root, dry=False)
        self.assertNotIn(str(young), said)
        self.assertTrue(alive(young))
        outside = fresh("hooks-sweep-outside-")
        far = self.loop(outside, "until [ -f " + self.watched + "/done ]; do sleep 1; done")
        with mock.patch.object(sweep, "LOOP_AGE", 0):
            said = sweep.sweep(self.root, dry=False)
        self.assertNotIn("wait loop " + str(far), said)
        self.assertTrue(alive(far))



class TheTop(unittest.TestCase):
    """M-compiler-layout step 3 (`.claude/rules/module-shape.md` § The top of
    the compiler's tree): a module written at the top of `compiler/` with no
    row in `TOP`, and a module of `compiler/lex/` whose `use` lines reach the
    parser, are told at the write, `ceiling.top_verdict` reading the judge's
    tables from `tests/harness/layout_top.hero`; the `layout` suite judges."""

    TABLES = (
        'constant TOP: [str]\n    [\n        "main door"\n        "library_source foundation"\n'
        '        "token foundation"\n        "cursor awaiting"\n    ]\n\n'
        'constant PARSER: [str]\n    ["cursor", "ast", "parse", "grammar_expr", "parse/"]\n'
    )

    def setUp(self):
        self.top = fresh("hooks-top-")
        self.tree = make_tree(os.path.join(self.top, "tree"))
        write(os.path.join(self.tree, "tests", "harness", "layout_top.hero"), self.TABLES)
        write(os.path.join(self.tree, "compiler", "token.hero"), "record Span\n    start: i64\n")
        write(os.path.join(self.tree, "compiler", "cursor.hero"), "use token\n\nrecord Cursor\n    pos: i64\n")

    def module(self, rel, text):
        return write(os.path.join(self.tree, *rel.split("/")), text)

    def test_a_module_at_the_top_with_no_row_is_told(self):
        code, said = written(self.tree, self.module("compiler/stray.hero", "function f()\n    return\n"))
        self.assertEqual(code, 2, said)
        self.assertIn("compiler/stray.hero stands at the top of the compiler's tree", said)
        self.assertIn("has no row for it", said)

    def test_a_module_at_the_top_with_its_row_is_quiet(self):
        code, said = written(self.tree, os.path.join(self.tree, "compiler", "token.hero"))
        self.assertEqual((code, said), (0, ""))

    def test_a_lex_module_reaching_the_cursor_through_another_is_told_its_chain(self):
        self.module("compiler/lex/words.hero", "use cursor\n\nfunction w()\n    return\n")
        code, said = written(self.tree, self.module("compiler/lex/head.hero", "use lex/words\n\nfunction h()\n    return\n"))
        self.assertEqual(code, 2, said)
        self.assertIn("compiler/lex/head.hero reaches the parser's cursor: lex/head uses lex/words uses cursor", said)

    def test_a_lex_module_naming_a_module_under_parse_is_told(self):
        self.module("compiler/parse/group.hero", "function g()\n    return\n")
        code, said = written(self.tree, self.module("compiler/lex/mark.hero", "use parse/group\n\nfunction m()\n    return\n"))
        self.assertEqual(code, 2, said)
        self.assertIn("reaches the parser's parse/group", said)

    def test_a_lex_module_reading_tokens_is_quiet(self):
        code, said = written(self.tree, self.module("compiler/lex/scan.hero", "use token\n\nfunction s()\n    return\n"))
        self.assertEqual((code, said), (0, ""))

    def test_a_module_the_layer_does_not_reach_may_use_the_cursor(self):
        code, said = written(self.tree, self.module("compiler/check/x.hero", "use cursor\n\nfunction x()\n    return\n"))
        self.assertEqual((code, said), (0, ""))

    def test_a_foundation_the_layer_uses_taking_the_cursor_is_told_the_chain_through_it(self):
        self.module("compiler/lex/scan.hero", "use token\n\nfunction s()\n    return\n")
        code, said = written(self.tree, self.module("compiler/token.hero", "use cursor\n\nrecord Span\n    start: i64\n"))
        self.assertEqual(code, 2, said)
        self.assertIn("compiler/token.hero lets the lexical layer reach the parser's cursor: lex/scan uses token uses cursor", said)

    def test_a_row_a_module_left_behind_is_told_at_the_next_write_of_a_module(self):
        """`git mv` runs no write hook; the `use` lines it leaves to be
        changed are written, and so is the judge's own file."""
        self.module("compiler/parse/cursor.hero", "use token\n\nrecord Cursor\n    pos: i64\n")
        user = self.module("compiler/parse/walk.hero", "use parse/cursor\n\nfunction w()\n    return\n")
        self.assertEqual(written(self.tree, user), (0, ""))
        os.remove(os.path.join(self.tree, "compiler", "cursor.hero"))
        for path in (user, os.path.join(self.tree, "tests", "harness", "layout_top.hero")):
            code, said = written(self.tree, path)
            self.assertEqual(code, 2, said)
            self.assertIn("has a row for cursor, and no module of that name stands at the top", said)
            self.assertIn("one stands at compiler/parse/cursor.hero.", said)
            self.assertEqual(said.count("has a row for"), 1, said)
        self.assertEqual(written(self.tree, self.module("examples/x.hero", "fine\n")), (0, ""))
        judge = self.module("tests/harness/layout_top.hero", self.TABLES.replace('        "cursor awaiting"\n', ""))
        for path in (user, judge):
            self.assertEqual(written(self.tree, path), (0, ""), path)

    def test_a_row_written_for_no_module_is_told(self):
        judge = self.module("tests/harness/layout_top.hero", self.TABLES.replace('"token foundation"\n', '"token foundation"\n        "ghost door"\n'))
        code, said = written(self.tree, judge)
        self.assertEqual(code, 2, said)
        self.assertIn("has a row for ghost, and no module of that name stands at the top of the compiler's tree. A module", said)

    def test_a_tree_without_the_judge_says_nothing(self):
        os.remove(os.path.join(self.tree, "tests", "harness", "layout_top.hero"))
        code, said = written(self.tree, self.module("compiler/stray.hero", "function f()\n    return\n"))
        self.assertEqual((code, said), (0, ""))

    def test_the_mirror_reads_the_tables_the_judge_holds(self):
        import ceiling

        top, parser = ceiling.top_tables(os.path.dirname(os.path.dirname(HOOKS)))
        self.assertIn("lexer", top)
        self.assertIn("foreign_words", top)
        self.assertNotIn("scan", top)
        self.assertEqual(parser, ["cursor", "ast", "parse", "grammar_expr", "parse/"])


class TheTopCarried(unittest.TestCase):
    """Defect 3425: a module `git mv` moves is written by no tool the write
    hook watches, so where it may stand is asked of what the commit carries
    (`carried_top.py`): of HEAD with the paths named, of the index where the
    commit takes it, never of the disk; and nothing is said where a piece of
    that tree cannot be read."""

    LAID = {
        "tests/harness/layout_top.hero": TheTop.TABLES,
        "compiler/token.hero": "record Span\n    start: i64\n",
        "compiler/cursor.hero": "use token\n\nrecord Cursor\n    pos: i64\n",
        "compiler/lex/scan.hero": "use token\n\nfunction s()\n    return\n",
        "compiler/parse/walk.hero": "use cursor\n\nfunction w()\n    return\n",
        "examples/x.hero": "fine\n",
    }
    TOLD = "stands at the top of the compiler's tree"
    ROW = '        "scan foundation"\n'

    def setUp(self):
        self.top = fresh("hooks-3425-")
        self.tree = make_tree(os.path.join(self.top, "tree"), repo=True)
        for rel, text in self.LAID.items():
            staged(self.tree, rel, text)
        self.commit("laid", *self.LAID)

    def commit(self, message, *paths):
        git(self.tree, "commit", "-q", "-m", message, "--", *paths)

    def said(self, command):
        return guard_bash.verdict(command, self.tree)

    def moved(self, old, new):
        os.makedirs(os.path.dirname(os.path.join(self.tree, new)), exist_ok=True)
        git(self.tree, "mv", "--", old, new)

    def with_row(self):
        """The judge's text with a row for `scan`."""
        return TheTop.TABLES.replace('        "token foundation"\n', self.ROW + '        "token foundation"\n')

    def test_the_issue_s_move_is_refused_by_whichever_name_it_is_committed(self):
        self.moved("compiler/lex/scan.hero", "compiler/scan.hero")
        for paths in ("compiler/lex/scan.hero compiler/scan.hero", "compiler/scan.hero", "compiler", "examples/x.hero"):
            said = self.said("git commit -F m -- " + paths)
            self.assertIsNotNone(said, paths)
            self.assertEqual(said.count("compiler/scan.hero " + self.TOLD), 1, paths)
            self.assertNotIn("The working tree's", said)

    def test_the_same_move_with_its_row_in_the_commit_passes(self):
        self.moved("compiler/lex/scan.hero", "compiler/scan.hero")
        staged(self.tree, "tests/harness/layout_top.hero", self.with_row())
        for paths in ("compiler tests/harness/layout_top.hero", "compiler/scan.hero tests/harness", "examples/x.hero"):
            self.assertIsNone(self.said("git commit -F m -- " + paths), paths)
        # The row in the working tree alone is what a pathspec takes too.
        git(self.tree, "reset", "-q", "--", "tests/harness/layout_top.hero")
        self.assertIsNone(self.said("git commit -F m -- compiler tests/harness/layout_top.hero"))

    def test_a_row_the_commit_leaves_behind_is_told_with_what_to_do(self):
        self.moved("compiler/lex/scan.hero", "compiler/scan.hero")
        staged(self.tree, "tests/harness/layout_top.hero", self.with_row())
        said = self.said("git commit -F m -- compiler/lex/scan.hero compiler/scan.hero")
        self.assertIn("compiler/scan.hero " + self.TOLD, said)
        self.assertIn("name that file after `--` too", said)
        self.commit("s", "compiler/lex/scan.hero", "compiler/scan.hero")
        self.assertNotIn("scan foundation", git(self.tree, "show", "HEAD:tests/harness/layout_top.hero").stdout)

    def test_paths_added_to_the_index_are_asked_of_it(self):
        merging(
            self.tree, ("compiler/lex/scan.hero", ""), ("compiler/scan.hero", self.LAID["compiler/lex/scan.hero"]),
            ("tests/harness/layout_top.hero", self.with_row()),
        )
        write(os.path.join(self.tree, "compiler", "scan.hero"), "use token\n\nfunction t()\n    return\n")
        for options in ("-i -F m", "--include -F m", "-qi -F m", "--inc -F m"):
            self.assertIsNone(self.said("git commit " + options + " -- compiler/scan.hero"), options)
        for options in ("-F m", "-mi", "-m -i", "-F i", "--amend -F m", "-o -F m"):
            self.assertIn(self.TOLD, self.said("git commit " + options + " -- compiler/scan.hero") or "", options)

    LEFT = "has a row for cursor, and no module of that name stands at the top"

    def without_row(self):
        """The judge's text with no row for `cursor`."""
        return TheTop.TABLES.replace('        "cursor awaiting"\n', "")

    def test_a_row_the_commit_s_move_leaves_behind_is_told(self):
        self.moved("compiler/cursor.hero", "compiler/parse/cursor.hero")
        for paths in ("compiler/cursor.hero compiler/parse/cursor.hero", "compiler", "compiler/cursor.hero"):
            said = self.said("git commit -F m -- " + paths)
            self.assertIn(self.LEFT, said or "", paths)
            self.assertNotIn("The working tree's", said)
        self.assertIn("one stands at compiler/parse/cursor.hero.", self.said("git commit -F m -- compiler"))
        # The commit of the new name alone, and of another file, leave the
        # old one at the top.
        for paths in ("compiler/parse/cursor.hero", "examples/x.hero"):
            self.assertIsNone(self.said("git commit -F m -- " + paths), paths)

    def test_a_row_taken_out_with_its_module_passes_and_one_left_out_is_told_what_to_do(self):
        self.moved("compiler/cursor.hero", "compiler/parse/cursor.hero")
        staged(self.tree, "tests/harness/layout_top.hero", self.without_row())
        self.assertIsNone(self.said("git commit -F m -- compiler tests/harness/layout_top.hero"))
        said = self.said("git commit -F m -- compiler")
        self.assertIn(self.LEFT, said)
        self.assertIn("has it out and this commit does not carry that", said)
        self.commit("m", "compiler")
        self.assertIn("cursor awaiting", git(self.tree, "show", "HEAD:tests/harness/layout_top.hero").stdout)
        # HEAD holds it now, so it is no later commit's; the row's own passes.
        staged(self.tree, "compiler/token.hero", "record Span\n    first: i64\n")
        self.assertIsNone(self.said("git commit -F m -- compiler/token.hero"))
        self.assertIsNone(self.said("git commit -F m -- tests/harness/layout_top.hero"))

    def test_a_module_removed_and_its_row_left_is_told_by_a_commit_of_the_removal_alone(self):
        os.remove(os.path.join(self.tree, "compiler", "cursor.hero"))
        self.assertIn(self.LEFT, self.said("git commit -F m -- compiler/cursor.hero") or "")
        git(self.tree, "rm", "-q", "--", "compiler/cursor.hero")
        self.assertIn(self.LEFT, self.said("git commit -F m -- compiler/cursor.hero") or "")
        self.assertIsNone(self.said("git commit -F m -- examples/x.hero"))
        # A path the shell has still to expand may be the row's.
        self.assertIsNone(self.said("git commit -F m -- compiler/cursor.hero $more"))
        staged(self.tree, "tests/harness/layout_top.hero", self.without_row())
        self.assertIsNone(self.said("git commit -F m -- compiler/cursor.hero tests/harness"))

    def test_a_row_added_for_no_module_is_told_by_the_judge_s_own_commit(self):
        write(os.path.join(self.tree, "tests", "harness", "layout_top.hero"), self.with_row())
        self.assertIn("has a row for scan, and no module", self.said("git commit -F m -- tests/harness/layout_top.hero") or "")

    def test_a_merge_that_leaves_a_row_behind_is_told_and_one_that_takes_it_out_passes(self):
        moved = (("compiler/cursor.hero", ""), ("compiler/parse/cursor.hero", self.LAID["compiler/cursor.hero"]))
        merging(self.tree, *moved)
        for command in ("git merge --continue", "git commit --no-edit"):
            self.assertIn(self.LEFT, self.said(command) or "", command)
        staged(self.tree, "tests/harness/layout_top.hero", self.without_row())
        import carried_top

        self.assertEqual(carried_top.offences(self.tree, self.tree, [], [], [], ["compiler/cursor.hero"], "index"), [])

    def test_a_module_moved_into_the_lexical_layer_is_told_its_chain(self):
        staged(self.tree, "compiler/parse/deep.hero", "use parse/walk\n\nfunction d()\n    return\n")
        self.commit("d", "compiler/parse/deep.hero")
        for old, new, chain in (
            ("compiler/parse/walk.hero", "compiler/lex/walk.hero", "lex/walk uses cursor"),
            ("compiler/parse/deep.hero", "compiler/lex/deep.hero", "lex/deep uses parse/walk"),
        ):
            self.moved(old, new)
            for paths in (old + " " + new, "examples/x.hero"):
                said = self.said("git commit -F m -- " + paths)
                self.assertIsNotNone(said, paths)
                self.assertIn(new + " reaches the parser's", said)
                self.assertIn(chain, said)
            self.moved(new, old)

    def test_a_chain_is_walked_in_what_the_commit_holds_and_never_on_the_disk(self):
        staged(self.tree, "compiler/words.hero", "function w()\n    return\n")
        git(self.tree, "mv", "--", "compiler/words.hero", "compiler/lex/words.hero")
        staged(self.tree, "compiler/lex/scan.hero", "use token\nuse lex/words\n\nfunction s()\n    return\n")
        paths = "compiler/lex/words.hero compiler/lex/scan.hero"
        write(os.path.join(self.tree, "compiler", "token.hero"), "use cursor\n\nrecord Span\n    start: i64\n")
        self.assertIsNone(self.said("git commit -F m -- " + paths))
        said = self.said("git commit -F m -- compiler/token.hero " + paths)
        self.assertIn("compiler/token.hero lets the lexical layer reach the parser's cursor: lex/scan uses token uses cursor", said)
        # Named, the edit is judged; staged beside, by what the index holds.
        git(self.tree, "add", "--", "compiler/token.hero")
        write(os.path.join(self.tree, "compiler", "token.hero"), "record Span\n    first: i64\n")
        self.assertIsNone(self.said("git commit -F m -- compiler/token.hero " + paths))
        self.assertIn("compiler/token.hero lets the lexical layer", self.said("git commit -F m -- " + paths))

    def test_a_removal_is_no_module_s_place_and_leaves_no_link_in_a_chain(self):
        staged(self.tree, "compiler/stray.hero", "function f()\n    return\n")
        staged(self.tree, "compiler/lex/mid.hero", "use cursor\n\nfunction m()\n    return\n")
        staged(self.tree, "compiler/lex/scan.hero", "use lex/mid\n\nfunction s()\n    return\n")
        self.commit("s", "compiler/stray.hero", "compiler/lex/mid.hero", "compiler/lex/scan.hero")
        git(self.tree, "rm", "-q", "--", "compiler/stray.hero", "compiler/lex/mid.hero")
        self.assertIsNone(self.said("git commit -F m -- compiler/stray.hero compiler/lex/mid.hero"))
        staged(self.tree, "compiler/lex/scan.hero", "use token\nuse lex/mid\n\nfunction s()\n    return\n")
        self.assertIsNone(self.said("git commit -F m -- compiler"))
        self.assertIn("lex/scan uses lex/mid uses cursor", self.said("git commit -F m -- compiler/lex/scan.hero"))

    def test_a_commit_that_carries_no_module_asks_nothing(self):
        import carried_top

        write(os.path.join(self.tree, "examples", "x.hero"), "fine, edited\n")
        write(os.path.join(self.tree, "compiler", "stray.hero"), "function f()\n    return\n")
        with mock.patch.object(carried_top, "offences", side_effect=AssertionError("asked")):
            self.assertIsNone(self.said("git commit -F m -- examples/x.hero"))
            git(self.tree, "add", "--", "compiler/stray.hero")
            self.assertRaises(AssertionError, self.said, "git commit -F m -- examples/x.hero")

    def test_a_merge_concluded_is_asked_of_the_index_it_concludes(self):
        merging(self.tree, ("compiler/lex/scan.hero", ""), ("compiler/scan.hero", self.LAID["compiler/lex/scan.hero"]))
        for command in ("git merge --continue", "git commit --no-edit"):
            self.assertIn("compiler/scan.hero " + self.TOLD, self.said(command) or "", command)

    def test_a_merge_that_brings_the_row_with_the_module_passes(self):
        merging(
            self.tree, ("compiler/lex/scan.hero", ""), ("compiler/scan.hero", self.LAID["compiler/lex/scan.hero"]),
            ("tests/harness/layout_top.hero", self.with_row()),
        )
        for command in ("git merge --continue", "git commit --no-edit"):
            self.assertIsNone(self.said(command), command)

    def test_a_module_of_a_placed_tree_is_the_package_s_wherever_it_stands(self):
        staged(self.tree, "tests/harness/placed_trees.hero", PLACED_TREES)
        module = "compiler/lex/heroes.packages/k@1.0.0-0123456789abcdef/k.hero"
        staged(self.tree, module, "use cursor\n")
        self.assertIsNone(self.said("git commit -F m -- " + module))
        self.assertIsNone(self.said("git commit -F m -- examples/x.hero"))

    def test_what_cannot_be_read_gives_no_opinion(self):
        import carried_top

        self.moved("compiler/lex/scan.hero", "compiler/scan.hero")
        both = "git commit -F m -- compiler/lex/scan.hero compiler/scan.hero"
        self.assertIn(self.TOLD, self.said(both))
        # A path the shell has still to expand may be the row's.
        self.assertIsNone(self.said(both + " $more"))
        # An object git does not hold, an answer git does not give.
        real = carried_top.answer
        for verb in ("ls-tree", "cat-file", "diff"):
            with mock.patch.object(carried_top, "answer", lambda top, *a, verb=verb, **k: None if a[0] == verb else real(top, *a, **k)):
                self.assertIsNone(self.said(both), verb)
        gone = lambda top, *a, **k: real(top, *a, **dict(k, given=b"0" * 40 + b"\n")) if a[0] == "cat-file" else real(top, *a, **k)
        with mock.patch.object(carried_top, "answer", gone):
            self.assertIsNone(self.said(both))
        # A judge with no tables, then no judge at all.
        staged(self.tree, "tests/harness/layout_top.hero", "use strings\n")
        self.assertIsNone(self.said(both + " tests/harness/layout_top.hero"))
        self.assertIn(self.TOLD, self.said(both))
        git(self.tree, "rm", "-q", "-f", "--", "tests/harness/layout_top.hero")
        self.assertIsNone(self.said(both + " tests/harness/layout_top.hero"))
        self.assertEqual(carried_top.offences(self.tree, self.tree, ["compiler/scan.hero"], ["compiler/scan.hero"], [], [], "index"), [])

    def test_a_first_commit_and_a_conflict_give_no_opinion(self):
        import carried_top

        first = os.path.join(self.top, "first")
        git(self.top, "init", "-q", "-b", "main", first)
        for rel, text in self.LAID.items():
            staged(first, rel, text)
        self.assertIsNone(carried_top.tree_of(first, "HEAD", set()))
        self.assertIn("compiler/token.hero", carried_top.tree_of(first, "index", set()))
        git(self.tree, "checkout", "-q", "-b", "other")
        staged(self.tree, "compiler/token.hero", "record Span\n    other: i64\n")
        self.commit("o", "compiler/token.hero")
        git(self.tree, "checkout", "-q", "main")
        staged(self.tree, "compiler/token.hero", "record Span\n    main: i64\n")
        self.commit("m", "compiler/token.hero")
        self.assertNotEqual(git(self.tree, "merge", "other", check=False).returncode, 0)
        self.assertIsNone(carried_top.tree_of(self.tree, "index", set()))

    def test_this_repository_s_own_modules_stand_where_the_mirror_lets_them(self):
        import carried_top

        root = os.path.dirname(os.path.dirname(HOOKS))
        tree = carried_top.tree_of(root, "HEAD", set())
        if tree is None:
            self.skipTest("this tree is no repository git reads")
        modules = [rel for rel in tree if rel != carried_top.JUDGE]
        self.assertGreater(len(modules), 1000)
        self.assertEqual(carried_top.asked(root, modules, tree), [])
        rows, _parser = carried_top.ceiling.tables_in(tree[carried_top.JUDGE])
        self.assertEqual(carried_top.ceiling.rows_left(rows, {carried_top.module_of(rel) for rel in modules}), [])


class TheCompilerDirectory(unittest.TestCase):
    """M-compiler-layout step 5 (2026-12-03): the compiler's directory is
    asked of the tree in hand, `compiler/` or, in a tree older than the
    rename, `selfhost/`, since these hooks run from the main checkout over a
    lane on either side of it. Measured that day: the main checkout's guard
    refused a harness run in the renamed lane, its mirror unable to read the
    lane's `selfhost/main.hero`."""

    def setUp(self):
        import ceiling
        import trees
        self.ceiling = ceiling
        self.trees = trees
        self.top = fresh("hooks-layout-")
        self.trunk = make_tree(os.path.join(self.top, "trunk"))
        self.lane = make_tree(os.path.join(self.trunk, ".claude", "worktrees", "lane"))

    def renamed(self, tree, to):
        """`tree` with its compiler's directory renamed `to`, and its compiler
        made one built from the sources as they then stand."""
        os.rename(os.path.join(tree, self.trees.compiler_dir(tree)), os.path.join(tree, to))
        built_from(tree)
        return tree

    def test_each_tree_answers_for_itself_and_a_fresh_one_takes_the_new_name(self):
        self.renamed(self.lane, "compiler")
        self.assertEqual(self.trees.compiler_dir(self.lane), "compiler")
        if self.trees.compiler_dir(self.trunk) != "selfhost":
            self.renamed(self.trunk, "selfhost")
        self.assertEqual(self.trees.compiler_dir(self.trunk), "selfhost")
        self.assertEqual(self.trees.compiler_dir(os.path.join(self.top, "nothing")), "compiler")
        self.assertEqual(self.trees.compiler_dir(None), "compiler")

    def test_the_directory_s_name_reaches_no_key(self):
        before = provenance.tree_sources(self.lane)
        self.renamed(self.lane, "compiler" if self.trees.compiler_dir(self.lane) == "selfhost" else "selfhost")
        self.assertEqual(provenance.tree_sources(self.lane), before)

    def test_a_harness_run_in_a_lane_on_the_other_side_of_the_rename_is_judged_by_it(self):
        other = "compiler" if self.trees.compiler_dir(self.trunk) == "selfhost" else "selfhost"
        self.renamed(self.lane, other)
        said = guard_bash.verdict("cd " + self.lane + " && ./heroes run tests/harness/main.hero -- ./heroes records", self.trunk)
        self.assertIsNone(said)
        write(os.path.join(self.lane, other, "main.hero"), "function main()\n    return\n# moved\n", T0 + 200)
        said = guard_bash.verdict("cd " + self.lane + " && ./heroes run tests/harness/main.hero -- ./heroes records", self.trunk)
        self.assertIsNotNone(said)
        self.assertIn(provenance.tree_sources(self.lane), said)
        self.assertIn("build " + other + "/main.hero", said)

    def test_the_ceiling_judges_the_module_of_the_tree_s_own_directory(self):
        over = "function f()\n" + "    x = 1\n" * 320
        for name in ("compiler", "selfhost"):
            if self.trees.compiler_dir(self.lane) != name:
                self.renamed(self.lane, name)
            other = "selfhost" if name == "compiler" else "compiler"
            self.assertIsNotNone(self.ceiling.verdict(self.lane, name + "/big.hero", text=over), name)
            self.assertIsNone(self.ceiling.verdict(self.lane, other + "/big.hero", text=over), other)

    def test_the_rebuild_names_the_tree_s_own_directory(self):
        for name in ("compiler", "selfhost"):
            if self.trees.compiler_dir(self.lane) != name:
                self.renamed(self.lane, name)
            self.assertIn("build " + name + "/main.hero", self.trees.rebuild_hint("seed/heroes.c", self.lane))
            self.assertTrue(self.trees.rebuild_hint(name + "/x.hero", self.lane).startswith("`./heroes build " + name))


if __name__ == "__main__":
    unittest.main()
