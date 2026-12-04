# Panel 266, historian (advisory, no veto)

Written as it went, 2026-12-03 from about 21:15, stopped by the usage limit,
resumed 2026-12-04 after 00:11. Every precedent carries the URL it was read
from and is marked `verified` (the page was read in this sitting and says what
the line says) or `unverified`. Panel 260's own file was not opened by this
seat (no directory listing in this seat's tools); what is said of it is the
shared brief's summary, `266-briefs/00-shared.md` lines 50-64.

## The shape being asked about

A component that probes for a system header and, where it finds one, checks
itself against it, so a header that is present and disagrees breaks the build
of programs that never use that component (`00-shared.md` lines 21-31).

## verdict

**approve (advisory), with conditions**, for **(e)'s first half as the repair of
the member, plus (b) with the refused member's words told at the failing link,
plus a strict form of the build in the project's own CI**. **object (advisory)**
to (h) as the only classifier of cause, for the reason given in P10.

## precedents

### P1. Autoconf: "present" and "usable" are two questions, and only the compiler's answer counts (verified)

- GNU Autoconf manual 2.72, § 20.7 *Header Present But Cannot Be Compiled*,
  https://gnu.org/software/autoconf/manual/autoconf-2.72/html_node/Present-But-Cannot-Be-Compiled.html
  (read 2026-12-03): "The transition began with Autoconf 2.56"; "As of
  Autoconf 2.64 both checks are performed", `configure` "complains loudly if
  the compiler and the preprocessor do not agree. However, only the compiler
  result is considered"; "As of Autoconf 2.70, only the compiler check is
  performed." The guideline: "mimic as much as possible the intended use."
- Autoconf manual 2.69, *External Software*,
  https://www.gnu.org/software/autoconf/manual/autoconf-2.69/html_node/External-Software.html
  (read 2026-12-04): with `[with_readline=check]` as the default, a failed
  `AC_CHECK_LIB` leaves `LIBREADLINE` empty and configure goes on; only where
  the user asked (`with_readline` not `check`) does it stop with
  `AC_MSG_FAILURE([--with-readline was given, but test for readline failed])`.
  The page: "enable support for readline only if the library is available on
  the system."
- When it is told, and to whom: at configure time, to whoever builds, once per
  machine. What went wrong: an existence probe (the preprocessor's) said yes
  where the header could not be used, and autoconf took the releases from 2.56
  to 2.70 to stop asking "is it there" and ask only "does it compile".
- Routes: **(e)'s second half** (the usability check picks the arm and does
  not stop the build) and **(g)** (the machine is asked ahead). The `check`
  idiom is the author's principle of 2026-11-25 in autoconf's words: what was
  asked for fails loudly, and what was not asked for may be absent.
  `__has_include(<cups/cups.h>)` is the existence question. The seven
  `_Static_assert`s ask the usability question, but as a hard error rather
  than as a probe whose "no" picks an arm.

### P2. Gentoo: "automagic dependencies" is the class's name (verified, from the testing wiki's copy)

- *Project:Quality Assurance/Automagic dependencies*,
  https://wikitest.gentoo.org/wiki/Project:Quality_Assurance/Automagic_dependencies
  (read 2026-12-04; the page carries the banner "This is Gentoo's testing
  wiki. It is a non-operational environment and its textual content is
  outdated"; the production page, wiki.gentoo.org, answered 502 or timed out
  three times): automagic dependencies are "shallow dependencies of a software
  recognized at build or runtime and changes the way the software works"; the
  build system "might find more stuff than the user required"; this "is the
  major cause of binary linking breaking after a depclean"; the fix is to "fix
  the build system to be able to disable at build time the dependency", for
  Autotools "just matter of adding a AC_ARG_WITH (or AC_ARG_ENABLE) call".
- Routes: it names defect 2865's shape. A header found on the machine changes
  the outcome for a program that did not ask for it. Gentoo's cure is the
  explicit switch, which is the declaration side the author's principle
  already holds (`layer` on a group). It does not by itself pick among
  (a)-(h).

### P3. CPython's optional extension modules: left out, told at the build's end, the import failing later (verified)

- `setup.py` at the `3.1` tag,
  https://chromium.googlesource.com/external/github.com/python/cpython/+/3.1/setup.py
  (read 2026-12-03): `build_extension` catches `(CCompilerError,
  DistutilsError)`, announces `WARNING: building of extension "%s" failed`,
  appends to `self.failed` and returns. At the end it prints `Failed to build
  these modules:` and `Python build finished, but the necessary bits to build
  these modules were not found:`. A module built but failing to import is
  renamed `<name>_failed<suffix>`.
- Today's form, `Tools/build/check_extension_modules.py` (gh-93939, 2022),
  https://chromium.googlesource.com/external/github.com/python/cpython/+/09ce59249960a2c382acaafc3d36128db6789fc7/Tools/build/check_extension_modules.py
  (read 2026-12-03): states `builtin`, `shared`, `disabled`, `missing`, `n/a`,
  `disabled_setup`. It prints `The necessary bits to build these optional
  modules were not found:` and `To find the necessary bits, look in
  configure.ac and config.log.`. `--strict`, "fail when a module is missing or
  fails to import", is off "unless env var PYTHONSTRICTEXTENSIONBUILD is set",
  and raises `RuntimeError("Failed to build some stdlib modules")`. Whether a
  module that fails to COMPILE under the post-setup.py Makefile build stops
  `make` is **unverified**; the script read has no state for it.
- What went wrong: the cause was told once, in a build log, and the program
  that needed the module was told only `ModuleNotFoundError: No module named
  '_sqlite3'`. PEP 534 (Orsava, Viktorin, Coghlan; created 2016-09-05; status
  Withdrawn), https://peps.python.org/pep-0534/ (read 2026-12-03): "This can
  confuse users who may not understand why a cleanly built Python is missing
  standard library modules." The repair landed nine years after the PEP, in
  3.15: Ulbrych and Viktorin, *Improved Errors for Missing Standard Library
  Modules*,
  https://discuss.python.org/t/improved-errors-for-missing-standard-library-modules/104540
  (opened 2025-10-24; a post of 2025-12-02 says it "has now landed in Python
  3.15"). The build records why a module is missing in `_stdlib_module_info`,
  which `traceback` reads at the failing import.
- Routes: **(b)**, as CPython ran it from at least 3.1. Its known defect is
  exactly what (b)'s "the refused members' words kept beside it, told at a
  link that needs one" closes, and CPython took until 3.15 to carry the
  build's reason to the point of use. The opt-in strict mode answers
  **question 4**: the same build is lenient for users and strict where the
  project asks. `layer.hero:534` can stay as the strict form, run by the
  project's CI, rather than as every user's build.

### P4. Erlang/OTP: applications left out at configure, told in a block at its end (verified)

- erlang-questions, 2019-05-27, OTP 19.3,
  https://erlang.org/pipermail/erlang-questions/2019-May/097985.html (read
  2026-12-03): configure prints `APPLICATIONS DISABLED` with `crypto : No
  usable OpenSSL found`, `ssh : No usable OpenSSL found`, `ssl : No usable
  OpenSSL found`, `jinterface : No Java compiler found`, and `APPLICATIONS
  INFORMATION` with `wx : wxWidgets not found, wx will NOT be usable`.
- What happened: the thread is a user asking why. The fix its replies offered
  (`--with-ssl=<path>` at a version 19.3 accepts) is **unverified**; it comes
  from a search summary and the reply was not opened. Rickard Green, quoted on
  erlang-questions on 2021-05-12,
  https://erlang.org/pipermail/erlang-questions/2021-May/101045.html (read
  2026-12-03): "As of OTP 24.0 configure will fail if you request sctp
  support, by passing --enable-sctp". Whether OTP keeps a per-application
  `SKIP` file holding the reason is **unverified**: searched, not found.
