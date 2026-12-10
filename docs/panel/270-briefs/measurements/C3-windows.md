# C3, Windows half: HTTPS through `hero_tls` on Windows, and its price in the compiler's build

Measured 2026-12-09, 22:30 to 22:33 WEST, on the project's Windows box: Windows Server 2025
Standard 24H2, build 26100.32690 (C1-windows.md), clang 23.1.1, target `x86_64-pc-windows-msvc`.
No timing is recorded (the brief's rule). Scripts as run, piped by `ssh win 'bash -s' < <script>`:
`toolchain-open-scratch/w-windows/c3a.sh`, `c3b.sh`, `c3c.sh`; their output `c3a.out`, `c3b.out`,
`c3c.out`; the clang logs copied back to `w-windows/box-logs/` (`a.log`, `b.log`, `c.log`,
`seed.log`, `seed5.log`). Trimmed: the SSH post-quantum warning lines.

## The tree on the box

From the lane `.claude/worktrees/toolchain-open` at `52c9b9a06b1a5bce196e2571251c4bce9d37c099`,
by `git ls-files`, into `C:\w\panel270-measure` (the box's lane place, `C:\w`):
```sh
cd .claude/worktrees/toolchain-open
{ git ls-files runtime; echo seed/heroes.c; echo seed/README.md; git ls-files examples/sieve examples/collatz; } > ../toolchain-open-scratch/w-windows/files.txt   # 206 paths
COPYFILE_DISABLE=1 tar --no-mac-metadata --no-xattrs -czf ../toolchain-open-scratch/w-windows/tree.tgz -T ../toolchain-open-scratch/w-windows/files.txt
scp -q .../tree.tgz win:C:/w/panel270-measure/tree.tgz
ssh win 'cd /c/w/panel270-measure && tar -xzf tree.tgz && find . -type f | wc -l && find . -name "._*" | wc -l'   # 208 (206 + archive + probe), 0
```

**The header is `runtime/hero_tls.h`, not `runtime/platform/hero_tls.h`** as the prompt named it:
`git ls-files | grep -i tls` in the lane lists `runtime/hero_tls.h` and `runtime/platform/hero_tls.c`
and no `runtime/platform/hero_tls.h`. The probe includes `"hero_tls.h"` with `-I runtime`.

## The probe

`w-windows/probe/tls_get.c`, **29 lines** (`wc -l probe/tls_get.c` on the box): prints
`hero_tls_available()`, calls `hero_tls_connect("heroes-lang.org", 443, 20000, NULL, 0, "",
HERO_TLS_CHECK_ALL)` (no roots given, so the system's store; every check), writes
`GET / HTTP/1.1\r\nHost: heroes-lang.org\r\nConnection: close\r\n\r\n` with `hero_stream_write`,
reads once with `hero_stream_read`, prints `hero_tls_version()` and the first line, closes.

## Linking it: every link error, stage by stage

```sh
FIVE="runtime/platform/hero_tls.c runtime/platform/hero_net.c runtime/platform/hero_stream.c runtime/platform/hero_stream_net.c runtime/platform/hero_time.c"
clang -I runtime probe/tls_get.c runtime/platform/hero_tls.c -o out/probe_a.exe        # stage A
clang -I runtime probe/tls_get.c $FIVE -o out/probe_b.exe                               # stage B
clang -I runtime probe/tls_get.c $FIVE runtime/runtime.c -o out/probe_c.exe             # stage C
```

**Stage A, `hero_tls.c` alone: exit 1, 20 undefined symbols** (`grep -o 'undefined symbol: [^ ]*' | sort -u`):
`hero_layer_alloc_zero`, `hero_layer_free`, `hero_net_close`, `hero_net_connect_within`,
`hero_net_last_error`, `hero_net_last_os_error`, `hero_net_local`, `hero_net_remote`,
`hero_net_set_deadline`, `hero_stream_close`, `hero_stream_hold_payload`, `hero_stream_last_error`,
`hero_stream_last_os_error`, `hero_stream_make`, `hero_stream_net_set_deadline`,
`hero_stream_net_socket`, `hero_stream_read`, `hero_stream_release`, `hero_stream_write`,
`hero_time_monotonic_ns`. Resolved by adding the other four files: stage B.

**Stage B, the five: exit 1, 9 undefined symbols**: `hero_handle_acquired_at`, `hero_handle_ended`,
`hero_handle_ending_at`, `hero_layer_alloc`, `hero_layer_alloc_zero`, `hero_layer_free`,
`hero_layer_grow`, `hero_mail_hear_stop`, `hero_signal_count_one`. Each is defined in a part
`runtime/runtime.c` includes (grep in the lane): `runtime/parts/alloc.c:780-801` (the four
`hero_layer_*`), `parts/alloc.c:1400,1496,1669` (the three `hero_handle_*`), `parts/mail.c:622`
(`hero_mail_hear_stop`), `parts/sigdoor.c:174,290` (`hero_signal_count_one`, one per platform arm).
Resolved by adding `runtime/runtime.c`: stage C.

**Stage C, the five and `runtime.c`: exit 0, 0 undefined and 0 duplicate symbols.** One warning,
the same in every build that takes `hero_tls.c`:
```
runtime/platform/hero_tls.c:2079:17: warning: 'wcscpy' is deprecated: This function or variable may be unsafe. Consider using wcscpy_s instead. ... [-Wdeprecated-declarations]
```
`runtime.c` defines no `main` the probe's collides with; no Windows library had to be named on the
line, `hero_tls.c:77-79` naming `secur32`, `crypt32` and `ncrypt` by `#pragma comment(lib)`.

## Running it

```sh
timeout 60 ./out/probe_c.exe     # run twice
```
```
available 1
tls version 13
status line: HTTP/1.1 200 OK
exit 0
```
The same three lines and exit 0 on the second run. (`hero_tls_version` answered 13; read as TLS 1.3
from the header's naming, not separately checked.)

## What the probe imports, and its size

```sh
ls -l out/probe_c.exe
llvm-objdump -p out/probe_c.exe | grep -i 'DLL Name'      # llvm-objdump is /c/Program Files/LLVM/bin/llvm-objdump
```
```
685056 bytes
DLL Name: Secur32.dll
DLL Name: CRYPT32.dll
DLL Name: ncrypt.dll
DLL Name: WS2_32.dll
DLL Name: IPHLPAPI.DLL
DLL Name: ADVAPI32.dll
DLL Name: KERNEL32.dll
```
All seven are present in `C:\Windows\System32` (`[ -e /c/Windows/System32/<f> ]`, each "present").
No `ucrtbase`, `vcruntime`, `msvcp` or `api-ms-*` import (`llvm-objdump -p out/sieve.exe | grep -i -E
"ucrt|vcruntime|msvcp|api-ms"` exit 1 on a Heroes program; the probe's list above has none either):
clang's driver on the box names the static CRT by default,
`clang -### probe/tls_get.c -I runtime -o out/x.exe 2>&1 | grep -o -i -E "[^ ]*(libcmt|msvcrt|oldnames|ucrt\.lib|libucrt|defaultlib)[^ ]*"`
printing `"-defaultlib:libcmt"` and `"-defaultlib:oldnames"`.

## Second half: the compiler's own build line, with and without the five

```sh
clang -I runtime seed/heroes.c runtime/runtime.c -Wl,/STACK:67108864 -o out/heroes.exe
clang -I runtime seed/heroes.c runtime/runtime.c runtime/platform/hero_tls.c runtime/platform/hero_net.c runtime/platform/hero_stream.c runtime/platform/hero_stream_net.c runtime/platform/hero_time.c -Wl,/STACK:67108864 -o out/heroes-five.exe
ls -l out/heroes.exe out/heroes-five.exe
llvm-objdump -p out/heroes.exe | grep -i 'DLL Name'; llvm-objdump -p out/heroes-five.exe | grep -i 'DLL Name'
llvm-size out/heroes.exe out/heroes-five.exe
./out/heroes.exe --version; ./out/heroes-five.exe --version
```
The first line is `seed/README.md`'s Windows line (README line 24), `-o` pointed into `out/`.

| | the seed's line | the line + the five |
|---|---|---|
| exit | 0 | 0 |
| warnings / errors | 0 / 0 | 1 (`hero_tls.c:2079` `wcscpy`) / 0 |
| bytes | 33,033,728 | 33,169,920 (+136,192) |
| `llvm-size` text / data | 31,534,973 / 1,496,430 | 31,640,230 / 1,526,806 |
| DLLs imported | `ADVAPI32.dll`, `KERNEL32.dll` | `ADVAPI32.dll`, `Secur32.dll`, `CRYPT32.dll`, `ncrypt.dll`, `WS2_32.dll`, `IPHLPAPI.DLL`, `KERNEL32.dll` |
| `--version` | `heroes 0.7.0` / `sources 6a6f271f7d98b0d9`, exit 0 | the same two lines, exit 0 |

The seed's C defines none of the five files' symbols (0 duplicate-symbol errors). Nothing in the
seed calls them yet, so the second binary carries them unused; whether lld keeps them in full or
drops part of them is not separated here beyond the byte counts above.

## Result

- **The probe compiles, links and prints `HTTP/1.1 200 OK`** from `https://heroes-lang.org/` over
  `hero_tls_connect` (Schannel), TLS version 13, with the system trust store, twice, exit 0.
- **What it needs to link**: the five platform files AND `runtime/runtime.c` (9 symbols from
  `parts/alloc.c`, `parts/mail.c`, `parts/sigdoor.c`); no library flag on the command line.
- **The probe**: 29 lines, 685,056 bytes, imports 7 DLLs, all in System32: `Secur32`, `CRYPT32`,
  `ncrypt`, `WS2_32`, `IPHLPAPI`, `ADVAPI32`, `KERNEL32`; static CRT.
- **The compiler's Windows line takes the five files with no error**: +136,192 bytes (0.41 %), and
  five more System32 DLLs imported (`Secur32`, `CRYPT32`, `ncrypt`, `WS2_32`, `IPHLPAPI`) beside
  `ADVAPI32` and `KERNEL32`; one deprecation warning more.
