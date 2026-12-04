# Panel 267: historian (advisory), 2026-12-04

Read whole first: `docs/panel/267-briefs/00-shared.md`, `historian.md`; then
`docs/panel/016-command-surface.md` (whole), `rebel/library/0.1.0/files/flags.hero`
lines 1-60, `compiler/cli/argv.hero` lines 1-200,
`.claude/worktrees/rebel-scratch/logs/b41/cli/2575-stopped.md` (trunk root),
`.claude/rules/cli-surface.md`, `.claude/rules/rebel.md`, `docs/design.md`
§3.5 (lines 929-959), `docs/roadmap/milestones/M-rebel-packages-manager.md`
lines 1-47, `267-reports/critic-briefs.md` lines 1-40. This seat had no
shell: nothing was run, built or grepped here; every precedent below was read
on the web on 2026-12-04 at the URL given. *Heroes of code* is not cited and
no line below rests on it.

## verdict

**approve (advisory): adopt route (a) with conditions**, the guard on the
two-word form kept; (f)'s second half (a written reason why `heroes` and
Rebel's `flags` differ) rather than its first; (c), (e) and (h) refused; (b)
left out of this sitting as an operand mechanism that does not reach a value.

## precedents

Routes as the shared brief names them. "verified" means the page or source
at the URL was read today and states what the line says; anything else says
`unverified` and why.

### The C lineage: the next word, whatever it opens with (c), plus attached forms

1. **POSIX, IEEE Std 1003.1-2024 (Issue 8), § 12.1 and § 12.2.** Guideline 10:
   *"The first -- argument that is not an option-argument should be accepted
   as a delimiter indicating the end of options. Any following arguments
   should be treated as operands, even if they begin with the '-' character."*
   The words *that is not an option-argument* mean `-o --` gives `--` as
   `-o`'s value. § 12.1 item 2: an application uses separate arguments for a
   mandatory option-argument, and *"a conforming implementation shall also
   permit"* option and option-argument in one string (`-ofile`, route (h)).
   Guideline 7: *"Option-arguments should not be optional."* Routes (c), (h),
   and (b) for operands only. **verified**,
   https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/V1_chap12.html
2. **POSIX `getopt()`, same edition.** Next element: *"optarg shall contain the
   next element of argv, and optind shall be incremented by 2"*; the text
   tests only that the element exists, never its first character. Same
   element: *"optarg shall point to the string following the option character
   in that element"*. So `-o=x` gives `=x`: that reading follows from the
   quoted sentence and was **not run** here. **verified** (text),
   https://pubs.opengroup.org/onlinepubs/9799919799/functions/getopt.html
3. **The cost of (c), and its owners calling it correct.** Red Hat bug 44007,
   filed 2001-06-08, *"getopt simply returns the next option as the parameter
   if there is no parameter"*, closed NOTABUG, Jakub Jelinek: *"No, getopt is
   right."* Linux man-pages 6.19 (2026-02-08), getopt(3) NOTES: *"an option
   requiring an argument will consume the next argument regardless of whether
   that argument is the correctly specified option argument or simply the next
   option"*. This is the failure Heroes' guard at `argv.hero:171-173` refuses
   (`-o --emit-c`). **verified**,
   https://bugzilla.redhat.com/show_bug.cgi?id=44007 ,
   https://man7.org/linux/man-pages/man3/getopt.3.html
