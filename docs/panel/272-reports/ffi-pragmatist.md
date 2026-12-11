# Panel 272, ffi-pragmatist

Begun 2026-12-11 at 01:23:35 CET (`date`), load 9.49 (`uptime`). My copy:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-ffi-pragmatist`, detached at `792b884f2`
(`git log -1 --format=%h`), `git status --short` empty; its `./heroes` reads `heroes 0.7.0` /
`sources 0d8e35f037428249` and is `cmp`-equal to `round-274/heroes`. Scratch in its `.tmp/`. No paid
run, nothing on GitHub but reads, no credential printed. Written as I go; every number carries its
command, and what was not run says so.

(sections follow as they are run)

## 1. Question 1: which supported machine still refuses a member (run between 01:25:14 and 01:44:45, `date`)

**The words.** A member's build line is `layer.hero:147-152`: `clang` + `toolchain.compile_words`
(`frozen.words`, an `@`-file remapping the runtime to its frozen copy, and `macos_floor.clang_words`)
+ `flags.level_words` (`flags()`'s 20 words, `frame_words`, the level, `debug_words`, `sanitizers`) +
`-c -MD -MT dep -MF <d> <member> -I <runtime> -o <o>` + `object_words`. The `@`-file is the runtime
itself, read from a copy, so a hand compile with `-I runtime` against the tree's runtime reads the same
bytes. `macos_floor.clang_words` adds nothing on this Mac: clang's triple reads
`arm64-apple-macosx27.2.0` (`clang -### -c t.c`), `MACOSX_DEPLOYMENT_TARGET`, `SDKROOT`, `CPATH` and
`C_INCLUDE_PATH` unset. `frame_words` is `-fno-omit-frame-pointer` on Darwin and
`-fstack-clash-protection -fno-omit-frame-pointer` on Linux (`runtime/parts/run.c:335-352`).

**The instrument**: `272-ffi-pragmatist/.tmp/q1/members.sh` (POSIX `sh`, one script for every machine)
compiles each of the 44 `runtime/platform/hero_*.c` alone under eight word sets: Rule 7's `WORDS`
(`-fsyntax-only`); the build's words at `-fsyntax-only` at `-O0 -g`, `-O2 -gline-tables-only` and
`-O0 -g` sanitized; and the build's words at `-c` at `-O0`, `-O2`, `-O0` sanitized and `-O2`
sanitized. 352 compiles per machine, each row exit, error count, warning count, first error
(`<machine>/members.tsv`). `in_image.sh` installs the image's own packaged clang
(`apt-get install --no-install-recommends clang`, `dnf install clang`, `apk add clang musl-dev`) and
records its version, the C library and the download size. One container at a time, `--rm`.

