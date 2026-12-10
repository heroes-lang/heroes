# Panel 270, ffi-pragmatist's report (written as it goes, from 23:15 on 2026-12-09)

Seat: ffi-pragmatist, design.md §1.11 and §4.19. Copy:
`.claude/worktrees/p270-ffi-pragmatist/` (detached at `52c9b9a06`), its
compiler built from the seed (`heroes 0.7.0`, `sources 6a6f271f7d98b0d9`,
exit 0, an empty log). Every working file is under that copy's `ffi270/`.
Nothing here is timed. Status: DONE (23:36 by `date`).

**Correction, 23:33** (the coordinator read the heading of step 2 at
23:32:41 and found it later than the clock): the times in my first five
headings were written from my estimate, not from `date`, and two were in the
future. Each is now the times of the files those steps wrote (`stat -f %Sm`,
read 23:33:00); from here on every time is a `date` taken as the step runs.

## Reading done

- `docs/panel/270-briefs/00-shared.md`, `ffi-pragmatist.md`, and the
  measurements C1, C3, C3-windows, C5, C6, G1, R1, R2, R3-windows, R4.
- `runtime/hero_tls.h` whole (405 lines).
- `runtime/platform/hero_tls.c` lines 1-120 (the arms), 2669-2860 (the Linux
  engine's hand-declared OpenSSL table and its loader), 3690-3740 (the
  refusal of defect 3217); `hero_stream.h`, `hero_stream_net.h`,
  `hero_net.h` (`hero_net_connect_within`), `hero_proxy.h`'s head; Rebel's
  `http.hero` lines 17-24 and 1581-1596 (its proxy tunnel). No
  `constructor` in any of the five members (`grep -n constructor`, none).

## Q1, step 1: the client, written and run on this Mac (23:16-23:21; times from my files' `stat`, see the correction above)

`ffi270/hget.c` in my copy, an HTTP/1.1 client over `hero_tls_connect`
told what `curl` is told today (`transport.hero:64-82`): `https://` alone, up
to five redirects to any `https://` host, 30 s to connect and shake hands,
the stall bound as a 60 s window that must bring 60 bytes (curl's
`--speed-limit 1 --speed-time 60`; each read's deadline is the window's end,
`hero_tls_set_deadline`), a body cap (`--max-filesize`), keep-alive with one
connection per host, a reused connection the server closed while idle
reopened once, `Content-Length`, `chunked` (extensions and trailers) and
to-the-close bodies, every length bounded (a line 8 KiB, a head 64 KiB and
100 fields, a chunk size 15 hex digits), `HTTPS_PROXY`'s `CONNECT` tunnel
through `hero_tls_client`, and curl's own exit numbers for each failure.
It calls 17 functions of the runtime's own headers and no other library
(`grep -oE` over the file, `sort -u`; *12* was written here at about 23:21
before the count was run, corrected at about 23:22).

```sh
cd .claude/worktrees/p270-ffi-pragmatist
clang -std=gnu11 -Wall -Wextra -Wconversion -Wsign-conversion -Werror=shorten-64-to-32 -fsyntax-only -I runtime ffi270/hget.c   # nothing printed
clang -I runtime ffi270/hget.c runtime/runtime.c runtime/platform/hero_tls.c runtime/platform/hero_net.c \
  runtime/platform/hero_stream.c runtime/platform/hero_stream_net.c runtime/platform/hero_time.c -o ffi270/hget-mac
# exit 0, 0 warnings, 615,784 bytes; otool -L: libSystem, CoreFoundation, Network, Security
timeout 120 ./hget-mac -n 10485760 -o mac-out https://heroes-lang.org/ https://heroes-lang.org/robots.txt \
  https://heroes-lang.org/style.css https://heroes-lang.org/docs/packages https://heroes-lang.org/no-such-file-p270.json https://heroes-lang.org/it/
```
```
tls available 1
1 200 47616 fnv 716d964ba6e97d22 conn 1 https://heroes-lang.org/
2 200 4426 fnv 240d6a1b1bbb4f94 conn 1 https://heroes-lang.org/robots.txt
3 200 90401 fnv 55117747e7f08099 conn 1 https://heroes-lang.org/style.css
4 200 62537 fnv abe5db5ba92e1c66 conn 1 https://heroes-lang.org/docs/packages/
5 FAIL curl-code 22 status 404: the server answered: 404
6 200 49027 fnv aaf854f5d986007e conn 1 https://heroes-lang.org/it/
connections opened 1
exit 22
```

**Six requests, one connection, one relative `308` followed, a `404` told as
curl's 22.** The host frames HTML `Transfer-Encoding: chunked` and
`style.css`/`robots.txt` by `Content-Length` over HTTP/1.1 (`curl -s
--http1.1 -D -`), so both framings ran. Against `curl -q -fsS --location
--max-redirs 5 --proto =https --proto-redir =https` of the same five URLs:
files 1, 2, 3 and 6 byte-identical by `cmp`; file 4 differs at byte 27,469,
and **so do two `curl` runs of it** (`cmp curl-out/4 curl-out/4b`, same
byte): Cloudflare's `data-cfemail` obfuscation changes per request, so the
page, not the client, differs.

