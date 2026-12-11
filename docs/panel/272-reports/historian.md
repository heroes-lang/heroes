# Panel 272, historian (advisory, no veto)

Written as it went, 2026-12-11 (the day the session's environment gives). **No hour is written in
this report**: this seat has no shell (its tools are Read, Write, WebSearch and WebFetch), so it
cannot run `date` and CLAUDE.md § RUN IT forbids a time not read from the clock. For the same reason
it ran no command in the tree, built nothing and made no worktree (its brief says it need not); every
count below is a page's, never a measurement of this repository's. Every precedent carries the URL it
was read from and is marked `verified` (the page was read in this sitting, 2026-12-11, and says what
the line says) or `unverified`. Pages were read through WebFetch, which returns a model's extraction
of the page with the quotations it was asked for; a quotation below is that extraction's, and where
the extraction said the page was silent the line says so.

Panel 266's historian report was re-read whole in this sitting
(`docs/panel/266-reports/historian.md`). Its P1 to P10 are **carried, not verified**, except P9's GNU
ld page, read again today (H23).

## verdict

**approve (advisory), with conditions**, for (b′) with (g): a member that does not compile here left
out of the build, told at a link that needs it, each member compiled and keyed alone.

**object (advisory)** to one part of it: **a refusal served from a cache across builds**, the
"refusal kept beside the member's key" of 00-shared.md § The routes, read as a negative cache. ccache
and sccache store no failed compile, and Bazel stopped uploading a failed action's outputs in 2019
and stopped accepting a cached non-zero result for remote repository rules in 2020 (H2, H3, H4); Nix,
which kept failures, removed that in 2.0, its author saying transient and permanent failures are hard
to tell apart (H1). And **object (advisory)** to the stub of question 12 as the default (H19 to H22).

In the shared brief's form: **adopt with conditions** (below, § condition).

## precedents

### Lead 1. Caching a failure

#### H1. Nix: failure caching existed, opt-in, never for a fetch, and was removed (verified)

- Nix 1.11's `nix.conf` manual, `doc/manual/command-ref/conf-file.xml` on the `1.11-maintenance`
  branch, https://raw.githubusercontent.com/NixOS/nix/1.11-maintenance/doc/manual/command-ref/conf-file.xml
  (read 2026-12-11), entry `build-cache-failure`: "If set to true, Nix will "cache" build failures,
  meaning that it will remember (in its database) that a derivation previously failed. If you then
  try to build the derivation again, Nix will immediately fail rather than perform the build again.
  Failures in fixed-output derivations (such as fetchurl calls) are never cached. The "failed"
  status of a derivation can be cleared using nix-store --clear-failed-paths. By default, failure
  caching is disabled." The page says nothing of a full disk or of transient failures (a search
  summary's "useful if the failure was actually transient (e.g. because the disk was full)" was NOT
  found on this page, so it is `unverified` and not used).
- What went wrong in practice: nix-dev, Bjørn Forsman, 2014-04-23,
  https://releases.nixos.org/nix-dev/2014-April/013117.html (read 2026-12-11): a rebuild of a package
  that had failed earlier answered "failed previously (cached)", though he had not changed his
  configuration, and `nix-store --clear-failed-paths` did not help. His follow-up, 2014-04-26,
  https://releases.nixos.org/nix-dev/2014-April/013143.html (read 2026-12-11): with
  `nix-store --clear-failed-paths '*'` and the option set off he asked "Why didn't nix honor my
  request to *not* do negative caching?" (the option's spelling differed between the man page,
  `build-cache-failures`, and Peter Simons's suggestion, `build-cache-failure`). Why it was on is on
  neither page; a search summary's "a Hydra install that had added build-cache-failure = true" is
  `unverified` (that message was not opened).
- Removed in Nix 2.0: *Release 2.0 (2018-02-22)*,
  https://nix.dev/manual/nix/2.18/release-notes/rl-2.0 (read 2026-12-11): "Failed build caching has
  been removed. This feature was introduced to support the Hydra continuous build system, but Hydra
  no longer uses it."
- Why, in its author's words: NixOS Discourse, *Nix caches successful builds. Why doesn't it cache
  unsuccessful builds?*,
  https://discourse.nixos.org/t/nix-caches-successful-builds-why-doesnt-it-cache-unsuccessful-builds/18696
  (read 2026-12-11): Eelco Dolstra, 2022-04-19, that Nix once supported it and dropped it, that it was
  mainly used by Hydra, "which now has its own negative caching", and that "it's hard to distinguish
  between transient and permanent failures"; sternenseemann the same day: "This would presume that the
  build failure was reproducible which it doesn't have to be", citing out-of-memory under limited
  resources. How Hydra's own negative cache tells the two apart was not read (§ search).
- Routes: the closest precedent to **(b′)'s kept refusal**, and its lesson is panel 266's
  compiler-engineer veto (a transient failure cached as an omission) in another system's words. Nix
  named one class of cause as the environment's (a fixed-output derivation is a fetch, so the
  network), never cached it, cached the rest as the derivation's, and its author later said the rest
  could not be reliably told apart; it ended the cache rather than refine the classifier. It bears on
  question 3's *a cause outside the key that lasts across both runs* and on question 18: a kept
  refusal is as sound as the list of causes it excludes.

#### H2. Bazel and the Remote Execution API: a failed action is not cached by Bazel, and a run that did not finish is told apart from one that failed (verified)

