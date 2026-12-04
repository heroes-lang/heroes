---
kind: decision
area: cli
milestone: M-rebel-packages-manager
filed: 2026-12-04
commit: none
github: none
---

- [ ] **panel 267** | A long flag that takes a value takes it after `=` too, the value whatever it opens with, while a value forgotten before another word that opens with `-` is still refused and `add`'s and `fetch`'s texts stay as panel 235's R19 fixed them | `docs/panel/267-a-long-flags-value-may-be-written-after-an-equals-sign-and-a-forgotten-value-is-still-refused.md`

    **Origin:** 2026-12-04, panel 267's synthesis, on defect 2575, whose lane (batch 41's cli) stopped on it as a sitting's ground that night, the author's *panel sì* of 2026-12-03 for this milestone; three seats sat (the ffi-pragmatist not seated, the blind seat's paid run unanswered).

    **Default today:** every word that opens with `-` after a flag that takes a value is refused as a forgotten value (`compiler/cli/argv.hero:171`), and `heroes` reads no `=` form (`--only=--help`: exit 2). Measured by the sitting: a path reaches a dash-led name as `./-x`; `--tag -x` is refused one layer below by design; `--only " -1"` already selects; the one shape no command line reaches is a test title that opens with `-`, and 0 of the tree's 24,456 titles do.

    **Recommendation:** ratify R1 to R4. R1, route (a): `--<flag>=<value>` on every long flag that takes a value, the value everything after the first `=`; the dash guard kept by the first character alone, never by the command's table (route (e) built: `-o --release` wrote a file of that name at exit 0); `-o=x`, `-C=x` and `-ox` refused; an empty value refused (defect 349); `run`'s `--` unchanged; `argv.hero` split back under its ceiling (+76 code lines, all in `compiler/cli/`). R2: where the next word is a flag of the command the refusal keeps today's text, so `fetch`'s goldens pass unchanged (panel 235's R19); `add` and `fetch` take `=` like every verb, pinned by a new `fetch` case. R3: one reader for `heroes`, Rebel's `flags` reading none of its arguments; the rule and each deliberate difference from Rebel's `flags` written once in `.claude/rules/cli-surface.md`. R4: the specification and design.md byte-equal.

    **What the author may turn:** question 2, whether the amendment of 2026-11-22 (*the most robust solution now always wins*) reaches a choice where no crash, corruption or wrong value is at stake, as the spec-warden read it to waive Principle 0; if it does not, the conservative route is the refusal's message alone naming `./-x` and a part of the title (route (d)). Question 3, whether R2's new `fetch` case, which widens what R19 fixes by one spelling and changes no byte R19 fixed, may land before the package manager's second version. And whether to pay the blind seat to read R1's help and message (unrun).

    ## Prior art

    `docs/panel/267-a-long-flags-value-may-be-written-after-an-equals-sign-and-a-forgotten-value-is-still-refused.md`, the historian's report `docs/panel/267-reports/historian.md`, every link read 2026-12-04:
    - **Reached first by Rust's clap**: [clap 4.5.53, `src/_concepts.rs`, Argument Parsing](https://docs.rs/crate/clap/4.5.53/source/src/_concepts.rs): a long flag's text runs to a `=`, everything after the `=` is taken as a value, and a value that starts with `-` needs `Arg::allow_hyphen_values` or `Arg::allow_negative_numbers` to be accepted.
