# R3: which DLLs a Heroes program imports on Windows

Measured 2026-12-09, 22:34 to 22:38 WEST, on the project's Windows box: Windows Server 2025
Standard 24H2, build 26100.32690, clang 23.1.1 `x86_64-pc-windows-msvc` (C1-windows.md,
C3-windows.md). Scripts as run, piped by `ssh win 'bash -s' < <script>`:
`toolchain-open-scratch/w-windows/r3.sh`, `r3b.sh`; output `r3.out`, `r3b.out`, logs in
`w-windows/box-logs/`. Trimmed: the SSH post-quantum warning lines. No timing recorded.

## The compiler

Built on the box from the lane's seed (`52c9b9a06`) by `seed/README.md`'s Windows line:
```sh
clang -I runtime seed/heroes.c runtime/runtime.c -Wl,/STACK:67108864 -o out/heroes.exe   # exit 0, 0 warnings
./out/heroes.exe --version     # heroes 0.7.0 / sources 6a6f271f7d98b0d9
```
Its own imports: `ADVAPI32.dll`, `KERNEL32.dll` (C3-windows.md).

## The programs, each built with `./out/heroes.exe build <file> -o out/<name>.exe` (the default level), then

```sh
ls -l out/<name>.exe
llvm-objdump -p out/<name>.exe | grep -i 'DLL Name'
timeout 120 ./out/<name>.exe > out/<name>-run.txt; cmp against main.expected with \r removed
```
The two copied over for this id (`examples/server` and the TLS golden case) went in a second
archive made the same way: `git ls-files examples/server` plus the case's `.hero` and `.expected`,
`COPYFILE_DISABLE=1 tar --no-mac-metadata --no-xattrs`.

| program | what it binds | build | bytes | DLLs imported | run |
|---|---|---|---|---|---|
| `examples/sieve` | nothing (no `extern`, no `use`) | exit 0 | 914,432 | `ADVAPI32.dll`, `KERNEL32.dll` | exit 0, matches `main.expected` |
| `examples/sieve`, `-O2` | the same | exit 0 | 863,232 | `ADVAPI32.dll`, `KERNEL32.dll` | not run |
| `examples/collatz` | `extern "hero_os.h"` (threads) | exit 0 | 910,848 | `ADVAPI32.dll`, `KERNEL32.dll` | exit 0, matches `main.expected` |
| `examples/server` | `extern "hero_net.h" layer` | exit 0 | 1,151,488 | `ADVAPI32.dll`, `WS2_32.dll`, `IPHLPAPI.DLL`, `KERNEL32.dll` | not run (a server) |
| `tests/golden/run/a-program-taking-the-tls-member-links-at-every-level.hero` | `extern "hero_tls.h" layer`, one call | exit 0 | 1,033,728 | `ADVAPI32.dll`, `Secur32.dll`, `CRYPT32.dll`, `ncrypt.dll`, `WS2_32.dll`, `IPHLPAPI.DLL`, `KERNEL32.dll` | `tls: true`, exit 0, as its `.expected` |
| the same, `-O2` | the same | exit 0 | 986,624 | the same seven | not run |

Every DLL named is present in `C:\Windows\System32`
(`for f in iphlpapi.dll advapi32.dll kernel32.dll secur32.dll crypt32.dll ncrypt.dll ws2_32.dll; do [ -e /c/Windows/System32/$f ] ...`:
all seven "present"). None is a C runtime DLL:
```sh
llvm-objdump -p out/sieve.exe | grep -i -E "ucrt|vcruntime|msvcp|api-ms"; echo $?     # 1, nothing
clang -### probe/tls_get.c -I runtime -o out/x.exe 2>&1 | grep -o -i -E "[^ ]*(libcmt|msvcrt|oldnames|ucrt\.lib|libucrt|defaultlib)[^ ]*"
# "-defaultlib:libcmt"  "-defaultlib:oldnames"
```
so clang links the static CRT by default, and `compiler/cli/flags.hero` names no CRT
(`grep -n -i -E 'libcmt|/MT|-MT|msvcrt|ucrt|static' compiler/cli/flags.hero` finds one comment line, 86,
about `static inline`). Three of the DLLs are KnownDLLs on this box
(`reg query 'HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\KnownDLLs'`: `kernel32`,
`advapi32`, `WS2_32`).

Asked in passing and refused: `./out/heroes.exe build ... --verbose` exits 2, *`build` does not
accept `--verbose`: it accepts --permissive, --dump-ir, --emit-c, -o, --include, --library,
--sanitize, -O0, -O2*.

## Result

- **A plain Heroes program imports two DLLs, `ADVAPI32.dll` and `KERNEL32.dll`, both System32's,
  and no C runtime DLL** (static `libcmt`): `examples/sieve` at the default level and at `-O2`, and
  `examples/collatz` with its `hero_os.h` threads. Both run and match `main.expected`.
- **A platform-layer member adds its own System32 DLLs and nothing else**: `hero_net.h` adds
  `WS2_32` and `IPHLPAPI`; `hero_tls.h` adds those and `Secur32`, `CRYPT32`, `ncrypt`, seven in all,
  at the default level and at `-O2`.
- So nothing a program here imports needs installing on a Windows Server 2025 box; INFERENCE, not
  run: the same on a clean Windows 10/11 client, whose System32 carries these DLLs, unverified on
  such a machine.