- Bazel commit bac30fed28ddc380b181fa9c9b90d3742fb07627, *remote: don't upload failed action
  outputs. Fixes #7232*, Jakob Buchgraber, 2019-01-28, read at
  https://bazel.googlesource.com/bazel/+/cb59bd26dd5886b9c05aca7edb7d6431a63ac48b%5E (the parent of
  `cb59bd26`, which is this commit; read 2026-12-11): "For historical reasons we are currently
  uploading the outputs of failed actions (exit code != 0). This was mostly so that test.log and
  test.xml of failed tests would be uploaded when BES was enabled."; the change stops it.
- Bazel commit *remote/repo: don't accept non-zero action result*, Closes #10916, Jakob Buchgraber,
  2020-03-13, https://bazel.googlesource.com/bazel/+/bdd2c7976cb08d1d8dee263b3e7cb6e9bf51a45c%5E%21/
  (read 2026-12-11): in `RemoteRepositoryRemoteExecutor`, a cached `ActionResult` with a non-zero exit
  code is no longer served; the action runs again (the commit's test checks both cases).
- BuildGrid issue 151, *Should failed actions be cached?*,
  https://gitlab.com/BuildGrid/buildgrid/-/issues/151 (read 2026-12-11; the page shows no date or
  author): BuildGrid "stores failed actions (exit code not equal 0) in the action cache", and "We had
  this discussion in Bazel a while ago and decided to not allow failed actions to be cached"; no
  decision is recorded on the page.
- The Remote Execution API, `build/bazel/remote/execution/v2/remote_execution.proto` on `main`,
  https://raw.githubusercontent.com/bazelbuild/remote-apis/main/build/bazel/remote/execution/v2/remote_execution.proto
  (read 2026-12-11, both parts): on `ExecuteResponse.status`, "If the status code is other than
  `OK`, then the result MUST NOT be cached" and "If the status has a code other than `OK`, it
  indicates that the action did not finish execution"; on an `Action`, the server "MAY choose to
  cache the result in the ActionCache unless `do_not_cache` is `true`". **No sentence of the file
  was found forbidding the caching of an `ActionResult` whose `exit_code` is non-zero** (both parts
  asked); the refusal is Bazel's, a client's, by the two commits above.
- Routes: the API keeps **two channels** for what this sitting calls the code's error and the
  environment's: an action that ran and exited non-zero (`exit_code`, cacheable by the protocol's
  letter) and an execution that did not finish (`status`, never cached). That is the line between a
  refusal kept with the key and today's `crashed` clang (`clang_asked.hero:149-162`, per 00-shared.md),
  and Bazel, by the two commits, keeps neither in the remote cache. Bazel's local action cache was not
  read on this point (§ search).

#### H3. ccache: a failed compile is not stored, and a header newer than the call disables caching (verified)

- ccache manual 4.14.4, https://ccache.dev/manual/latest.html (read 2026-12-11): the statistic
  "Compilation failed": "The compilation failed. No result stored in the cache." Direct mode is
  disabled where "a modification time of one of the include files is too new (needed to avoid a race
  condition)", and "If modification time (mtime) or status change time (ctime) of the source file or
  one of the include files is equal to (or newer than) the time that ccache was invoked, ccache
  disables caching completely"; "You can set sloppiness to include_file_ctime,include_file_mtime to
  opt out of the safety measure." `compiler_check`: `mtime` (default, "Hash the compiler's mtime and
  size, which is fast"), `content`, `none`, `string:value`, or a command whose stdout and stderr are
  hashed. The key holds, in direct mode, "the input source file" and "the compiler options" beside
  the common part (the compiler's identity by `compiler_check`, its name); in preprocessor mode, "the
  preprocessor output from running the compiler with `-E`". "Ccache only supports compilation of a
  single file".
- Routes: **lead 5's cached unit** (one compile, keyed on its own source, the headers it reached and
  the compiler's identity) and **hole 1** (questions 2 and 19). ccache refuses to cache when any file
  it read is not older than the moment ccache was invoked, so its window opens **before** anything is
  read. Today's `stood.held` reads its `since` at `layer.hero:140`, after the `-M` at :92 (00-shared.md
  § What the tree holds); ccache's shape would read it before the `-M`. That is an inference from the
  page and the brief's line numbers, unrun.

#### H4. sccache: a failed compile is not stored, and a distributed failure falls back only when the distribution itself failed (verified)

- `src/compiler/compiler.rs` on `main`,
  https://raw.githubusercontent.com/mozilla/sccache/main/src/compiler/compiler.rs (read 2026-12-11,
  the first 100,000 of 155,029 characters): `if !compiler_result.status.success()` logs "Compiled in
  {}, but failed, not storing in cache" and returns `CompileResult::CompileFailed` ("Not in cache, but
  compilation failed."), before the `storage.put`; a comment, "Failed builds are not cached so this
  tampering should not cause too much trouble."; a local compile after a distributed one only where
  the distributed attempt itself errored, "Could not perform distributed compile, falling back to
  local".
- Routes: lead 1's consensus. Of the compile caches read today, **none keeps a failed compile**
  (ccache, sccache, Bazel's remote cache); Nix kept failures, opt-in, and removed that. Gradle's
  build-cache page, https://docs.gradle.org/current/userguide/build_cache.html (Gradle 9.9.4, read
  2026-12-11), has no sentence about a failed task, so Gradle is counted neither way. Buck2: no page
  about a failed action's caching was found (§ search), a question rather than a finding.

### Lead 2. Re-asking a failure under other conditions

#### H5. distcc: retry locally, and the second answer classifies the first (verified)

