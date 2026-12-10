# Panel 270: the timed measurements, on a still machine (the coordinator, 2026-12-10)

The clocks the sitting owed (the plan's C2 timing, O1, C3's build seconds) and the
compiler-engineer's launch cost, which the critic's second pass read as taken beside
round 271's gate (`critic-reports.md` § 9a). Run by `toolchain-open-scratch/timed/run.sh`
after `prep.sh`, from `date` 00:25:03 to 00:38:44, on this Mac (Apple silicon, macOS
27.2), with ISSUES told before and after and running nothing (its message before the window opened:
*nothing of mine runs on this Mac now*), no container running (`docker ps`), the
machine held awake (`PreventUserIdleSystemSleep 1`), load 1.79 at the start and 2.47
at the end (`sysctl vm.loadavg`, every row's own reading in `timed.log`). Every clock
is `/usr/bin/time -p`; runs alternated in pairs, **the first pair left out**, the best
and the spread of the rest given. Scripts, `timed.log` and every run's output are in
the sitting's evidence archive.

The compilers: `heroes-next`, the compiler-engineer's stage 2 at `52c9b9a06` (today's
`curl` route, `sources 1b82ab8234c78c79`); `heroes-tls`, its prototype of route (d)
(`sources 00556928317a9f90`); `seedbase-bare` and `seedbase-fw`, one compiler (HEAD's,
`sources 6f13ec240e42ecc0`) linked without and with CoreFoundation, Network and
Security, the seat's own pair (`otool -L`).

## A: `heroes add rebel`, cold, three routes, one server

The compiler-engineer's `serve.py` (HTTP/1.1 keep-alive, TLS, 127.0.0.1:8472) over a
copy of its index (Rebel 0.1.0, 2,139 files, `find ... -type f | wc -l`), its own
authority trusted by `CURL_CA_BUNDLE` for `curl` and `SSL_CERT_FILE` for the prototype;
a fresh program folder each run. The third route is the version as one download, the
baseline the historian's prediction names: `/usr/bin/curl -o v.tgz` of
`rebel/0.1.0` as one gzip'd tar (13,894,633 bytes, `ls -l`), then `tar -xzf`.

| route | runs | best `real` | spread | `user` + `sys` at the best | connections, requests (server log) |
|---|---|---|---|---|---|
| `curl` per file (today) | 5 | **19.05 s** | 19.05 to 19.37 | 7.64 + 5.80 | 2,141 and 2,141 each run |
| route (d), `heroes-tls` | 5 | **4.12 s** | 4.12 to 4.21 | 3.50 + 0.50 | 3 and 2,141 each run |
| one archive | 5 | **0.38 s** | 0.38 to 0.62 | 0.14 + 0.20 | 1 and 1 |

Both `heroes` routes wrote `sum = "sha256-0808effc804ffb117750411a7512dfa2f7cc44fb93212e014329c36f2b1b1f38"`
in every run (`grep -o` of each folder's `heroes.toml`). Route (d) is 4.6 times
today's, the archive 10.8 times route (d) and 50 times today's. `curl`'s `real` stands
5.6 s above its `user` + `sys`: the server's work and 2,141 handshakes, which a
client's clock waits on by construction, not a machine that was busy (the other
routes' ratios are 0.1 s and 0.04 s).

**What a loopback server hides, read after the window** (`rtt.txt`, `rtt-reuse.txt`):
five fresh `curl` requests of `https://heroes-lang.org/robots.txt` read
`time_connect` 11 to 18 ms after the lookup and a first byte at 75 to 245 ms; five
requests in one `curl` over **one reused connection** (`num_connects` 1 for the first,
0 for the four after it) read a first byte at 119 ms for the first and **49 to 104 ms
for each of the four**. So 2,141 requests made one after another to a host like this
one would cost about 105 to 223 s (2,141 × 49 ms to 2,141 × 104 ms): **INFERENCE**,
one small file of the site and not the index (which no host serves yet), but enough
that route (d) sequential is not the answer on a real network, and loopback was.

## B: what the three frameworks cost a launch

100 launches a clock (`sh -c` loop), 8 pairs, the first left out:

| what | without the frameworks | with them | per launch |
|---|---|---|---|
| `heroes --version` | 0.23 s (0.23 to 0.25) | 0.33 s (0.33 to 0.35) | +1.0 ms, from 2.3 to 3.3 ms (+43 %) |
| `heroes check` of a one-line file | 1.15 s (1.15 to 1.22) | 1.26 s (1.26 to 1.31) | +1.1 ms, from 11.5 to 12.6 ms (+10 %) |
| an empty C `main` (the seat's `empty/bare`, `empty/fw`) | 0.15 s | 0.24 s | +0.9 ms: the loader's work alone |

The compiler-engineer's direction stands, now measured on a still machine: the cost
is the frameworks being loaded at launch (the empty `main` carries 0.9 of the 1.0
ms), so the lazy route removes it, owing the `__typeof__`-typed table the critic
measured (§ 9b).

## C: clang on the seed's line, without and with the five members

In a clean tree of `52c9b9a06` (`git archive`), 4 pairs: the line
`clang -I runtime seed/heroes.c runtime/runtime.c` **11.78 s** (11.78 to 11.87), the
same with the five members of route (d) **12.01 s** (12.01 to 12.18): +0.23 s, +2 %,
`real` within 0.2 s of `user` + `sys` on every row. Binaries 21,285,272 and
21,431,304 bytes (+146,032).

## D: `-O0` against `-O2` (O1)

- **The compiler built cold** by `heroes-next` in the clean tree, one run each (a cold
  build is one event): `-O0` **163.80 s** (`user` 122.31, `sys` 30.77), `-O2`
  **223.24 s** (177.75, 33.10); 30,070,312 and 16,984,920 bytes.
- **What each costs to run, `heroes check compiler/main.hero`**, 6 pairs: `-O0`
  **12.51 s** (12.51 to 12.59), `-O2` **3.68 s** (3.68 to 3.73): **3.4 times**.
- **Three examples built cold** (`binarytrees`, `collatz`, `checksum`, each alone in its
  folder, `build/` removed before each run), 4 pairs: `-O0` 1.02, 1.09 and 1.21 s,
  `-O2` 2.29, 2.36 and 2.53 s, **about 2.2 times**; binaries 445,560 to 451,096 bytes
  at `-O2` against 552,648 to 592,920 at `-O0` (about 20 % smaller).
- **Their run time is not measured**: every run of the three reads `real` 0.00 or
  0.01 s, under `/usr/bin/time -p`'s resolution, at both levels. What `-O2` buys a
  program that runs long is unmeasured by this sitting; the compiler's own `check`
  above is the one long-running Heroes program measured.
