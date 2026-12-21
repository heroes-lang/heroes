# Panel 274, ffi-pragmatist (read `00-shared.md` first)

Your mandate is design.md §1.11 and §4.19, reached by grep: compile, do not opine; you veto ABI breakage
or a binding made categorically harder. Your copy is **`.claude/worktrees/274-ffi-pragmatist/`** (00-shared
§ 8: made by the coordinator, or by you with `git worktree add --detach`, then `rm -rf build`; build from the
seed in it, three stages, judged by the one reading `sources 7054be7c6f54261f`; never build in the
repository; never print a credential; no paid run). Your report:
`.claude/worktrees/panel-274/docs/panel/274-reports/ffi-pragmatist.md`, written as you go. **A build here
takes minutes** (stage 2 `real 214.66`, stage 3 `real 258.28` in the coordinator's worktree, 00-shared § 8):
run each stage as its own command, in the background, and read its log, never one foreground command past
600 s.

A platform fact is run on that platform or it is an inference (CLAUDE.md § Verification): Linux in this
Mac's containers (`docs/platforms/linux/LINUX-MACHINE.md`), Windows on the box, which you start yourself
(`python3 -I docs/platforms/windows/power-on.py`, again to press Connect), never asking the author.

## What you judge: the C under Q5, Q6 and Q8, and the signer's side of Q9

1. **The hashes in C (Q5, route a)**: write SHA-384 and SHA3-384 as a runtime door beside
   `runtime/parts/sha256.c` (126 lines, its door declared at `runtime/hero_compiler.h:80-89`, included at
   `runtime/runtime.c:405`), each checked against a known-answer set you name, compiled with the seed's one
   clang line on this Mac and on Linux; and what it adds to every program's runtime object.

2. **The system's cryptography (Q5 route c, Q6 route c)**, every row a question until compiled against
   the real header: whether CommonCrypto or CryptoKit, CNG and OpenSSL expose SHA-384 and SHA3-384, and
   ML-DSA-87 and LMS verification, and from which OS or library version each does. Write the probe for
   each and compile it where the header is; what `runtime/platform/hero_crypto.c` (4,063 lines) already
   binds and its floors (its header's comments, `runtime/hero_crypto.h`). **What is bound already** (the
   critic's F20, read in this repair): `runtime/hero_crypto_pbkdf2.h` (107 lines) computes PBKDF2 by HMAC
   over SHA-1, SHA-256, SHA-384 or SHA-512, *"the four every platform's library offers (CNG has no
   SHA-224)"* (its lines 65 to 70), so SHA-384 from the system is bound on every platform today and
   SHA3-384 is the open half; and on Linux the layer loads OpenSSL 3's `libcrypto.so.3` *"when a program
   first asks and never named on the link line"* (`runtime/hero_crypto.h:41`), a floor route (c) would put
   under every build of a program with packages, where today it stands under a program that calls the
   layer. The author's 3237's *3a* puts the verifier in Heroes: this row is what the author could choose
   instead, recorded with its floors, never adopted by you.

3. **Feature 974 (Q8): a binding judged on the platform that builds it.** Measured first (00-shared § 5,
   the critic's runs re-run in this repair): a build refuses a wrong `extern` result width in every module
   it compiles, the `extern` reached or not, and `heroes check` passes it; a consumer's build of a fetched
   package refuses it after an `add` and a `check` that exit 0. So Q8 is WHEN and WHERE, not WHETHER. Write
   one package binding a header whose widths differ by platform (zlib's `uLong` in `compressBound`, or a
   header you choose and say why), with its wrappers and **a program whose build compiles every module
   holding an `extern` group** (reaching each `extern` is not needed, by the measurement above), and build
   it with your stage 3 on this Mac, on Linux and on the Windows box. Report which builds refuse which
   declaration, so the sitting knows what a publish-time build on one platform proves for a consumer on
   another. **And a parameter's width**: only result widths were run; whether a wrong PARAMETER width is
   refused, reached or not, and what spec § 13's exemption *"except a parameter C converts exactly (`i16`
   against int) and what a `ptr` points at"* (`spec/heroes-spec.md:418-419`) leaves unchecked on each
   platform, by a run. Then: who should run
   that build (00-shared § 4, Q8 routes a to e), and whether compiling a stranger's headers on the
   service's machine is panel 235's C5 (*no fetched code runs at build*) or another risk (clang on hostile
   input), each a reading you state as one.

4. **The signer's C (Q9, custody)**: what the signer binds, whichever host runs it: LMS signing with its
   state written before each signature (064 reads `hash-sigs`' `read.me` and RFC 8554 § 5.4.1), ML-DSA-87
   signing, and, if a hardware module holds the keys, its interface (PKCS#11: whether its 3.x mechanisms
   name HSS or LMS and ML-DSA is a question for you and the historian; compile against a real
   `pkcs11.h` if you find one). **And a rented cloud HSM or key service** (the critic's F8, 00-shared § 7):
   what a signer calls to sign through one (a provider's SDK over HTTPS, or PKCS#11 through a vendor's
   library), whether any offers LMS/HSS or ML-DSA signing today (a question, unread here), and whether it
   keeps the LMS state for the signer. Name what you compiled and where, and what you could not.

5. **Q7's keys at the boundary**: how a public key compiled into `heroes` is held (a constant in Heroes,
   bytes in the runtime), and whether a key rotation touches the runtime's ABI.

## What you return

Your seat's structure (`.claude/agents/ffi-pragmatist.md`), then `## Custody` (00-shared § 7) with your
recommendation and what it costs the author, then `## Commands`. Your prediction names a binding and a
platform, checkable at M-delivered-toolchain's close.