- distcc's man page, `man/distcc.1` on `master`,
  https://raw.githubusercontent.com/distcc/distcc/master/man/distcc.1 (read 2026-12-11): "distcc
  distinguishes between "genuine" errors such as a syntax error in the source, and "accidental"
  errors such as a networking problem connecting to a volunteer. In the case of accidental errors,
  distcc will retry the compilation locally unless the DISTCC_FALLBACK option has been disabled."
  `DISTCC_SKIP_LOCAL_RETRY`: "If set, when a remote compile fails, distcc will no longer try to
  recompile that file locally." `DISTCC_ENABLE_DISCREPANCY_EMAIL`: "If set, distcc sends an email
  when a compilation failed remotely, but succeeded locally." `DISTCC_BACKOFF_PERIOD`: a server is
  avoided, 60 s by default, "after that server yields a compile failure".
- `src/compile.c` on `master`, https://raw.githubusercontent.com/distcc/distcc/master/src/compile.c
  (read 2026-12-11), in `dcc_build_somewhere`, for a remote compiler status below 128: "Remote compile
  just failed, e.g. with syntax error. It may be that the remote compilation failed because the file
  has an error, or because we did something wrong (e.g. we did not send all the necessary files.)
  Retry locally. If the local compilation also fails, then we know it's the program that has the
  error, and it doesn't really matter that we recompile, because this is rare. If the local
  compilation succeeds, then we know it's our fault, and we should do something about it later.
  (Currently, we send email to an appropriate email address)." Where both fail: "Don't punish that
  server, it's innocent."
- What went wrong in practice: distcc list, Philippe Mathieu, 2015-11-18,
  https://lists.samba.org/archive/distcc/2015q4/004432.html (read 2026-12-11): he expected "the
  compilation not to be retried locally when there is a "genuine" error" and saw "Warning: remote
  compilation of 'path_info.cc' failed, retrying locally"; his follow-up, 2015-11-19,
  https://lists.samba.org/archive/distcc/2015q4/004433.html (read 2026-12-11), settles on
  `DISTCC_SKIP_LOCAL_RETRY`. So the man page names the retry for accidental errors and the code, as
  read, retries a genuine one too.
- Routes: **(b′)'s re-ask**: a failure confirmed by a second run is the program's, one that vanishes
  is the system's, and the disagreement is reported. The method rests on **the second run varying the
  suspected cause**: distcc changes the machine. (b′)'s `-fsyntax-only` re-ask changes the mode on the
  same machine and in the same environment, so it can separate a cause living in code generation or
  the output file (a full disk at `-o`, a backend error) from the front end, and it cannot separate a
  cause both runs share (question 3's fake `clang`, question 18's `SDKROOT`). An inference from the
  two pages and the brief, unrun. distcc's discrepancy report is the precedent for **question 16**: a
  member `-c` refuses and `-fsyntax-only` accepts is, in distcc's words, "our fault", never the
  source's.

#### H6. icecream: a remote failure is redone locally only for causes it names (verified)

- `client/remote.cpp` on `master`,
  https://raw.githubusercontent.com/icecc/icecream/master/client/remote.cpp (read 2026-12-11): a local
  rebuild is forced by a thrown `remote_error` for four named causes: the remote ran out of memory
  ("the server ran out of memory, recompiling locally", 101); output needing a stdout/stderr
  workaround (102); a failed local preprocessing in GCC's `-fdirectives-only` mode (103: "GCC's
  -fdirectives-only has a number of cases that it doesn't handle properly, so if in such mode
  preparing the source fails, try again recompiling locally"); "remote is missing file, recompiling
  locally" (104). For an ordinary non-zero compile the remote's status and output are returned and
  nothing is rebuilt. `client/main.cpp` on `master`,
  https://raw.githubusercontent.com/icecc/icecream/master/client/main.cpp (read 2026-12-11), catches
  `remote_error` and `client_error`, logs "local build forced by remote exception", and builds locally.
- Routes: the brief's lead (icecc "said to compile a failed remote job again locally") holds **only
  for causes icecream has named as the environment's**; any other refusal is the program's at once.
  That is a **route nobody listed** (N2, § argument): classify by **what** failed (out of memory, a
  file missing, an output not writable, a signal), a list the project keeps, rather than by **where**
  clang stopped (panel 266's (h)) or by re-asking everything (distcc). Today's `crashed` code is its
  first entry.

#### H7. Android's Soong over reclient: remote, then local on failure (verified, the definition only)

- `remoteexec/remoteexec.go` on `main`,
  https://android.googlesource.com/platform/build/soong/+/main/remoteexec/remoteexec.go (read
  2026-12-11): "RemoteLocalFallbackExecStrategy is the exec strategy to indicate that the action
  should be run remotely and fallback to local execution if remote fails." What reclient does with
  the two answers was not read on a primary page (§ search).

### Lead 3. A component left out and told at use

#### H8. distutils and setuptools: `optional=True`, a failed compile left out with a warning (verified)

- CPython checkin r70914, tarek.ziade, 2009-04-01, "#5583 Added optional Extensions in Distutils",
  https://mail.python.org/pipermail/python-checkins/2009-April/080755.html (read 2026-12-11):
  `Lib/distutils/command/build_ext.py` gains `except (CCompilerError, DistutilsError) as e:`, `if not
  ext.optional: raise`, `self.warn('building extension "%s" failed: %s' % ...)`.
- setuptools' `Extension` docstring, `setuptools/extension.py` on `main`,
  https://raw.githubusercontent.com/pypa/setuptools/main/setuptools/extension.py (read 2026-12-11):
  `optional` "specifies that a build failure in the extension should not abort the build process,
  but simply not install the failing extension."
- Routes: **(b′) without its re-ask or its key**, the closest in shape: each extension compiled
  alone, its failure caught, left out, a warning at build time. Every `CCompilerError` counts, a
  killed compiler or a full disk among them, by the `except` clause (an inference; no page read today
  says what happens to such a failure). What the user of a left-out extension is told at import is not
  on these pages; panel 266's P3 (carried) has CPython's own optional modules told
  `ModuleNotFoundError` and, from 3.15, the build's reason.

