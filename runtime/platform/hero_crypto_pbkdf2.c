/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_crypto_pbkdf2.c — PBKDF2 by the system's own library, one
 * member of the archive the compiler puts on the link line of a program that
 * says `layer` (`compiler/cli/layer.hero` builds, keys and links it). Its
 * header, `hero_crypto_pbkdf2.h`, says what each function answers; this file
 * says how.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so a definition
 * with another signature than the header's is `conflicting types` where it
 * is compiled.
 *
 * WHY A MEMBER OF ITS OWN (defect 2687). From 2026-11-22 (feature 2655) to
 * 2026-12-04 PBKDF2 stood in `hero_crypto.c`, and every program reaching
 * Rebel's `crypto` reaches it (`crypto/internal/derive`), so the linker took
 * that member whole into a program that only digested, and with it the
 * Security and CoreFoundation frameworks its `.linker_option`s name and the
 * CryptoKit member's CryptoKit, Foundation and Swift runtime. Measured on
 * this Mac on 2026-12-04 at `-O2`, before this member: a program printing one
 * SHA-256 linked thirteen libraries, twelve of them frameworks or Swift's,
 * 1,311,912 bytes. The member names no framework: each arm calls one
 * library, the one a program links already where it can, and keeps no state
 * another member reads.
 *
 * WHAT EACH ARM CALLS, the four HMACs every platform's library offers (CNG
 * has no SHA-224, so Rebel's `crypto` computes it, MD5, SHA-512/224,
 * SHA-512/256 and SHA-3 itself, the same bytes):
 *
 *   macOS     CommonCrypto's `CCKeyDerivationPBKDF`, in `libSystem`
 *   Linux     OpenSSL 3's `PKCS5_PBKDF2_HMAC` and `EVP_sha*`, `dlopen`ed
 *   Windows   CNG's `BCryptDeriveKeyPBKDF2` over a provider opened for HMAC
 *
 * Why the system's (feature 2655): Rebel's own PBKDF2, written in Heroes, took
 * 4.85 s for the 600,000 iterations of HMAC-SHA-256 OWASP asks of a login,
 * built at `-O2` on an Apple silicon Mac (2026-11-22), most of it in the lists
 * each HMAC allocates; each system's library takes a fraction of a second.
 *
 * THE LIBRARIES ARE LINKED BY THE MEMBER ITSELF: on Windows `bcrypt` by
 * `#pragma comment(lib)`; on macOS nothing, CommonCrypto being `libSystem`'s;
 * on Linux nothing, since `libcrypto.so.3` is opened with `dlopen` at the
 * first call that needs it, `RTLD_LOCAL`, and never closed, so no pointer
 * outlives it. A process whose `hero_crypto.c` or `hero_tls.c` opened the
 * same library holds one copy of it: `dlopen` counts the opens of one file.
 *
 * NO MEMORY OF ITS OWN: every byte the member writes is the caller's
 * `buffer`, overwritten with zeros where the system fails.
 *
 * Written from the platforms' documentation: Apple's `CommonKeyDerivation.h`,
 * OpenSSL's `PKCS5_PBKDF2_HMAC(3)` and `EVP_sha256(3)`, the Win32 reference
 * for `BCryptOpenAlgorithmProvider` and `BCryptDeriveKeyPBKDF2`; RFC 8018
 * § 5.2. Each arm is `hero_crypto.c`'s of 2026-11-22, moved whole: the
 * answers are the same bytes.
 */

#include "hero_crypto_pbkdf2.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
/* What only a program that takes this member links. MSVC's word, which
 * clang reads on the MSVC target as `hero_crypto.c` has it. */
#if defined(_MSC_VER)
#pragma comment(lib, "bcrypt.lib")
#endif
#elif defined(__APPLE__)
#include <CommonCrypto/CommonCryptoError.h>
#include <CommonCrypto/CommonKeyDerivation.h>
#else
#include <dlfcn.h>
#include <pthread.h>
#endif

/* -- THE LAST FAILURE, PER THREAD ------------------------------------------ */

/* The words kept of a failure, with their zero byte. */
#define HERO_PBKDF2_WORDS_MOST 512