| machine | clang | C library | pulled | refusals of 352 | warnings |
|---|---|---|---|---|---|
| this Mac, macOS 27.2.1, SDK 27.2 | Apple clang 21.0.0 (clang-2100.4.1.1) | libSystem | (installed) | **0** | 0 |
| `ubuntu:26.04` arm64 (26.04.1 LTS) | Ubuntu clang 21.1.8 | glibc 2.43 | 80.3 MB | **0** | 0 |
| `debian:trixie-slim` arm64 (13) | Debian clang 19.1.7 | glibc 2.41 | 79.6 MB | **0** | 0 |
| `debian:sid` arm64 (forky/sid) | Debian clang 23.1.7 | glibc 2.43 | 85.7 MB | **0** | 0 |
| `ubuntu:24.04` arm64 | Ubuntu clang 18.1.3 (the floor, `clang_floor.hero` `FLOOR` 18) | glibc 2.39 | 88.0 MB | **0** | 0 |
| `fedora:latest` arm64 (Fedora 45) | clang 23.1.6 | glibc 2.44 | 156 MiB | **0** | 0 |
| `heroes-linux-arm64:latest` (Debian 13) | Debian clang 22.1.8 (preinstalled) | glibc 2.41 | none, `--network none` | **0** | 0 |
| `ubuntu:22.04` arm64 | Ubuntu clang 14.0.0, **below the floor 18**: `heroes` refuses this clang before any member compiles (`clang_floor.hero`) | glibc 2.35 | 79.9 MB | **0** | 0 |
| `ubuntu:20.04` arm64 | clang 10.0.0, below the floor | glibc 2.31 | 48.2 MB | 308: **every build-word row**, `clang: error: unknown argument: '-fstack-clash-protection'`; every Rule 7 row passes | 0 |
| `debian:bullseye` arm64 (11) | **unrun**: `apt-get install clang` failed, `debian-security` answering 404 for `libc6-dev 2.31-13+deb11u14` (`debian-bullseye/install.txt`); its clang 11 is below the floor anyway | glibc 2.31 | (55.9 MB asked) | (352 rows `clang: not found`, not a member's refusal) | |
| `alpine:latest` arm64 (3.25.0), `clang musl-dev` | Alpine clang 23.1.6 | **musl** | 318.5 MiB | **31**, four members: `hero_disk.c:127` `'linux/stat.h' file not found`, `hero_syslog.c:52` `'linux/memfd.h'`, `hero_xattr.c:55` `'linux/limits.h'` (each at all eight word sets, Rule 7's included), and **`hero_serial.c:2386:31` `implicit conversion changes signedness: 'unsigned int' to 'int' [-Werror,-Wsign-conversion]` at the seven build word sets and not at Rule 7's** | 0 |
| `alpine:latest`, `+ linux-headers` | the same | musl | 325.4 MiB | **7**, `hero_serial` alone, the build's words alone | 0 |

**Alpine is not a machine `heroes` builds on at all**: in the same container, `clang -I runtime
seed/heroes.c runtime/runtime.c -o heroes` exits 1 with 8 errors in the runtime proper, before any member
(`runtime/parts/sigjump.c:191:23: call to undeclared function 'dladdr1'`, `siglookup.c:266:28:
use of undeclared identifier 'dlvsym'`; glibc's own extensions; `alpine-linux-headers/seed.txt`). So musl
is outside question 1's class: the runtime, not the layer, refuses the machine first. **But `hero_serial`
there is question 15's gap made real**: a member that Rule 7's words accept and the build's
`-Werror=sign-conversion` refuses, for a reason that is the machine's C library and not the project's
text (musl declares `int ioctl(int, int, ...)`, glibc `int ioctl(int, unsigned long, ...)`, and
`TIOCGPTN` is `0x80045430`, above `INT_MAX`). Under (b′) on a machine where the runtime did build, that
member would be left out in silence for every program not linking it, and Rule 7 would never see it.
**Ubuntu 20.04 shows the same gap in another form**: every member passes Rule 7 and every one refuses
the build's words, on a word the clang does not know; there the floor refuses first, so (b′) never runs.

**Run on the platforms this sitting can run, at `792b884f2`: no machine whose clang is at or above the
floor and whose C library the runtime builds on refuses any member, at any of the eight word sets.**
The CI's Linux legs install Ubuntu's packaged `clang` on `ubuntu-26.04` (`ci.yml:469`, its comment at
:409-415 reading 21.1.8): my `ubuntu:26.04` row is that distribution and that package, not the runner
image (which may hold more). The runner images themselves (`ubuntu-26.04`, `ubuntu-26.04-arm`,
`macos-26`, `windows-latest`) are not mine to run; Rule 7 read green on all four at `295ffb2a1` (the
critic's reading, 00-shared.md), and the run for `792b884f2`, 48671805545, still had its suites' parts
queued at 01:37:26 (`gh run view --json jobs`, read-only). **The Windows SDK is unrun** here (the box
not started); **the macOS SDK at a stated floor is unrun** beyond what clang reads on this Mac (no
floor word added, triple `macosx27.2.0`); Rule 7's `keep_available` (`-mmacosx-version-min=11.0`) is
the project's own reading of that half and was not re-run by me.

So the class (b′) would serve is, measured: **a foreign header ahead of the system's** (`CPATH`; run by
the prep) and **a damaged runtime copy** (the prep's cut file), plus the machines below the floor and
on musl, which the compiler refuses before the layer. I found no supported machine in it.
(Procedure: at 01:34 a `docker run --rm --network none heroes-linux-arm64` reading tool versions ran
for a few seconds while my Alpine container was up, two containers of mine at once; one at a time
since.)

## 2. Question 2: the name only the left-out member defined (C alone and this Mac, between 01:44:56 and 01:47:17, `date`; Linux with the compiler in § 2b)

**In C alone, Linux arm64** (`heroes-linux-arm64:latest`, Debian clang 22.1.8, GNU ld 2.44, LLD 22.1.8;
`.tmp/q2/c_alone.sh`, outputs `.tmp/q2/out-c/`). The 44 members compiled with the build's words at
`-O0`, archived whole (`layer-all.a`, 44 objects) and without `hero_printing.o` (43); `libswap.a` in
the container's `/usr/local/lib` defining `hero_printing_last_error` to return 42 beside `swap_answer`
(7); the program's unit including `hero_printing.h` and `swap.h`; linked as `link.link_line` writes a
Linux line (`compiler/cli/link.hero:170-208`): the level words, `-rdynamic`, the objects, then **one
group holding `-lswap` and the layer's archive after it**.

| linker | layer's archive | link | run | who supplied it (`--trace-symbol`) |
|---|---|---|---|---|
| GNU ld, grouped | without `hero_printing.o` | 0 | **0, `printing: 42 swap: 7`** | `/usr/local/lib/libswap.a(swap.o)` |
| GNU ld, grouped | **with** it (today's archive) | 0 | **0, `printing: 42 swap: 7`** | `/usr/local/lib/libswap.a(swap.o)` |
| lld, grouped, library in `/usr/local/lib` | either | 1, `unable to find library -lswap` | | lld searches no folder clang's driver does not hand it (`clang -###`: `-L/usr/lib/gcc/aarch64-linux-gnu/14`, `/lib/aarch64-linux-gnu`, `/usr/lib/aarch64-linux-gnu`, `/usr/lib/llvm-22/lib`, `/lib`, `/usr/lib`) |
| lld, grouped, library in `/usr/lib` | without | 0 | **0, 42** | `/lib/libswap.a(swap.o)` |
| lld, grouped, library in `/usr/lib` | **with** | 0 | **0, 42** | `/lib/libswap.a(swap.o)` |
| GNU ld / lld, ungrouped (layer first, as an Apple line) | without | 0 | 0, 42 | libswap |
| GNU ld / lld, ungrouped | with | 1, `multiple definition` / `duplicate symbol` | | both named |
| **ld64** (this Mac, ld-27106.1), the Apple line (`-L` folder; nothing written outside the repository) | without | 0 | **0, 42** | |
| ld64 | **with** | 1, `duplicate symbol '_hero_printing_last_error'` in `layer-all.a[17](hero_printing.o)` and `libswap.a[2](swap.o)` | | |

**What this says, measured**: on Linux the layer's own definition never protected this link. In the
group `link_line` writes, the library stands before the archive, its object is pulled for the name
first, and the layer's `hero_printing.o` is never pulled: **42 at exit 0 with today's archive**, GNU
ld and lld alike. Only on Darwin, where the archive stands before the libraries, does the member's
presence turn the link into a duplicate. So whatever refuses this program today is **the compiler's
trace of who supplied each bound name** (`cli/supplied.hero`), not the archive, and that trace does
not ask whether the layer's member was built.

**With the real compiler on this Mac** (`./heroes`, `sources 0d8e35f037428249`; `.tmp/q2/mac/run_mac.sh`,
`results.txt`), panel 266's compiler-engineer's `swap.hero` (`extern "hero_printing.h" layer` binding
`hero_printing_last_error`, `extern "swap.h" link "swap"` binding `swap_answer`), against the tree's
runtime (`rt-tree`) and a copy whose `hero_printing.c` is **empty** (`rt-gone`: its object defines
nothing, which is what a link reads of (b′)'s left-out member; no route built):

| runtime | library and header from | build | told |
|---|---|---|---|
| tree | `--library lib --include inc` | 1 | `ffi_defined_elsewhere`, both definitions named |
| tree | `LIBRARY_PATH`, `CPATH` | 1 | `ffi_defined_elsewhere`: the archive's `hero_printing.o` and `libswap.a(swap.o)` |
| **gone** | `--library`, `--include` | **1** | **`ffi_unpaired_release`**: *declared by a header no folder this build names holds, and defined by a library of `lib`, a folder this build names: they may be two releases of library `swap`* |
| **gone** | `LIBRARY_PATH`, `CPATH` | **1** | **`ffi_unpaired_release`**, the folder *which `LIBRARY_PATH` names* |

Never 42 on this Mac, and the words are true but not the cause: the cause is the left-out member, and
the remedy offered (*take `lib` out of `--library`*) leads to the next build's link missing the name.

## 3. Question 3: a member another member calls (run between 01:38:50 and 01:52:44, `date`)

**Recount at `792b884f2`** (`.tmp/q3/edges.sh`: each member compiled alone with the build's words at
`-O0`, `nm -g` defined and `nm -u` undefined globals, an undefined name another member defines being an
edge; then panel 266's probe of `layer_link.why_unbuilt` rebuilt as `compiler/p272_probe.hero` in my
copy, never committed, names read from a file, `.tmp/q3/join.sh` joining its answer to `nm`'s definer):

| | edges | distinct names | definers | `why_unbuilt` names the definer | names **another member** |
|---|---|---|---|---|---|
| this Mac, arm64-apple-darwin | 116 | 67 | 8 | 38 | **29** (9 `hero_audio_coreaudio` names told as `hero_audio.c`'s, 5 `hero_stream`'s and 5 `hero_net`'s as `hero_audio.c`'s, ...) |
| Linux arm64 (`heroes-linux-arm64`) | 285 | 225 | 15 | 78 | **147** (98 `hero_ui_gtk` names told as `hero_ui.c`'s, 9 `hero_audio_pulse` as `hero_audio.c`'s, 6 `hero_ui_web_gtk` as `hero_ui_gtk.c`'s, ...) |

Panel 266 read 283, 223, 76 and 147 on Linux arm64 at `a35d46626`; the two names added since are both
told right, and **the 147 stand unchanged**. Every name maps to a header of the layer
(`declared_names`), so every one reaches `why_unbuilt`.

**What each linker prints, `hero_net` left out, a program taking `hero_tls`** (C alone,
`.tmp/q2/mac/ld64-nonet.txt`, `.tmp/q2/out-c/nonet-linux.txt`, `lld-link.txt`):

- **ld64**: `"_hero_net_why_of", referenced from: _hero_tls_apple_failed in layer-nonet.a[29](hero_tls.o)`.
- **GNU ld**: `layer-nonet.a(hero_tls.o): in function 'hero_tls_end': /rt/platform/hero_tls.c:3925:(.text+0x17ec): undefined reference to 'hero_net_remote'`.
- **lld**: `undefined symbol: hero_net_remote >>> referenced by hero_stream_net.c:116 ... hero_stream_net.o:(hero_stream_net_of) in archive layer-nonet.a >>> referenced by hero_tls.c:3925 ...`.
- **lld-link** (a two-member stand-in cross-compiled for `x86_64-pc-windows-msvc` in the container; the
  Windows SDK unread): `undefined symbol: hero_net_close >>> referenced by layer.lib(hero_tls.obj):(hero_tls_end)`.
- **link.exe's `LNK2019`: unrun.** The box is billed by the hour (`power-on.py`'s docstring) and my
  brief names it without a size, so I did not start it; `link_report.hero:39-41` reads its
  `top.lib(top.obj) : error LNK2019: unresolved external symbol base_helper referenced in function top_value`.
  One run worth the coordinator's choice: this program, `hero_net.c` emptied, on the box, `link.exe` and
  lld-link, about 15 minutes of the box.

**Every linker names the referrer, the caller, never the member that would define the name**, and
`link_report.references` keeps only the referrer's archive. **The compiler today** (this Mac, a runtime
copy whose `hero_net.c` is empty, `extern "hero_tls.h" layer` binding `hero_tls_last_error`,
`.tmp/q3/run/mac.err`): exit 1, four `error[ffi_layer_unbuilt]`, *`hero_net_stop_asked` ... of the
layer's members `platform/hero_audio.c` names it, and the object this target builds of it ...
defines it nowhere*, and the three others told as **`platform/hero_tls.c`**'s, the caller's. Not one
names `hero_net`. Under (b′) with `hero_net` refused, these are the words a user gets unless the
telling is rebuilt.

**What the telling must read** to name the refused member: the refusal kept with the member's key
(its path and clang's words), never `c_words.used`'s first textual mention (right for 78 of 225 here,
38 of 67 on this Mac). **Not the header either, measured**: I first wrote that a layer name is declared
in the header named after its member; `.tmp/q3/<p>/header-vs-definer.txt` says otherwise. The shared
arm headers declare **141 of Linux arm64's 225 names** (`hero_ui_arm.h` 98 defined by `hero_ui_gtk`
and 27 by `hero_ui`, `hero_audio_arm.h` 9 by `hero_audio_pulse` and 7 by `hero_audio`) and **16 of this
Mac's 67** (`hero_audio_arm.h`, 9 `hero_audio_coreaudio`, 7 `hero_audio`): one header, a definer that
depends on the target and on the direction of the call. Header and definer agree for the other 84 and
51. So the reading that is right on every target is the one the link itself allows: **a link that
misses a name the layer declares, in a build that left members out, tells every left-out member with
its kept refusal** (the Swift-on-another-target arm of `why_unbuilt` first, as today), and attributes a
name to one member only where it is certain, one member left out. Per-name attribution by definer would
need each target's name-to-member table from objects compiled where the member compiles (a release's CI,
Rule 7's run, question 13's route), which no build on the refusing machine has.

## 4. Question 4: what an omission changes at the C level (run between 01:48:52 and 01:52:44, `date`)

`grep -rn 'pragma weak\|__weak__\|attribute__((weak' runtime/` at `792b884f2`: four lines, each an `extern`
declaration (`parts/calls.c:148` `_mh_execute_header`, `parts/sigfiber.c:99,101`
`__real___sanitizer_*_switch_fiber`, `platform/hero_tls.c:4717` an Apple call made weak for its macOS
version), **none naming a member's function**. Run-time lookups by name: `grep -rn
'dlsym\|GetProcAddress' runtime/ | grep -cE '"hero_'` prints **0** (`rebind_image.c`'s 20 `dlsym`s name the C
library's own calls). Constructors: `hero_ui_gtk.c:1383` loads GTK before `main`, and its comment says
the member, and its constructor, is linked only into a program that calls the arm; `hero_ui.c:665`
stands inside the Windows arm. A member left out of an archive therefore runs no constructor in a
program that never pulled it, which is every program that links: **an omission changes whether a
program links, never what a linked program runs**, with one exception below.

The one shape I could build where it might: **a shared library of the program's, compiled against the
layer** (panel 260's R3 lets a group say `layer` before `link`), whose call of `hero_net_last_error`
the executable supplies through `-rdynamic` (`.tmp/q2/shlib.sh`, `.tmp/q2/out-c/shlib.txt`). With the
whole archive both GNU ld and lld pull `hero_net.o` for the library's reference and the program prints
`foo: 100` at exit 0; **without `hero_net.o` both refuse the link** (`shl/libfoo.so: undefined reference to
'hero_net_last_error'`; lld `undefined reference ... (disallowed by --no-allow-shlib-undefined)`, its
default for an executable). Not a run-time failure, under the line's own words. A linker given
`--allow-shlib-undefined` would make it one (the loader's *symbol lookup error* at the call); whether
any word a program can hand the link reaches that is a question, unrun (`link` takes names alone;
`pkgconfig` answers pass a closed set, `libraries.refused`).

**The exception**: a link that loads the archive whole (`layer_reach.hero`'s every-member guard,
`--whole-archive`/`-all_load`) links every member that exists, constructors included; under (b′) a
refused member is absent there with no word. That is the project's test, not a user's program, and it
is where the project's own bug must stay red (question 4 of the shared brief; my condition 3).

`-rdynamic` exports what is linked and pulls no archive member (panel 104's flag, `link_flags.hero:70`);
it changes nothing here.

## 5. Question 5: (g)'s archive (run between 01:50:59 and 01:52:44, `date`)

- **No name is defined twice across members**, so member order chooses no definition: `nm` over the 44
  objects, 810 defined globals on this Mac and 843 on Linux arm64, `uniq -d` 0 on both; every one
  `hero_`-prefixed on Linux, and on this Mac all but clang's own three, `___copy_helper_block_8_32r`,
  `___destroy_helper_block_8_32r` (`hero_tls`) and `___os_log_helper_16_2_1_8_34` (`hero_syslog`),
  each `weak private external` (`nm -m`), one member each.
- **Member names are read by the compiler**: `supplied_kept.layer_needs` keys a member's needs by its
  object's base name (`hero_net`), matched against the trace's `layer-<key>.a(hero_net.o)`, and every
  linker's referrer words name `<archive>(hero_tls.o)` (question 3). So (g) must archive each object
  under its member's own name, `hero_<m>.o`, never a keyed name, or those readers lose the member. The
  index (`rcs`/`rcsD`, `archiver.hero:130-136`) is rewritten by every archiving and does not care
  which build compiled an object.
- **Loose objects are not an archive**: on this Mac a program calling only `hero_time`, linked with the
  44 objects loose, fails on **104 undefined references** (the Swift members' `hero_ui_appkit_*`,
  `hero_crypto_cryptokit_*`, the frameworks' names), where the archive links it and runs (`clock: 1`,
  exit 0, 535,280 bytes) (`.tmp/q2/mac/clock-*.txt`). Loose, every member is linked whole, every
  constructor runs (`hero_ui_gtk`'s GTK load in every program) and every member's needs must resolve;
  on COFF, that `/OPT:REF` drops an included object's unreferenced functions and keeps its `.CRT$XCU`
  constructor entries is my memory of MSVC's linker, **unverified and unrun** (no box, no `link.exe`). So (g) archives, and the archive it writes must be today's
  in everything a linker reads: one object per member, under the member's name, one index.
- **Objects from different builds in one archive**: each object's debug information names it by its own
  path (`toolchain.object_words`, `-object-file-name=`), so an archive composed of objects keyed per
  member is one set of bytes only if each object's name is a function of its member's key alone, not of
  the build that compiled it; `layer.hero:554`'s test (two cold builds, one archive byte for byte) is
  what would say so, and must hold under (g) unchanged. Unrun: (g) is not built.

## 6. Beside question 1: the `CPATH` instance has a silent half (run between 01:53:57 and 01:55:18, `date`)

Question 1's class is two instances, and the first, *a foreign header ahead of the system's*, was run
only in its loud form (a `termios.h` holding `#error`, which R2 tells at exit 2). Its other form is a
foreign header that compiles. In `.tmp/q6/` on this Mac: `foreign/termios.h` reads the real header
with `#include_next` and then moves one constant, `#undef TCSANOW` / `#define TCSANOW 2` (`TCSAFLUSH`,
which discards input waiting at the port; the `#undef` keeps `-Werror=macro-redefined` silent).
Preprocessed with and without it, `hero_serial.c` reads `tcsetattr(fd, 2, &t)` against the tree's
`tcsetattr(fd, 0, &t)` (one line each, `grep -c`). Then, `CPATH=$PWD/foreign`:

- the golden clock program (`the-platform-layer-clock-never-goes-back.hero`): **build exit 0, run exit 0,
  stderr `wrote clock.bin` alone**; the archive's record names `foreign/termios.h` twice
  (`build/layer-*.deps.txt`);
- a program binding `hero_serial_last_error` through `extern "hero_serial.h" layer`: **build exit 0**,
  `serial: 0` at exit 0, 71 `hero_serial_` symbols in the binary (`nm`).

So a member of the project's own C is compiled against a C-library header found in an environment folder,
its behaviour changed, with no word. `shadowed.hero` refuses exactly this (*a header of the C library
that the compiler's own C reads is the C library's, never a file of a folder the program names*, defect
2333), **the environment's folders included** (`CPATH`, `C_INCLUDE_PATH`, its :34-41, panel 237's R2),
but it asks the runtime's opening and the headers the program's groups reach (`checked`, :115-125), never
a member's own compile: `hero_serial.h` includes `<stdint.h>` and `"hero_stream.h"` alone (`grep -n
'#\s*include' runtime/hero_serial.h`; its three `termios` words are comments, :18, :271, :272), the
member's `.c` includes `<termios.h>`. (I first wrote here that it does not name the environment's folders; its own
comment at :34 says it does, and the sentence above replaces mine.) **This predates (b′) and is not caused by
it**; it bears on it because it is half of (b′)'s class: (b′) acts on the header that refuses and leaves
the one that compiles as it is. The robust closure of the instance is one rule for both halves: **a
member that reads a header of the C library from a folder the build or the environment names is
refused**, as the runtime's opening is, with the folder and the file named. Under it the `CPATH`
instance leaves (b′)'s class, refused whole as a polluted search and told as such, and the class is the
damaged runtime copy alone. Handed to the coordinator to file (`blocking` by
`.claude/rules/verification.md` § Bounded discovery's *a wrong value ... a correct program* reading, the
coordinator's call); I write nothing on GitHub.

## (resumed) The seat's second instance, from 02:05:09 CET (`date`)

The first instance was stopped by an API limit after § 6. Resumed at 02:05:09 (`date`; `uptime` load
3.91), the report read whole and continued, never restarted. The copy still at `792b884f2` (`git log -1`),
`git status --short` holding only `.tmp/` and the probe `compiler/p272_probe.hero` (§ 3, never committed);
`./heroes --version` `sources 0d8e35f037428249`. One container of mine stood, `p272-ffi-linux`
(`heroes-linux-arm64:latest`, started 00:45:02Z by `docker inspect`, my copy read-only at `/src`, its
`.tmp/` at `/out`), holding stage 3 built inside it the way 00-shared.md § Rules asks
(`.tmp/linux-stages.txt`: seed `6a6f271f7d98b0d9`, stage 2 `27306505327f225f`, stage 3
`0d8e35f037428249`, the tree's key). **The first instance's last words were about a grep that printed 3
where 0 was meant**; re-run: `grep -rnoE '"_?hero_[a-z0-9_]+"' runtime/platform/*.c
runtime/platform/*.swift | wc -l` prints **3**, and the three lines are labels, not lookups:
`hero_net.c:3356` and `:3386` pass `"hero_net_of"` to the handle ledger (`hero_handle_acquired_at`,
`hero_handle_ending_at`) as the name a report prints, and `hero_watch.c:1963` names a dispatch queue
`"hero_watch"`. § 4's own grep (`dlsym\|GetProcAddress` lines holding `"hero_`) prints **0**, re-run
02:06, and no member asks the loader for another member by name (`RTLD_DEFAULT`, `RTLD_SELF`, `dlopen(NULL`
over `runtime/platform/`: none; `GetModuleHandleW(NULL)` in `hero_ui_win32.c`, ten lines, each the
executable's own instance handle for a window class, no lookup). § 4's sentence stands.

## 2b. Question 2 with the real compiler in Linux arm64 (run 02:07:40 to 02:09:22, `date`)

`.tmp/q2/linux_compiler.sh` in `p272-ffi-linux` (Debian clang 22.1.8, GNU ld 2.44), stage 3 of the tree:
panel 266's `swap.hero` (`extern "hero_printing.h" layer` binding `hero_printing_last_error`,
`extern "swap.h" link "swap"`) against the tree's runtime and the `rt-gone` copy (`hero_printing.c`
empty, what a link reads of (b′)'s left-out member), **the library and its header in folders the build
does not name**, the case 00-shared.md question 6 asks: a folder the platform searches by itself.
Outputs `.tmp/q2/out-linux/`.

| `libswap` where | runtime | build | run | told |
|---|---|---|---|---|
| `/usr/local/lib/libswap.a`, header `/usr/local/include` | tree | 1 | | `ffi_defined_elsewhere`: *would be called from library `swap` ... not from the C library*, `/usr/local/lib/libswap.a(swap.o)` named |
| the same | **gone** | **0** | **0, `printing: 42 swap: 7`** | nothing |
| `/usr/lib/aarch64-linux-gnu/libswap.a`, header `/usr/include` | tree | 1 | | `ffi_defined_elsewhere` |
| the same | **gone** | **0** | **0, `printing: 42`** | nothing |
| `/usr/local/lib/libswap.so` (`ldconfig`) | tree | 1 | | `ffi_defined_elsewhere` |
| the same | **gone** | **0** | **0, `printing: 42`** | nothing |

**Question 6 answered, run: yes.** With the layer's member present the compiler refuses the program
(exit 1, the right code and both files); with the member's definition absent, which is what (b′) makes of
a refused member, **the same program links `libswap`'s definition and prints a wrong value at exit 0**,
static and shared, in both of the platform's own folders. The layer's `hero_printing_last_error` returns
0 (`printing: 0`, the golden printing program, compiler-engineer.md § 3); 42 is another library's.

**Which reader drops it, read in the code and matched to the kept answers.** `supplied_judged.judged`
(`supplied_judged.hero:71-87`) does mark the binding: a `layer` group names no library, so its `own` is
empty and `libswap`, a library the program names, is not its own. Then `supplied_verdict.after_link`
takes the marked bindings of groups naming no library (`lone`, `supplied_verdict.hero:86`;
`supplied_judged.hero:297-304`), asks **the platform alone** who defines each (the program's objects, the
runtime and the layer's archive, no library of the program's, unresolved names allowed,
`supplied_probe.platform`, :97), and **`supplied_judged.platform_kept` drops the refusal where the
platform answers no file** (`:330-331`, `answer == ""`). Its comment (`:306-317`, defect 2395) is
glibc's `fabs`: a name the platform alone defines nowhere, which the program's `link "m"` supplies, is
*one definition either way*. The kept rows say which way each build went
(`/work/q2run/build/supplied-*.txt` in the container): with the tree's runtime `platform
hero_printing_last_error build/layer-53f2538767eafaf0-6f39e31352ae509d.a(hero_printing.o)`, so the
marker stands; with `rt-gone` `platform hero_printing_last_error` and an empty answer, so it is dropped.
**Under (b′) the left-out member makes every one of its names answer "" to the platform probe, and the
rule written for `fabs` turns a refused substitution into a silent one.** On this Mac (§ 2) the same
program was refused only because the library stood in a folder the build named (`--library`,
`LIBRARY_PATH`), and the reader that answered was `supplied_paired` (`ffi_unpaired_release`, its
`tied` asking whether that folder is clang's own, `supplied_paired.hero:288`), a reader about two
releases of one library, true in words and not the cause. So whether a wrong definition is refused
depends on which folder the other library sits in. The same program with the library in a folder the
platform searches by itself on this Mac (`/usr/local/lib`) is **unrun**: it would write outside the
repository's root.

**Question 3's program on Linux with the compiler** (the same container, `rt-net`, `hero_net.c` empty,
`tls.hero` binding `hero_tls_last_error`): build **1**, **17** `error[ffi_layer_unbuilt]` for one cause,
one per name of `hero_net.h` the link missed, each told as a name *of the layer's members
`platform/hero_audio.c` names* (3), `platform/hero_stream_net.c` (8) or `platform/hero_tls.c` (6),
never `hero_net`, each with the note *a name only a member of another target defines leaves its link
short on this one*, false here (`grep -oE` over `.tmp/q2/out-linux/tls-net-gone.err`). It is today's
code reading (b′)'s input, not the compiler-engineer's route, which tells a left-out member at the link
(compiler-engineer.md § 2); the count is what that route must bring to one.

## 7. A library of the program's own calls a member's name (this Mac by the first instance, files dated 01:56 to 01:57 by `ls -la`; Linux arm64 02:09)

Panel 260's R3 lets a group say `layer` before `link`: the program's own library is compiled against
the layer and calls it. `.tmp/q7/`: `foo.c` (`#include "hero_printing.h"`, `foo_answer` returns `100 +
hero_printing_last_error()`), compiled against the tree's real header and accepted by clang on both
machines; `libfoo.a` and `libswap.a` (the latter defining `hero_printing_last_error` to return 42) in
`lib/`, their headers in `inc/`; `foo.hero` binds `foo_answer` through `extern "foo.h" layer link "foo"`
and `swap_answer` through `extern "swap.h" link "swap"`, and binds no name of the layer itself. Built
with `--include inc --library lib` (`run.sh`; on Linux `linux.sh`, the same folders, stage 3 in
`p272-ffi-linux`).

| machine | runtime | build | run |
|---|---|---|---|
| this Mac, ld64 | tree | **0** | **0, `foo: 142 swap: 7`** |
| this Mac | gone | 0 | 0, `foo: 142` |
| Linux arm64, GNU ld | tree | **0** | **0, `foo: 142`** |
| Linux arm64 | gone | 0 | 0, `foo: 142` |

`nm` of the two libraries against the names the layer's headers declare (a grep of `hero_*(` over
`runtime/hero_*.h` and `runtime/platform/*.h`, 1,150 names, an approximation of
`layer_bound.declared_names`): `libswap.a` defines one, `libfoo.a` references one, the same
`hero_printing_last_error`. **A wrong value at exit 0 today, with the layer's member present, on both
machines.** On this Mac the kept whole probe even recorded it, `dup hero_printing_last_error
.../lib/libswap.a[2](swap.o)|.../build/layer-3f0ac97103a897a6-0074edbb77cf329a.a[15](hero_printing.o)`
(`.tmp/q7/build/supplied-08d6726f175a2546.txt:218`), and nothing judged it: `layer_whole` and
`whole_found` skip a duplicate with fewer than two libraries the program names
(`supplied_judged.hero:244`, `:124`), and the layer's archive is not one. On Linux the name was never
traced (`.tmp/q7/out-linux/trace-rows.txt`: `foo_answer` and `swap_answer` alone), since `traced`
(`supplied.hero:119-143`) holds the bound names, the names bindings reach, the runtime's needs and the
taken members' needs, and **not the names a member defines that a group's library calls**.

**This predates (b′) and (b′) does not move it** (the four rows agree), so it is no ground of a veto on
the proposal. It is a hole in design.md §4.19's rule of panel 239 (*a linked program holds one
definition of a C name*, :2903): its own *what is not refused* (:2933-2937, defect 2375, static FFmpeg's
identical copies) names *a name no group binds ... defined by two libraries the program names and
needed by a third*, and here one of the two definitions is the layer's own, which the group that needs
it declared it is compiled against. **design.md does not cover this shape**; whether defect 2375's
ruling reaches it is a question for the coordinator to file, `blocking` by the class rules' *a wrong
value* if it does not. It bears on (b′) in one way: with the member left out, the one trace of it on
Darwin, the `dup` row, is gone (the `rt-gone` build keeps none, `.tmp/q7/build/supplied-57f981a6244227c2.txt`).

## 8. The C-level check that refuses both, and what it costs

The brief's question 2 asks what C-level check refuses the substitution before the link. **Not a check
of the left-out member's names alone**: on the refusing machine it has no object, and § 3 measured that
a header does not name its definer (141 of Linux arm64's 225 member-to-member names declared by a
shared arm header). **The set is every name a header of the layer declares** (`layer_bound.declared_names`,
`layer_bound.hero:319`), and the rule one line: **a name a header of the layer declares is the layer's;
supplied by any file but the layer's archive and the runtime, the build stops, both files named**, the
binding's own `ffi_defined_elsewhere` where a group binds it, and where a member was left out, the member
and clang's words beside it. In the code that is two changes, neither built here: `platform_kept` never
drops a marker for a declared name (§ 2b), and `traced` adds the declared names any input of the line
references (§ 7; on Apple's linker the map already lists every name, on GNU ld and lld one
`--trace-symbol` each, `supplied_probe.hero:255-268`, or the named libraries' own `nm -u` read first,
which found the one name of § 7 in two commands). What a binding author writes under it: nothing new.
`foo.c` stays as it is and compiles against the real header as before; a library that must define a name
the layer declares is the one that changes, as `ffi_defined_elsewhere`'s note already tells it
(`objcopy --localize-symbol`, `nmedit -R`, `-fvisibility=hidden`). No layout, ownership or `str` crosses
the boundary differently; **(b′) and (g) break no C ABI** (§§ 4 and 5).

## 9. Containers, and what was not run

`p272-ffi-linux` was the one container of mine after the restart; stopped and removed at the end of
this report (below). Unrun, each said where it bears: the substitution of § 2b on this Mac with the
library in a folder the platform searches by itself (outside the root); anything on the Windows box
(§ 3); the compiler-engineer's built route against § 2b's program (its copy is not mine to enter;
prediction below); § 5's byte-for-byte archive under (g), which is not built.

## 10. Verdict (written 02:12, `date`)

- `verdict`: **veto**, on the ground my brief names, *a link that can take another definition than the
  member a program binds*, and lifted by condition 1 alone. Not on the ABI: (b′) and (g) change no
  layout, ownership, `str` or refcount at the boundary, and a binding's C is the same text (§§ 4, 5, 8).
- `section`: design.md §4.19, :2902-2903, *a function a group binds is called from its own library, in
  every module and every order of the modules, or the program is refused* (panel 239's R1); and §1.12's
  *boundary that is complete and defended*. design.md does not cover § 7's shape (one of two definitions
  the layer's own); said there.
- `experiment`: the binding C a program's own library writes under panel 260's R3, `foo.c` including
  the tree's real `hero_printing.h`, and a squatting `swap.c`: **clang accepted both** on this Mac (Apple
  clang 21.0.0) and in Linux arm64 (Debian clang 22.1.8). Beside it, the 44 members alone under eight
  word sets on eleven machine configurations (§ 1: 0 refusals of 352 on every supported one), the link
  matrices of §§ 2 to 5 in C alone, and the compiler at the tree's key on both machines: § 2b's program
  **refused with the member present and built, printing 42 at exit 0, with it absent**, three placements.
- `argument`: (b′) acts on a class I measured empty on every supported machine (§ 1), and where it acts
  it changes a verdict the FFI already owns. The compiler refuses `libswap` supplying a name a `layer`
  group binds because the platform probe answers the layer's member; with that member left out the probe
  answers nothing, and `platform_kept`, written for glibc's `fabs`, drops the refusal: a wrong value at
  exit 0, on Linux, from the platform's own folders, static and shared (§ 2b). The proposal's telling
  fires only where a link *misses* a name; here nothing is missed. A rule that leaves a member out must
  first make its names un-suppliable.
- `prediction`: at the step of M-homed-issues that lands (b′), panel 266's `swap.hero` built in
  `heroes-linux-arm64` against a runtime copy whose `hero_printing.c` carries a planted `#error`, with
  `libswap.a` in `/usr/local/lib` and its header in `/usr/local/include`, **exits non-zero and writes no
  binary**; falsified if it exits 0 and the binary prints `printing: 42`. Checkable sooner: the
  compiler-engineer's stage 1 route as reported (compiler-engineer.md § 2, no change to
  `supplied_judged.hero` named) **exits 0 and prints 42** on that run, since its omission reaches the
  same `platform_kept`; falsified if it refuses.
- `condition`: the veto is lifted when the route's landing carries, in the same commit series:
  1. **A name a header of the layer declares is never one definition either way**: `platform_kept`
     keeps the refusal for every name `layer_bound.declared_names` holds, and § 2b's program, the member
     refused, is refused on Linux arm64, run in the container before the landing (the prediction), with
     a compiler test that reaches `platform_kept` with a declared name and an empty platform answer.
  2. **Told once, naming the left-out member**: § 2b's 17 `ffi_layer_unbuilt` for one cause become one
     refusal at exit 2 naming `hero_net` and clang's words, never the caller and never *another target*;
     a name tied to one member only where one member was left out, every left-out member listed
     otherwise (§ 3).
  3. **The project's own bug stays red on every leg**, MSVC's included (the compiler-engineer's
     `linked_program` assertion), and **Rule 7 gains the build's `-Werror=` set** (`flags()`), since § 1's
     `hero_serial` on musl is a member the dialect words accept and the build's words refuse.
  4. **(g)'s archive is today's archive to a linker**: one object per member under `hero_<m>.o`, one
     index, `layer.hero:554`'s two cold builds byte-equal (§ 5).
  What would change the verdict to approve with no veto: condition 1 landed and run. To object rather
  than veto: a reading of design.md §4.19 that a `layer` group's bound name is not *a function a group
  binds* (I found none; :2915-2916 names *a group naming no library, the C library's* as bound).
  Beside the proposal, for the coordinator to file by class (I write nothing on GitHub): § 7's shape,
  a group's library reaching another library's definition of a layer name at exit 0 today on both
  machines (the trace's `dup` row recorded and unjudged on Darwin); and § 6's silent half of a foreign
  C-library header on `CPATH`, whose robust closure, refusing it for a member as for the runtime's
  opening, also takes that instance out of (b′)'s class.

Files: this report; the seat's scratch under
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-ffi-pragmatist/.tmp/` (`q1/` the member
compiles per machine, `q2/` the C-alone links, the Mac and Linux compiler runs and `out-linux/`, `q3/`
the edge counts and the probe, `q6/` the foreign `termios.h`, `q7/` the library shape and its Linux
run).

**Closed 02:12:48** (`date`): the libraries § 2b put in the container's system folders removed, then
`p272-ffi-linux` stopped and removed (`docker stop`, `docker rm`); `docker ps -a` then lists no container
of mine (`p272-ce-linux`, `b-rebel-2680`, `k-scram-2630` and the exited `b40-linux-gtk` are other
seats' and lanes'). Nothing written outside the repository's root; no paid run; nothing on GitHub.