## Q1, step 2: the Linux engine's OpenSSL ABI, checked against OpenSSL's own headers (23:22-23:24; `abi_check.out` 23:23:23, the mutant's 23:23:34)

My seat's first question of any `dlopen` route: is what the code calls through
the pointer what the library's header says? `hero_tls.c:2669-2686` says the
member *declares the functions it calls below, with OpenSSL 3's own
signatures*, and `:2798-2799` opens `libssl.so.4` with the same table. **No
file of the tree checks that table** (`git grep -l 'SSL_CTRL_CHAIN_CERT\|hero_tls_openssl\|openssl/ssl.h' -- tests compiler .github runtime`
names `hero_tls.c` alone). So I checked it, with the headers this Mac has:
Homebrew's `openssl@3` (3.5.9; `@3.3`, `@3.4`, `@3.6` are links to the same
keg, `ls -la /opt/homebrew/opt`) and `openssl@4` (4.1.0).

`ffi270/abi_check.py` (run `python3 -I`): the table's text, `sed -n
2721,2770p` of `hero_tls.c` (`ffi270/hand_table.h`, 45 function pointers and
the ALPN callback type); each name looked up in OpenSSL's headers by clang
(`-ast-dump=json -ast-dump-filter=<name>`), its return and parameters
compared at the ABI's grain on LP64 (a pointer is `ptr`, an integer its C
type, a variadic flagged); and the 29 numbers of `:2689-2717` each a
`_Static_assert(HERO_X == X)` compiled against the header.

```
hand table: 45 functions, 29 numbers
OpenSSL 3.5.9: functions differing 0, deprecated 0 [], numbers: clang exit 0, 0 errors
OpenSSL 4.1.0: functions differing 0, deprecated 1 ['SSL_set1_host'], numbers: clang exit 0, 0 errors
```

**The instrument is live**: a mutant table (`SSL_read`'s `int count` made
`size_t`, `ERR_error_string_n`'s `unsigned long` made `unsigned int`) and a
mutant number (`HERO_SSL_CTRL_CHAIN_CERT 88`) read `functions differing 2`,
both named, and `static assertion failed due to requirement '88 == 89'`
(`ffi270/abi_check_mutant.out`). A first run had six false differences, my
parser's (it kept the name `larg` of `long larg`); repaired before the
reading above.

**Reading for the sitting.** Today the table is right for 3.5.9 and 4.1.0
(the C3 probe's `200` on Fedora's 4.0.3 agrees). But it is **memory nobody
checks going forward**: the next OpenSSL that changes one of 45 signatures or
29 numbers is called through the old one, silently, and 4.1.0 already marks
`SSL_set1_host` deprecated, which a distribution building OpenSSL without its
deprecated API removes (an inference; unrun). Under route (d) that table
becomes the **compiler's** door to every package on Linux. This is my veto's
ground (my brief: *a route that can read or write memory nobody checked*),
and it is answered by a check, not by a refusal: the condition is in the
verdicts below.

## Q1, step 3: the cases curl's words name, against a server of my own on localhost (23:24-23:26; the stall rows 23:29:53-23:31:54)

Coordinator's reminder received (no file outside the root): nothing of mine
was ever written to the scratchpad. One log of my first build went to
`.claude/worktrees/p270-ffi-build.log`, inside the root but outside my copy,
and was moved at once to `p270-ffi-pragmatist/ffi270/seed-build.log` (0
bytes). Since about 23:24 every clang of mine runs with `TMPDIR` set to
`ffi270/tmp`, since a multi-file link writes its objects to `TMPDIR`; the
two links of `hget-mac` before it (about 23:19 and 23:20) wrote clang's
intermediate objects to the system's `TMPDIR`, which clang removes itself.

A throwaway CA and a `localhost`/`127.0.0.1` leaf (`ffi270/pki/`, made with
Homebrew's `openssl` 4.1.0), and `ffi270/server.py` (`python3 -I server.py
pki 18443 18080`, PID 94966, stopped by its PID at the end): HTTPS on 18443
closing a connection idle 2 s, and a `CONNECT` proxy on 18080. Each run under
`timeout`, its output through `head -c`.

| case | what `hget-mac` printed | curl's own answer |
|---|---|---|
| no roots given (the system's store) | `FAIL curl-code 60`: `kind 32, os -25318: the peer's certificate was refused: “localhost” certificate is not trusted` | 60 |
| `-r pki/ca.pem`: `/cl/100000` then `/chunk/25000` (1000-byte chunks, an extension, a trailer) | `200 100000 ... conn 1`, `200 25000 ... conn 1`; bytes equal to the generator's (`python3 -I`, `True` each) | |
| `/redir/3/127.0.0.1`, each `302` to the **other host name**, absolute | `200 5 ... conn 5`: three redirects, a new connection at each change of host | |
| `/redir/6/...`, six | `FAIL curl-code 47 status 302: more than 5 redirects` | 47 |
| `/tohttp`, a `302` to `http://` | `FAIL curl-code 1`: `a redirect to another scheme than https:// is refused` | 1 (`--proto-redir =https`) |
| `/close/50` (`Connection: close`), `/cl/10`, `/eof/3000` (no length, to the close) | `200 50 conn 11`, `200 10 conn 12`, `200 3000 conn 12`, bytes equal | |
| `/cl/10`, `sleep:4` (the server closes at 2 s idle), `/cl/20`, `/cl/30` | `200 10 conn 1`, `200 20 conn 2`, `200 30 conn 2`: the reused connection found closed before a byte, reopened once, then kept; the server's log shows its idle timeout | |
| `-n 50000`: `/cl/100000`, `/chunk/100000`, `/eof/100000`, `/cl/50000` | 63, 63, 63, `200 50000`; the first refused from its `Content-Length` before a byte of body | 63 |
| `-x 127.0.0.1:18080` (`HTTPS_PROXY`'s route, CONNECT then TLS with the server's name) | `FAIL curl-code 2`: `kind 11, os 0: on macOS TLS runs only over a connection Network.framework makes (hero_tls_connect): TLS over a stream the program holds is Secure Transport's alone, deprecated since macOS 10.15`; the proxy's log shows the `CONNECT` it served | curl tunnels it today |