static _Thread_local int64_t hero_pbkdf2_kind_said;
static _Thread_local int64_t hero_pbkdf2_os_said;
static _Thread_local char hero_pbkdf2_words[HERO_PBKDF2_WORDS_MOST];

/* `text` copied into `into`, `most` bytes with the zero, cut where a
 * character ends; answers the length copied. */
static size_t hero_pbkdf2_copy_text(char *into, size_t most, const char *text) {
    size_t length = text == NULL ? 0 : strlen(text);

    if (most == 0) {
        return 0;
    }
    if (length > most - 1) {
        length = most - 1;
        /* `text[length]` is the first byte left out: while it continues a
         * character, the character it belongs to is left out whole. */
        while (length > 0 && ((unsigned char)text[length] & 0xC0u) == 0x80u) {
            length -= 1;
        }
    }
    if (length > 0) {
        memcpy(into, text, length);
    }
    into[length] = '\0';
    return length;
}

/* The failure this call answers: its kind, the platform's number, and
 * words, the system's where it gave some, or NULL for none. */
static void hero_pbkdf2_said(int64_t kind, int64_t os, const char *words) {
    hero_pbkdf2_kind_said = kind;
    hero_pbkdf2_os_said = os;
    (void)hero_pbkdf2_copy_text(hero_pbkdf2_words, sizeof hero_pbkdf2_words, words);
}

static void hero_pbkdf2_fine(void) {
    hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_OK, 0, NULL);
}

int64_t hero_crypto_pbkdf2_last_error(void) {
    return hero_pbkdf2_kind_said;
}

int64_t hero_crypto_pbkdf2_last_os_error(void) {
    return hero_pbkdf2_os_said;
}

int64_t hero_crypto_pbkdf2_last_message(void *buffer, uint64_t count) {
    if (buffer == NULL || count == 0) {
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_INVALID, 0, "no room was given for the message");
        return -1;
    }
    return (int64_t)hero_pbkdf2_copy_text((char *)buffer, count > SIZE_MAX ? SIZE_MAX : (size_t)count, hero_pbkdf2_words);
}

/* -- THE CHECKS EVERY CALL MAKES ------------------------------------------- */

/* `count` bytes at `bytes` overwritten with zeros through a volatile
 * pointer, which the compiler may not drop as a store nobody reads: a key
 * the system half wrote is never left to be read. */
static void hero_pbkdf2_wipe(void *bytes, size_t count) {
    volatile unsigned char *at = (volatile unsigned char *)bytes;

    if (bytes == NULL) {
        return;
    }
    while (count > 0) {
        *at = 0;
        at += 1;
        count -= 1;
    }
}

/* Whether `count` bytes stand behind `bytes`, at most
 * `HERO_CRYPTO_PBKDF2_MOST` of them; refused as `what` where not. */
static bool hero_pbkdf2_bytes_given(const void *bytes, uint64_t count, const char *what) {
    char words[160];

    if (bytes == NULL && count > 0) {
        (void)snprintf(words, sizeof words, "%s: a count of %llu with no bytes behind it", what, (unsigned long long)count);
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_INVALID, 0, words);
        return false;
    }
    if (count > HERO_CRYPTO_PBKDF2_MOST) {
        (void)snprintf(words, sizeof words, "%s: %llu bytes, past the %llu a call takes", what, (unsigned long long)count, (unsigned long long)HERO_CRYPTO_PBKDF2_MOST);
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_INVALID, 0, words);
        return false;
    }
    return true;
}

static bool hero_pbkdf2_is_digest(int64_t digest) {
    return digest >= HERO_CRYPTO_PBKDF2_SHA1 && digest <= HERO_CRYPTO_PBKDF2_SHA512;
}

/* The bytes a pointer and a count name, a NULL pointer read as no bytes
 * where the count is 0: every arm's call is handed a real pointer. */
static const unsigned char hero_pbkdf2_nothing[1] = { 0 };

static const unsigned char *hero_pbkdf2_bytes_or_nothing(const void *bytes) {
    return bytes == NULL ? hero_pbkdf2_nothing : (const unsigned char *)bytes;
}