#### H9. Ruby's `ext/extmk.rb`: left out unless asked for, and a member another member needs breaks later (verified)

- `ext/extmk.rb` on `master`, https://raw.githubusercontent.com/ruby/ruby/master/ext/extmk.rb (read
  2026-12-11): failed extensions are listed at the end, "*** Following extensions are not compiled:",
  each "Could not be configured. It will not be installed." or "Skipped because its parent was not
  configured.", then "*** Fix the problems, then remove these directories and try again if you
  want."; a failure stops the build (`exit 1`) only for a "mandatory" extension, one matching an
  explicit `--with` pattern (`mandatory_exts[ext] = true if File.fnmatch(n, ext)`, `abandon ||=
  mandatory_exts[ext]`).
- What went wrong in practice: Ruby bug 16475, Robert A. Heiler, 2020-01-03, Ruby 2.7.0,
  https://bugs.ruby-lang.org/issues/16475 (read 2026-12-11): zlib, readline, dbm, openssl and gdbm
  "Could not be configured"; the build went on, and `make install` stopped on "cannot load such file
  -- openssl (LoadError)", "make: *** [do-install-all] Error 1". Tee KOBAYASHI, 2021-05-19,
  reproduced it on 2.7.3 and found the repair in RubyGems (`Gem::Specification#to_ruby` no longer
  requiring `openssl`); Jeremy Evans closed it 2021-06-16, backport to 2.7 required. Arch Linux
  FS#53752, *ruby 2.4.1 built without openssl*, 2017-04-22, https://bugs.archlinux.org/task/53752.html
  (read 2026-12-11): `bundle install` failed with "Could not load OpenSSL."; closed the same day as a
  duplicate of FS#53750 (the cause is not on the page).
- Routes: **(b′) at the grain of an extension**, with autoconf's *what was asked for fails loudly*
  (P1, carried) as `--with-ext`. And **question 7** observed: a component that built (RubyGems)
  needed one that was left out, and its user was told a `LoadError` naming the left-out one with no
  cause; seventeen months from report to closing.

#### H10. Perl's `Configure`: an extension whose library is missing is dropped, by design (verified)

- Perl/perl5 issue 11958 (RT 110706), *Wishlist: Configure option to fatalize if certain extensions
  cannot be built*, opened 2012-02-14, open, https://github.com/Perl/perl5/issues/11958 (read
  2026-12-11): the report, "This should definitely throw an error, but gets silently dropped"
  (`DB_File` with `libdb-dev` missing); Andy Dougherty the same day, "That's not a fatal error; it's a
  supported configuration"; Dan Collins, 2016-09-20, proposed a `-Dneed_extensions=` that would exit
  with an error when a selected extension is not built.
- Routes: an omission decided by a **probe** (Configure finding the library), not by a refused
  compile: panel 266's (e) shape rather than (b′)'s. It is the precedent for the strict form's cost
  when a project has none: the wishlist for it stands open since 2012.

#### H11. Qt: a feature switched off at configure is told at use, at compile time, naming itself (verified)

- `src/corelib/global/qtconfigmacros.h` (Qt 6),
  https://codebrowser.dev/qt6/qtbase/src/corelib/global/qtconfigmacros.h.html (read 2026-12-11): "The
  QT_CONFIG macro implements a safe compile time check for features of Qt. Features can be in three
  states: 0 or undefined: This will lead to a compile error when testing for it; -1: The feature is
  not available; 1: The feature is available"; `#define QT_CONFIG(feature) (1/QT_FEATURE_##feature ==
  1)`; `#define QT_REQUIRE_CONFIG(feature) static_assert(QT_FEATURE_##feature == 1, "Required feature
  " #feature " for file " __FILE__ " not available.")`.
- Routes: **the telling at use**: a program that needs the left-out piece is stopped with the piece's
  name, and a misspelt feature is a compile error rather than a silent "no". The omission itself is
  configure's probe, not a failed compile.

#### H12. GCC's libsanitizer: not built on a target the project's table does not list (verified, the table only)

- `libsanitizer/configure.tgt` on `trunk`,
  https://gnu.googlesource.com/gcc/+/trunk/libsanitizer/configure.tgt?autodive=0 (read 2026-12-11):
  "# Filter out unsupported systems.", a catch-all `*)` and `arm*-*-*fdpiceabi` setting
  `UNSUPPORTED=1`. What a user passing `-fsanitize=address` on such a target is told (`cannot find
  -lasan` in search summaries) is **unverified**: no primary page read.
- Routes: **the machine told by the project** (question 13): where a component exists is the
  project's table, decided ahead, never inferred from a compile that failed on the user's machine.

#### H13. Go: a package whose every file a constraint excludes is told at the build, with the cause (verified)

- `src/cmd/go/testdata/script/build_no_go.txt`, https://go.dev/src/cmd/go/testdata/script/build_no_go.txt
  (read 2026-12-11): `go build ./exclude` must fail with stderr "build constraints exclude all Go files
  in "; a directory with no Go files at all gets "no Go files in ".
- Routes: **the telling at use**, with the cause in the words (a constraint, not an absence). The
  exclusion is declared by the package's own files, not by a failed compile.

#### H14. Zig's lazy analysis: an error in code nothing reaches is never reported (verified)

- Zig issue 335, *compile errors for unused things*, opened 2017-04-19 by andrewrk, open,
  https://github.com/ziglang/zig/issues/335 (read 2026-12-11): "compile error for unused non-pub
  function decl"; "Some thought will have to be put into how to make this work without sacrificing
  compile speed or lazy evaluation."; andrewrk, 2024-08-09, "I am not interested in feedback on this
  issue."