- Routes: **(b)** at the grain of an application, the reason told at the
  build's end. OTP 24's turn is P1's lesson again: what was asked for fails
  loudly.

### P5. Rust's `libc` and `ctest`: layouts held to system headers in a separate test crate, never in the user's build (verified)

- libc's `build.rs`, https://docs.rs/crate/libc/latest/source/build.rs (read
  2026-12-04): it runs `rustc --version` (and `freebsd-version` or `emcc
  -dumpversion` on two targets) and emits `cargo:rustc-cfg` flags. It compiles
  no C and reads no header.
- `libc-test`'s `build.rs`, version 0.2.134,
  https://docs.rs/crate/libc-test/0.2.134/source/build.rs (read 2026-12-04):
  `extern crate ctest2 as ctest;`, `ctest::TestGenerator::new()`, headers
  registered through `headers!`. Its skips carry the header drift in comments,
  for example `// FIXME: the array size has been changed since macOS 10.15
  ([8] -> [7]).` over `("statfs", "f_reserved") => true,`.
- ctest README, https://docs.rs/crate/ctest/0.2.16/source/README.md (read
  2026-12-04): it checks that "function signatures, constant values, struct
  layout/alignment" and "type size/alignment" match C, and lists libc under
  projects using it.
- Routes: **(e)'s first half**, word for word: `hero_printing.c`'s copies of
  CUPS's records held to `cups.h` only in the project's CI. The drift is found
  by the project, on the machines it chooses, and a user whose header moved
  is never stopped by the check.