/* -- THE ARMS' CONTRACT ----------------------------------------------------- */

/* Whether this machine's library is there: always on macOS and Windows; on
 * Linux, whether `libcrypto.so.3` opened with every function below. */
static bool hero_pbkdf2_arm_ready(void);

/* PBKDF2 by the HMAC `digest` names into `out`, `count` bytes; every count
 * is at most `HERO_CRYPTO_PBKDF2_MOST` and every pointer real, the common
 * part having checked them; false with the failure said. */
static bool hero_pbkdf2_arm_derive(int64_t digest, const unsigned char *password, size_t password_count, const unsigned char *salt, size_t salt_count, uint64_t iterations, unsigned char *out, size_t count);

/* -- THE CALLS -------------------------------------------------------------- */

int64_t hero_crypto_pbkdf2_offers(int64_t digest) {
    if (!hero_pbkdf2_is_digest(digest)) {
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_INVALID, 0, "the number names no PBKDF2 of SHA-1, SHA-256, SHA-384 or SHA-512");
        return -1;
    }
    hero_pbkdf2_fine();
    return hero_pbkdf2_arm_ready() ? 1 : 0;
}

int64_t hero_crypto_pbkdf2(int64_t digest, const void *password, uint64_t password_count, const void *salt, uint64_t salt_count, uint64_t iterations, void *buffer, uint64_t count) {
    if (!hero_pbkdf2_is_digest(digest)) {
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_INVALID, 0, "the number names no PBKDF2 of SHA-1, SHA-256, SHA-384 or SHA-512");
        return -1;
    }
    if (iterations == 0 || iterations > HERO_CRYPTO_PBKDF2_MOST || count == 0 || count > HERO_CRYPTO_PBKDF2_MOST) {
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_INVALID, 0, "PBKDF2 takes 1 to 2147483647 iterations and makes 1 to 2147483647 bytes");
        return -1;
    }
    if (!hero_pbkdf2_bytes_given(password, password_count, "the password") || !hero_pbkdf2_bytes_given(salt, salt_count, "the salt") || !hero_pbkdf2_bytes_given(buffer, count, "the key's room")) {
        return -1;
    }
    if (!hero_pbkdf2_arm_ready()) {
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_UNSUPPORTED, 0, "this machine has no libcrypto.so.3, the system's cryptography");
        return -1;
    }
    if (!hero_pbkdf2_arm_derive(digest, hero_pbkdf2_bytes_or_nothing(password), (size_t)password_count, hero_pbkdf2_bytes_or_nothing(salt), (size_t)salt_count, iterations, (unsigned char *)buffer, (size_t)count)) {
        hero_pbkdf2_wipe(buffer, (size_t)count);
        return -1;
    }
    hero_pbkdf2_fine();
    return (int64_t)count;
}

/* ===========================================================================
 * THE APPLE ARM: CommonCrypto, which `libSystem` holds.
 * ========================================================================== */
#if defined(__APPLE__)

static bool hero_pbkdf2_arm_ready(void) {
    return true;
}

/* CommonCrypto's rounds are an `unsigned` and its password `char`s: both
 * hold what the common part admits. */
static bool hero_pbkdf2_arm_derive(int64_t digest, const unsigned char *password, size_t password_count, const unsigned char *salt, size_t salt_count, uint64_t iterations, unsigned char *out, size_t count) {
    CCPseudoRandomAlgorithm prf = kCCPRFHmacAlgSHA256;
    int status;

    if (digest == HERO_CRYPTO_PBKDF2_SHA1) {
        prf = kCCPRFHmacAlgSHA1;
    } else if (digest == HERO_CRYPTO_PBKDF2_SHA384) {
        prf = kCCPRFHmacAlgSHA384;
    } else if (digest == HERO_CRYPTO_PBKDF2_SHA512) {
        prf = kCCPRFHmacAlgSHA512;
    }
    status = CCKeyDerivationPBKDF(kCCPBKDF2, (const char *)password, password_count, salt, salt_count, prf, (unsigned)iterations, out, count);
    if (status != kCCSuccess) {
        char words[96];

        (void)snprintf(words, sizeof words, "CCKeyDerivationPBKDF answered %d", status);
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_OTHER, (int64_t)status, words);
        return false;
    }
    return true;
}

