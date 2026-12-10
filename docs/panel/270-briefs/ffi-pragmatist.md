# Panel 270, ffi-pragmatist (read 00-shared.md first; repaired by 23:13:50 after the critic's first pass, `docs/panel/270-reports/critic-briefs.md`)

*Corrected 2026-12-09 at 23:58 by the coordinator, from the file's modification time (`ls -lT`, saved 23:13:50): this heading said `repaired 23:30-23:45`, a window written before it had come; panel 270's synthesis records it.*

Your copy: `.claude/worktrees/p270-ffi-pragmatist/`. Your ceiling is the C
boundary (design.md §1.11, §4.19); your veto stands on ABI breakage and on a
route that can read or write memory nobody checked. The questions you judge:
1, 2 and 6, from the C side.

1. **The C a transport over `hero_tls` needs.** Read `runtime/hero_tls.h`
   whole and `runtime/platform/hero_tls.c`'s loader (lines 2790-2860) and its
   refusals (around line 3720, defect 3217). Write an HTTP/1.1 client in C
   over `hero_tls_connect` that reads many files over one connection
   (`Connection: keep-alive`, `Content-Length` and chunked bodies, a bound on
   bytes, redirects as `curl` is told today, up to five to any `https://`
   host, with its 30-second connect bound and stall bound), and
   compile it on this Mac, in `heroes-linux-arm64:latest`, in a bare
   `debian:trixie-slim` with clang (no `ca-certificates`), and with libssl
   removed. Say, for each, what a user would read: C3 measured
   `HERO_TLS_CERT_UNTRUSTED` and `HERO_TLS_UNSUPPORTED`
   (`measurements/C3.md`); is either as plain as C5's `no_curl`? The Windows
   box: ask the coordinator in your report, with what you would run;
   C3-windows already read `200 OK` there. **Route (j)**: the same client
   with roots `heroes` carries (`hero_tls_connect`'s `roots`,
   `runtime/hero_tls.h` lines 197-206): does bare Debian slim then read
   `200`, and what would a release's roots cost to keep fresh?
2. **The seed's line.** C3 compiled the compiler with the members on the one
   line, no flag (`measurements/C3.md`; `C3-windows.md`'s second half already
   answers Windows' plain line: +136,192 bytes, five DLLs, one `wcscpy`
   warning at `hero_tls.c:2079`; check rather than redo). Check what the
   compiler's `seed/README.md` line on Windows (its stack flag) gives, and
   whether a member's `dlopen` of libssl at startup or at first use changes
   what `heroes --version` needs on a Linux with no libssl (panel 242's
   ffi-pragmatist measured a `heroes` linked with `-lcurl` exiting 127 there
   on two verbs, `--version` and `check /dev/null`,
   `docs/panel/242-reports/ffi-pragmatist.md:197`; *every verb* was its
   prediction).
3. **Route (e)**: libcurl through `dlopen` on Linux and the platforms' own HTTP
   stacks (WinHTTP, `NSURLSession`): what binding each needs, whether panel
   242's veto (a value past `...` read wrong, defect 2421) reaches it, and what
   it costs beside (d).
4. **Question 2**: G1 ran `cat-file --batch` on this Mac only; run it on the
   box under Git for Windows if the coordinator starts it, `core.autocrlf=true`,
   and compare bytes. On the box too, if started: `heroes add` from E2's
   index with System32's `curl.exe` alone on the PATH, which nobody has run.
5. **Question 6**: R1 (`minos 27.2`), R2 (`GLIBC_2.34`), R3 (System32 DLLs
   only) and R4 (no static binary; musl does not compile, task 3158). Which
   floor a shipped `heroes` should state on each platform, what the runtime's
   `dladdr1`/`dlvsym` use (R4) would need to compile on musl, and whether a
   musl build is a Linux channel's need.
6. Verdict per question, conditions, one prediction.
