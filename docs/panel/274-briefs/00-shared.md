# Panel 274, shared brief: the service that publishes, the signed index, and a binding built before it is published

Written from 00:56 on 2026-12-21 (`date`), read-only on the tree, in the worktree
`.claude/worktrees/panel-274`, branch `panel-274`, at `6ba5b3d4f` (`git log --oneline -1`), `git status
--short` empty when the writing began. Every number, path and count below carries the command that
produced it, run while this brief was written; a fact read from a record and not run again says so and
names the record. M-delivered-toolchain's **step U**: a FULL panel (spec § 1 moves, and a tool surface
and an architecture are ruled), five seats and the completeness critic, which reads these briefs first.

**Repaired after the critic's first pass** (`274-reports/critic-briefs.md`, findings F1 to F27), from 01:32
on 2026-12-21 (`date` read `Mon Dec 21 01:32:03 CET 2026`), at the same commit; what changed and the
command behind each new fact is `274-reports/briefs-repairs.md`. A fact marked *the critic's* was measured
by the critic in this sitting, between 01:07 and 01:30, with the command its report names.

## 1. The proposal, in ten lines

```
1. 3223: the service that publishes is a Heroes program with Rebel, in 3224's generator's home; it keeps an
   append-only log (a Merkle tree) of every published version's name, version and sum, each withdrawal mark
   and each name's first publisher, served as static files of the bucket `heroes-index` beside the index's files.
2. 3237: every head of that log is signed by LMS SHA-256/192 and by ML-DSA-87, both required; `heroes add` and
   `heroes fetch` verify both signatures, the sum's inclusion in the head and the head's consistency with the
   last head they kept, before they trust a sum; sums, listings and the log's tree are SHA-384 and SHA3-384, both checked.
3. spec § 1, each of its three `sum` lines (48, 54, 58), shape A:
   - sum = "sha256-<64 hex digits>"
   + sum = "sha384-<96 hex digits> sha3-384-<96 hex digits>"
4. 974: a version whose package holds an `extern` group is built against its headers, every module holding an `extern` group compiled, before it is published.
```

The exact three lines each variant writes are in `llm-ergonomist.md` § The change between the two variants and in
`README-coordinator.md`; shape A is the agent's recommendation recorded in
`docs/measurements/064-*.md` (a recommendation, read, not re-run), put here so the seats have one text to
attack, never as the sitting's choice.

## 2. What is already decided, and by whom (the retro-record half)