#endif

/* ===========================================================================
 * THE LINUX ARM: OpenSSL 3's `libcrypto.so.3`, opened with `dlopen`.
 *
 * WHY `dlopen`, as `hero_crypto.c` says it: the layer's archive is compiled
 * for every program a machine builds, so a member that included
 * `<openssl/evp.h>` would stop every build on a machine without OpenSSL's
 * headers, and one linked `-lcrypto` every program on one without the
 * library. The functions below are declared with OpenSSL 3's own signatures
 * (its ABI is kept across 3.x under `libcrypto.so.3`), none deprecated, and
 * found by `dlsym` once; one missing is the library missing, and then every
 * call answers `HERO_CRYPTO_PBKDF2_UNSUPPORTED`.
 * ========================================================================== */
#if !defined(_WIN32) && !defined(__APPLE__)

/* The functions this arm calls, found once. */
typedef struct hero_pbkdf2_openssl {
    const void *(*EVP_sha1)(void);
    const void *(*EVP_sha256)(void);
    const void *(*EVP_sha384)(void);
    const void *(*EVP_sha512)(void);
    int (*PKCS5_PBKDF2_HMAC)(const char *password, int password_count, const unsigned char *salt, int salt_count, int iterations, const void *digest, int count, unsigned char *out);
    unsigned long (*ERR_get_error)(void);
    void (*ERR_error_string_n)(unsigned long error, char *buffer, size_t count);
} hero_pbkdf2_openssl;

/* The functions, found once by `hero_pbkdf2_load` under `hero_pbkdf2_once`,
 * and read only after it: whether they were all found. */
static hero_pbkdf2_openssl hero_pbkdf2_ssl;
static bool hero_pbkdf2_ssl_found;
static pthread_once_t hero_pbkdf2_once = PTHREAD_ONCE_INIT;

/* One function by name into `*slot`; false where the library has none. C11
 * has no conversion between an object pointer and a function pointer, so
 * the address is copied by its bytes, which POSIX makes the same for both
 * (`dlsym`'s own page). */
static bool hero_pbkdf2_find_function(void *library, const char *name, void *slot, size_t slot_size) {
    void *found = dlsym(library, name);

    if (found == NULL || slot_size != sizeof found) {
        return false;
    }
    memcpy(slot, &found, sizeof found);
    return true;
}

#define HERO_PBKDF2_FIND(name) ok = ok && hero_pbkdf2_find_function(library, #name, &hero_pbkdf2_ssl.name, sizeof hero_pbkdf2_ssl.name)

static void hero_pbkdf2_load(void) {
    static const char *const names[] = { "libcrypto.so.3", "libcrypto.so.4" };
    bool ok = true;
    void *library = NULL;

    for (size_t i = 0; i < sizeof names / sizeof names[0] && library == NULL; i += 1) {
        library = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
    }
    if (library == NULL) {
        return;
    }
    HERO_PBKDF2_FIND(EVP_sha1);
    HERO_PBKDF2_FIND(EVP_sha256);
    HERO_PBKDF2_FIND(EVP_sha384);
    HERO_PBKDF2_FIND(EVP_sha512);
    HERO_PBKDF2_FIND(PKCS5_PBKDF2_HMAC);
    HERO_PBKDF2_FIND(ERR_get_error);
    HERO_PBKDF2_FIND(ERR_error_string_n);
    hero_pbkdf2_ssl_found = ok;
}

static bool hero_pbkdf2_arm_ready(void) {
    (void)pthread_once(&hero_pbkdf2_once, hero_pbkdf2_load);
    return hero_pbkdf2_ssl_found;
}

/* OpenSSL's newest reason for the failure on this thread, as words, the
 * queue emptied. */