**The proxy row is the one regression route (d) carries on macOS as the
runtime stands**, and Rebel's `http.hero:17-21` already says so of its own
client (*macOS's TLS does not begin [it], so there it fails
`unsupported`*). It is repairable in the runtime, compiled and not run: a
proxy put on the Network.framework connection's privacy context,
`nw_proxy_config_create_http_connect` and `nw_privacy_context_add_proxy`
(`ffi270/nwproxy.c`, 14 lines), compiles clean at
`MACOSX_DEPLOYMENT_TARGET=14.0` and is refused at 13.0 and 11.0, `is only
available on macOS 14.0 or newer` for both functions
(`-Werror=unguarded-availability-new`), so below 14 it needs
`__builtin_available` and a refusal in words. Linux and Windows reach
`hero_tls_client` (below for Linux).

**Roots, measured for route (j)'s cost** (`ffi270/roots/`):
heroes-lang.org's chain is `WE1` <- `GTS Root R4` (cross-signed by
`GlobalSign Root CA`; `openssl s_client -showcerts`, 23:25). Debian's bundle
in `heroes-linux-arm64` (`ca-certificates 20250419+deb13u1`) holds 148 roots,
222,073 bytes; this Mac's `/etc/ssl/cert.pem` holds 123; by SHA-256
fingerprint **93 common, 55 Debian's alone, 30 the Mac's alone**, so two
stores current on one day disagree on a third of their roots; 16 of Debian's
148 expire before 2030. `hero_tls` takes up to 512 roots and 16 MiB of PEM
(`HERO_TLS_CERTS_MOST`, `HERO_TLS_PEM_MOST`, `hero_tls.c:311,597`).

## Q1, step 4: Linux arm64, bare Debian slim with clang, libssl removed, route (j) (23:26-23:31)

Scripts `ffi270/linux1.sh`, `slim.sh`, `slim2.sh`, `store.sh`; outputs
`ffi270/linux1.out`, `slim.out`, `slim2.out`; one container at a time,
`--rm`, my copy mounted read-only at `/src`. The package downloads of
`slim.sh` (`apt-get install --no-install-recommends clang`, which the brief's
*bare debian:trixie-slim with clang* needs) are the only network beyond
heroes-lang.org and localhost; `slim2.sh` and `store.sh` install nothing.

**`heroes-linux-arm64:latest`** (Debian clang 22.1.8, glibc 2.41, OpenSSL 3,
`ca-certificates`): `hget.c` syntax-checked with `-Wall -Wextra -Wconversion
-Wsign-conversion`, 0 warnings; linked with the five members, 0 warnings,
688,744 bytes, `NEEDED` `libgcc_s.so.1` and `libc.so.6` only. The six
heroes-lang.org URLs: **the same six lines as on the Mac, the same FNV for
files 1, 2, 3 and 6** (so the same bytes as `curl`), one connection, exit
22. `server.py` run inside the container: roots given, `/cl/100000`,
`/chunk/25000`, the three cross-host redirects, the idle close then reuse,
all `200`, exit 0. **Through the CONNECT proxy, Linux tunnels**:
`/cl/100000`, `/chunk/25000`, `/cl/10` all `200` over **one** tunnel
(`conn 1`), the proxy's log one `CONNECT`.

