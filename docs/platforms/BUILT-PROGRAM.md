# What a built program needs where it runs, read from the binary

Feature 1080's measurements, and the commands that take them again. A binary `heroes build` writes
needs, on the machine that runs it, the libraries its link names and a system at least as new as its
floor: the oldest macOS its load commands claim, the newest glibc symbol version it asks for. Both are
read from the binary itself, never from the machine that built it. `heroes build` compiles at `-O2`
since feature 1080 (panel 270's R6, ratified by the author's reading of 2026-12-10), `-O0` where an
author debugs; the readings below are the same at both levels.

## The commands

| platform | the libraries | the floor |
|---|---|---|
| macOS | `otool -L <binary>` | `otool -l <binary> \| grep -A4 LC_BUILD_VERSION`, its `minos` line |
| Linux | `ldd <binary>`, or `readelf -d <binary> \| grep NEEDED` where `ldd` must not run it | `objdump -T <binary> \| grep -o 'GLIBC_[0-9.]*' \| sort -V \| tail -1` |
| Windows | `llvm-objdump -p <binary>.exe`, its `DLL Name` lines | the same command's `MajorSubsystemVersion`, which claims less than the imports ask |

## macOS, measured 2026-12-21

On this Mac, macOS 27.2.1 on arm64, Apple clang 21.0.0, SDK 27.2, with the tree's compiler at
`61f0944e0` (`sources 7054be7c6f54261f`):

- **A program that binds nothing** (`print("hello")`) built at `-O2` and at `-O0`, and the compiler
  itself, each name `/usr/lib/libSystem.B.dylib` and nothing else. So a Heroes binary carries no
  sidecar, as feature 1080's first reading found on 2026-09-10.
- **Its floor is the build machine's** where `MACOSX_DEPLOYMENT_TARGET` is unset: `minos 27.2`,
  the SDK's version, for all three. With the variable at `13.0` the same program says `minos 13.0`.
  clang reads the variable, and `swiftc` is handed the same number (`compiler/cli/macos_floor.hero`,
  `compiler/cli/swift_floor.hero`; defect 3220).
- **A program that binds a library names it**: `examples/sqlite` built with the variable at `14.0`
  names `/usr/lib/libsqlite3.dylib`, the system's, and says `minos 14.0`; `examples/raylib` names
  `/opt/homebrew/opt/raylib/lib/libraylib.620.dylib`, and its link prints, through `heroes build`,
  at exit 0: `ld: warning: building for macOS-14.0, but linking with dylib
  '/opt/homebrew/opt/raylib/lib/libraylib.620.dylib' which was built for newer version 27.0`.
  Homebrew's libraries on this Mac say `minos 27.0` (`otool -l` of `libSDL2-2.0.0.dylib` too), so
  such a binary needs macOS 27.0 whatever its own `minos` says.
- **No static binary**: macOS ships no static libc (design.md §3.1).

**Still open, panel 270's R6 second bullet**: *a floor stated, one number, that does not move with the
build machine*. Where the variable is unset the floor is still the SDK's. The reading above is why the
number is not set here: a stated floor below the build machine's makes every link against a library
built for that machine warn, and the binary's `minos` then claims a macOS its libraries do not run
on. Which floor a build states where it links such a library is a question put to the coordinator on
2026-12-21, unrun as a resolution.

**Answered 2026-12-22 by the author's (a) on decision 3337**: the stated floor binds what Heroes
compiles, and a link raises its floor to the newest macOS a file it links says
(`compiler/cli/link_floor.hero`). The link runs at the stated floor with Apple's map. Each file the map
names is read for its macOS from its own bytes (`compiler/cli/macho_minos.hero`, a version 5 text stub
by `compiler/cli/tbd_minos.hero`). Where one is newer, the link runs again at the newest, and one line
on stderr names each such file and its macOS. Measured on this Mac that morning, with the variable at
`14.0` and `-O2`, `examples/raylib` builds at exit 0 and prints this one line:

```
note: the program is linked for macOS 27.0, not 14.0, the macOS this build compiles for: `/opt/homebrew/Cellar/raylib/6.2/lib/libraylib.dylib` is built for macOS 27.0, so no older macOS loads it; a build of it for macOS 14.0 or older keeps 14.0
```