static void hero_pbkdf2_ssl_said(int64_t kind, const char *what) {
    char reason[256];
    char words[HERO_PBKDF2_WORDS_MOST];
    unsigned long error = hero_pbkdf2_ssl.ERR_get_error();
    unsigned long last = error;

    while (error != 0) {
        last = error;
        error = hero_pbkdf2_ssl.ERR_get_error();
    }
    if (last != 0) {
        hero_pbkdf2_ssl.ERR_error_string_n(last, reason, sizeof reason);
        (void)snprintf(words, sizeof words, "%s: %s", what, reason);
    } else {
        (void)snprintf(words, sizeof words, "%s", what);
    }
    hero_pbkdf2_said(kind, (int64_t)(last & 0x7FFFFFFFu), words);
}

/* Every count an `int`, which the common part's bound keeps them within. A
 * password's length of -1 would be read as a C string's; none below 0
 * reaches it. */
static bool hero_pbkdf2_arm_derive(int64_t digest, const unsigned char *password, size_t password_count, const unsigned char *salt, size_t salt_count, uint64_t iterations, unsigned char *out, size_t count) {
    const void *md = hero_pbkdf2_ssl.EVP_sha256();

    if (digest == HERO_CRYPTO_PBKDF2_SHA1) {
        md = hero_pbkdf2_ssl.EVP_sha1();
    } else if (digest == HERO_CRYPTO_PBKDF2_SHA384) {
        md = hero_pbkdf2_ssl.EVP_sha384();
    } else if (digest == HERO_CRYPTO_PBKDF2_SHA512) {
        md = hero_pbkdf2_ssl.EVP_sha512();
    }
    if (hero_pbkdf2_ssl.PKCS5_PBKDF2_HMAC((const char *)password, (int)password_count, salt, (int)salt_count, (int)iterations, md, (int)count, out) != 1) {
        hero_pbkdf2_ssl_said(HERO_CRYPTO_PBKDF2_OTHER, "PKCS5_PBKDF2_HMAC failed");
        return false;
    }
    return true;
}

#endif

/* ===========================================================================
 * THE WINDOWS ARM: CNG's BCrypt, as `hero_crypto.c`'s arm ran it on the box
 * on 2026-11-18 (Windows 10.0.26100, clang 23.1.1 for the MSVC target).
 * ========================================================================== */
#if defined(_WIN32)

static bool hero_pbkdf2_arm_ready(void) {
    return true;
}

/* The digest's provider opened for HMAC, its handle the pseudo-random
 * function `BCryptDeriveKeyPBKDF2` runs, closed after. CNG's counts are
 * `ULONG`s, which the common part's bound keeps them within. */
static bool hero_pbkdf2_arm_derive(int64_t digest, const unsigned char *password, size_t password_count, const unsigned char *salt, size_t salt_count, uint64_t iterations, unsigned char *out, size_t count) {
    LPCWSTR algorithm = BCRYPT_SHA256_ALGORITHM;
    BCRYPT_ALG_HANDLE prf = NULL;
    NTSTATUS status;
    char words[160];

    if (digest == HERO_CRYPTO_PBKDF2_SHA1) {
        algorithm = BCRYPT_SHA1_ALGORITHM;
    } else if (digest == HERO_CRYPTO_PBKDF2_SHA384) {
        algorithm = BCRYPT_SHA384_ALGORITHM;
    } else if (digest == HERO_CRYPTO_PBKDF2_SHA512) {
        algorithm = BCRYPT_SHA512_ALGORITHM;
    }
    status = BCryptOpenAlgorithmProvider(&prf, algorithm, NULL, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (status < 0) {
        (void)snprintf(words, sizeof words, "BCryptOpenAlgorithmProvider answered 0x%08lX", (unsigned long)status);
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_UNSUPPORTED, (int64_t)(uint32_t)status, words);
        return false;
    }
    status = BCryptDeriveKeyPBKDF2(prf, (PUCHAR)password, (ULONG)password_count, (PUCHAR)salt, (ULONG)salt_count, (ULONGLONG)iterations, out, (ULONG)count, 0);
    (void)BCryptCloseAlgorithmProvider(prf, 0);
    if (status < 0) {
        (void)snprintf(words, sizeof words, "BCryptDeriveKeyPBKDF2 answered 0x%08lX", (unsigned long)status);
        hero_pbkdf2_said(HERO_CRYPTO_PBKDF2_OTHER, (int64_t)(uint32_t)status, words);
        return false;
    }
    return true;
}

#endif