Read, not run, each from the place named. **The seats record real objections to these and do not stage
dissent** (`.claude/skills/panel/SKILL.md` step 1); the sitting is drafted open, `- [ ]`, because its
other half is provisional (the skill's step 5, defect 3186).

- **The author's answers of 2026-12-10 on feature 3237** (its body, `gh issue view 3237 --repo
  heroes-lang/heroes --json body`): *1a* a signed append-only log, a transparency log, in two stages, the
  index's signature first; *2a* in this milestone, before the index's first public release; *3a* the
  verifier written in Heroes inside the compiler, LMS SHA-256/192 (SP 800-208) and ML-DSA-87 (FIPS 204),
  **both required**; *4a* taken to this sitting with 3223, its measurements first; *5c* SHA-384 and SHA3-384
  both computed and both checked, for the sums, the file listing and the log's tree. The same body: *"By
  the author's word of that day the compiler does not take them from Rebel."*
- **Panel 270's R3, as the author's reading amended it** (decision 3218, the answers *1a 2b 3a 4c 5a 6b
  7a*; `docs/panel/270-*.md` § The resolution and § Author's verdict): the index is files a static host
  serves, one address per file, a published version's bytes never change; the service holds an append-only
  record of sums refusing other bytes, a withdrawal is a mark, a name is its first publisher's, every file
  the service adds and its shape decided before the next release, since the index's lines are read strictly.
  *4c*: `heroes add` asks the host for `gzip`. *2b*: `heroes` carries no roots, because *"a bundle inside a
  binary ages with the binary"* (the coordinator's reading that turned the recommendation, quoted there).
- **The host**: a Cloudflare R2 bucket `heroes-index` behind `https://index.heroes-lang.org`, the author's
  answer of 2026-12-20 (3224's comment, https://github.com/heroes-lang/heroes/issues/3224#issuecomment-7894709817,
  read with `gh issue view 3224 --json comments`); the custom domain connected only after the private
  trial, the author's act. The compiler holds the address once: `HEROES_INDEX` at
  `compiler/fetch/index_source.hero:49`, value `"https://index.heroes-lang.org"` (`sed -n 44,52p`).
- **The order**: the static half first, then the service that publishes (uploads, who holds a name, what a
  withdrawn version does), written in Heroes with Rebel (`web`, `http`, `sql/postgres`, `s3`, `oauth2`,
  `jose`, `semver`, `archive`, `crypto`, `metrics`, `tracing`), the author's choice of 2026-11-17
  (`docs/roadmap/milestones/M-package-index.md`, the paragraph *Decided 2026-11-17*). Refused that day:
  *a static index alone with publishing left to git and a request by hand*. Each of those eleven
  packages stands as a folder of `rebel/library/0.1.0/files/` (`ls -d` of each, all present).
- **The compiler takes nothing of Rebel**: `.claude/rules/rebel.md:19`, *"no `use <rebel>/…`, no
  catalogue, no copy of a Rebel function under another name"*. **A question, not a premise**: 3218's
  *4c* (panel 270) says Rebel's inflate is *"brought into `compiler/fetch/` as the compiler's own code"*; whether that
  is a copy the rule refuses, and whether it reaches SHA-384, SHA3-384, LMS or ML-DSA, is the sitting's to
  say, the author having said of 3237 that the compiler does not take them from Rebel.

## 3. The questions each route answers

- **Q1, 3223's engine and home**: what runs when a package's author publishes, where it runs, and where its
  code lives. 3224's generator's home is undecided: `ls rebel/` prints `examples generators library`, and
  3224's own body says only *"written by a program outside `compiler/`"* (`gh issue view 3224 --repo
  heroes-lang/heroes --json body`, read 01:36 on 2026-12-21); the coordinator's plan of 2026-12-20 (a
  git-ignored file no clone holds, quoted here so no reader needs it) says of 3224 *"its home is not
  decided"*.
- **Q1b, the publisher's half: how a version reaches the service** (no question asked it before the
  critic's F6). Whether a package's author hands a version over by a `heroes` verb (CLAUDE.md § 10, *"Any
  new capability is a `heroes` subcommand or flag"*, and `.claude/rules/cli-surface.md`'s stopping rule), by
  a web upload, or by a pointer request (Q1 (b)); **where the publisher's credential lives** (a token file
  under the user's home is a new input the four-class rule must judge, `cli-surface.md:124`, *"A fifth
  input class is refused"*; the environment is an existing class, `cli-surface.md:103`). The record already
  presumes a verb: panel 235's R6, *"the verb that publishes or records a release refuses a catalogue
  holding one"* (a `path` entry; `docs/panel/235-*.md` lines 631-632, `sed -n 629,633p`), and its R20, *"the
  index applies C3's refusals at publish, so it never serves a tree a consumer's fetch refuses"* (line
  801). Q8 (a), *"the author's machine builds ... before it uploads"*, presupposes an uploading client too.
  No verb publishes today (§ 5).
- **Q2, the log**: what one record holds, how the tree is built and served as static objects of the bucket,
  and the names and shapes of every file it adds to the index (read strictly by `heroes`: a third field on
  a `versions` line is `index_refused` today, `compiler/fetch/listing_read.hero:35,45,56` and
  `index_source.hero:93,102`, and a version listed twice at `index_source.hero:109`). **Which objects are
  mutable** (critic's F21): the signed head and each `versions` file change at every publish, while R3's
  *"a published version's bytes never change"* and 3224's comment (*"Publishing adds objects and never
  replaces the whole"*) describe the immutable ones; how a cache in front of the bucket is kept from
  serving an old head (a false rollback, or a consistency failure that is only stale), and what a client
  does with one.
- **Q3, what is signed and what the client verifies**: stage 1 (*the index's signature first*) and stage 2
  (the log), each named; what `heroes add` and `heroes fetch` check (the two signatures, an inclusion proof,
  a consistency proof); **where the client keeps the last head it saw**, if anywhere.
- **Q4, the sum's shape and the spec**: which spelling of a two-hash `sum` spec § 1 writes, and what moves
  with it. **And the strict `versions` line under shape A** (critic's F21): `index_source.hero:96-114`
  splits a `versions` line at its first space and judges the rest as one sum (`sed -n 96,115p`); under shape
  A the rest holds a space, so a field the service later adds to that line (R3: *"every file the service
  adds and its shape decided before the next release"*) can no longer be a space-separated third field.
- **Q5, the hashes**: in the runtime's C beside `runtime/parts/sha256.c`, in Heroes inside `compiler/`, or
  through the system's cryptography; how many passes an `add` makes; and what every build pays. **Every
  route is priced on BOTH paths**, `add` (and `fetch`) and every `check`, `build`, `test` and `doc` of a
  program that uses a placed package (Q5', § 5's measured recheck).
- **Q5', what the build's recheck of a placed tree verifies** (added on the critic's F1 and F5). Every
  `check`, `build`, `test` and `doc` re-hashes every byte of a placed tree today, warm cache or not
  (measured, § 5), and 064 priced only `add` (`grep -n -i -E 'R7|every build|packages\.hero'
  docs/measurements/064-*.md` prints nothing). The recheck's purpose, by its own comment, is to detect an
  edit after placement: *"a tree inside the program is a folder anything can edit, and an edited tree
  compiling at exit 0 is the outcome robustness refuses"* (`compiler/module/fingerprint.hero:16-18`), while
  trust against the index is decided by `add` and `fetch`. So: must the recheck be the full two-hash `sum`
  of R7's and R19's words, or may it be cheaper and still be the `sum`, and what each gives up (§ 4's Q5'
  routes).
- **Q6, the verifier** (Heroes inside the compiler, 3237's *3a*): its size, its home, its test vectors.
- **Q7, the keys**: how `heroes` holds the trusted public keys, how a key is rotated, what an index other
  than the default (a catalogue's `index` line) is verified with, and what the `file://` indexes of the
  goldens are signed with.
- **Q8, feature 974**: is a binding verified by a build before it is published; by whom (the author's
  machine, the service, a CI), on which platforms, and what a published version records of it.
- **Q9, custody, the author's**: § 7 below.

## 4. The routes on the table, and the route nobody listed

Each list is the coordinator's, enumerated from the records named; a seat that finds a route not here
says so first. For each question, **what would have to be true for a route nobody listed** is written
beneath it (CLAUDE.md § RUN IT, *the list is a measurement*).

**Q1, the engine** (panel 270's shared brief listed (d), (e), (f), `docs/panel/270-briefs/00-shared.md:295-301`;
panel 270 ruled the static half; `grep -n -i engine` over its synthesis prints lines 18 and 94 on the
publishing engine, the second the spec-warden's *"any engine whose consumer entry keeps `version` +
`sum`"*, and no R-item picks one of (d), (e), (f), a reading of R1 to R7):
(a) a service that takes uploads, authenticates the publisher (Rebel's `oauth2`, `jose`), computes the sum
with the compiler's algorithm, appends to the log and writes objects to the bucket (Rebel's `s3`; whether it
speaks to R2's S3 interface is a question); (b) an index of pointers a request amends, the author's variant
of 2026-11-23 (`M-package-index.md`, *A variant the opening sitting measures*): the service fetches the
pointed commit, sums it and records it; (c) no publishing step, the index derived from a forge on the first
request and the log refusing other bytes after it (panel 270's (f)); **(c) has no service taking uploads, so
it stands against the author's choice of 2026-11-17 and must answer its words**, *"then the service that
publishes (uploads, who holds a name, what a withdrawn version does)"* (`M-package-index.md:44-45`, `sed -n
38,47p`), as (d) must answer its refusal; (d) a generator run by the project's
CI on a request in a repository, refused on 2026-11-17 as *publishing left to git and a request by hand*,
listed so the refusal is visible. **Where the program runs is open**: R2 is storage, and a Heroes program is
a native binary; which host runs it (a machine of the author's, a rented server, a CI runner on a
schedule, or **compute beside the bucket**: a service on the same provider's account that runs a native
Linux binary or a container, so the publishing program stands beside R2 with no machine of the author's
kept; whether the provider offers one that runs a Heroes binary, and at what price, is a question, unread
here, the critic's F25) is a question, and every one of them is an outward act, the author's.
*Unlisted would need*: a publishing model with no running service at all that still refuses other bytes
under a version and gives a name to its first publisher (for instance the log appended only by a signer the
author runs by hand); the 2026-11-17 refusal is the fact it would have to answer.

**Q2, the log**: (a) RFC 6962/9162's Merkle tree with a signed head, served as tiles of static objects (the
candidates the historian checks: Go's checksum database's tiles, C2SP's `tlog-tiles`, `signed-note` and
`tlog-checkpoint`, the Static CT API); (b) a hash chain of records, each naming the previous one's hash, a
head signed (no logarithmic inclusion proof); (c) the `versions` files themselves signed, no tree (stage 1
alone). *Unlisted would need*: an append-only guarantee a client can check without a proof per sum.

**Q3, what the client verifies and keeps**: verification (a) signatures and inclusion, every run; (b) (a)
plus consistency against a head kept between runs. **The kept head's home**: (i) nowhere, (b) then
impossible across runs, so (i) is a route AGAINST the proposal, whose line 2 asks *"the head's consistency
with the last head they kept"*, not one beside it; (ii) a field of the catalogue `heroes.toml`, which
`.claude/rules/cli-surface.md` § Four input classes says holds the dependencies a `use <name>/…` reaches
and the address of the index the verbs read, *"and nothing else (spec § 1)"* (`cli-surface.md:103-107`;
the phrase is the rule's alone: `grep -n -i 'nothing else' spec/heroes-spec.md` matches lines 186, 351 and
482, none about the catalogue, and `grep -n -i -w index spec/heroes-spec.md` matches lines 362, 367 and
393, each an array's index, so the spec names neither the package index nor the catalogue's `index`
line); (iii) under `build/`, a cache a clean deletes; (iv) a
file under the user's home, which the rule's *"a fifth input class is refused"* may reach (a question:
`grep -rn -E '"HOME"|XDG_|APPDATA|LOCALAPPDATA' compiler --include=*.hero` prints two lines, both of
`compiler/fetch/git_config.hero`, reading `HOME` to find git's configuration); (v) inside the placed tree
`heroes.packages/`; (vi) **a recent signed head compiled into each release of `heroes`** (the critic's F7),
which gives a client with no file a floor against a rollback past its release, and ages with the binary,
3218's *2b* objection, the tension Q7 already puts for keys. *Unlisted would need*: a
rollback or a split view detected with no state on the client, for instance by witnesses co-signing heads
(a question for the historian: C2SP's `tlog-witness`, Sigsum).

**Q4, the sum's shape** (shapes A to D are `docs/measurements/064-*.md`'s, read): (A) one string, two
prefixed hex halves, a space between, both required, in order; (B) two keys; (C) A in base64; (D) one prefix
and 192 hex digits; (E) the catalogue keeps today's `sha256-` sum and the two strong hashes live in the
index and the log alone. **E answers 3237's *5c* only if** a SHA-256 collision between two trees cannot reach a
build, which *5c*'s reason (*"a collision in a single hash would give two trees one sum with both
signatures still valid"*) says it can: E is listed as the conservative route, never as compliant.
*Unlisted would need*: a spelling shorter than C that keeps both digests whole, or a `sum` naming a
construction over both (a hash of the pair), which loses a reader's ability to see each half.

**Q5, the hashes**: (a) C in the runtime, a door beside `hero_file_sha256` (`runtime/hero_compiler.h:80-89`,
`runtime/runtime.c:405` including `parts/sha256.c`, 126 lines by `wc -l`); (b) Heroes inside `compiler/`,
written by the compiler (Rebel's are 149 + 91 lines for SHA-384 and 247 + 72 for Keccak,
`wc -l rebel/library/0.1.0/files/crypto/internal/{sha512,rounds512,keccak,sponges}.hero`, and the compiler
may not copy them); (c) the system's cryptography through the platform layer (`runtime/platform/hero_crypto.c`,
4,063 lines by `wc -l`, signs with SHA-384 schemes today, `grep -n SHA384 runtime/hero_crypto.h`: lines 128,
130, 133; it exports no plain digest, its 26 exported functions counted by `grep -c -E '^[A-Za-z].*hero_crypto_[a-z_]+\(' runtime/hero_crypto.h`);
and, beside any of them, (d) defect 3320's third pass removed, and (e) the compiler a user builds at `-O2`:
`heroes build`'s default is `-O0` at this tree (`compiler/cli/verbs.hero:43`, `default_level: "-O0"`),
panel 270's R6 adopted `-O2` (3218's *5a*) and feature 1080 holds it, unlanded. **Each route is priced on
both paths** (Q5): `add`'s three passes, and the recheck every `check`, `build`, `test` and `doc` makes of a
placed tree (§ 5: about 1.0 to 1.1 s of CPU for Rebel 0.1.0 today with the C SHA-256, the critic's
reading). At 064's per-pass figures for the hashes in Heroes (about 40 s a pass at `-O0`, 6.2 s at `-O2`,
carried, not re-run), route (b) checked the same way would add about 40 s at `-O0`, or 6.2 s at `-O2`, to
every `check` of a program that uses Rebel, not only to `add`: arithmetic, unrun. For route (c) on the
build path, panel 270's acceptance item 3 already holds *"the frameworks loaded at first use, a launch
costing no more than before they were linked"* (`docs/roadmap/milestones/M-delivered-toolchain.md:77-79`,
`sed -n 75,81p`); a system-library hash on the build path would load them on every `check`.
*Unlisted would need*: the per-file hashes left SHA-256 inside a listing whose own sum is the two strong
hashes; 3237's *5c* names the file listing among what both hashes cover, so this too is conservative,
never compliant.

**Q5', the build's recheck** (the critic's F5): (f) the build checks the placed tree against a per-file
listing written at placement, after the two strong hashes verified it there, keeping the C SHA-256 on the
build path (the mechanism exists for a tree placed by an entry's `packages` line, its `heroes.list`,
`compiler/module/fingerprint.hero:20-29`, `sed -n 14,30p`); (g) a size-and-time stamp written at placement:
the critic's probe kept a file's size and modification time (`touch -r`) and flipped one bit, which
today's full hash refused and a stamp would let through, so (g) is the conservative route with a measured
hole; (h) the full two-hash `sum`, as R7 and R19 read today. Whether (f) is still *"the sum"* in R7's
and R19's words is the sitting's to say, a question, never a premise. *Unlisted would need*: an edit
after placement detected with no hash of the files' bytes at all, for instance by the filesystem refusing
the edit (a read-only placement), which a user's `chmod` undoes.

**Q6, the verifier**: (a) Heroes inside `compiler/`, 3237's *3a*; (b) C in the runtime; (c) the system's
cryptography (whether CryptoKit, CNG and OpenSSL verify ML-DSA-87 and LMS, and from which versions, is a
question for the ffi-pragmatist and the historian, none of it run here); (d) **SLH-DSA, FIPS 205's
stateless hash-based signature** (the critic's F8), in place of LMS: § 7's whole custody question exists
because LMS is **stateful**, and 3237's body names no SLH-DSA (`grep -c -i -E 'slh|sphincs|fips 205|205'`
over its body as read with `gh issue view 3237 --json body` at 01:36 prints 0; its quote of the profile's
Table I names ML-DSA-87). Whether PP-26-4956 or CNSA 2.0 admits SLH-DSA is the historian's question; if
the page refuses it, it is recorded as refused by the profile. (b), (c) and (d) turn 3237's *3a* and are
recorded only as what the author could choose, with their measurements, never adopted by a seat.

**Q7, the keys**: (a) compiled into `heroes` beside `HEROES_INDEX`, rotated by a release; (b) (a) plus a
signed statement by the old key naming the next (TUF's root rotation is the candidate the historian
checks); (c) HSS (RFC 8554's hierarchy), one long-lived top key compiled in, signing bottom keys that sign
heads; (d) for another index: refused unsigned, told on stderr as a `path` is, its key named by a
catalogue field (spec § 1 moves), or **its key named in the environment** (the critic's F7), one of the four
input classes (`.claude/rules/cli-surface.md:103`), as Go names another checksum database and its key in
`GOSUMDB` (a candidate the historian verifies): that route moves neither spec § 1 nor the catalogue's
*"and nothing else"*, and costs a machine-dependent trust the falsifier (`cli-surface.md:116-122`) must be
read against, a question. **A tension, a question for the seats**: 3218's *2b* refused carried roots
because a bundle ages with the binary; a public key compiled in ages with the binary too.
*Unlisted would need*: a key a client learns on first use and pins, which is trust on first use, the very
thing a first `add` from git does today (panel 235's R6, *"a first `add` from git trusts on first use"*).

**Q8, feature 974** (its comment of 2026-12-11, https://github.com/heroes-lang/heroes/issues/974#issuecomment-7637863359;
panel 237's R4 keeps `check` asking clang nothing, `grep -n 974 docs/panel/237-*.md`, lines 93-94):
(a) the author's machine builds every module of the package holding an `extern` group (a `heroes test` of
each, or a program that uses each) before it uploads, the
publish refused on any refusal; (b) the service builds it on its own platform; (c) a CI builds each version on
its legs; (d) the index's generator records, per version, the platforms where it built, beside R5's oldest
release (3225); (e) nothing at publish, as today, with feature 2460's note at a `path` build.
**Measured, so Q8 is WHEN and WHERE a refusal lands, not WHETHER a wrong binding runs** (the critic's F2
and F17, § 5): on the platform that builds, a wrong result width never links today; `heroes test` and any
`build` refuse it in every module they compile, reached or not, while `check` exits 0; and a consumer's
`heroes build` of a fetched package refuses it after an `add` and a `check` that exit 0. What a
publish-time build moves is the moment (before the publish, not at a consumer's first build) and, with
several legs, the platforms; so the seats weigh Q8's routes under ergonomics and the publish's promise
rather than under memory safety (rank 3 already holds on the building platform). **The question that
stays**: whether a check clang does not make changes this, spec § 13's exemption *"except a parameter C
converts exactly (`i16` against int) and what a `ptr` points at"* (`spec/heroes-spec.md:418-419`), and
whether a wrong PARAMETER width is refused unreached as a result width is (only results were run).
**A reading every route meets, unrun here**: a build judges a binding against the header of the platform
that builds it (the ffi-pragmatist's item 3 runs it on three). *Unlisted would need*: a
check of an `extern` against its header that runs no clang (panel 237's R4 measured clang in `check` at
about 4.2 times its cost on a two-line program, its synthesis lines 89 to 94).

## 5. Measured while this brief was written

All in the worktree at `6ba5b3d4f`.

| fact | command | answer |
|---|---|---|
| the tree's key | `python3 -I -c` of `.claude/hooks/provenance.py`'s `tree_sources('.')` | `7054be7c6f54261f` |
| the compilers built here | `clang -I runtime seed/heroes.c runtime/runtime.c -o build/heroes-from-seed`, then `build compiler/main.hero` twice, each `--version` | stage 1 `6a6f271f7d98b0d9`, stage 2 `66d3f5af643abfd2`, **stage 3 `7054be7c6f54261f`**, the tree's: a seat needs stage 3 |
| the spec, vendored and real | `./build/heroes-stage3 measure spec/heroes-spec.md` | maximum 11,206 (`cl100k_base`), **real 14,739** on `claude-opus-5` pinned 2026-12-12, headroom 1,645 against 16,384 |
| shape A written in | `measure` of the spec with the three lines replaced (`README-coordinator.md` § The blind seat, *The inputs*, and § Shape C) | 11,444, **+238 vendored, a lower bound** |
| shape C written in | the same, base64 | 11,407, **+201 vendored, a lower bound** |
| the real price of A or C | `measure spec/heroes-spec.md --refresh` | **unrun**: an API request, left to the spec-warden inside the budget |
| the spec's sums | `git grep -n 'sha256-' -- spec/heroes-spec.md` | lines 48, 54, 58 |
| the verbs the spec names | `grep -n -o -E 'heroes [a-z]+' spec/heroes-spec.md` | `heroes add` (twice), `heroes doc`, `heroes test`; no `check`, no `build` |
| files holding `sha256-` | `git grep -l 'sha256-' \| wc -l`, and under `compiler`, `tests/golden/fetch` | 635; `compiler/` 15; `tests/golden/fetch` 211 |
| the `fetch` golden cases | `find tests/golden/fetch -mindepth 1 -maxdepth 1 -type d \| wc -l` | 120 |
| the verbs | `grep -n 'Command(' compiler/cli/table.hero` and its `name:` lines | 17 rows: lex, parse, check, doc, build, run, test, fmt, add, fetch, new, doctor, mutate, probe, measure, grammar, this; **no verb publishes** |
| ML-DSA, LMS, XMSS in the tree | `git grep -l -i -E 'ml-dsa\|mldsa\|dilithium\|lm-ots\|lmots\|xmss\|hash-sigs\|SP 800-208' -- compiler runtime rebel seed` | nothing, exit 1 (that pattern, those four trees) |
| files the routes touch | `wc -l` | `compiler/module/fingerprint.hero` 402, `compiler/module/packages.hero` 472, `compiler/module/catalogue.hero` 486, `compiler/fetch/index_source.hero` 509, `add.hero` 643, `staging.hero` 587, `build_list.hero` 280, `index_files.hero` 112, `listing_read.hero` 92, `placing.hero` 89, `compiler/cli/check.hero` 454, `compiler/cli/sha256.hero` 292, `runtime/parts/sha256.c` 126, `runtime/hero_compiler.h` 238; `compiler/fetch/` 40 files, 9,865 lines |
| the three hash passes of an `add` | `sed -n` at each line 064 cites | still where it says: `index_files.hero:68` (each file as it lands), `staging.hero:139` (the staged tree), `placing.hero:49` (the placed tree, defect 3320) |
| **a placed tree is re-hashed, every byte, at every `check`, `build`, `test` and `doc` that reads it, warm cache or not**: measured by the critic | in `.claude/worktrees/274-critic-scratch/` with the stage 3 compiler: `heroes add json` from a `file://` copy of `tests/golden/fetch/add-from-the-index.case/idx`, `heroes build` twice (exit 0, 0); one byte appended to `logo.png`, a file no module reads; then restored and ONE BIT flipped with the size and the modification time kept (`touch -r`, `stat -f '%z %m'` `11 1797811828` before and after) | the next warm `build` exits 1, `error[package_unread]: ... a file of it was changed, added or taken out since it was placed`, and so do `check`, `test` and `doc` (`fmt` exits 0, it reads no package): no size-or-time shortcut stands in front of the hash. Re-run in this repair at 01:34: that `build` exits 1 with that message, the file still `11 1797811828`. The code: `packages.hero:229-230`'s comment and `fingerprint.of(package.opened)` at line 240; a second tree hash on the build path where another tree of the same package stands beside the entry's (`module/placed_beside.hero:135`, asked at `packages.hero:131`) |
| what that recheck costs today, the critic's price to plan by, NOT the compiler's speed | the critic's local index of Rebel 0.1.0 (2,142 files, 54M), `heroes add rebel`, then `heroes check` of a two-line program reading `<rebel>/semver`, four runs alternating with the same tree named by a `path` entry (not fingerprinted), `/usr/bin/time -p`, load average 5.9 to 7.3 on 8 cores | placed `user` 1.70, 1.70, 1.69, 1.78 s; `path` 0.66, 0.67, 0.69, 0.65 s: **about 1.0 to 1.1 s of CPU on every `check` and build** for the R7 recheck with the C SHA-256; the machine was not still, so a seat re-measures it by the latency rule |
| a wrong `extern` result width, which commands refuse it: measured by the critic, re-run in this repair | `.claude/worktrees/274-critic-scratch/k2a/`: a group `extern "string.h"` declaring `function strlen(s: cstr lent) -> f64`; files with a wrapper and no `test` (`notest.hero`), with no function calling `strlen` and one unrelated `test` (`unreached.hero`), the group alone (`bare.hero`), and a program whose module `lib.hero` holds the group and `main` calls only `lib.one()` | `heroes check` exit 0; `heroes test` exit 1 on each, `error[ffi_return_type]: strlen returns unsigned long in string.h, not f64`, the message then saying clang read the header; `heroes build` of the program exit 1 at `b/lib.hero:2:5`. Re-run at 01:34: `test notest.hero` 1, `test unreached.hero` 1, `check notest.hero` 0. So what refuses is any `build`, `run` or `test` whose program compiles the MODULE holding the group, reached or not |
| the same, through a fetched package: measured by the critic, re-run in this repair | `.claude/worktrees/274-critic-scratch/zapp/`: a package `zb` from a `file://` index, its module holding the bad group and `one()`; a program calling only `zb.one()` | `heroes add zb` exit 0 (the critic's), `heroes check` exit 0, `heroes build` exit 1, `error[ffi_return_type]` at `heroes.packages/zb@1.0.0-2446b22894ee763e/zb.hero:2:5`; re-run at 01:34, `check` 0 and `build` 1 |
| how long a seat's builds take here | `cat build/p274-scratch/stage2.log stage3.log` in the coordinator's worktree, `/usr/bin/time -p` beside other work, no load read | stage 2 **`real 214.66`** (00:46:01 to 00:49:36), stage 3 **`real 258.28`** (00:49:46 to 00:54:05): minutes, not the skill's *31 to 61 s* of 2026-09-24 (§ 8) |
| the default level a user's compiler is built at | `sed -n 40,44p compiler/cli/verbs.hero` | `-O0` |
| what the system's cryptography signs with | `grep -n -i -E 'ed25519\|sha384\|ml.?dsa' runtime/hero_crypto.h` | Ed25519, ECDSA and RSA schemes over SHA-384 among them; no ML-DSA |

**Read from records, not re-run** (the prototype and its logs are gone, `docs/measurements/064-*.md`
§ the preamble): one `heroes add` of Rebel 0.1.0 from a `file://` index, both compilers at `-O0`: **15.06 s
stock, 135.52 s with SHA-384 and SHA3-384 in Heroes beside each SHA-256 call**, about 9 times; 6,426 file
hashes, three times 2,142; the hashes in Heroes about **40 s a pass at `-O0`, 6.2 s at `-O2`**, 064's arithmetic on its measured
rates, against 0.76 s for today's C with the reading; verify paths in C as yardsticks, **ML-DSA-87 500 lines without the
hash, LMS/HSS 305**; the LMS state a counter written before each signature (RFC 8554 § 5.4.1, SP 800-208
§§ 1, 7, 8.1, 9.1 as quoted there). Measured 2026-12-15 and 16, at `a99310e6b` and `8a1507c92`. And from
panel 270's synthesis: the spec-warden's prediction, *"spec § 1 at most +20 real tokens over 14,553 for
everything the milestone delivers"*, which is M-delivered-toolchain's acceptance item 9
(`docs/roadmap/milestones/M-delivered-toolchain.md`, item 9). **14,553 is the whole document's real count
as pinned on 2026-12-08**, never § 1's alone: `git show <c>:compiler/measure/pinned.hero` reads
`SPEC_REAL_TOKENS` 14553 at `548f8385d~1`, then 14641 (`548f8385d`), 14677 (`2a093e155`), 14769
(`c6021a1e7`) and 14739 (`5d240d2d2`), each of those four an M-homed-issues commit of 2026-12-12 (`git log
--since=2026-12-08 -- compiler/measure/pinned.hero`), and panel 270's own table names the instrument as
*"`heroes measure spec/heroes-spec.md --refresh` at the closing commit"* (its line 418, `grep -n 14,553
docs/panel/270-*.md`), a whole-document count. So the live readings are two: **(a) the whole document at
the close, at most 14,573**, already false today by 166 (`python3 -I -c 'print(14739-14573)'`), other
milestones' sentences, before this sitting adds a token; or **(b) the milestone's own delta, at most +20**,
which shape A's +238 vendored, a lower bound, exceeds. **Shape A exceeds +20 under either reading.** Which
reading the prediction meant is the spec-warden's question; a prediction is scored, never re-worded.

## 6. Open questions, each a question and not a premise

1. Whether a SHA3-384 sum beside the SHA-384 one leaves the NSA's profile (PP-26-4956 allows SHA3-384
   *"for internal hardware functionality only"*, as 3237's body quotes it). Not read again here.
2. SP 800-208's numeric identifiers for `LMS_SHA256_M24_*` and `LMOTS_SHA256_N24_*`, *"TBD"* in its
   text (064); where they were assigned since. Unread.
3. Whether Rebel's `s3` speaks to R2's S3 interface; whether R2 behind the custom domain serves each file
   compressed (3224's comment leaves it to the private trial).
4. What one build of a program using a placed Rebel tree pays for the R7 check on a still machine, and
   with two hashes under each route of Q5 and Q5'. The refusal is measured and the price today read on a
   busy machine (§ 5, the critic's); the still reading and every two-hash price are the
   compiler-engineer's.
5. Whether a publish-time build (Q8) is *fetched code run*, which panel 235's C5 refuses at build: clang
   compiles and runs nothing of the package, and the service would compile a stranger's headers on its own
   machine. A question for the ffi-pragmatist.
6. Whether the two signatures sign one message (the head) or each other's output, and what *both required*
   means when one key is rotated and the other is not.
7. How often the log signs (per publish, or a head every interval), which sets LMS's tree height and how
   long one key lasts. Unmeasured; no publishing rate exists yet.
8. Whether the goldens' `file://` indexes are signed (test keys, their LMS state) or exempt, and what R19's
   *"the fingerprint's algorithm, as the sum of a fixed tree"* (panel 235) owes a changed algorithm.
9. Whether panel 235's R20, *"no signing at first (PyPI removed PGP in 2023)"*, is superseded by the
   author's 3237 *1a* in the record's words; the decision issue says it if so.

## 7. Custody: the author's question, the sitting recommending

**Who holds the signing keys, where the signer runs, and how LMS's state is kept** are the author's,
never a seat's and never the coordinator's: the coordinator's plan of 2026-12-20 (a git-ignored file no
clone holds, quoted here whole so no reader needs it) says *"who holds the signing keys and where the
signer runs (LMS's state) is the author's custody, the sitting recommending"*. Each seat that has a view writes one paragraph under `## Custody` in its report: the
route it would recommend, what it rests on (a measurement or a page read), and what it costs the author
(a device bought, a machine kept, a recovery procedure). The routes the records name, each to be judged,
none adopted: a hardware module that keeps the counter (SP 800-208 § 8.1, as 064 quotes it); a file on a
machine of the author's (*"not sufficient"*, § 9.1); HSS with the top tree kept offline and bottom trees
reserved in batches (§ 7, and `hash-sigs`' reservation); the signer inside the publishing service's host;
a CI runner, which keeps no counter between runs (a question whether any does); **a rented cloud HSM or
key service** (the critic's F8: no device bought, the counter kept by the provider, a monthly cost and a
provider trusted; whether any signs LMS or ML-DSA is the historian's and the ffi-pragmatist's question);
and, if Q6 (d) is weighed, **SLH-DSA, which keeps no state**, so no counter to hold at all. The synthesis
puts the question to the author with one recommendation and its reason.

## 8. How every seat works

- **Read this file, then your own brief.** Write your report as you go, not at the end, to
  `.claude/worktrees/panel-274/docs/panel/274-reports/<seat>.md`.
- **Your copy is `.claude/worktrees/274-<seat>/`**, one seat's and never two. If the coordinator has not
  made it, make it from the main checkout: `git worktree add --detach .claude/worktrees/274-<seat>
  6ba5b3d4f`, then `cd` into it and `rm -rf build`. Build there from the seed: `clang -I runtime
  seed/heroes.c runtime/runtime.c -o heroes`, then `./heroes build compiler/main.hero -o heroes-2`, then
  `./heroes-2 build compiler/main.hero -o heroes-3`, and judge with the first whose `--version` second
  line reads `sources 7054be7c6f54261f` (here, stage 3). Never build, edit or run in the repository, in
  `.claude/worktrees/panel-274` or in another seat's copy; a prototype lives in your copy alone.
- **The builds take minutes, and the watchdog is 600 s** (`.claude/skills/panel/SKILL.md` step 3c). In the
  coordinator's worktree stage 2 read `real 214.66` and stage 3 `real 258.28` (`build/p274-scratch/stage2.log`
  and `stage3.log`, beside other work); the skill's *"31 to 61 s to rebuild"* is a figure of 2026-09-24,
  not this tree's. So **run each stage as its own command, in the background** (and any other build or
  run that may pass a few minutes), wait on its notification, and write the stage's `--version` into your
  report as each finishes; two stages in one foreground command pass 600 s at those times.
- **Never print a credential**: `gh auth status`, never `gh auth token`; the API key, where a step needs
  it, is read in a subshell and only its length printed.
- **No paid run but the one your brief names** (a `claude -p` session, an API request, a cloud run). One
  you find worth running goes in your report with its size, for the coordinator.
- **A program that may not end** is built and its binary run under `timeout`, its output to `/dev/null`
  or through `head -c`, never `timeout heroes run` (`.claude/rules/verification.md` § A run that may not
  end).
- **GitHub is read-only** for every seat: `gh issue view`, `gh api` as a GET.
- Your report ends with your seat's output structure (`.claude/agents/<seat>.md`), a `## Custody`
  paragraph where you have one, and a `## Search` or `## Commands` list of what you ran.
