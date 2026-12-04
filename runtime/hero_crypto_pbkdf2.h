/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * hero_crypto_pbkdf2.h — the platform layer's PBKDF2 (RFC 8018 § 5.2): a key
 * derived from a password by the HMAC of SHA-1, SHA-256, SHA-384 or SHA-512,
 * by the SYSTEM's own library (feature 2655; defect 2687; spec § 13).
 *
 * A HEADER OF THE PLATFORM LAYER, AND NOT OF THE RUNTIME, as `hero_crypto.h`
 * is: its functions are defined in `platform/hero_crypto_pbkdf2.c`, a member
 * of the archive on every program's link line that says `layer`, which the
 * linker takes only into a program that calls one; a group binds them by
 * naming this header, `extern "hero_crypto_pbkdf2.h" layer`, with no `link`
 * word and no flag.
 *
 * A MEMBER OF ITS OWN, AND NOT `hero_crypto.h`'s (defect 2687): every program
 * that reaches Rebel's `crypto` reaches its PBKDF2, and the linker takes a
 * member whole, so while PBKDF2 stood in `hero_crypto.c` a program that only
 * digested took on macOS the Security, CoreFoundation, CryptoKit and
 * Foundation frameworks and the Swift runtime, which that member's sealing
 * and signing name. This member names none of them: on each platform it
 * calls one library, and the one a program links already where it can.
 *
 *   - macOS: CommonCrypto's `CCKeyDerivationPBKDF`, which `libSystem` holds
 *     and every program links already.
 *   - Linux: OpenSSL 3's `PKCS5_PBKDF2_HMAC` in `libcrypto.so.3`, loaded when
 *     a program first asks and never named on the link line, so the member
 *     compiles and links on a machine with no OpenSSL, and there every call
 *     answers `HERO_CRYPTO_PBKDF2_UNSUPPORTED`.
 *   - Windows: CNG's `BCryptDeriveKeyPBKDF2`, `bcrypt.dll`, which only a
 *     program that takes this member links.
 *
 * NO PLATFORM TYPE AND NO CONDITIONAL BUT THE GUARD (the ffi-pragmatist's
 * condition (1) on panel 234's P2, held by the net's `runtime` suite): a
 * group sees `int64_t`, `uint64_t` and `void *`, and every platform's arm of
 * the member is compiled against the one prototype below.
 *
 * EVERY FAILURE IS A VALUE, NEVER A FAULT: a call answers -1, and
 * `hero_crypto_pbkdf2_last_error()` then names the kind,
 * `hero_crypto_pbkdf2_last_message()` the system's words. The last failure
 * is this member's own, per thread, so no state is shared with another
 * member of the layer.
 */

#ifndef HERO_CRYPTO_PBKDF2_H
#define HERO_CRYPTO_PBKDF2_H

#include <stdint.h>

/* The kinds of failure, the same numbers on every platform and the same as
 * `hero_crypto.h`'s kinds of those names; the platform's own number for the
 * last failure is `hero_crypto_pbkdf2_last_os_error()`. */
#define HERO_CRYPTO_PBKDF2_OK 0
/* An argument the member refuses: a number that names none of the four
 * HMACs, a count of 0 or past `HERO_CRYPTO_PBKDF2_MOST`, a count with no
 * bytes behind it. */
#define HERO_CRYPTO_PBKDF2_INVALID 1
/* This machine computes no PBKDF2: no `libcrypto.so.3` on this Linux. */
#define HERO_CRYPTO_PBKDF2_UNSUPPORTED 11
/* The system failed for a reason none of these names; its words say it. */
#define HERO_CRYPTO_PBKDF2_OTHER 12

/* The HMACs PBKDF2 is computed with: by SHA-1, SHA-256, SHA-384 or SHA-512,
 * the four every platform's library offers (CNG has no SHA-224). */
#define HERO_CRYPTO_PBKDF2_SHA1 50
#define HERO_CRYPTO_PBKDF2_SHA256 51
#define HERO_CRYPTO_PBKDF2_SHA384 52
#define HERO_CRYPTO_PBKDF2_SHA512 53
/* The most bytes of a password, of a salt and of a key derived, and the most
 * iterations, that `hero_crypto_pbkdf2` takes: what every platform's call
 * takes at once, OpenSSL's `int` the narrowest. */
#define HERO_CRYPTO_PBKDF2_MOST UINT64_C(2147483647)

/* 1 where this machine computes PBKDF2 by the HMAC `digest` names, 0 where
 * it does not (a Linux machine with no `libcrypto.so.3`); -1 with
 * `HERO_CRYPTO_PBKDF2_INVALID` for a number that names none of the four. */
int64_t hero_crypto_pbkdf2_offers(int64_t digest);

/* PBKDF2 (RFC 8018 § 5.2) with the HMAC `digest` names, one of the four
 * `HERO_CRYPTO_PBKDF2_SHA*`: `count` bytes of key made from `password_count`
 * bytes of `password` and `salt_count` bytes of `salt` by `iterations`
 * HMACs a block, written into `buffer`, which holds `count` bytes. Either
 * count of bytes given may be 0, its pointer then NULL. Answers `count`, or
 * -1: `HERO_CRYPTO_PBKDF2_INVALID` for a digest none of the four,
 * `iterations` or `count` of 0 or past `HERO_CRYPTO_PBKDF2_MOST`, a password
 * or a salt past it, bytes with no pointer; `HERO_CRYPTO_PBKDF2_UNSUPPORTED`
 * where this machine computes none (no `libcrypto.so.3`);
 * `HERO_CRYPTO_PBKDF2_OTHER` where the system fails. Nothing in `buffer` is
 * to be read after a failure: it is overwritten with zeros. */
int64_t hero_crypto_pbkdf2(int64_t digest, const void *password, uint64_t password_count, const void *salt, uint64_t salt_count, uint64_t iterations, void *buffer, uint64_t count);

/* The kind of the last call's failure on this thread,
 * `HERO_CRYPTO_PBKDF2_OK` after a call that did not fail, and the
 * platform's own number for it (0 where the member itself refused). */
int64_t hero_crypto_pbkdf2_last_error(void);
int64_t hero_crypto_pbkdf2_last_os_error(void);

/* The last failure on this thread told in words, the system's own where it
 * gave some, written into `buffer` with a zero byte after it, cut at a
 * character's end where it does not fit; answers the length written
 * without that byte, 0 where there is none, -1 with
 * `HERO_CRYPTO_PBKDF2_INVALID` where `count` is 0. */
int64_t hero_crypto_pbkdf2_last_message(void *buffer, uint64_t count);

#endif