ld warns nothing, the binary says `minos 27.0`, and it prints its expectation at exit 0. The same
build by the compiler before the change says `minos 14.0` under ld's warning. A program whose
libraries are all older than the stated floor keeps that floor and is told nothing.

**The number is 14.0 since 2026-12-22** (feature 1080, panel 270's R6; `STATED` in
`compiler/cli/macos_floor.hero`), where `MACOSX_DEPLOYMENT_TARGET` is unset or empty. It is the newest
macOS a member of the platform layer needs, read that day by compiling each member at fourteen floors
from 11.0 to 27.3 (macOS 27.2.1, SDK 27.3, Apple clang 21.0.0, Swift 6.4.4):

| member | oldest macOS it compiles for, arm64 | what stops it below |
|---|---|---|
| the 44 members in C, and `runtime.c` | 11.0 | nothing; what is newer is guarded in `hero_proc.c` and `hero_tls.c` |
| `hero_crypto_cryptokit`, `hero_ui_appkit_dialogs`, `hero_ui_appkit_print`, `hero_ui_appkit_system` | 11.0 | nothing |
| `hero_ui_appkit` | 14.0 | `NSApp.activate()`, `inactiveSchedulingPolicy` |
| `hero_ui_appkit_windows` | 14.0 | `NSApp.activate()` |

The Swift members read the same on x86-64. The C ones compile there at no floor, the runtime refusing
Darwin x86-64 (feature 3172), and no error of theirs is of a macOS.

Read by `otool -l` on this Mac the same evening, with a compiler that states the number:

- a program that binds nothing says `minos 14.0` at `-O0` and `-O2`, with the variable unset and
  empty, under the 27.3 SDK and the 26.5 one, and with clang 22.1.8; so does one that reaches the
  AppKit members, and so does `examples/sqlite`;
- the author's variable still decides: `13.0` gives 13.0, `28.0`, newer than the SDK, gives 28.0, and
  `10.9` gives 11.0, the first macOS of an arm64 Mac;
- `examples/raylib` and `examples/sdl` are raised to 27.0 by Homebrew's libraries, each in its one
  line, with no variable to set;
- a program whose groups reach a name newer than the floor is built for that name's macOS and told so
  in one line, or refused where the variable names an older one (defect 3383): `strchrnul` gives
  15.4.

**The compiler built from the seed is not held to it.** The one clang line reads no Heroes constant, so
its `minos` is clang's own choice: 27.2 on this Mac.

**Correction, 2026-12-22, to the reading of 2026-12-21**: with the variable unset clang's own floor is
the older of the SDK's version and the macOS of the machine, not the SDK's version. Under SDK 27.3 on
macOS 27.2.1 its triple says 27.2, and under SDK 26.5 it says 26.5.

## Linux arm64, measured 2026-12-21

In the `heroes-linux-arm64` image (Debian 13, glibc 2.41, Debian clang 22.1.8), the compiler built
there from the seed with the one clang line (`sources 6a6f271f7d98b0d9`):

- **A program that binds nothing** built at `-O2` and at `-O0`, and the compiler itself, each need
  `libgcc_s.so.1`, `libc.so.6` and the loader `ld-linux-aarch64.so.1` (`ldd`), and nothing else.
- **Their floor is glibc 2.34**: the newest version `objdump -T` names, asked by `__libc_start_main`,
  `dlopen`, `dladdr`, `pthread_create` and the other calls glibc 2.34 moved into `libc.so.6`; `stat`,
  `lstat` and `fstat` ask 2.33, `pthread_getattr_np` and `pthread_sigmask` 2.32.
