# Panel 266, ffi-pragmatist: report (written as it went, 2026-12-03)

Seat: the C boundary (design.md §1.11, §4.19). Copy: `.claude/worktrees/p266-ffi-pragmatist`
at `a35d46626`. Container: `p266-ffi`, from `heroes-linux-gtk:arm64` (Debian 13.8 trixie, clang
19.1.7, gcc 14), the tree put in by `git archive` (seed, runtime, compiler, the two programs),
never mounted.

## 1. Question 1: does a real `libcups2-dev` trip the asserts? Run: no.

Commands, in the container, compiler built from the seed (`clang -I runtime seed/heroes.c
runtime/runtime.c -o heroes`, exit 0, `sources 6b0849574984312f`):

- **Without CUPS headers** (`/usr/include/cups` absent): the clock program
  (`tests/golden/run/the-platform-layer-clock-never-goes-back.hero`) build exit 0, run exit 0
  (*the clock reads: true*); the printing program
  (`tests/golden/run/a-program-taking-the-printing-member-links-at-every-level.hero`) build exit
  0, run exit 0 (*printing: 0*).
- **`apt-get install libcups2-dev`**: Debian's `2.4.10-3+deb13u2` (arm64), `CUPS_VERSION 2.0410`.
  Trixie offers no `libcups3-dev` (`apt-cache policy`, `apt-cache search libcups`).
