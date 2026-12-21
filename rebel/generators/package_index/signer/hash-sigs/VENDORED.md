# hash-sigs, branch `192`, vendored

Cisco's hash-sigs, a C implementation of RFC 8554's LMS and HSS signatures,
carried here for the index's signer (`../lms.hero`), which signs every head
of the package index's log with an LMS SHA-256/192 key (panel 274's R6 and
R12; NIST SP 800-208's 24-byte parameter sets). Its `192` branch is the one
that has them: `LMS_SHA256_N24_H5` to `H25` and `LMOTS_SHA256_N24_W1` to `W8`
(`common_defs.h`), the identifiers RFC 9858 assigns.

## What is here, and from where

`https://github.com/cisco/hash-sigs.git`, branch `192`, commit
`d711fa7c8a7a00e234dc4d58af05abd71f7181a5` (2026-05-13, *"Merge pull request
#38 from cisco/master"*), the head of `origin/192` in the clone read on
2026-12-21. Here: the 25 `.c` units the library is made of, every header they
include, and the licence, 48 files, 8,655 lines of C. Left out: the test
programs (`test_*.c`, `test_hss.h`), `demo.c`, the single-threaded
`hss_thread_single.c` (the library is built with `hss_thread_pthread.c`), the
`Makefile` (`../native.hero` builds the units), and the notes (`README`,
`read.me`, `programming.notes`, `ACVP Definition.txt`, `.gitignore`).

**Every file is the commit's byte for byte but one**, `sha256.h`, whose
lines 8 to 10 choose the portable SHA-256 of `sha256.c` instead of OpenSSL's:

    -#define USE_OPENSSL 1   /* We use the OpenSSL implementation for SHA-256 */
    -                        /* (which is quite a bit faster than our portable */
    -                        /* C version) */
    +#define USE_OPENSSL 0   /* Heroes: the portable C version, not OpenSSL's */
    +                        /* (OpenSSL's is quite a bit faster than our portable */
    +                        /* C version; VENDORED.md says why it is not used) */

(`sha256.h`'s SHA-256: upstream `6c26814482c7eb74ffe9b1a7cf8d05cf483fa386ca96d5ee90097f682c963128`,
here `384f40a96ceec28de11f6d4383319735596c46d4301e795e916099780bb121c0`.) The
signer's host then needs no OpenSSL to build or run it, and the bytes hashed
are this folder's alone; panel 274's build-publish built the same branch the
same way (`libhss192t.a`) and measured a height-10 signature at 5.76 ms.

## Why vendored, not fetched

- **The licence allows it**: `license.txt`, BSD 3-clause, Copyright (c) 2017
  Cisco Systems, Inc.; redistribution in source form keeps the notice, which
  is this folder's `license.txt`, unchanged.
- **The signer runs where the keys are** (R12), and a build that fetches its
  signing code from the network at each run trusts the network on the one
  host the project most needs to trust nothing on. Vendored, the bytes are
  read once, here, and a change to them is a commit somebody reads.
- **The precedent is the runtime's own**: `runtime/vendor/monocypher/`, a C
  library of cryptographic primitives that reads no outside data, admitted by
  the author's answer to decision 2594 (2026-11-19). hash-sigs is the same
  class, and it is not the runtime's: it is linked into the signer alone,
  never into a Heroes program or the compiler.