**Bare `debian:trixie-slim` + `apt-get install --no-install-recommends
clang`** (Debian clang 19.1.7): `ca-certificates` `un`, no
`/etc/ssl/certs/ca-certificates.crt`, no `curl`, `git` or `wget`,
`libssl.so.3` present (C1's row, reproduced).

| what was run there | answer |
|---|---|
| `hget-slim https://heroes-lang.org/robots.txt`, the system's store | `FAIL curl-code 60`: `kind 32, os 20: the peer's certificate was refused: unable to get local issuer certificate` |
| **route (j)**, `-r` Debian's 148 roots (222,073 bytes) | `200 4426` and `200 90401`, one connection, exit 0, the Mac's FNVs |
| route (j), `-r` one root, `GTS Root R4` (765 bytes) | `200 4426`, exit 0 |
| `-r` one root that does not sign the host (the test CA) | **the same words as the bare row**: `kind 32, os 20 ... unable to get local issuer certificate` |
| `libssl3t64` removed (`dpkg -r --force-depends`, `slim2.sh`) | `tls available 0`; `kind 11, os 0: this machine has no OpenSSL 3: libssl.so.3 could not be opened`, exit 2; the same with the 148 roots given |

**So bare Debian slim reads `200` under route (j)**, with the whole bundle
or with the one root the host chains to today. Nothing crashed in any row.

**What a user would read, against C5's `no_curl`.** C5 names the missing
thing and the remedy: *`curl` could not be started on this machine ...:
install curl, or put it on the PATH*. `hero_tls` gives neither:

- `HERO_TLS_CERT_UNTRUSTED` reads **the same kind, the same OS number and
  the same words** for *this machine has no store of authorities* (bare
  slim) and *an authority nobody trusts signed this certificate* (the test
  CA's row; and on the CI image, `localhost` with no roots). A compiler
  message built on it cannot say *install ca-certificates* without
  guessing, and the second case is the one a person between the machine and
  the index produces. `curl` on the same bare machine (C6) says *error
  setting certificate file: /etc/ssl/certs/ca-certificates.crt*, exit 77:
  **on this one row curl's words are plainer than the runtime's.**
- The distinction costs little. `ffi270/store_probe.c` (40 lines) asks
  OpenSSL's own defaults through `dlopen`, as `hero_tls.c` asks the rest
  (`X509_get_default_cert_file`, `_dir`, and their environment names; the
  four signatures held to OpenSSL 3.5.9's and 4.1.0's headers by
  `_Static_assert`, `ffi270/store_check.c`, exit 0 for both): built in the
  CI image, it reads `file /usr/lib/ssl/cert.pem (SSL_CERT_FILE): present;
  dir /usr/lib/ssl/certs (SSL_CERT_DIR): 297 entries` there and `absent ...
  0 entries`, `store: NONE`, in bare slim.
- `HERO_TLS_UNSUPPORTED` names the file (`libssl.so.3`) and, said by
  defect 3217, says *OpenSSL 3* where `libssl.so.4` was tried too, and says
  *could not be opened* also where the library opened and one of 45
  functions was missing (`hero_tls_load` sets one flag for both,
  `hero_tls.c:2808-2860`; read, not run). It is no plainer than C5 until
  3217 is repaired and the two causes are told apart.

**The Windows box**, for the coordinator, if started (unrun here): copy
`ffi270/hget.c`, `ffi270/route-e/winhttp_get.c` and the tree's `runtime/`
and `seed/` as C3-windows did (`COPYFILE_DISABLE=1 tar --no-mac-metadata
--no-xattrs`), then

```sh
clang -I runtime ffi270/hget.c runtime/runtime.c runtime/platform/hero_tls.c runtime/platform/hero_net.c runtime/platform/hero_stream.c runtime/platform/hero_stream_net.c runtime/platform/hero_time.c -o hget.exe
timeout 120 ./hget.exe -n 10485760 https://heroes-lang.org/ https://heroes-lang.org/robots.txt https://heroes-lang.org/style.css https://heroes-lang.org/docs/packages https://heroes-lang.org/no-such-file-p270.json https://heroes-lang.org/it/
# expected: the Mac's six lines and FNVs for 1, 2, 3, 6; one connection; exit 22
clang -std=gnu11 -Wall -Wextra winhttp_get.c -lwinhttp -o winhttp_get.exe && timeout 120 ./winhttp_get.exe heroes-lang.org /robots.txt /style.css /docs/packages /nope
```

## Q2: the seed's line, and what `heroes` needs at start on a Linux with no libssl (23:28-23:30)

**Windows' line with its stack flag is already measured**, and I checked
rather than redid it: C3-windows' second half ran `seed/README.md`'s Windows
line, `-Wl,/STACK:67108864`, with and without the five members (its lines
107-108): exit 0 both, 0 errors, +136,192 bytes, one warning more
(`wcscpy`, `hero_tls.c:2079`), five System32 DLLs more, `--version` the same.
`sed -n 20,30p seed/README.md` in my copy names that flag on line 24, the
line C3-windows cites. So the stack-flag line is the line C3-windows ran.

**At start, on Linux, the members load nothing**: `hero_tls_load` runs under
`pthread_once` from `hero_tls_arm_ready`, which only `hero_tls_available`
and the calls that make a connection reach (`hero_tls.c:2861-2864,
3716-3727`), and no member has a `constructor` (`grep -n constructor` over
the five, none). Measured, `slim.sh`: the compiler built from the seed in
bare slim twice, the plain line (22,008,168 bytes) and the line with the five
members (22,161,256, +153,088 with Debian's clang 19.1.7; C3's +218,616 was
clang 22.1.8), then `libssl3t64` removed:

| `libssl.so.3` absent | `--version` | `check /dev/null` | `check roman.hero` | `build` | the built program | `run` | `fmt` | `doctor` | `add` (a `file://` index, no git) |
|---|---|---|---|---|---|---|---|---|---|
| plain `heroes` | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| `heroes` + the five | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |

Identical exit for every verb asked, both printing `heroes 0.7.0` / `sources
6a6f271f7d98b0d9`; `add` is `error[no_git]` for both (`file:///nowhere`
needs git today, the shared brief's point). Panel 242's `-lcurl` heroes exits
127 on such a machine (its report, line 197); **a `heroes` holding
`hero_tls` starts on it, and only the verb that reaches the network says
`HERO_TLS_UNSUPPORTED`**, at the call. `check /dev/null` is 2 for both
because `/dev/null` is no `.hero` file (unread further; the same for both is
what this row asks). Nine verbs of the table's, not all of them: the rest is
an inference from the code above.

On macOS the three frameworks are linked at start (`otool -L`, C3), and they
are the system's own, on every macOS; on Windows the five DLLs are
System32's (C3-windows, R3-windows). Neither is a library a user installs.

## Q3: route (e), each platform's own HTTP stack (23:28-23:29)

Compiled, not run (`ffi270/route-e/`):

| binding | what the C needs | what clang checks | result |
|---|---|---|---|
| libcurl, through its own header | `curl_easy_setopt(CURL *, CURLoption, ...)`, every option a value past `...` | **nothing past the `...`**: `route-e/curl_wrong.c`, four wrong values (an `int` for a `char *` URL, a `char *` for a `long` timeout, an `int` for a `curl_off_t` cap, an `int` for a `long`) against the SDK's curl 8.7.1 header, `clang -Wall -Wextra`: **exit 0, 0 warnings**. curl's own checker, `typecheck-gcc.h`, is included only where `__GNUC__ == 4 && __GNUC_MINOR__ >= 3` or above (`curl.h:3222-3224`), and clang says `__GNUC__ 4`, `__GNUC_MINOR__ 2` (`clang -dM -E`) | defect 2421's class, the value past `...` read wrong, **with the header present** |
| libcurl through `dlopen` on Linux | the same calls with no header at all (libcurl's `-dev` is not on a user's machine): every `CURLOPT_*` number and every option's type copied by hand | nothing, by construction | panel 242's veto reaches it whole, and more: the numbers too are unchecked |
| WinHTTP | `route-e/winhttp_get.c`, 48 lines: `WinHttpOpen` with the automatic proxy, `WinHttpSetTimeouts` (30 s, 60 s), 5 redirects and never https to http by `WinHttpSetOption`, `WinHttpReadData`, wide strings | every call's prototype (no `...`); `WinHttpSetOption`'s value is a `void *` and a length, unchecked | `zig cc -target x86_64-windows-gnu -municode -Wall -Wextra ... -lwinhttp` (mingw-w64's header, zig 0.15.2): exit 0, 0 warnings, an `.exe` of 563,200 bytes, unrun |
| CFNetwork (C) | `CFReadStreamCreateForHTTPRequest` | the prototypes | `'CFReadStreamCreateForHTTPRequest' is deprecated: first deprecated in macOS 10.11 - Use NSURLSession API` |
| `NSURLSession` from C | every message a cast of `objc_msgSend` | **nothing**: `route-e/cfnet.c` passes a `long` where `dataTaskWithURL:` takes an `NSURL *`, `-Wall -Wextra`: 0 warnings | an unchecked call per message, or an Objective-C member in the runtime |

**Beside (d)**: (d) adds **no new foreign signature** to the compiler on any
platform. Every call it makes is to the runtime's own headers, which clang
checks against their definitions at every build (`hero_tls.c` includes its
own header first, its comment says, *so a definition with another signature
than the header's is `conflicting types`*), and the one hand-copied ABI under
it, OpenSSL's 45 functions, I checked above and can be checked by the net.
(e) adds three bindings of three stacks, of which one (libcurl) is unchecked
past `...` even with its header and two (CFNetwork's stream, `objc_msgSend`)
are deprecated or unchecked. WinHTTP alone is a clean C binding; it buys the
system's proxy settings for free, which (d) on Windows reads through
`hero_proxy.h` and then tunnels itself.

## Q1, step 5: the stall bound, measured, and repaired in my client (23:24-23:32 by `date`)

The two stall rows, `/stall` (100 bytes promised, 10 sent, then 90 s of
silence) and `/trickle` (one byte every 5 s), run on the Mac under `timeout
200` at 23:24:44: **`exit 124`, `timeout` ended it**. My first stall bound
kept 60 s windows end to end and counted the head's bytes in the first, so
a stall ran up to twice the window: `/stall` ended only at the server's own
close at 90 s, `/trickle` would have ended at about 120 s, past the 200 s
the two shared. Repaired the way curl reads `--speed-limit 1 --speed-time
60`: one-second buckets, and once 60 s have passed since the request, fewer
than 60 bytes over the last 60 s is a stall, asked every second (each read's
deadline 1 s, `hero_tls_set_deadline`). Rebuilt (0 warnings) and run again
at 23:29:53:

```
1 FAIL curl-code 28 status 0: the transfer stalled: fewer than 60 bytes in the last 60 seconds
2 FAIL curl-code 28 status 0: the transfer stalled: fewer than 60 bytes in the last 60 seconds
connections opened 2
exit 28
```

(`ffi270/stall-mac2.out`, written 23:31:54.) The lesson for the sitting:
curl's three bounds are three lines of curl's words, and the first version of one of them was wrong in a way
only a server that stalls on purpose showed. Whatever writes the transport
owes these cases as tests (`server.py`'s paths are a list of them).

## Q5: the floors, from the C side (23:31-23:34 by `date`)

**macOS: the TLS member sets a floor of its own, macOS 15.5, and nothing
says so.** Each of the four Apple members compiled at five deployment
targets with availability made an error (`MACOSX_DEPLOYMENT_TARGET=<t> clang
-c -I runtime -Werror=unguarded-availability-new -Werror=unguarded-availability
runtime/platform/<m>.c`): `hero_net`, `hero_stream`, `hero_time` clean at
10.15, 11.0, 12.0, 13.0 and 14.0; **`hero_tls` refused at all five**,
`'sec_protocol_metadata_copy_negotiated_protocol' is only available on macOS
15.5 or newer`. The call is `hero_tls.c:4467`, in `hero_tls_apple_chosen`,
which reads what every handshake chose, unguarded (no `__builtin_available`
in the file, `grep`). With default flags at 13.0 it is **one warning and exit
0**, and the client linked at 13.0 carries `minos 13.0` and `(undefined)
weak external _sec_protocol_metadata_copy_negotiated_protocol (from
Security)` (`nm -m ffi270/hget-mac13`). A weak import the loader leaves NULL
on a system without it, called on every connection: on macOS 13.0 to 15.4 I
expect a call through NULL at the first handshake. **Unrun: no macOS older
than 27.2 here**; so this is an inference from the binary's import, put as a
question for whoever has such a machine. It bites today, not only under
route (d): R1 measured that `MACOSX_DEPLOYMENT_TARGET` reaches clang through
`heroes build`, so any program taking the TLS member, Rebel's `http`
included, built for an older macOS has this import. **For the coordinator to
file as a defect** (I have no GitHub write): `hero_tls.c:4467` unguarded
below 15.5, the runtime's floor for TLS unstated, the shape beside it being
every unguarded availability-marked call of a platform member compiled for
macOS, which the compile above asks of four of them (the others unasked).

**glibc**: the members add no `GLIBC_` version (C3). The OpenSSL floor sits
on the same machines: `hget-linux`, built in the CI image (glibc 2.41), run
in `ubuntu:22.04` (`Ubuntu 22.04.5 LTS`, glibc 2.35, its own `libssl.so.3`,
version unread; no CA bundle): `tls available 1`, the system's store
`kind 32 ... unable to get local issuer certificate`, and with the one
`GTS Root R4` root `200 4426` and `200 90401` over one connection, the Mac's
FNVs. So the 45-function table loads and works on that OpenSSL 3 too, and
route (j) reads `200` on bare Ubuntu 22.04 as on bare Debian 13. A shipped
`heroes` built in an older image (route b) lowers `GLIBC_2.34` with no
change in this member (inference: it calls no versioned symbol C3 did not
list).

**Static and musl: a static `heroes` cannot reach the system's OpenSSL at
all.** `ffi270/musl/dl.c`, a `dlopen("libssl.so.3")` as `hero_tls_load`
does, linked `zig cc -target aarch64-linux-musl -static` (exit 0, `statically
linked`), run in `ubuntu:22.04` and in the CI image, both holding
`libssl.so.3`: `dlopen libssl.so.3: NULL: Dynamic loading not supported`,
exit 1. So under route (d) a static musl `heroes` answers
`HERO_TLS_UNSUPPORTED` to every fetch, unless a TLS library is compiled into
it, which is the opposite of the author's 2026-11-16 choice (*the system's
own TLS*, `hero_tls.h:17-20`). And task 3158 is larger than R4's eight
compile errors: `ffi270/musl/ctx.c`, `getcontext` and `swapcontext`, links
for `aarch64-linux-gnu` and is refused for `aarch64-linux-musl`, `ld.lld:
error: undefined symbol: getcontext`, `swapcontext` (musl declares them and
defines neither). The runtime defines and wraps the context calls and finds
the C library's own by `dlvsym` (`siglookup.c:233-270`, the table
`hero_dl_ours`; 19 files of `runtime/parts/` name them, `grep -c`), so a musl
arm needs its own context switch as well as replacements for `dladdr1` and
`dlvsym`: read, unrun. **A musl build is not a channel's need from my
seat**: it would remove the one route by which the compiler reaches TLS
without carrying a TLS library.

**Windows**: R3 and C3-windows show System32 DLLs only and a static CRT. The
member names `SCH_CREDENTIALS` (`SCHANNEL_USE_BLACKLISTS`, `hero_tls.c:65`),
whose oldest Windows I have not run; a question for the box, unrun.

## Q4: question 2 on the box, asked of the coordinator (written 23:34 by `date`; unrun)

The box is the coordinator's to start; this is what I would run there, in a
`C:\w\panel270-ffi` folder, after copying G1's two scripts
(`toolchain-open-scratch/g-index/scripts/make_repo.sh` and
`catfile_compare.py`) and E2's index folder (`g-index/prog/idx`) with
`COPYFILE_DISABLE=1 tar --no-mac-metadata --no-xattrs`:

```sh
git --version                                        # Git for Windows' own words, recorded
sh make_repo.sh git/small 4 v0.1.0 && sh make_repo.sh git/forty 39 v0.1.0
git -C git/forty config core.autocrlf                # must read true
python -I catfile_compare.py git/small v0.1.0 work; python -I catfile_compare.py git/forty v0.1.0 work
# G1's question on Git for Windows: batch vs blob byte-identical 5/5 and 40/40, CR bytes 0 in both,
# and the control checkout gaining CRs
# then E2's index with System32's curl.exe alone on the PATH (C1-windows: curl 8.16.0, Schannel):
mkdir app && env PATH="/c/Windows/System32:$(dirname $(command -v clang))" ./heroes.exe add rebel --index file:///C:/w/panel270-ffi/idx -C app; echo "exit $?"
# if that reads error[no_git], the absolute file:// asks git too (transport.root_of, G1): add Git for
# Windows' git.exe to the PATH and run again; the first answer is itself the row's finding
# and the same over https: E2's serve.py on 127.0.0.1:8443 with its own certificate, which
# Schannel will refuse unless that certificate is in the user's store: the row to read is the words.
```

What each answer would change: a difference between `--batch` and `blob`
under Git for Windows refuses route (b) of question 2 on Windows; `heroes add`
at exit 0 with System32's `curl.exe` alone says route (a) needs no install on
a Windows that carries System32's `curl.exe` (C1-windows: the box does; a
client Windows is its inference, unrun) and leaves question 1's
Windows half to the message and the process count, not to availability.

One more reading of the check of step 2, at 23:35 by `date`: `abi_check.py`
run inside `heroes-linux-arm64:latest` against its own `libssl-dev`
(`3.5.10-1~deb13u1`, `/usr/include/openssl/ssl.h` present): `OpenSSL 3.5.10
(/usr/include): functions differing 0, deprecated 0 [], numbers: clang exit
0, 0 errors`. **So the CI's Linux image can run that check today**; the
server of step 3 was stopped by its PID (94966) at 23:35:20, nothing of mine
left running (`pgrep`, `lsof`, `docker ps`).

## Verdicts (written 23:35 to 23:36 by `date`)

My ground: design.md §1.11 (line 484; the FFI is every package's door to the
platform) and §1.12 (line 667: *a Heroes program must not segfault*, and
*the compiler and the runtime check rather than assume*), §4.19 (line 2719).
No route the sitting lists breaks the C ABI or makes a binding harder, so
**no veto**; two findings come close to my veto's second ground (memory
nobody checked), and each is a condition below.

**Question 1, `curl`.**
- **Route (d), HTTPS over `hero_tls`: adopt, with conditions F1 to F5.** It
  adds no foreign signature to the compiler on any platform (17 calls, all to
  the runtime's own headers, which clang holds to their definitions), reads
  many files over one connection (six URLs, `conn 1`, on the Mac and in
  Linux), and its link costs nothing at start where libssl is missing (Q2).
  The HTTP/1.1 client itself should be **Heroes over `extern "hero_tls.h"`**,
  not C in the runtime: my C client is 857 lines (`wc -l`) and its first stall
  bound was wrong; in Heroes the parsing is bounds-checked and only the 17
  calls cross the boundary. (Whether the compiler may bind the platform
  layer is the compiler-engineer's; C3 says the seed's line takes it with no
  flag.)
- **Route (e): refuse libcurl in every form** (its `...` is unchecked even
  with its header, Q3, panel 242's veto reaching it), **refuse CFNetwork's
  stream** (deprecated since 10.11) and **`NSURLSession` from C** (an
  unchecked `objc_msgSend` cast per message). WinHTTP alone is a clean
  binding; I see no reason to take it beside (d), whose Windows arm read
  `200` on the box (C3-windows).
- **Route (j), carried roots: adopt only as the fallback where the machine
  has no store at all** (`store_probe`'s `NONE`), the whole bundle of the
  release's own build image (148 roots, 222,073 bytes today), never a
  one-root pin (the host's anchor is a CDN's choice: `GTS Root R4` today),
  and said on stderr each time it is used. Never where a store exists: a
  non-empty `roots` replaces the system's (`hero_tls.h:197-199`), which would
  undo the author's *a security update of the system reaches every program*
  (`hero_tls.h:17-20`). The conservative alternative, recorded: no carried
  roots, and F3's message naming `ca-certificates`.
- **(a), (b), (g), (h), (i)** touch no C of mine; I have no objection from
  the boundary, and (a)'s 2,141 processes (C2) are the cost (d) removes.

**Question 2, `git`.** No objection from the C side to (a), (b) or (c): all
three keep git a program and cross no C boundary; (b)'s byte-identity on
Windows is the box's to read (Q4). (e), a git client in the compiler, is the
one route that adds an inflate (a C library, or one written in Heroes);
unrun here, and panel 242's measured exit 127 for a linked library is the
shape to measure before it.

**Question 6, the floors.**
- macOS: **a channel sets `MACOSX_DEPLOYMENT_TARGET` at its build (R1's
  route b), but not below 15.5 for a `heroes` that holds `hero_tls` until
  `hero_tls.c:4467` is guarded** (F2 below).
- glibc: route (b), an older build image; the members add no version.
- **Static and musl: refuse as a channel's need under route (d)**: a static
  binary cannot `dlopen` the system's OpenSSL (`Dynamic loading not
  supported`, measured), and the runtime's context calls have no musl
  definition (measured at link). Task 3158 stays the runtime's, not a
  channel's.
- `-O`: no ruling from my seat; a leak through C is judged at `-O0` on
  every leg (`.claude/rules/platforms.md`), which `build`'s `-O0` default
  keeps.

## Conditions

- **F1 (the ABI nobody checks).** The 45 OpenSSL signatures and 29 numbers
  of `hero_tls.c:2689-2770` are held by a check in the net, run where
  OpenSSL's headers are (the CI image has them, read above), red on any
  difference: `ffi270/abi_check.py`'s question, written in the harness's
  terms. The same for `hero_crypto.c`'s `dlopen` of the same libraries
  (`rebel.yml:647`; its table unread by me). Without it, route (d) makes an
  unchecked ABI the compiler's door to every package on Linux, and I would
  turn this to a veto.
- **F2 (a NULL call on older macOS).** `hero_tls.c:4467`'s
  `sec_protocol_metadata_copy_negotiated_protocol` guarded by
  `__builtin_available(macOS 15.5, *)`, the protocol read as none below it,
  and the member compiled in the net at the oldest deployment target a
  channel will state with `-Werror=unguarded-availability-new`; until then
  the floor of a `heroes` with TLS is 15.5, stated.
- **F3 (the words).** The Linux arm tells a machine with no store apart from
  an untrusted authority (OpenSSL's own defaults, `store_probe.c`'s four
  calls, their signatures held to the header), so the compiler can say
  *install ca-certificates* as plainly as C5 says *install curl*; and
  defect 3217 repaired, *no OpenSSL 3* and *could not be opened* told apart
  from *opened, one function missing*.
- **F4 (the proxy).** On macOS a `CONNECT` proxy through Network.framework
  (`nwproxy.c`, macOS 14 and newer, compiled), or route (d) does not take
  `HTTPS_PROXY` from `curl` on macOS until it does: said in the message, not
  silent. Linux tunnels today (measured).
- **F5 (the cases).** The transport's tests include `server.py`'s cases:
  both framings, chunk extensions and trailers, a cap from `Content-Length`
  and mid-body, six redirects, a redirect to `http://`, a host change, an
  idle close then reuse, a stall and a trickle, and a proxy tunnel.

**What would change my verdict**: F1 refused, which leaves unchecked memory
in the compiler's path (to veto); or a measurement that the Heroes client
over `hero_tls` cannot keep curl's bounds (the stall, the cap, five
redirects) on one of the four legs (to refuse (d) for that leg).

## Prediction

**At M-delivered-toolchain's close**, if the transport is route (d):
`heroes add rebel` of Rebel 0.1.0 from an `https://` index starts **0**
`curl` processes and **fewer than 30** TLS connections in all, one open at a
time per host and reused while the server keeps it alive (measurement C2:
2,141 `curl` processes for the same add; how many requests the index's host
serves on one connection is unread, and is this bound's risk), and on a bare `debian:trixie-slim` with
`clang` installed `--no-install-recommends` it ends either at exit 0 (route
(j) taken) or with a message naming `ca-certificates`, and **never** with
OpenSSL's *unable to get local issuer certificate* as the only words. False
if either count or that message is read otherwise.

## Files (all under `.claude/worktrees/p270-ffi-pragmatist/ffi270/`)

`hget.c` (the client), `server.py` (the cases), `abi_check.py` and
`hand_table.h` (the ABI check; `abi_check.out`, `abi_check_mutant.out`),
`store_probe.c`, `store_check.c`, `nwproxy.c`, `route-e/` (`curl_wrong.c`,
`cfnet.c`, `winhttp_get.c` and logs), `musl/` (`ctx.c`, `dl.c`), the
container scripts `linux1.sh`, `slim.sh`, `slim2.sh`, `store.sh`,
`u2204.sh` (the first three with their `.out`; the last two printed into this report), `roots/` (Debian's bundle, the one-root pin),
`pki/` (the throwaway CA).
