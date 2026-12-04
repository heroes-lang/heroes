---
kind: decision
area: cli
milestone: M-rebel-packages-manager
filed: 2026-12-04
commit: none
github: none
---

- [ ] **panel 266** | A member of the platform layer is held to its system header by the project's CI, never by a user's build, and a member that does not compile where a program is built is told as the machine's; whether leaving such a member out is the fallback refused on 2026-11-25 | `docs/panel/266-a-member-of-the-layer-is-held-to-its-system-header-by-the-projects-ci-and-one-that-does-not-compile-here-is-told-as-the-machines.md`

    **Origin:** 2026-12-04, panel 266's synthesis, on defect 2865, whose lane (batch 40's cli-b) stopped on it as a sitting's ground the evening before, the author's *panel sì* the same evening; four seats of five sat (the blind seat's paid run unanswered).

    **Default today:** panel 234's R6 and panel 260's R5: a declared build pays the whole archive, so one member that does not compile on a machine stops every program saying `layer` with `internal error: the platform layer did not compile` (reproduced 2026-12-03 21:19, exit 2). Measured by the sitting: no packaged `cups.h` trips `hero_printing.c`'s asserts (Apple 2.3.4, Debian trixie 2.4.10, sid 2.4.20, Ubuntu 26.04 2.4.16, Fedora 45 2.4.19); a broken or foreign `cups.h` under `/usr/local/include` does.

    **Recommendation:** ratify R1 to R3. R1, (e1): `hero_printing.c` reads no system `cups.h` in a user's build; a check file the `runtime` suite compiles on every Darwin and Linux leg holds its layouts and the 34 functions it loads to `cups.h`, red never skipped, `libcups2-dev` on both Linux CI legs, one shared list for the loader and the check (built: exit 0 under a broken and a disagreeing header, four planted mistakes refused). R2, (c): a member that does not compile where a program is built is told as the machine's, the member, where clang stopped, its words, at exit 2, never `internal error`, never decided by where clang stopped. R3: the specification byte-equal.

    **What the author may turn:** question 3, whether leaving out a member that does not compile here, so that a program reaching no such member builds (route (b′), built by the compiler-engineer, with panel 260's per-member cache (g) to close the holes the critic read), is the fallback the author refused on 2026-11-25 (panel 260's line 322, *a rule hiding it would be a fallback*, and its ratified R5). If it is not, a later sitting builds (b′) with (g) and amends R5. And whether to pay the blind seat to read R2's message (unrun).

    ## Prior art

    `docs/panel/266-a-member-of-the-layer-is-held-to-its-system-header-by-the-projects-ci-and-one-that-does-not-compile-here-is-told-as-the-machines.md`, the historian's report `docs/panel/266-reports/historian.md`, every link read 2026-12-04 by the historian:
    - **Taken from Rust**: [libc's build script](https://docs.rs/crate/libc/latest/source/build.rs) reads no C header, and [libc-test's](https://docs.rs/crate/libc-test/0.2.134/source/build.rs) holds the layouts to the system's headers apart: R1.
    - **Taken from Go**: [x/sys/unix's README](https://go.googlesource.com/sys/+show/master/unix/README.md): the files are generated in a container from fixed sources, so a user's headers never matter: R1.
    - **Taken from Python**: [PEP 534](https://peps.python.org/pep-0534/): a module whose build failed was told only as *No module named* at its import: R2 tells the cause where it fails.