- Ziggit, *Lazy compilation causing no compile errors within unused functions is a headache*, opened
  by ElnuDev 2025-09-01,
  https://ziggit.dev/t/lazy-compilation-causing-no-compile-errors-within-unused-functions-is-a-headache/11821
  (read 2026-12-11): "your program will compile without so much as a warning from the compiler";
  andrewrk the same day tied the behaviour to conditional compilation and said "There is nothing
  planned really to address this."; the workaround offered is `std.testing.refAllDecls` (forcing
  analysis from a test), which ForeverZer0 quotes andrewrk as having called, in early 2023, "a hack
  that will almost certainly be removed from the standard library" (that quotation is the thread's,
  its original not read).
- Routes: **260's (h)** in a language (question 11): what no unit reaches is never compiled, so its
  error reaches nobody. The price Zig pays is **question 4's**: the project's own bug in a piece no
  test reaches ships, and the cure offered is a strict pass the project runs (`refAllDecls`), which is
  Rule 7's role here. It holds for (b′) as much as for 260's (h).

### Lead 4. A silent substitution after an omitted member

#### H15. Apple's two-level namespace: made the default in Mac OS X 10.1 because a flat namespace cannot say whose definition a name is (verified)

- *Executing Mach-O Files*, Apple,
  https://developer.apple.com/library/content/documentation/developertools/conceptual/machotopics/1-articles/executing_files.html
  (read 2026-12-11): "The two-level namespace feature of OS X v10.1 and later adds the module name as
  part of the symbol name of the symbols defined within it"; "Programs created by the OS X v10.0
  development tools add all symbols from all loaded shared libraries into a single global list"; "In
  the flat namespace, two or more libraries cannot contain symbols with different implementations
  that share the same name because the dynamic linker cannot know which library contains the
  preferred implementation."; "By default, the static linker in OS X v10.1 and later uses a two-level
  namespace for all Mach-O files."

#### H16. Solaris: a reference binds to the first definition found (verified)

- *Direct Bindings and Interposition*, Oracle Solaris 11.3 Linkers and Libraries Guide (updated March
  2018), https://docs.oracle.com/cd/E53394_01/html/E54813/gejgf.html (read 2026-12-11): "Under the
  default search model, symbol references are bound to the first definition that is found in the
  series of dependencies that have been loaded. This first symbol is said to interpose on the other
  symbols of the same name."; its remedies include "Localize symbol instances to remove name space
  collision." and "Remove the multiple instances to leave one symbol definition."

#### H17. lld: two linkers, one command line, two different definitions chosen, both links succeeding (verified)

- *--warn-backrefs*, https://lld.llvm.org/ELF/warn_backrefs.html (read 2026-12-11): "A linker such as
  GNU ld makes a single pass over the input files from left to right"; "LLD remembers the symbol table
  of archives that it has previously seen"; so a link may succeed with LLD and fail with GNU ld, or
  "both links succeed but they have selected different objects from different archives" that define
  the same symbols; the option exists to identify "cases where LLD and GNU ld archive selection may
  differ."

#### H18. A defect of the shape: the wrong `foo` called, a segfault (verified)

- gcc-help, Philipp Schmidt, 2012-08-24, *Functions with the same name being called in different
  libraries (not exported): Wrong one gets called in main program*,
  https://gcc.gnu.org/pipermail/gcc-help/2012-August/108626.html (read 2026-12-11): a class of libB
  "actually tries to call the foo()-function from libA", a segfault; Marc Glisse's reply points at
  symbol visibility and linker maps; no confirmed cause on the page.
- Routes for lead 4 (H15 to H18): **question 6 is real in kind**. The linkers read resolve an
  undefined name to whatever definition their search reaches first and say so in their own manuals,
  and two vendors built a mechanism against it (two-level namespace, direct binding). A defect in
  which an **omitted archive member's** name was supplied by another library was searched for and not
  found (§ search), so the specific case is a question. Whether a `hero_`-prefixed name can meet a
  definition elsewhere is a fact of the names and the search path, which this seat did not run. It
  gives a **route nobody listed** (N3 below): the build intersects the program's undefined names with
  the left-out members' names **before** the link and stops there, so no library on the search path is
  ever asked.

### Question 12. The stub that aborts at run time

#### H19. glibc's stubs: linked, warned at link time, failing at run time, and autoconf had to learn to refuse them (verified)

- glibc `include/libc-symbols.h`, https://codebrowser.dev/glibc/glibc/include/libc-symbols.h.html
  (read 2026-12-11): "When a reference to SYMBOL is encountered, the linker will emit a warning
  message MSG."; `#define link_warning(symbol, msg)` places `msg` in a `.gnu.warning.` section named
  after the symbol; "/* A canned warning for sysdeps/stub functions. */ #define stub_warning(name)
  __make_section_unallocated (".gnu.glibc-stub." #name) link_warning (name, #name " is not
  implemented and will always fail")". The critic's memory (00-shared.md question 12) is therefore
  **verified** as glibc's own source text; that the linker prints it is glibc's comment, and which
  linkers do (GNU ld, lld, ld64, MSVC's link) was not read.
- glibc `include/stubs-prologue.h`, https://codebrowser.dev/glibc/glibc/include/stubs-prologue.h.html
  (read 2026-12-11): "It defines a symbol `__stub_FUNCTION' for each function in the C library which
  is a stub, meaning it will fail every time called, usually setting errno to ENOSYS."
- Autoconf's `AC_LANG_FUNC_LINK_TRY(C)`, `lib/autoconf/c.m4` on the autotools mirror's `master`,
  https://raw.githubusercontent.com/autotools-mirror/autoconf/master/lib/autoconf/c.m4 (read
  2026-12-11): "The GNU C library defines this for functions which it implements to always fail with
  ENOSYS. Some functions are actually named something starting with __ and the normal name is an
  alias.", then `# if defined __stub_$1 || defined __stub___$1` / `choke me` / `# endif`.
- Routes: the stub's own ecosystem shows its cost. A stub makes "is this function here?" answer
  *yes* at the link, so glibc added a link-time warning and a header of every stub, and autoconf
  added a deliberate compile error to turn *yes* back into *no*. A stub needs a second detector
  beside it.

#### H20. Windows' delay-loaded DLLs: the link succeeds, the failure is an exception at run time (verified)

- *Error handling and notification*, Microsoft Learn (updated 2021-08-03),
  https://learn.microsoft.com/en-us/cpp/build/reference/error-handling-and-notification (read
  2026-12-11): "If your program uses delay-loaded DLLs, it must handle errors robustly, since failures
  that occur while the program is running will result in unhandled exceptions."; "For a `LoadLibrary`
  failure, the standard `VcppException(ERROR_SEVERITY_ERROR, ERROR_MOD_NOT_FOUND)` is thrown. For a
  `GetProcAddress` failure, the error thrown is `VcppException(ERROR_SEVERITY_ERROR,
  ERROR_PROC_NOT_FOUND)`."