- **On an older glibc the loader refuses it** and nothing of the program runs: in `debian:bullseye`
  (glibc 2.31) the `-O2` binary exits 1 with three lines, one a version,
  ``./hello-o2: /lib/aarch64-linux-gnu/libc.so.6: version `GLIBC_2.33' not found (required by
  ./hello-o2)``, then `GLIBC_2.32` and `GLIBC_2.34`. In `ubuntu:22.04` (glibc 2.35) it prints `hello`
  at exit 0.
- **Built from the seed, the floor is the building machine's glibc** (panel 270's R4): a channel builds
  `heroes` and the programs it builds on the machine that runs them, so this floor binds only a binary
  carried to another machine.
- **No static binary as a channel's need** (panel 270's R4): a static binary cannot `dlopen` OpenSSL,
  which the platform layer opens at run time, and the runtime against musl is task 3158's.

**Unrun on arm64**: whether a program whose groups reach the platform layer names more than these three
libraries at link. On x86-64 it does not, below.

## Linux x86-64, measured 2026-12-23

In the `heroes-linux` image (Debian 13, glibc 2.41, Debian clang 22.1.8), under Rosetta on an arm64 Mac,
the compiler built there from the seed with the one clang line (`sources 6a6f271f7d98b0d9`). **No CI job
runs these commands**: this page said until that day that the CI's leg reads them, and no workflow holds
`ldd` or `objdump`. The container is where they are read.

- **A program that binds nothing** at `-O2` (732,296 bytes) and at `-O0` (878,136), and the compiler
  itself, each need `libgcc_s.so.1`, `libc.so.6` and the loader `ld-linux-x86-64.so.2`, and nothing else.
- **Their floor is glibc 2.34**, as on arm64 and by the same calls.
- **A program that reaches the platform layer names the same three**: the net, crypto, TLS and ui members'
  programs of `tests/golden/run/`, at `-O0`, and their floor is 2.34 too. The layer opens OpenSSL, GTK and
  the rest with `dlopen`, so `ldd` does not show what such a program needs beyond them.

**Unrun**: an older glibc on x86-64 (on arm64 the loader refuses the binary, above); the members' programs at
`-O2`; and what the layer opens at run time, listed as the loader maps it.

## Windows x86-64, measured 2026-12-23

On Windows Server 2025 (10.0.26100), clang 23.1.1 for `x86_64-pc-windows-msvc`, with the compiler at
`bd28469ea` (`sources 37485fa341383447`). Each program was copied alone into an empty folder and run
with Windows' own two folders on the PATH, under a debugger naming every DLL the loader mapped:

- **A program that binds nothing** (`print("hello")`) names `KERNEL32.dll` and `ADVAPI32.dll` and
  nothing else, at `-O2` (842,240 bytes) and at `-O0` (894,976).
- **One that reaches the platform layer names more, all of it Windows' own**: the net member
  `WS2_32.dll` and `IPHLPAPI.DLL`; TLS those, `CRYPT32.dll`, `ncrypt.dll` and `Secur32.dll`, SChannel's
  and no OpenSSL; the ui member the net's and twelve of the desktop's (`USER32.dll`, `GDI32.dll`,
  `COMCTL32.dll`, `COMDLG32.dll`, `SHELL32.dll`, `ole32.dll` and the rest).
- **It needs no Visual C++ redistributable**: the C runtime is linked into the binary, and none of these
  programs named or loaded `vcruntime140.dll` or `msvcp140.dll`, which that machine holds.
- **Its floor is Windows 7, and Windows 8 where the program reaches `hero_time.h` or TLS**, though the
  header says 6.0, the linker's default: every program imports `QueryUnbiasedInterruptTime`, and those
  `GetSystemTimePreciseAsFileTime`, which the SDK declares from 7 and from 8. Read from the imports; no
  Windows older than 10.0.26100 was run.
- **A DLL the machine lacks is told by its number alone**: the program exits `0xC0000135` (-1073741515
  in cmd and in PowerShell) and writes nothing on either stream. A library a program binds itself
  travels beside it.
- **A library opened late is in no import table**: Direct2D, DirectWrite and UI Automation for a drawing
  area, ODBC, and WinHTTP for the proxy are Windows' own; `WebView2Loader.dll`, for a web view, is not,
  and ships beside the program.

**Unrun**: a Windows that never had a toolchain (the box can run neither Windows Sandbox nor a
container); a window on a desktop; Windows on arm64; a Windows older than 10.0.26100; and the imports of
`heroes.exe` itself.
