# Panel 272, ffi-pragmatist (read `00-shared.md` first)

Your copy: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-ffi-pragmatist/` (00-shared.md
§ Rules says how to make it and your compiler: **stage 3, `./heroes`, never the seed's compiler alone**,
its `--version` reading `sources 0d8e35f037428249` before anything is judged with it; in a container,
stage 3 built inside the same way). Your ceiling is the C boundary (design.md §1.11, §4.19);
you veto on ABI breakage and on a link that can take another definition than the member a program binds.
Your report: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272/docs/panel/272-reports/ffi-pragmatist.md`,
written as you go. Never print a credential; no paid run. Docker images you may use or pull: 00-shared.md
§ Rules; also standing (`docker images`, 00:46): `debian:trixie-slim`, `debian:sid`, `ubuntu:24.04`,
`ubuntu:22.04`, `fedora:latest`; and, read again at 01:14:39 (`docker images`, `docker image inspect`),
**`ubuntu:26.04`** (arm64, *Ubuntu 26.04.1 LTS*, no `clang` packaged in it), the distribution of the
CI's two Linux legs though not their runner image, **`alpine:latest`** (arm64, Alpine 3.25.0, musl,
`/lib/ld-musl-aarch64.so.1`), a second C library, `debian:bullseye` and `ubuntu:20.04` (arm64), and
`heroes-linux:latest` (amd64, emulated). One container of yours at a time, removed when done; a
container named `k-scram-2630` is another lane's, never touch it.

Your work is the C and the linkers; the compiler-engineer builds the route in its own copy, which you
never enter.

1. **Question 1, the class after R1.** `hero_printing.c` reads no `cups.h` since `0b69cfce3`, and the
   layer holds no `__has_include` (`grep`, summed: 0). Which supported machine still refuses a member?
   Compile **every** C member alone with `-fsyntax-only -I runtime` under the runtime's own words (read
   them from `compiler/cli/toolchain.hero`'s `compile_words` :229 and `compiler/cli/flags.hero`'s
   `level_words`) on this Mac and in each Linux image above with its own packaged clang, and list every
   member that refuses with clang's first error. Name each image's clang and the size you pulled. Say
   which images are the CI's (`ubuntu-26.04`, `ubuntu-26.04-arm`, `macos-26`, `windows-latest`, 00-shared.md)
   and which are not; the Windows SDK and the macOS SDK at the stated floor (`compiler/cli/macos_floor.hero`,
   `swift_floor.hero`) are unrun here unless you run them, said so. Beside it, the shapes already run:
   a foreign header ahead of the system's on `CPATH` and a damaged runtime copy (00-shared.md).
   **The CI's four runner images are not unrun**: the `runtime` suite's Rule 7
   (`tests/harness/layer_compiles.hero`, 00-shared.md § The project's guards) compiles every member alone
   on each leg with `WORDS` (`-std=gnu11 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -fsyntax-only`,
   :45-51), and that half read green on all four at `295ffb2a1`; you may read the next run's part logs read-only
   (`gh run view <run> --job <id> --log`; the run for `792b884f2`, 48671805545, read `queued` at
   01:13:58). `compile_words` begins with `frozen.words`, an `@`-file of the build's frozen overlay
   (`compiler/cli/frozen.hero:299-304`), which a hand compile cannot take literally: Rule 7's `WORDS` are
   the hand compile the net already makes, so yours adds what lies between them and the build's
   (`level_words`: `flags()`'s `-Werror=` set, the level, the debug and sanitizer words; and `-c`),
   00-shared.md question 15.
2. **The name only the left-out member defined** (panel 266's compiler-engineer, condition 4, unrun
   then). In Linux arm64, in C alone: an archive of the layer's objects without `hero_printing.o`, a
   `libswap.a` in the container's `/usr/local/lib` defining `hero_printing_last_error` to return 42, and
   a program object calling it, linked as the compiler links (`compiler/cli/link.hero`'s `link_line`,
   the archive inside GNU ld's group) with `-lswap`: does GNU ld, and does lld, link it and print 42 at
   exit 0? Then read `compiler/cli/supplied.hero`, `supplied_paired.hero` and `supplied_names.hero`
   (`tied`) and say which of them would ask that link and what they would answer when the layer's own
   definition is absent; and what C-level check refuses it before the link (a name a refused member
   defines, from its object's symbols where it compiled elsewhere or its header's declarations,
   `layer_bound.declared_names`, supplied by anything on the line).
3. **A member another member calls** (question 7). Panel 266's tables are in
   `docs/panel/266-reports/evidence.tar.xz` (`p266-ffi-pragmatist/build/p266/edges-linux.tsv`,
   `probe-all.tsv`, `joined.tsv`): recount them at this tree on this Mac and in Linux arm64 (`nm` over
   each member's object). With one member left out, what does each linker print (ld64, GNU ld, lld; and
   `lld-link`'s and `link.exe`'s `LNK2019` from `compiler/cli/link_report.hero`'s readers, unrun unless
   you start the Windows box, `python3 -I docs/platforms/windows/power-on.py`), which object it names as
   the referrer, and what the telling must read to name the refused member rather than the caller
   (`layer_link.why_unbuilt`, `c_words.used` over a member's text, named the wrong member for 147 of 223
   such names at panel 266).
4. **What an omission changes at the C level**: members with a load-time constructor
   (`hero_ui.c:665`, `hero_ui_gtk.c:1383`, by `grep -n '__attribute__((constructor'`), a weak import
   (`hero_tls.c:4717`, `weak_import`), and the runtime's **weak references**: `grep -rn 'pragma
   weak\|__weak__\|attribute__((weak' runtime/` prints four lines, each an `extern` **declaration** and
   none a definition, `parts/calls.c:148` (`_mh_execute_header`, `weak_import`), `parts/sigfiber.c:99` and
   `:101` (`__real___sanitizer_start_switch_fiber` and `__real___sanitizer_finish_switch_fiber`, `weak`),
   and `platform/hero_tls.c:4717`, none naming a member's function (this item said *weak definitions*
   until the critic's first pass). A weak reference to a left-out member's name would link and read NULL (an inference, unrun);
   the runtime holds none today by that grep. Which of these makes a left-out member change what a program
   that links runs, rather than whether it links; and `-rdynamic`, which every POSIX link line carries (`compiler/cli/link_flags.hero:70-88`, panel 104).
5. **(g)'s archive**: per-member objects compiled by different builds and archived, or linked as loose
   objects: does anything a linker or a loader reads differ from today's one archive (member order,
   duplicate member names, `ranlib`'s table, `/OPT:REF` on COFF)? `layer.hero`'s test at :554 holds two
   cold builds to one archive byte for byte.
6. Verdict, conditions, one falsifiable prediction with its milestone.