#### H21. Apple's weak linking: an absent symbol's address is NULL, and an unchecked call may terminate (verified)

- Apple's Framework Programming Guide, its weak-linking page (updated 2013-09-17),
  https://developer.apple.com/library/archive/documentation/MacOSX/Conceptual/BPFrameworks/Concepts/WeakLinking.html
  (read 2026-12-11): "If a weakly linked symbol is not available in a framework, the linker sets the
  address of the symbol to NULL."; "If you attempt to use a non-existent symbol without first
  checking, the dynamic linker may generate a runtime binding error and terminate the corresponding
  process."

#### H22. Erlang: a call to a function no loadable module defines raises `undef` at the call (verified)

- `error_handler`, Erlang/OTP kernel (source tag OTP-29.2),
  https://www.erlang.org/doc/apps/kernel/error_handler.md (read 2026-12-11): `undefined_function/3`
  "is called by the runtime system if a call is made to `Module:Function(Arg1,.., ArgN)`" that is
  undefined; it "first attempts to autoload `Module`", and "Otherwise an `undef` exception is
  raised."
- Routes for question 12 (H19 to H22): the stub has four working precedents (glibc, Windows, Apple,
  Erlang), so it is no invention. In three of them the failure moved from link to run and something
  was added to bring it back earlier or to make the program meet it: glibc a link warning and autoconf
  a compile error, Microsoft an instruction to handle errors "robustly", Apple a NULL test the
  programmer must write. Erlang accepts the failure at the call, which is Erlang's design and not this
  language's thesis (a mistake is a compile error). An abort with words is no memory fault, so
  design.md §1.12 does not by itself refuse it (an inference from 00-shared.md's wording of §1.12).

### Question 14. 260's (i), a link-driven closure

#### H23. GNU ld's archive groups: the linker's own fixed point over members (verified; panel 266's P9 page read again)

- GNU ld manual, *Options*, https://sourceware.org/binutils/docs/ld/Options.html (read 2026-12-11,
  the first 100,000 of 152,636 characters): `--start-group` / `--end-group`: "The specified archives
  are searched repeatedly until no new undefined references are created."; "Using this option has a
  significant performance cost."; "The linker will search an archive only once, at the location where
  it is specified on the command line." The part read says nothing of a name defined both by an
  archive member not pulled in and by a shared library.

#### H24. LLVM's ORC: a unit is compiled when one of its symbols is looked up, and a failure goes to the lookup (verified)

- *ORC Design and Implementation*, https://llvm.org/docs/ORCv2.html (read 2026-12-11): "The
  `materialize` function will be called for you when any symbol provided by the unit is looked up";
  lookup "triggers compilation of the symbol(s) searched for (if they have not been compiled
  already)"; "If any symbol fails to materialize the query immediately calls the query handler with an
  error."; "The LLLazyJIT extends LLJIT and adds a CompileOnDemandLayer to enable lazy compilation of
  LLVM IR."
- Routes for question 14 (H23, H24): **260's (i)** has two halves with precedents. The linker's
  fixed point over already-compiled members is GNU ld's group (and lld's memory of archives, H17).
  Compiling on demand from a symbol that is needed, with the failure handed to whoever asked, is ORC's
  materialization, at JIT time. **A static build that compiles members on demand from the linker's
  report of undefined names was searched for and not found** (§ search): a question, not an absence.

### Lead 5. The cached unit

#### H25. Bazel: one key per action, only whitelisted variables in it, and tools outside the workspace untracked (verified)

- *Remote Caching*, https://bazel.build/remote/caching (read 2026-12-11): "Each action has inputs,
  output names, a command line, and environment variables."; "The action cache, which is a map of
  action hashes to action result metadata" beside "a content-addressable store (CAS) of output files";
  "Only environment variables explicitly whitelisted via `--action_env` are included in an action
  definition."; "Bazel currently does not track tools outside a workspace. This can be a problem if,
  for example, an action uses a compiler from `/usr/bin/`. Then, two users with different compilers
  installed will wrongly share cache hits because the outputs are different but they have the same
  action hash." (the page links issue 4558 and offers no remedy).

#### H26. ccache: the macOS clang wrapper's own variables are in every key (verified)

