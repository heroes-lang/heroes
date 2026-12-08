# M-deployable-binary — what the machine that RUNS a program needs


**Scheduled 2026-09-10 by author decision**, from § What production-ready means
row 4, which had no owner at all: M-install-channels answers *how do I get the
compiler*, and nothing in this file answered *what does the machine running my
binary need*.

**What it delivers**, three measurements and one decision. `otool`/`ldd` on a
built binary on **each** platform, written into `docs/platforms/`. Whether a
binary built against the CI image's glibc runs on an older server, and what it
says when it does not. Whether a Linux binary can be **static**, which is the
difference between a `scratch` image and a distro image — `design.md:708-710`
already records that macOS has no static libc, so one flag cannot answer for
three platforms. And the decision: **`heroes build` defaults to `-O0` while
`run` defaults to `-O2`**, so the artifact somebody ships is the slow one unless
they know to ask. A changed default, a `--release` alias or one sentence, and
§10's stopping rule judges a flag here like any other — but not silence.

**What warrants it is one measurement and one silence.** On this Mac a Heroes
binary links `/usr/lib/libSystem.B.dylib` and nothing else, so it carries no
sidecar; the same question on Linux and on Windows is **unrun**.

**Why here.** Before M-install-channels: a channel that installs a compiler whose
output nobody knows how to ship is half a channel. A row of its own and not that
row's bullet, because they are two deliverables — the compiler, and the user's
program — which is §14's own test.

**What it does not deliver**: any outward act. **Soundness lane**, unless the
`-O` decision takes a flag.

## Retired into M-delivered-toolchain, 2026-12-08

**Retired 2026-12-08 into M-delivered-toolchain**, at row 80, by the author's answer *1a* of that evening
(`docs/roadmap/scheduling.md`). This page asked to stand before the channels, *a channel that installs a
compiler whose output nobody knows how to ship is half a channel*, and the channels stand in that row since
that morning, so the one place left for the order is the same row. What it delivers, the three
measurements and the `-O` decision, is that row's, the decision a question for its opening sitting (task
3199). Nothing above this line changes, and the row numbers above are those of their dates.
