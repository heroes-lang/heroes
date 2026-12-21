# Panel 274, compiler-engineer (read `00-shared.md` first)

Your ceiling is design.md §1.1, §1.7 and Part 5, reached by grep; you veto a core construct or a breach of
the ceiling. Since 2026-11-22 the most robust solution wins (CLAUDE.md § Precedence), so a cost you
measure is reported and weighed, never a reason by itself to take a weaker route. Your copy is
**`.claude/worktrees/274-compiler-engineer/`** (00-shared § 8: made by the coordinator, or by you with
`git worktree add --detach`, then `rm -rf build`; build from the seed in it, three stages, the third reads
`sources 7054be7c6f54261f` as it did in the coordinator's worktree; never build in the repository; never
print a credential; no paid run). Your report: `.claude/worktrees/panel-274/docs/panel/274-reports/compiler-engineer.md`,
written as you go. **A build here takes minutes**: in the coordinator's worktree stage 2 read `real 214.66`
and stage 3 `real 258.28` beside other work (00-shared § 5 and § 8), so run each stage as its own command,
in the background, and read its log; one foreground command holding both passes the 600 s a seat's command
is watched for (`.claude/skills/panel/SKILL.md` step 3c).

## What you judge: Q2 to Q8, the compiler's half of each

1. **Where every line lands, cited by file and line count.** The files the routes touch are in 00-shared
   § 5 (`wc -l` at `6ba5b3d4f`). The fetch path: `compiler/fetch/index_source.hero` (509, the protocol and
   `HEROES_INDEX` at 49), `index_files.hero` (112, line 68 hashes each file as it lands), `staging.hero`
   (587, line 139 the staged tree), `placing.hero` (89, line 49 the placed tree, defect 3320),
   `build_list.hero` (280), `listing_read.hero` (92, the strict reader); the fingerprint
   `compiler/module/fingerprint.hero` (402) and its runtime door `runtime/parts/sha256.c` (126,
   `runtime/hero_compiler.h:80-89`, `runtime/runtime.c:405`); the recheck at every build
   `compiler/module/packages.hero:240` (panel 235's R7). Price stage 1 (the index's signature) and stage 2
   (the log, inclusion and consistency proofs) apart.