- **Same two builds again**: both build exit 0, run exit 0. Not the cache: the archive built
  after the install (20:22:28, the package's `.list` written 20:22:20) has a new key, and its
  reach record `build/layer-517c626323077f86.deps.txt` lists `/usr/include/cups/cups.h`,
  `ipp.h`, `http.h` (line 1114 on); the archive before the install had another key and no
  `cups` row.
- **The member compiled directly** with `compiler/cli/flags.hero`'s words (lines 135-155):
  `-O0` exit 0, `-O2` exit 0, zero warnings each; `-fsanitize=address,undefined` exit 0;
  `heroes run` (`-O2`) of the printing program exit 0. `-E` shows `cups_dest_t` 38 times, so the
  asserts were evaluated, not skipped.

So on Debian trixie arm64 the class's trigger is **not** a real libcups2 header: the seven
asserts hold against CUPS 2.4.10. The trigger stays what the shared brief says: a header that
is present and disagrees, or a broken one (the issue's reproduction plants an `#error`).

## 2. Route (e): two C forms, compiled; (e1) is sound, (e2) is not

The C is in my copy, `build/p266/e/` (untracked): `hero_printing_cups.h`, the member's five CUPS
records AND its table of the 34 `dlsym`'d functions in one header, every CUPS type spelled
through a `HERO_CUPS_*` macro (defaults `void`, `int`, `hero_cups_*`), plus one X-macro list
`HERO_CUPS_FUNCTIONS(X)` of slot and name that the loader and the check both read;
`member_e1.c`, the member's head under (e1), which reads no `cups.h`; `check_cups.c`, the (e1)
check, which includes `<cups/cups.h>` unconditionally, re-spells the same table with CUPS's
types, and holds the seven existing asserts, the four enumerations the member spells `int` to
`int` (`__builtin_types_compatible_p`), and **each of the 34 slots to `__typeof__(&cupsFn)`**;
`member_e2.c`, (e2), the mismatch folded into a constant `HERO_CUPS_AGREES`. All compiled with
`compiler/cli/flags.hero`'s words plus `-Werror` (`run_e1.sh`, `run_e2.sh`).

**Run on this Mac, Apple clang, SDK CUPS 2.3.4** (planted headers put first by `-isystem`, as a
`/usr/local/include` one would be):

| header | status quo member | (e1) member | (e1) check, suite only | (e2) member |
|---|---|---|---|---|
| real (SDK 2.3.4) | 0 | 0 | 0 | 0, agrees=1 |
| broken, `#error` (the issue's reproduction) | 1 | **0** | 1 | **1** |
| disagrees (`size_t num_options`, libcups 3's spelling) | 1 | **0** | 1 | 0, **agrees=0** |

**And the check's falsifiers**, mutants of the header compiled with `check_cups.c`: `get_option`'s
count `long`, `write_request_data`'s length `int`, `cups_dest_t.num_options` `size_t`,
`ipp_delete` taking an attribute: **each refused**, exit 1, the slot named
(`...is not the member's slot`). **The same `long` planted in the tree's real member compiles
at exit 0 against the same real `cups.h`** (`build/p266/sq/`): today the seven asserts hold
five layouts and nine numbers, and **not one of the 34 function types the member calls through
is held to anything, on any platform**. That is a binding verified less than an `extern` group
is (design.md §4.19: *the C compiler sees the real header*).

**(e2) is unsound and does not repair the defect.** It still includes the machine's `cups.h`,
so the issue's own reproduction (a broken header) still stops every layer program: exit 1. And
where the header disagrees it compiles and makes the binary answer `HERO_PRINTING_UNSUPPORTED`
**on every machine it later runs on**, decided by the BUILD machine's header, which says nothing
about the run machine's `libcups.so.2`; the project's own bug (a wrong copy) becomes a silent
run-time "no printing" instead of a refusal. It hides a real layout change from the CI wherever
no CI check tells *unsupported* from *no printers* (the CI's runners have no printer); a fail-open
on the project's bug, which my seat cannot approve.

**(e1) is sound, on one condition.** The ABI the member binds is the SONAME's, not the
header's: it `dlopen`s `libcups.so.2` (`/usr/lib/libcups.2.dylib` on macOS), and CUPS cannot
change `cups_dest_t` or a function's type under that SONAME without breaking every binary
already linked to it; libcups 3 is `libcups.so.3`, which this member never opens. So the build
machine's header is the wrong thing to ask on a user's build, and the right thing to ask ONCE,
where the project's own copy is judged: the `runtime` suite, on each CI leg. **The condition**:
today `ci.yml` installs no CUPS development package (`grep -n cups .github/workflows/ci.yml`:
nothing), so on both Linux legs the status quo's asserts are evaluated **nowhere the project
runs**, only on a user's machine that happens to carry `libcups2-dev`. (e1) is sound only with
`libcups2-dev` installed on the Linux legs and the suite's check RED, not skipped, where a CI leg
lacks the header; on macOS the SDK always has it.

**Run again on Linux arm64** (`p266-ffi`, Debian clang 19.1.7, real `libcups2-dev` 2.4.10): the
same table, cell for cell; `check_cups.c` holds all 34 function types and the layouts to CUPS
2.4.10 as to Apple's 2.3.4.

**And the whole chain, the issue's own shape** (a `cups.h` in a system directory, not an `#error`
in the member as the shared brief's reproduction planted): `/usr/local/include/cups/cups.h`
written broken, then disagreeing; the clock program built with the tree's runtime and with a
copy whose `hero_printing.c` lost lines 1865-1877 (the `__has_include` block, (e1)'s member):

| planted `/usr/local/include/cups/cups.h` | tree's runtime | (e1) runtime |
|---|---|---|
| broken (`#error`) | **exit 2**, *internal error: the platform layer did not compile*, clang at `/usr/local/include/cups/cups.h:1:2` | exit 0, *the clock reads: true* |
| disagrees (`size_t num_options`) | **exit 2**, same, clang at **`runtime/platform/hero_printing.c:1870:16`** | exit 0, *the clock reads: true* |

**A fact for route (h)**: where the header disagrees, clang stops INSIDE the runtime's own text
(the `_Static_assert` line), so (h)'s rule *inside the runtime's text, the compiler's bug* tells
a machine's header as an internal error. (h) alone misreads this defect's main shape.

## 1, continued: libcups 3, and three more systems' CUPS 2

Images pulled (the author's leave of 2026-12-03), each its own container, removed after:
`debian:sid` (210 MB), `fedora:latest` (Fedora 45, 293 MB), `ubuntu:26.04` (26.04.1 LTS, the CI's
Linux legs' release, 181 MB), `alpine:latest` (3.24.4, 13.6 MB), all arm64.

- **`libcups3-dev` is packaged by none of them**: trixie and sid (`apt-cache policy`: no
  candidate), Ubuntu 26.04 (`apt-cache policy`: none; `apt-get download` exit 100), Fedora 45
  (`dnf repoquery --available libcups3-devel`: nothing). So question 1's libcups 3 half is
  **unrunnable on a packaged header** today; the planted `size_t num_options` header above is
  its stand-in, and it trips the asserts (status quo exit 1). Whether a future `libcups3-dev`
  puts its header at `<cups/cups.h>` or under its own folder is unrun; the member would not
  `dlopen` its `libcups.so.3` either way.
- **Every packaged CUPS 2 header agrees**: the tree's member and `check_cups.c` both exit 0
  against sid's 2.4.20 (clang 23.1.7), Fedora's 2.4.19 (clang 23.1.6) and Ubuntu 26.04's 2.4.16
  (clang 21.1.8); Ubuntu's leg repeated the whole broken / disagrees table, cell for cell.

So on five CUPS headers (Apple 2.3.4, Debian 2.4.10 and 2.4.20, Ubuntu 2.4.16, Fedora 2.4.19)
no real header trips the asserts. **The class's real trigger is a header that is broken or
foreign at `<cups/cups.h>`** (a hand install, a `/usr/local` leftover, a future libcups 3 at the
old path), never a distribution's own. That makes it rare and also unfixable by the user: the
program in front of them does not print.

## 4. Other members whose headers vary (run)

- **Debian/Ubuntu**: `linux/memfd.h` and `linux/stat.h` belong to `linux-libc-dev`, which
  `libc6-dev` **Depends** on (`apt-cache depends libc6-dev`); `sys/random.h` is `libc6-dev`'s
  own (`dpkg -S`). **Fedora 45**: `kernel-headers` provides both `linux/*.h`, and `glibc-devel`
  requires `kernel-headers >= 3.2`; `sys/random.h` is `glibc-devel`'s (`rpm -q --whatprovides`,
  `--requires`). So on a supported glibc Linux a machine that can compile `stdio.h` has all
  three: their only failure mode is the same as for any libc header, broken, and the runtime's
  own compile shares that fate with them.
- **Alpine 3.24 (musl), no `linux-headers` package**: `hero_syslog.c` refused, *'linux/memfd.h'
  file not found*; `hero_disk.c` refused, *'linux/stat.h' file not found*; `hero_sys.c` and
  `hero_printing.c` compile. But the RUNTIME itself does not compile there
  (`runtime/parts/sigjump.c:189`, `dladdr1` is glibc's), so on Alpine every program fails, not
  only layer ones: the class's *missing header* shape exists on a real system, behind a wall
  this class is not. Alpine is no CI leg.
- `hero_acl.c`'s `sys/acl.h` and `uuid/uuid.h` (libacl's and libuuid's on Linux) stand under
  `#if defined(__APPLE__)` (lines 53-57): Linux never reads them. Every global a Linux member
  defines starts with `hero_` (`nm -g --defined-only` over the 43 objects of the container's
  archive: none other), so a member missing from an archive cannot be silently replaced by a
  C library's symbol of the same name.

- **The only optional library's header a member includes is `cups/cups.h`**: `grep -hoE '#\s*include\s*<[^>]+>'` over `runtime/platform/*.c *.h`, filtered for gtk, glib, gio, pulse, sql, odbc, secret, dbus, systemd, curl, ssl and cups, prints that one line; GTK, ODBC, PulseAudio and libsecret are `dlopen`ed with no header. So after (e1) no member reads a header that a supported system's optional package decides.

## 5. Question 5: a Swift member `swiftc` refuses (run on this Mac)

The production path, `layer_reach.for_build` (`compiler/cli/layer_reach.hero:62-76`), passes
`layer.archive` only the Swift members the program's headers reach (`reached`, line 110); every
C member is compiled for every program that says `layer`. A `swiftc` refusal returns code
`clang` (`layer_swift.hero:254`) and is told as the C one is. Planted `let p266Planted: Int =
"not an int"` in a runtime copy's `hero_crypto_cryptokit.swift`, `HEROES_RUNTIME=<copy>`: the
clock program (`hero_time.h`) **build exit 0**; the crypto program
(`a-program-taking-the-crypto-member-links-at-every-level.hero`) **exit 2**, *internal error:
the platform layer did not compile*, swiftc at the planted line. **So the Swift member is the
same class in its telling and already route (a) in its reach**: the layer already scopes the
members it compiles by reach for Swift, and does not for C. That precedent is the tree's own.

## 3 and 6. What the existing maps miss for route (b)'s link-time telling

**The linker's report is read; that is not where (b) breaks.** `link_report.references` already
reads GNU ld (an archive member's `in function` reference and a `.data` reference from a static
initialiser), ld64's `referenced from:`, ld.lld's `undefined symbol:` and `undefined reference:`,
lld-link's, and `link.exe`'s `LNK2019` and `LNK2001`, which is the data reference with no function
(its own tests, `link_report.hero:281-298`; read, not run here; `link.exe` unrunnable without the
paid box). And the links (b) relies on cannot succeed in silence: **no weak reference into a
member** (`grep weak` over `runtime/platform/`: the only `weak` attributes are the runtime's own
`parts/sigfiber.c:99-101` and `parts/calls.c:148`), **no lookup of a `hero_` name by
`dlsym`/`GetProcAddress`**, and **every global a member defines is `hero_`-prefixed** (`nm`,
above). `-rdynamic` exports what is linked and pulls in no archive member, so it changes nothing.
The CI's `--whole-archive`/`-all_load` guard (`layer_reach.hero:332`) links every member that
EXISTS, so under (b) a refused member is absent there too, with no word.

**Member-to-member calls are real and many**: `nm -u` against `nm -g --defined-only` over the 43
objects of the Linux arm64 archive (`build/p266/edges-linux.tsv`): **283 references from one
member to a name another defines, 223 distinct names**, among them `hero_ui_print_gtk` →
`hero_printing` (`hero_printing_media`), `hero_ui` → `hero_ui_gtk` (98), `hero_tls` →
`hero_net` (12). Under (b), a refused `hero_printing.c` leaves a GTK program that prints with a
link short of `hero_printing_media`, referenced from INSIDE the archive, not from the program.
`told` reaches it (`layer_bound.declared_names` maps every `.h` of the layer, internal ones
included), and hands it to `why_unbuilt`.

**`why_unbuilt` then tells a false cause, run** (`compiler/p266_probe.hero` in my copy, kept since at `build/p266/p266_probe.hero`, run with
the seed's compiler, target set to `aarch64-unknown-linux-gnu`, never committed):

- `hero_printing_media`: *of the layer's members `platform/hero_printing.c` names it, and the
  object this target builds of it ... defines it nowhere*. Under (b) that object was never built;
  clang refused it on the machine's `cups.h`. **A false cause, for every refused member.**
- `hero_ui_arm_absent` and `hero_ui_arm_accessible_name`: it names **`platform/hero_ui.c`**; the
  definer on Linux is `hero_ui_gtk.c`. `hero_audio_arm_beep`: **`hero_audio.c`**; the definer is
  `hero_audio_pulse.c`. `hero_stream_close`: **`hero_audio.c`**; the definer is `hero_stream.c`.
  **The wrong member**: `why_unbuilt` returns the first member, in `runtime.c`'s order, whose
  TEXT names the word (`c_words.used`), and a caller listed before its callee names it first.

**Over all 223 names, run** (the same probe, the names a list literal, `build/p266/probe-all.tsv`
joined to `nm`'s definers by `build/p266/join.sh`): `declared_names` maps **all 223** to a header
of the layer, so `told` hands every one to `why_unbuilt`; it names the definer for **76** and
**another member for 147** (98 `hero_ui_gtk` names told as `hero_ui.c`'s, 9 `hero_audio_pulse`
as `hero_audio.c`'s, 6 `hero_net` and 5 `hero_stream` as `hero_audio.c`'s, and so on). A grep
imitating the walk said 75 and 148; the two names it got wrong are why the probe, not the grep,
is the number. **Question 6's answer: yes.** Under (b), `why_unbuilt` tells a false cause for
every refused member (*the object this target builds ... defines it nowhere*), and for 147 of
the 223 names a member calls across the archive it names the wrong member. Neither map knows a
member was refused; (b) needs the refused record read first and the definer found from the
objects' defined symbols (`nm`), as this probe's join did, never from the first text that
names the word.

**Question 2 for (b), read, not run**: the reach is ONE clang run over the 43 members, and it is
*absent where an input did not preprocess* (`reached_each.hero:35-48`; `layer.hero:83-93`
serves nothing warm without it). A broken `cups.h` (`#error`) fails the preprocessing, so under
(b) as the reach stands **every layer build on that machine compiles all 43 members cold**,
until the header is repaired; the key that would re-ask only the refused member is a per-member
reach, which does not exist. Its cost is unrun.

## Verdict

- **verdict**: **adopt with conditions** (e1), as this defect's repair, with (c)'s telling for
  what remains; **veto (e2)**; **object to (b)** as it stands. No route breaks the C ABI: no
  value's layout, ownership or `str`'s NUL changes in any of them.
- **section**: design.md §4.19 (*the C compiler sees the real header*; *a header's own code
  fails closed*, panel 245's R1) and §1.11 (the layer is the door; a program that does not print
  must not pay for printing's header).
- **experiment**: `build/p266/e/` in my copy: `hero_printing_cups.h`, `check_cups.c`,
  `member_e1.c`, `member_e2.c`, compiled under `flags.hero`'s words plus `-Werror` against six
  real CUPS headers (Apple 2.3.4, Debian 2.4.10 and 2.4.20, Ubuntu 26.04's 2.4.16, Fedora 45's
  2.4.19), all accepted, and two planted ones; four planted mistakes in the table, all refused;
  the full build chain on Linux arm64 with a planted `/usr/local/include/cups/cups.h`: tree exit 2,
  (e1) exit 0.
- **argument**: The member binds `libcups.so.2`'s ABI, fixed by its SONAME, so a user's build
  header is the wrong judge and the CI the right one. (e1) removes the layer's only
  `__has_include`, so no packaged system's header can stop a layer program, and it adds the 34
  function types nobody verifies today. (e2) still fails the issue's own reproduction and turns a
  wrong copy into a silent *unsupported* on every machine: a binding error that fails open,
  which §4.19 refuses. (b) is safe at the link (no weak references, no `dlsym` of `hero_` names,
  every global prefixed `hero_`) but `why_unbuilt` tells a false cause for every refused member and names the wrong member for 147 of 223 cross-member names, measured.
- **conditions**: (1) `libcups2-dev` installed on both Linux CI legs, and `check_cups.c` compiled
  by the `runtime` suite on every Darwin and Linux leg, **red where the header is missing on a
  CI leg**, never a skip; (2) the loader and the check read one X-macro list, so neither names a
  function the other does not; (3) whatever telling is adopted for a member clang refuses never
  decides *machine or compiler* by where clang stopped (route (h) misreads the `_Static_assert`
  shape, measured); (4) if (b) is adopted at all, `why_unbuilt` finds the definer from the
  objects' defined symbols or the refused record, never the first text naming the word.
- **prediction**: with (e1) landed and condition 1 in place, the first CI run of the batch
  that lands it reads `check_cups.c` green on Darwin arm64, Linux x86-64 and Linux arm64. On
  Linux arm64 (Ubuntu 26.04), the clock program then builds at exit 0 with a broken
  `/usr/local/include/cups/cups.h` planted. Checkable at that batch's push; Linux x86-64 is
  unrun here.
- **what would change it**: a packaged distribution whose `libcups.so.2` differs from its own
  `cups.h` (the SONAME argument would fall, and the check would have to run on the build
  machine again); or a member besides `hero_printing.c` found reading an optional header (then
  (e1) repairs one member, not the class, and (a) or (c) carries more weight).