### P6. Go's `golang.org/x/sys/unix`: layouts generated from fixed sources, so the user's headers never matter (verified)

- README, https://go.googlesource.com/sys/+show/master/unix/README.md (read
  2026-12-03): "New Build System (currently for `GOOS == "linux"`)"; it "uses
  a Docker container to generate the go files directly from source checkouts
  of the kernel and various system libraries", and "generated files will not
  change based on what the person running the scripts has installed on their
  computer".
- Commit ea9bcade75, "unix: generate all Linux go files from source", Joe
  Richey, 2017-03-08,
  https://go.googlesource.com/sys/+/ea9bcade75cb975a0b9738936568ab388b845617
  (read 2026-12-04): the old scripts "use the header files installed on the
  user's system", which made it "hard to generate files for all the
  architectures or to have consistency between users". The new system builds
  the files "for the 11 supported architectures directly from source checkouts
  of Linux, glibc, and bluez".
- Routes: **(e)'s first half** and panel 260's **(P1)**: the layouts are
  fixed by the project from known headers, and no user's build reads a header
  to check them.

### P7. `openssl-sys`: a header present at a version the crate does not know aborts the build (verified)

- `build/main.rs` of openssl-sys 0.9.80,
  https://docs.rs/crate/openssl-sys/0.9.80/source/build/main.rs (read
  2026-12-03): `validate_headers` preprocesses `build/expando.c` against the
  found include directories (`try_expand()`) and reads marker lines, and
  `version_error()` panics: "This crate is only compatible with OpenSSL
  (version 1.0.1 through 1.1.1, or 3.0.0), or LibreSSL 2.5 through 3.7.0, but
  a different version of OpenSSL was found. The build is now aborting due to
  this version mismatch."
- What happened: FreeBSD bug 261452, *security/vaultwarden: build failure with
  libressl as default SSL*, 2022-01-25,
  https://lists.freebsd.org/archives/freebsd-ports-bugs/2022-January/013255.html
  (read 2026-12-03): the port failed in `openssl-sys-0.9.71` against the
  system's LibreSSL, and the report says it "was fixed in `openssl-sys` crate
  v0.9.72". Every new upstream version is a build failure until the crate
  learns it. The crate's `vendored` feature as the way out is **unverified**
  (search summary of rust-openssl issue 1645, not opened).