4. **GNU `getopt_long` / glibc.** *"A long option may take a parameter, of the
   form --arg=param or --arg param"* (man-pages getopt_long(3)); glibc manual,
   Argument Syntax: *"-o foo and -ofoo are equivalent"*, *"To specify an
   argument for a long option, write --name=value"*, `--` ends options, a lone
   `-` is an ordinary argument. getopt(3): two colons, an optional argument,
   only in the same word (*"This is a GNU extension"*). Routes (a), (h), (b)
   **verified**; whether `--arg param` takes a `param` opening with `-` is
   **unverified** (getopt_long(3) does not say, and the NOTES sentence of item
   3 stands on getopt(3)'s page; not run).
   https://man7.org/linux/man-pages/man3/getopt_long.3.html ,
   https://sourceware.org/glibc/manual/latest/html_node/Argument-Syntax.html
5. **git `parse-options.c`.** `get_arg` takes the stuck value, else
   `*arg = *++p->argv`, with no test of a leading `-`. gitcli: *"When a
   command-line option takes an argument, use the stuck form ... `--long-opt=Arg`
   ... An option that takes optional option-argument must be written in the
   stuck form."* Routes (c), (a), (h). **verified**,
   https://raw.githubusercontent.com/git/git/master/parse-options.c ,
   https://git-scm.com/docs/gitcli
6. **Go's `flag` package.** Forms `-flag`, `--flag`, `-flag=x`, `-flag x`
   (*"non-boolean flags only"*); parsing stops before the first non-flag
   (*'"-" is a non-flag argument'*) or after `--`. `parseOne` (go.dev source,
   about lines 1128-1134): *"It must have a value, which might be the next
   argument"* then `value, f.args = f.args[0], f.args[1:]`, no dash test.
   Routes (a), (c), (b). **verified**, https://pkg.go.dev/flag ,
   https://go.dev/src/flag/flag.go
7. **Python `optparse`.** The optparse page's *Choosing an argument parsing
   library*: *"supplying `-o -v` gives `output="-v"` and `verbose=False` when
   using optparse, but a usage error with argparse"*, and *"`-o --` gives
   `output="--"`"*. Route (c). **verified**,
   https://docs.python.org/3/library/optparse.html
8. **Rust `getopts`** (the reader rustc's driver uses:
   `use rustc_session::getopts::{self, Matches};`, `options.parse(args)` in
   `handle_options`). Its source: `else if let Some(n) = args.next() {
   vals[opt_id].push((arg_pos, Val(n)));`, no dash test; `--name=value` split
   on the first `=`; `--` ends options. Routes (c), (a), (b). **verified**,
   https://raw.githubusercontent.com/rust-lang/getopts/master/src/lib.rs ,
   https://doc.rust-lang.org/nightly/nightly-rustc/src/rustc_driver_impl/lib.rs.html

### The newer declarative readers: Heroes' guard by default, `=` the way out (a)

9. **clap (Rust), 4.6.10 docs.** `Arg::allow_hyphen_values`: *"Not setting
   `Arg::allow_hyphen_values(true)` and supplying a value which starts with a
   hyphen is an error"* (`--pattern -file` gives `ErrorKind::UnknownArgument`).
   clap's concepts page (4.5.53): *"Everything after the `=` is taken as a
   Value"*. The parser source takes an attached value with no hyphen test
   (`// Attached are always done`), and strips one `=` after a short option, so
   `-o=1` reads `1` (test `multiple_vals_pos_arg_equals`); `--foo==value`
   reads `=value`. Opting into (c) per argument carries a warning: *"Prior
   arguments with `allow_hyphen_values(true)` get precedence over known
   flags"*, and the test `leading_hyphen_with_flag_after` reads `-o -2 -f` as
   two values, `-f` swallowed. **This is route (a) with the guard, lane
   b41-cli's recommendation, as a shipped default.** cargo depends on it
   (`clap = "4.6.0"`). **verified**,
   https://docs.rs/clap/latest/clap/struct.Arg.html#method.allow_hyphen_values ,
   https://docs.rs/crate/clap/4.5.53/source/src/_concepts.rs ,
   https://raw.githubusercontent.com/clap-rs/clap/master/clap_builder/src/parser/parser.rs ,
   https://raw.githubusercontent.com/clap-rs/clap/master/tests/builder/opts.rs ,
   https://raw.githubusercontent.com/rust-lang/cargo/master/Cargo.toml
10. **Swift ArgumentParser** (Swift is in the project's ancestry). Default
    `SingleValueParsingStrategy` `.next`: *"the input `--foo --bar foo bar`
    would result in an error ... This is the **default behavior** for
    `@Option`-wrapped properties."* `.unconditional` (route c): *"Note: This
    is usually *not* what users would expect. Use with caution."*
    `.scanningForValue` reads ahead past options: *"This may be *unexpected*
    for users."* The articles say a key and value are separated *"with an
    equal sign (`=`) or a space"*. **verified** for the strategies,
    https://raw.githubusercontent.com/apple/swift-argument-parser/main/Sources/ArgumentParser/Parsable%20Properties/Option.swift ,
    https://raw.githubusercontent.com/apple/swift-argument-parser/main/Sources/ArgumentParser/Documentation.docc/Articles/DeclaringArguments.md ;
    **unverified** whether `--foo=-x` is accepted under `.next` (not stated on
    either page; not run).
11. **Python `argparse`: a table-dependent guard, the shape of route (e), and
    its record.** Its docs (3.15.2): *"positional arguments may only begin
    with `-` if they look like negative numbers and there are no options in
    the parser that look like negative numbers"*; with a `-1` option
    declared, `-2` becomes an error, so declaring one option changes how
    another word is read, which is (e)'s stated cost. Its source also reads a
    dash-led word **containing a space** as a value (`# if it contains a
    space, it was meant to be a positional`). `-o=x` reads `x`
    (`arg_string.partition('=')`). **bpo-9334 / gh-53580**, *"argparse does not
    accept options taking arguments beginning with dash (regression from
    optparse)"*: opened 2010-07-22 (a port of a2x from optparse *"subtly
    breaks it"*), closed *wont fix* on bpo 2021-12-26, closed *not planned* on
    GitHub 2026-10-21, the closing comment: *"optparse is no longer
    deprecated ... When using argparse, attaching the value with = handles the
    reported case"* (its example value opens with `--`). A 2025-08-22 comment:
    *"It doesn't work if you want to do `--foo=--`."* When the issue was
    reopened between the two closures is **unverified**. **verified** otherwise,
    https://docs.python.org/3/library/argparse.html ,
    https://raw.githubusercontent.com/python/cpython/main/Lib/argparse.py ,
    https://github.com/python/cpython/issues/53580

### Attached form only

12. **Nim** (`parseopt` and the compiler; CLAUDE.md § 6 copies Nim's
    surface). *"Passing values to options requires a separator (:/=)"*; a
    separate value word only where `shortNoVal`/`longNoVal` is set; nimc:
    *"single letter options that take an argument require a colon. E.g.
    -p:PATH"*, `-o:FILE, --out:FILE`; `nim r`: arguments after the project
    file *"are passed to the program being run"*, no `--`. A third shape: no
    guard is needed because no value is ever a separate word. **verified**,
    https://nim-lang.org/docs/parseopt.html , https://nim-lang.org/docs/nimc.html

### `--` already taken: what git did, and what `run --` copies

13. **git `--end-of-options`, Git 2.24.0, announced 2019-11-04.** *"The
    command line parser learned "--end-of-options" notation; the standard
    convention ... has been to use "--" as the delimiter, but that would not
    work for commands that use "--" as a delimiter between revs and
    pathspec."* gitcli: *"Because `--` disambiguates revisions and paths in
    some commands, it cannot be used for those commands to separate options
    and revisions."* The precedent for question 2: when `--` already means
    something else, git added a second spelling rather than overloading it.
    **verified**,
    https://www.kernel.org/pub/software/scm/git/docs/RelNotes/2.24.0.adoc ,
    https://lkml.iu.edu/hypermail/linux/kernel/1911.0/01413.html
14. **cargo run**: *"All the arguments following the two dashes (`--`) are
    passed to the binary to run."* Heroes' `run --` (`argv.hero:31-34`,
    `:115-141`) is this meaning. **verified**,
    https://doc.rust-lang.org/cargo/commands/cargo-run.html .
    `zig run file.zig -- args`: **unverified**, tutorials and forum posts
    only; the official manual page read (mankier, zig 0.16.0) does not show it.

### Operands and dash-free spellings, route (g)

15. **GNU coreutils `rm`** (8.32 man page): *"To remove a file whose name
    starts with a '-', for example '-foo', use one of these commands: rm --
    -foo; rm ./-foo"*. `./-x` is the documented dash-free spelling of a path.
    **verified**, https://manpages.debian.org/bullseye/coreutils/rm.1.en.html
16. **libtest's `--exact`**, the precedent for (g)'s exact `--only`: filters
    *"match any substring"*; `--exact` *"forces filters to match the full
    path of the test exactly"*. The page does not say how to pass a filter
    opening with `-`. **verified**, https://doc.rust-lang.org/rustc/tests/index.html

### The tag that opens with a dash: git's own porcelain refuses to make one

17. **git `refs.c`, `check_tag_ref`**: `if (name[0] == '-' || !strcmp(name,
    "HEAD")) return -1;`, and `builtin/tag.c` dies *"'%s' is not a valid tag
    name."*; `check_branch_ref` refuses `*name == '-'` the same way. So
    `git check-ref-format "refs/tags/-x"` exits 0 (the brief's measurement)
    while a tag named `-x` cannot be created by `git tag`; such a tag can only
    arrive by plumbing or from elsewhere. **verified** (today's master),
    https://raw.githubusercontent.com/git/git/master/refs.c ,
    https://raw.githubusercontent.com/git/git/master/builtin/tag.c ;
    **unverified**: that the check dates from 2011 (a search excerpt only;
    lore.kernel.org answered 403, the molgen mirror 404).
18. **The danger in the other direction, a value read as an option
    downstream: CVE-2017-1000117**, git's announcement of 2017-08-10: *"A
    "ssh://..." URL can result in a "ssh" command line with a hostname that
    begins with a dash "-", which would cause the "ssh" command to instead
    (mis)treat it as an option"*; fix: *"forbidding such a hostname ... a
    repository name that begins with a dash "-" is also forbidden now."* Any
    route admitting `--tag=-x` leans on the brief's fact that the tag reaches
    git after a `--` (`fetch/transport.hero:226-231`, `git_source.hero:93`),
    which this seat read from the brief and did not open. **verified**,
    https://lkml.iu.edu/hypermail/linux/kernel/1708.1/03059.html

### Two readers of one command line, by two rules: has it been done, and what did it cost

19. **Python's standard library: three readers, two rules on exactly this
    question.** argparse refuses `-o -v`, optparse reads `-v` (item 7). The
    cost is item 11, a regression filed in 2010, closed *wont fix* in 2021
    and *not planned* in 2026, and a deprecation reversed: Storchaka opened
    *Getopt and optparse vs argparse* on 2024-10-29 (*"Usually, if option `-f`
    has a required parameter, `-f -b` means option `-f` with argument `-b`"*),
    and PR 126227 (Coghlan, merged 2024-12-23) removed the getopt and optparse
    deprecation notices and added *Choosing an argument parsing library*,
    which now **states the difference and its reason**: optparse where *"the
    application requires additional control over the handling of options
    which accept parameter values that may start with `-` (such as delegated
    options to be passed to invoked subprocesses)"*. The 2026 closure cites
    that documentation. **verified**,
    https://discuss.python.org/t/getopt-and-optparse-vs-argparse/69618.md ,
    https://github.com/python/cpython/pull/126227 ,
    https://docs.python.org/3/library/optparse.html ,
    https://github.com/python/cpython/issues/53580 ;
    **unverified**: that the 3.13 backport (GH-128191) merged.
20. **Go's toolchain: two readers, one rule.** `cmd/go/internal/cmdflag`
    reimplements flag reading for the `go` command, *"This function is
    loosely derived from (*flag.FlagSet).parseOne"*, and keeps its rule
    (`value, args = args[0], args[1:]`). The precedent for route (f)'s first
    half done by sharing a rule rather than a function; `.claude/rules/rebel.md`
    forbids `compiler/` a copy of a Rebel function, and on my reading not a
    shared rule. **verified**,
    https://go.dev/src/cmd/go/internal/cmdflag/flag.go
21. **Rust's toolchain: two readers, two rules.** rustc reads through getopts
    (item 8, (c)); cargo through clap 4.6 (item 9, the guard by default).
    **verified** for the mechanisms; **unverified** whether cargo's own value
    options set `allow_hyphen_values`, and **not found**: any record of what
    the difference cost (not searched beyond one query, below).

## argument

Of eleven readers, six take the next word whatever it opens with, (c), and a
forgotten value then swallows the next flag: Red Hat closed that NOTABUG in
2001. Three, argparse, clap and Swift's ArgumentParser, keep Heroes' guard by
default; clap and argparse take `--name=value` as the way out. The one that
reads by the table, argparse, saw bpo-9334 filed in 2010 and closed in 2026 by
pointing at `=`. Swift's aside, whose `=` reading is unverified, I found no
reader with a guard and no escape, which is `heroes` today. So (a) with the
guard is clap's shipped default. Two rules in one project have precedent;
Python closed its defect by citing the difference it had written down.

## condition

What would change this reading:

- a guard-keeping reader whose `=` escape was **withdrawn**, or produced a
  recurring class of defects (argparse's *"`--foo=--`"* comment is the one
  hint found; if a source showed it general, (a)'s value rule needs more than
  "everything after the first `=`");
- a record that (c) **without** a guard ran at scale with no
  flag-swallowed-as-value defects reported (would weaken the guard's case;
  item 3 points the other way);
- a package index Heroes reads holding a git tag whose name opens with `-`
  (would make `--tag=-x` a real need rather than a reachable corner, item 17);
- a tool using `--` both as `run`'s pass-through and as end-of-options on its
  other commands without a reported defect (would make (b) cheap for
  question 4; git's item 13 is the counter-precedent);
- for question 3: a reader in the guard family that reads `-o=x` as `=x` (I
  found getopt's `=x` only in the (c) family; clap and argparse read `x`).

**Conditions on the adoption**, each with its precedent:

1. **The guard on the two-word form stays** (items 9-11; item 3 is what it
   refuses). Not route (c) for `heroes`.
2. **`=` on the long spellings; the value is everything after the first `=`,
   whatever it opens with**, `-`, `--` and a further `=` included (clap's
   `--foo==value` reads `=value`); the sitting's cases should include
   `--only=--` because argparse's edge was exactly there. The empty value is
   refused as `-o ""` is (defect 349): a deliberate departure, since clap's
   `issue_1105_empty_value_long_equals` accepts `--option=` as `""`; record it.
3. **`-o=x` and `-ox` stay refused, as unknown words** (route (h) refused):
   the precedents give `-o=x` two meanings, getopt's `=x` (POSIX text, item 2)
   and clap's, argparse's and Rebel's `x`, so either reading surprises one
   family, and a strict refusal surprises neither. If `-o` and `-C` take only
   a path and a folder (the stop file's reading; not run here), `./-x`
   (item 15) reaches every such value, and the refusal may name it.
4. **No route (e)**: argparse's negative-number rule is (e)'s documented
   shape, and its defect record the longest-lived found (item 11).
5. **Route (f)'s second half: write the difference with Rebel's `flags`
   down**, in `.claude/rules/cli-surface.md` and in `flags.hero`'s header,
   with a reason. Python's docs supply one (delegated options passed to
   subprocesses, item 19); the Heroes reason for the guard is the thesis, a
   forgotten value refused. Or align `flags` to the guard; either way, not
   silence. And **M-rebel-packages-manager's opening says which reader reads
   `heroes add`'s and `heroes fetch`'s argv**: that page rewrites both verbs
   with Rebel, and if they took Rebel's `flags`, one binary would read
   `add --tag -x` as a value and `build -o -x` as a refusal, Python's three
   readers inside one executable, against cli-surface.md's *one argv table*.
6. **(b) is not this defect's repair**: POSIX makes `--` an operand delimiter
   (item 1) and no reader read here documents `--` supplying the value of a
   flag written before it. If question 4 takes it up, git's
   `--end-of-options` (item 13) is the precedent for a second spelling where
   `--` is taken, and cargo (item 14) for `run`'s meaning; panel 016 already
   listed *"`--` as the end of flags"* among *"Rejections, so relaxable"*
   (`016-command-surface.md:156-157`).
7. **Panel 016 is no ruling on a value's spelling**: its item 1 refused
   `--dump=<stage>` because *"the stage is fully determined by the command
   name"* (lines 58-61) and kept from the ergonomist only *"an error that
   enumerates"* (line 63). The lane's reading holds by lines 50-63 and
   156-157; `docs/panel/` was not grepped from this seat (no shell).

**Recommendation among the routes**: **(a)**, with conditions 1-3; (f)'s
written difference, condition 5; (g) as words the refusal may print for path
and folder flags (`./-x`) and libtest's `--exact` (item 16) as the precedent
if an exact `--only` is ever wanted, not as the repair, since alone it leaves
a dash-distinguished `--only` text unreachable; (d) superseded by (a);
(b) deferred to question 4; (c), (e) and (h) refused.

**Falsifiable prediction** (checkable at **M-package-index**, the chain's row
79): no package of the index `heroes add` reads will carry a git tag whose
name opens with `-`, because `git tag` refuses to create one (item 17); so
`--tag=-x` will have no user, and 2575's real need is `--only` alone.
Falsified by one such tag in the index. A second, checkable at the second
milestone tag after the landing: under (a) with the guard, no defect is filed
in either class the precedents record, a flag read as a value (item 3) or a
dash-led value unreachable (item 11).

## search

Every query run today, standard mode, and every page opened:

- POSIX: fetched § 12 (Guidelines 5, 6, 7, 10, 13, 14; § 12.1 item 2) and
  `getopt()`, both Issue 8 (2024), pubs.opengroup.org.
- GNU: man-pages getopt(3) (twice: forms, then NOTES and version 6.19) and
  getopt_long(3) at man7.org; glibc manual Argument Syntax and Getopt Long
  Options at sourceware.org (gnu.org twice failed: a 30 s timeout and a
  connection reset). Search *"forgot value "-o" option took next flag as
  output filename created file named "--" bug report getopt"*: found Red Hat
  44007 (opened) and the man-page note; **no incident report of a file
  created under a flag's name was found**, which rests on that one query.
- Go: pkg.go.dev/flag, go.dev/src/flag/flag.go (`parseOne`),
  go.dev/src/cmd/go/internal/cmdflag/flag.go. Search *"golang/go issue flag
  package "-flag -x" next argument starting with dash consumed as value"*:
  found issues 15352 and 53691 (not opened) and no issue on this question.
- Rust: docs.rs clap 4.6.10 `Arg` (allow_hyphen_values, allow_negative_numbers,
  require_equals), clap 4.5.53 `_concepts.rs`, clap master `parser.rs` and
  `tests/builder/opts.rs`; getopts master `lib.rs`; rustc_driver_impl
  `lib.rs` (nightly docs); cargo master `Cargo.toml`; cargo-run and libtest
  docs. Searches: *"clap "--opt=-value" hyphen value equals sign accepted
  without allow_hyphen_values"*, *"clap-rs issue value starting with hyphen
  "--arg=-" works equals syntax workaround allow_hyphen_values"* (neither
  answered; the source did), *"clap error "tip: to pass" "as a value, use"
  hyphen"* (**not confirmed**: whether clap's error suggests a spelling is
  unverified and not used), *"rustc_session config getopts crate ..."*. Not
  searched: a record of rustc/cargo disagreement costing anyone.
- Python: docs.python.org argparse (3.15.2), optparse, the migration howto;
  CPython main `argparse.py` (two reads); github.com/python/cpython issue
  53580 (two reads) and PR 126227; discuss.python.org thread 69618. Searches:
  *"argparse "regression from optparse" options taking arguments beginning
  with dash issue 9334"*, *"Python 3.13 what's new optparse "no longer"
  deprecated ..."*, *"cpython gh-126180 optparse getopt soft deprecation
  reverted"*.
- Swift: swift-argument-parser main `Option.swift` and
  `DeclaringArguments.md`.
- Nim: nim-lang.org parseopt and nimc.
- Zig: ziglang.org documentation (master; the first 100,000 characters
  read, no `zig run` usage there), mankier zig(1) 0.16.0; searches *""zig
  run" usage "[-- [args]]" ..."* and *"zig build-exe help
  "-femit-bin[=path]" ..."*: secondary sources only, so Zig is cited for
  nothing.
- git: git-scm.com gitcli; master `parse-options.c`, `refs.c`,
  `builtin/tag.c`; kernel.org RelNotes 2.24.0; LKML announcements of
  2.24.0 and of 2.14.1 (CVE-2017-1000117). Searches *"git 2.24 release notes
  "--end-of-options" ..."*, *"CVE-2017-1000117 ..."*, *"git refs.c
  check_tag_ref "name[0] == '-'" ..."*; the 2011 origin of the tag check
  stays unverified (github.molgen.mpg.de 404, lore.kernel.org 403).
- coreutils: search *"GNU rm --help "To remove a file whose name starts with
  a" ..."*, then the Debian 8.32 page opened.
- Languages of the ancestry not swept, because none has a command-line
  reader this question touches that I could name: Wirth's Pascal-P4, Oberon,
  Cyclone, Hylo, Erlang, K/APL, Idris, cfront. A sentence about them would
  rest on this list, not on a search.
- In the repository: the files named at the top; no `grep` of `docs/panel/`
  or the issues was possible from this seat, so *no sitting rules a value's
  spelling* rests on panel 016's text and the lane's stop file, not on a
  sweep.