- `src/ccache/ccache.cpp` on `master`,
  https://raw.githubusercontent.com/ccache/ccache/master/src/ccache/ccache.cpp (read 2026-12-11, both
  parts, 119,097 characters): in `hash_common_info()` ("information common for the direct and
  preprocessor modes"), `always_hash_env_vars` holds, under `#ifdef __APPLE__`, "On macOS,
  /usr/bin/clang is a compiler wrapper that switches compiler based on at least these variables:"
  `DEVELOPER_DIR`, `MACOSX_DEPLOYMENT_TARGET`; in `get_manifest_key()`, direct mode only, "Hash
  environment variables that affect the preprocessor output.": `CPATH`, `C_INCLUDE_PATH`,
  `CPLUS_INCLUDE_PATH`, `OBJC_INCLUDE_PATH`, `OBJCPLUS_INCLUDE_PATH`, `CLANG_CONFIG_FILE_SYSTEM_DIR`,
  `CLANG_CONFIG_FILE_USER_DIR`, `INCLUDE`, `EXTERNAL_INCLUDE`. `SDKROOT` appears nowhere in this file;
  whether another file of ccache hashes it was not read.
- Routes for lead 5 (H3, H25, H26): **(g)**, each member compiled, keyed and served alone, is how the
  caches read key their unit: one compile (Bazel: one action) per key. What a key holds is where they
  differ, and their failures are **question 18**: Bazel's own page says a compiler outside the key
  shares hits between machines whose outputs differ, and ccache names the variables the macOS clang
  wrapper reads (`DEVELOPER_DIR`, `MACOSX_DEPLOYMENT_TARGET`) and the include-path variables as key
  inputs. Whether `compile_words` and the `-M` rows already carry each of them is the sitting's to
  run.

## argument

Leaving a component out where it cannot be built, and telling it at use, has run for decades:
distutils' `optional` and Ruby's extmk on a failed compile, Qt's `QT_REQUIRE_CONFIG` and Go's
constraints on a declaration, Zig's lazy analysis on reach. Their failures name two needs: a strict
form the project runs (Ruby's `--with-ext`, Zig's `refAllDecls`, Perl's wishlist open since 2012) and
the cause carried to the failing use (Ruby bug 16475's bare `LoadError`). What precedent refuses is
keeping the failure: ccache and sccache store no failed compile, Bazel uploads none; Nix kept them,
opt-in, until 2.0, transient and permanent failures being hard to tell apart. distcc's re-ask
classifies by changing the machine; `-fsyntax-only` changes only the mode.

(117 words, counted by eye, since this seat has no `wc`.)

**Routes nobody listed**, from the precedents (each unbuilt, a question for the sitting):

- **N1, (b′) with (g) and no negative cache**: a refused member is compiled again at every build and
  only an object that compiled is kept (H2, H3, H4; Nix after 2.0, H1). It is question 3's *or what
  else*: no transient failure can be served, since no failure is kept. Its price is one member's cold
  compile per build on a machine that refuses it, which question 5's measurement would price.
- **N2, the environment's causes named** (H6, H2): a refusal is the machine's only where what failed
  is on a list the project keeps (a signal, out of memory, an output not writable, a file missing),
  every other refusal the member's; neither where clang stopped (panel 266's (h)) nor a re-ask alone.
- **N3, the left-out names checked before the link** (H15 to H18): the program's undefined names
  against the left-out members' exported names, stopping there, so question 6 closes by construction
  rather than by watching the linker fail.

## condition

**What would change this reading:**

- **Hydra's own negative cache** (H1, Dolstra: Hydra "now has its own negative caching"), if its
  source shows a rule that tells a transient failure from a permanent one and has held for years:
  that would weaken the objection to a kept refusal. Not read (§ search).
- **Buck2 or any remote cache that keeps a failed action and serves it** without the trouble Nix
  had: not found.
- **A static build that compiles members on demand from the linker's undefined names**: it would
  give 260's (i) a precedent of its own (H24 is a JIT's). Not found.
- **A defect in which an omitted archive member's name was supplied by another library at the link**
  (H18 is a shared library's wrong `foo`, not an omitted member's): it would make N3 a requirement
  rather than a precaution.

**The conditions of the advisory approval** (the shared brief's *adopt with conditions*):

1. **No refusal is served across builds from a cache** (N1). If the sitting keeps one anyway, it
   keeps it under ccache's discipline and Bazel's 2020 rule: the compiler's identity, the variables
   the macOS clang wrapper reads (`DEVELOPER_DIR`, `MACOSX_DEPLOYMENT_TARGET`) and the include-path
   variables in the key (H26), with `SDKROOT`, which ccache's file does not hold and question 18
   names; every file the compile read older than the moment it began (H3); and a refusal found in the
   cache re-asked before it is told (H2).
2. **The `-fsyntax-only` re-ask is not read as telling apart a cause both runs share** (H5); those
   causes are named (N2), and a member `-c` refuses and `-fsyntax-only` accepts (question 16) is told
   as the toolchain's or the machine's and filed, distcc's discrepancy report, never as the member's
   text.
3. **The strict form stays red on every CI leg** for a member the project's own text keeps from
   compiling (question 4) and for one refused only inside question 15's gap: Ruby's `--with-ext`, the
   `refAllDecls` Zig's users write, the `-Dneed_extensions=` Perl never got (H9, H14, H10).
4. **A member another member calls**: a program stopped through the caller is told the left-out
   member and clang's words, not only the caller's missing name (H9, Ruby bug 16475; question 7).
5. **The left-out names are checked before the link** (N3), or question 6 is run and shown closed on
   each leg.
6. **The stub is not the default** (question 12): in each of glibc, Windows and Apple, moving the
   failure from link to run came with something added to meet it earlier or by hand (H19 to H21).

**Prediction (falsifiable)**: if (b′) lands with a member's refusal served from a cache across
builds, then by the second `m-*` tag after the landing a defect will be filed whose build is refused
for a member that compiles when asked again, the cause gone and the refusal served: Nix's "failed
previously (cached)" of 2014 (H1). Checkable at that tag: search the defects filed between the
landing commit and the tag for a layer refusal that a cold build directory does not reproduce. If the
sitting keeps no refusal across builds (N1), the prediction does not apply.

## search

Done 2026-12-11 by WebSearch (standard mode) and WebFetch only. No shell, no build, no container, no
command in the tree; nothing on GitHub was written; no paid run.

- **Queries** (WebSearch, in order):
  1. Nix "build-cache-failure" option derivation previously failed fixed-output never cached
  2. ccache manual "compile failed" statistics not cached "include file too new"
  3. Bazel remote cache failed actions not uploaded non-zero exit code action cache
  4. Nix manual 1.11 nix.conf "build-cache-failure" "clear-failed-paths" "transient"
  5. Nix 2.0 release notes "--clear-failed-paths" removed failure caching
  6. Gradle build cache failed task outputs not cached "only" successful
  7. Buck2 cache failed actions "action error" remote execution cache hit failure
  8. remote_execution.proto ActionResult exit_code "SHOULD NOT" cache non-zero exit code UpdateActionResult
  9. remote_execution.proto ActionResult "exit_code" "The exit code of the command" ExecuteResponse "cached_result" status "did not finish execution"
  10. icecream icecc remote compile failed "rebuilding locally" local recompile error
  11. distcc remote compile fails retry locally "DISTCC_FALLBACK" compiler error not retried
  12. reclient rewrapper exec_strategy "remote_local_fallback" documentation local fallback failed remote action
  13. sccache compile failed not cached "fall back" local compile server error
  14. setuptools Extension optional "a build failure in the extension should not abort the build process"
  15. Ruby build "Following extensions are not compiled" "Could not be configured. It will not be installed" openssl
  16. Qt QT_REQUIRE_CONFIG macro static_assert "Required feature" "not available" qtconfigmacros.h
  17. libsanitizer configure.tgt UNSUPPORTED target not built "-fsanitize=address" "cannot find -lasan"
  18. ruby ext/extmk.rb "Following extensions are not compiled" make fail exit status "--with-out-ext" fatal configure failed extension
  19. Perl Configure extensions skipped "DB_File" "GDBM_File" not built when library missing INSTALL "extensions" Configure "dynamic_ext"
  20. Apple two-level namespace Mac OS X 10.1 symbol name conflicts different libraries same symbol flat namespace documentation
  21. glibc stub_warning "is not implemented and will always fail" link_warning gnu/stubs.h __stub_
  22. bug crash symbol clash shared library same function name wrong definition used silently "symbol interposition" sqlite OR zlib OR LLVM
  23. lld archive semantics "--warn-backrefs" traditional Unix linkers archive order differs GNU ld documentation
  24. build system compile only the source files whose symbols the linker reports undefined, iterate until no undefined symbols, fixed point link-driven
  25. Hydra queue runner FailedPaths "cached failure" transient failure retry maxTries aborted build step status
  26. Buck2 "cache" failed action "error" not cached OR "failure caching" OR "cache failures" buck2 remote execution action cache non-zero exit
  27. Zig lazy analysis compile errors in unused functions not reported issue unreferenced declarations not analyzed
  28. go/build NoGoError "build constraints exclude all Go files in" source
  29. Erlang error_handler undefined_function code loading interactive mode call to module not loaded undef exception documentation
- **Pages read**: every URL cited above. Also read and not cited: GitHub Perl/perl5 issue 13216 (RT
  119537, the redirect of a search hit; about 64-bit types, not about extensions).
- **Redirects followed**: nixos.org/nix-dev to releases.nixos.org; www.python.org/pipermail to
  mail.python.org; rt.perl.org to github.com/Perl/perl5; code.woboq.org to codebrowser.dev (read at
  codebrowser.dev/glibc/glibc/...).
- **Unreachable**: git.lix.systems (403, the commit removing `build-cache-failure`'s documentation);
  git.ruby-lang.org (403, `extmk.rb`'s log and a tagged copy; read on GitHub's mirror instead);
  opensource.apple.com (404, distcc-1648's `compile.c` and cctools-384's release notes; read on
  GitHub and developer.apple.com instead); git.stg.centos.org (404, `libc-symbols.h`; read on
  codebrowser.dev).
- **Searched and not found** (each a question, not an absence; the query numbers above): Buck2's
  handling of a failed action in its cache (7, 26); a sentence of the Remote Execution API forbidding
  the caching of a non-zero `exit_code` (8, 9, and the proto read whole); Hydra's negative cache and
  how it tells a transient failure (25); a static build compiling members on demand from the linker's
  undefined names (24); a project-specific defect in which an omitted archive member's name was
  supplied by another library (22); what a user is told on `-fsanitize=address` where libsanitizer
  was not built (17, search summaries only).
- **Not searched**: Hydra's source; Bazel's local action cache's handling of a failed action; the
  python-dev thread *With setuptools, "optional" C extension module error is fatal* (seen in results,
  not opened); what a left-out setuptools extension's user is told at import; reclient's own
  documentation and goma's local fallback; icecream's README; whether lld, ld64 or MSVC's link print
  glibc's `.gnu.warning` text; a precedent for question 13's carrying a CI verdict to a user's build
  (wheel platform tags, conda); Swift's `canImport` and `@available`, Nim, Hylo, Cyclone and Oberon on
  this sitting's questions; CPython's `PYTHONSTRICTEXTENSIONBUILD` again (panel 266's P3, carried).
- **The book**: *Heroes of code* was not opened in this sitting and was not used as a route; nothing
  here rests on it.