- Routes: the same shape as `hero_printing.c`, told well, which is **(c)**:
  the cause is named at build time. It is scoped by Cargo's DECLARED graph, so
  only crates that depend on `openssl-sys` stop. That is what route (a) lacks:
  its closure is read from text, and panel 260 measured it short.

### P8. Cargo's optional dependencies, and Go's import closure: a component is compiled only where it is declared (verified)

- The Cargo Book, *Features*,
  https://doc.rust-lang.org/cargo/reference/features.html (read 2026-12-03):
  "Dependencies can be marked "optional", which means they will not be
  compiled by default"; "this dependency will only be included if the `gif`
  feature is enabled"; and features "should be _additive_". The page says
  nothing of a feature that fails on a platform.
- `cmd/go`, https://pkg.go.dev/cmd/go (read 2026-12-04): "Build compiles the
  packages named by the import paths, along with their dependencies"; `"cgo"`
  is a build tag "if the cgo command is supported".
- Routes: **a route nobody listed, (i)**. Make the members' dependencies on
  one another declared and checked, as Go's imports and Cargo's manifests are.
  The closure is then exact by construction rather than inferred from the
  runtime's text, the gap panel 260 measured as 9 calls on macOS and 107 on
  Linux. Whether panel 260's (P1)/(P2) or its route (a) already weighed a
  declared member graph is **a question**; this seat did not open panel 260's
  file.

### P9. Static archives: the linker, not the compiler, chooses the members (verified)

- GNU ld manual, *Options*, https://sourceware.org/binutils/docs/ld/Options.html
  (read 2026-12-04): "The linker will search an archive only once, at the
  location where it is specified on the command line"; "If the archive
  defines a symbol which was undefined in some object which appeared before
  the archive, the linker will include the appropriate file(s) from the
  archive". `--whole-archive`: "include every object file in the archive in
  the link, rather than searching the archive for the required object files."
- Link-time telling of the missing provider: the GTK list, 2015-03-27,
  https://lists.gnome.org/archives/gtk-app-devel-list/2015-March/msg00064.html
  (read 2026-12-04), shows ld naming the library that holds a symbol absent
  from the link: `/usr/lib/libgobject-2.0.so.0: error adding symbols: DSO
  missing from command line`. The companion note `... is defined in DSO ... so
  try adding it to the linker command line` is **unverified**; its primary
  page (lists.fedoraproject.org) sat behind a bot check.
- Routes: **(b)** keeps panel 234's R6 contract (the linker chooses) and
  changes only which members stand in the archive. The precedent for telling
  "what would have defined this" at the link is ld's own.

### P10. Compilers do tell a system header's text from the program's (verified), and that is why (h) misreads this defect

- GCC, *System Headers*,
  https://gcc.gnu.org/onlinedocs/cpp/System-Headers.html (read 2026-12-04):
  system headers "often cannot be written in strictly conforming C.
  Therefore, GCC gives code found in system headers special treatment. All
  warnings, other than those generated by '#warning', are suppressed while
  GCC is processing a system header."
- Routes: **(h)** is feasible, since a compiler's own notion of a system
  header exists. But in this defect the failing `_Static_assert`s stand in
  `hero_printing.c`'s OWN text (lines 1869-1875, per `00-shared.md`), and the
  disagreement is with the header. A classifier by where clang stopped would
  call this failure the runtime's own, an internal error, when the cause is
  the machine. That is an **inference** from the brief's line numbers; the
  diagnostic was not run here.

## argument

Every precedent that survived separates the project's check from the user's
build. Rust's `libc` and Go's `x/sys` hold layouts to headers in their own CI
or containers, and no user's build reads a header to check one (P5, P6).
Autoconf and OTP 24 fail loudly only on what was asked for (P1, P4). Gentoo
names the rest a defect (P2). CPython ran (b) for at least fifteen years, and
its lasting cost was the cause told in a build log instead of at the failing
use. PEP 534 opened that in 2016 and Python 3.15 closed it (P3). So (e)
removes this member's class. (b), with the member's words at the link and a
strict CI form, removes the layer's class without repeating CPython's
error. (h) alone would misclassify this very failure (P10).