2. **What every build pays, measured (Q5 and Q5').** That a build reaches the recheck is settled: the
   critic ran it, and this repair re-ran it (00-shared § 5): one bit flipped in a placed `logo.png`, a file
   no module reads, its size and modification time kept, and the next warm `build` exits 1 with
   `error[package_unread]`, as do `check`, `test` and `doc`; no size-or-time shortcut stands in front of the
   hash (`packages.hero:229-230` and `fingerprint.of(package.opened)` at line 240, and a second tree hash at
   `module/placed_beside.hero:135`, asked at `packages.hero:131`, where another tree of the same package
   stands beside the entry's). Start from the critic's price, `heroes check` of a two-line program reading
   `<rebel>/semver`, placed `user` 1.70 to 1.78 s against 0.65 to 0.69 s for the same tree by a `path`
   entry, about 1.0 to 1.1 s of CPU a `check` for the recheck, read at load 5.9 to 7.3 and so **a price to
   plan by, not a measurement of speed**. Measure it again in your copy with a placed package from a
   `file://` index (Rebel 0.1.0 is 2,142 files at `a99310e6b` by 064's count: re-count it), `heroes check`
   and `heroes build` with the cache warm, by the latency rule (best of N stated runs, the first discarded,
   a run whose `real` stands more than 0.1 s above `user` plus `sys` discarded, **the machine still**:
   `.claude/rules/verification.md` § The latency ceiling's instrument; if it cannot be still, say so and
   give the ratio). Then price **every Q5 route on both paths**, `add` and every `check`, `build`, `test`
   and `doc`: arithmetic on 064's per-pass costs is an inference and says so (00-shared § 4 Q5 carries the
   arithmetic: route (b) about 40 s a pass at `-O0`, 6.2 s at `-O2`, per check), a prototype in your copy is
   a measurement. And judge **Q5'**, what the recheck verifies, routes (f) to (h) of 00-shared § 4: the
   recheck's purpose by its own comment is an edit after placement (`fingerprint.hero:16-18`), and
   `fingerprint.hero:20-29` already writes a per-file listing, `heroes.list`; may the recheck be cheaper
   than `add`'s two hashes and still be the `sum` of R7's and R19's words, and what each route gives up
   (a stamp of size and time is the hole the critic's bit-flip measured).

3. **The hash routes (Q5)**, each priced: C in the runtime beside `hero_file_sha256` (what every
   program's runtime then carries, which panel 235's R6 asked measured before its SHA-256 door landed:
   measure the object's size and whether dead-stripping removes it from a program that never fetches);
   Heroes inside `compiler/`, written by the compiler, never copied from Rebel (`.claude/rules/rebel.md:19`;
   whether 3218's *4c* (panel 270) is a precedent here is 00-shared § 2's question); the system's cryptography
   through the platform layer. Beside each, defect 3320's third pass removed, and `-O0` against `-O2`
   (`compiler/cli/verbs.hero:43` reads `-O0` today; feature 1080 holds R6's `-O2`). 064's two-hash add
   was 135.52 s against 15.06 s at `-O0`: say what it would be under the route you recommend, measured or
   marked as arithmetic. **The in-tree template for route (b)** (the critic's F20, each read in this
   repair): `compiler/cli/sha256.hero` (292 lines), SHA-256 in Heroes, used through `use cli/sha256` by
   `module/placed.hero:11`, `cli/check_json.hero:40` and `module/fingerprint.hero:33`; its header (lines 8
   to 17) keeps 32-bit words inside an `i64`, every sum masked, because an `i64` that overflows aborts (spec
   § 7), and records its cost at `-O0`, *"1,686, 1,692 and 1,695"* instructions retired a byte (defect 383);
   `compiler/mutate/sha1.hero` (169 lines) uses the same 32-in-64 trick. SHA-384's words are 64 bits wide
   and do not fit that trick: Rebel's `crypto/internal/rounds512.hero` holds each as *"a word of 64 bits
   held in an `i64`, its highest bit as the sign (`crypto/internal/word`)"* (its lines 4 and 5), so the
   compiler's own SHA-384 needs that arithmetic written in `compiler/`, and its cost a byte is a question
   the template's 1,686 does not answer. Route (c)'s floor: `runtime/hero_crypto_pbkdf2.h` (107 lines)
   binds HMAC-SHA-384 through the system on every platform today (its lines 65 to 70), and on Linux the
   platform layer loads OpenSSL 3's `libcrypto.so.3` at first use (`runtime/hero_crypto.h:41`); put under
   every build, that is a library every build of a program with packages would then need.

4. **The verifier (Q6)**, Heroes inside the compiler (3237's *3a*): its size. 064's C yardsticks are 500 lines
   for ML-DSA-87's verify without the hash and 305 for LMS/HSS (read, not re-run). Write the smaller of
   the two in Heroes in your copy far enough that the number is real, or say why you did not, and name the
   test vectors it would be held to (the standards' own, where they publish them: a question for the
   historian if you cannot find them). Where it lives (`compiler/fetch/`, `compiler/module/`, a new
   folder) and the ceiling `.claude/rules/module-shape.md` sets per module. A signed index reaches
   `compiler/fetch/made_index.hero` (69 lines), the index maker the compiler's tests use (`git grep -l 'use
   fetch/made_index' -- compiler` names `fetch/add.hero`, `fetch/fetch_all.hero` and
   `fetch/index_source.hero`): say what it would sign with.

5. **The client's state (Q3)**: where the last head lives, priced per home (none, the catalogue, `build/`,
   the user's home, `heroes.packages/`), against `.claude/rules/cli-surface.md` § Four input classes
   (*"a fifth input class is refused"*) and the falsifier there. Which home survives `rm -rf build` and a
   second machine, and what each gives up.

6. **The goldens (Q7, Q4)**: 120 `fetch` cases, 211 files of `tests/golden/fetch` holding `sha256-`
   (00-shared § 5). What a signed `file://` index needs in them (test keys and their state, or an
   exemption, and what that exemption would let through), and what panel 235's R19 fixed (*the
   fingerprint's algorithm, as the sum of a fixed tree*). Count the lines that move under shapes A and C
   with a command, not 064's survey. **And the strict `versions` line under shape A** (the critic's F21):
   `index_source.hero:96-114` splits a line at its first space and judges the rest as one sum, so shape A's
   inner space means a field the service later adds to that line can no longer be a space-separated third
   field; say what the reader would become, and whether that weighs against A.

7. **Feature 974 (Q8)**: measured first (00-shared § 5, the critic's runs re-run in this repair): `heroes
   check` passes a wrong `extern` result width, and any `build`, `run` or `test` whose program compiles the
   module holding the group refuses it, reached or not, a fetched package's included (`heroes add zb` 0,
   `check` 0, `build` 1). So on the platform that builds, a wrong width never links today, and Q8 asks WHEN
   (before the publish, or at a consumer's first build after an `add` that exited 0) and WHERE (which
   platforms), not WHETHER. Then: what a publish-time build runs, in which program, on whose machine; why
   `compiler/cli/check.hero` (454 lines, no clang: `grep -c -E 'clang|probe' compiler/cli/check.hero`)
   keeps panel 237's R4 line or does not; and whether the index's generator can record, per version, the
   platforms where it built, beside R5's oldest release (feature 3225's record), in a file no released
   compiler asks for.

8. **3223's home and its code (Q1)**: the service is outside `compiler/`; what it must compute exactly as
   the compiler does (the sum, the listing, the log's leaf hash), how the two are held to one answer (a
   shared golden, a test that runs both), and whether any of it pulls `compiler/` toward Rebel.

9. **The publisher's half (Q1b)**: if a version reaches the service by a `heroes` verb, what that verb
   costs in `compiler/cli/` (today 17 rows in `compiler/cli/table.hero`, none publishes), what it reads
   (the publisher's credential: an environment variable is an existing input class, a token file under the
   user's home a new one, `.claude/rules/cli-surface.md:103` and `:124`), and how panel 235's R6 (*"the verb
   that publishes or records a release refuses a catalogue holding one"*, a `path` entry) and R20 (*"the
   index applies C3's refusals at publish"*) land in code, in the verb or in the service.

## What you return

Your seat's structure (`.claude/agents/compiler-engineer.md`), then `## Custody` if you have a view (00-shared
§ 7), then `## Commands`. Your prediction names a line count or a harness number checkable at
M-delivered-toolchain's tag. A route you would veto says what would lift the veto.