## condition

What would change this reading:

- A precedent where an archive of what compiles let a link succeed against a
  DIFFERENT definition of an omitted member's symbol, a silent substitution
  (another library, a weak symbol), rather than fail. That would make (b)
  unsound, and I did not search for one.
- Evidence that CPython's Makefile-era build turned a module's compile failure
  back into a hard stop BECAUSE leaving it out had harmed users (unverified
  either way, P3).
- Panel 260's file showing that a declared member graph, (i), was already
  weighed and measured unworkable.

Prediction (falsifiable): if (b) lands without the refused member's clang
words at the failing link, the first defect filed against it will report a
link failure naming an undefined layer symbol with no cause, PEP 534's shape.
Checkable at the first milestone tag after the resolution lands: search the
defects filed since for a link failure on a layer name whose body says the
cause was not told.

## search

Done 2026-12-03 about 21:15-21:25 and 2026-12-04 from 00:11, by WebSearch
(standard) and WebFetch only. No local build was run and no container was
used; this seat ran nothing in the tree.

- **Queries**:
  - Gentoo automagic dependencies wiki
  - CPython setup.py "Failed to build these modules" "necessary bits..."
  - Python 3.12 What's New setup.py removed ... check_extension_modules
  - check_extension_modules.py ... Modules/Setup.stdlib
  - autoconf "present but cannot be compiled" ...
  - rust-lang libc crate ctest libc-test ...
  - golang.org/x/sys unix README mkall.sh Docker ...
  - openssl-sys "but a different version of OpenSSL was found" ...
  - Erlang OTP configure "APPLICATIONS DISABLED" SKIP ...
  - rust-lang/libc libc-test build.rs ctest ...
  - Zig ships libc headers ...
  - ld "is defined in DSO" ...
  - One mistaken query, "heroes panel 260 layer", returned nothing relevant
    and was replaced by reading the brief.
- **Pages read**: every URL cited above. Also read and not cited: the 3.12
  What's New (truncated before *Build Changes*, so not used), the Gentoo
  policy guide and devmanual (neither holds the term "automagic"), and the
  rust-lang/libc README (names CI, not ctest).
- **Unreachable**: wiki.gentoo.org (502 and timeouts), web.archive.org (this
  tool cannot fetch it), raw.githubusercontent.com libc-test path (404),
  sources.debian.org python3.14 path (404), lists.fedoraproject.org (bot
  check), the autoconf 2.72 *External Software* page (429, then a timeout;
  read at 2.69).
- **Looked for and not found**: an OTP per-application `SKIP` file (OTP
  sources, mailing lists); Zig's own documentation of shipped libc headers
  (only secondary pages: cargo-zigbuild's README and blogs, so Zig is
  `unverified` and not a precedent here).
- **Not searched**:
  - a precedent for (d)'s "closure first, link as judge" or for a link retried
    with more members;
  - a silent substitution after an omitted archive member (the condition
    above);
  - Nix's sandbox, Swift, Nim, Hylo and Cyclone on this question.
- **The book**: *Heroes of code* was not used as a route for this sitting;
  none of its rooms covers build-system dependency detection, so nothing here
  rests on it.

## Verdict for the sitting (the shared brief's form)

**Adopt with conditions** (advisory): (e)'s first half for `hero_printing.c`,
with its record layouts held to `cups.h` in the project's CI and never in a
user's build; and (b) for the layer's class, under three conditions:

1. the refused member's clang words are told at any link that fails on a name
   it defines;
2. a strict form of the layer's build (every member must compile) runs in the
   project's CI, keeping `layer.hero:534`'s guard there;
3. (h) is not the only classifier of cause.

Question 3, whether (b) is the fallback refused on 2026-11-25, is the
author's. In precedent terms, CPython's and OTP's omission compiles LESS,
which is not the shape "a fallback that compiles everything" names, but only
the author's words can settle it.
