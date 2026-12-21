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

## The files

Each line is a file of this folder and the blob git names its bytes by
(`git hash-object`), as `git ls-tree` prints them at upstream's commit: 47
of the 48 are `d711fa7`'s blobs, read against a clone of the branch on
2026-12-22, and `sha256.h`'s is this folder's, after the change above. The
`records` suite reads this list (`tests/harness/vendored_trees.hero`): a
file it names whose bytes are its blob is upstream's, and no check of this
project's words reads it; a `.c` or `.h` beside them it does not name is a
stray, as anywhere outside the directories that own C; and a file whose
bytes moved is read as this project's again and told. An update of the copy
writes the list again from the new commit's tree.

    831420c09f7517c203e2f7e293d0b1eed23f5641 common_defs.h
    bf4b13281150eff520cb87b2948c4fd60f7cd7c2 config.h
    acd2d363eb38a18c7c22e91f0fa0fb5f5474bd63 endian.c
    9f8099d808ed9ea8c589810ee4110a725c32fa79 endian.h
    ceeb6a5c4c73d9aee63f2d943ad3dd70a28b412f fips202.c
    0aca0a18bdd920e902860021d6e580c08719058c fips202.h
    efc9d0363e270d0e2b5f9345244ff78a12638738 hash.c
    ff615d9d2990e891f73d6fc32b88a20ba16ea677 hash.h
    3fcfe072532533ad6aed4f4eaf431d712783ea04 hss.c
    7217c8451ce0f9acbb0efc5ff48b71bb59cde96d hss.h
    9993931d53c82a5ce57b28afe5a6b69cafef18a1 hss_alloc.c
    7208a1af4260c331bdaaed404bdc9c712e7d6c56 hss_aux.c
    ab0e7fe14f96bc7f7dd298a4a7b7a7282c7f7f14 hss_aux.h
    392509bb11d7f5208d69fcff7d0ccd382efef399 hss_common.c
    c455b9af5e901822719210b565cdc564c9b40497 hss_common.h
    e36f8f896e191ce03db831fad8900ca428c7f3f4 hss_compute.c
    d1ca5fc331d3c53bc86ca83c9151bdcde7485a94 hss_derive.c
    9b8a15ea5152f9abbdccbabbd3a52cf571322230 hss_derive.h
    6f0a1cf7afdfb25e7859b86d6a58cdf6fddaa587 hss_generate.c
    5c2680c185b2e51add36647125834c8d7fe0ccea hss_internal.h
    f147d55426773d4786ac66c81ee49d19dbe5299e hss_keygen.c
    1a7537e1ac7d5bd1417144f588b18446a08c4c2b hss_param.c
    a1bdca75916da2a15f215751fc7b2254fa6d6c9c hss_reserve.c
    3b101c11309abe34f6f8882798bb53816822c26d hss_reserve.h
    fd5fe03a7e0d81d26d6b37c21c0285e1746f1bac hss_sign.c
    d5856f04ddd5f3073df3c1f9b173a9b867bd8ed9 hss_sign_inc.c
    6dbd022c09ebd08964e15ced4b7e287a1b540af3 hss_sign_inc.h
    fbf572ad4b38d2cc91f4ce443407b2406361d92c hss_thread.h
    be8a60e10345d5cebdb42691b03d1bad6c3bc481 hss_thread_pthread.c
    d86015a0374bc759ff37e998906b48bc680ac126 hss_verify.c
    7a29deb275255eb5f5803be59f47f0f899b62bce hss_verify.h
    4622575323a772226b935c22bd300161f8a157df hss_verify_inc.c
    b88d0c3931253655d717aa7ff4661f52a0ad415e hss_verify_inc.h
    f2bd33490301f68c8aa59f8929e05b2f2571b160 hss_zeroize.c
    702d91137b339abfa63b6881112ea94825f9df62 hss_zeroize.h
    4e5a9b9b1e64077c7b3c6a573195e7c4acc91f9a license.txt
    46bfe0f114ca02410bf4b0bfff3b3c261adede5a lm_common.c
    027eda22148b4a9d8e6e141954db486e17391e2c lm_common.h
    4fcf6903429855386a89bd8e802c1337ed181b62 lm_ots.h
    95ab3573874fbcfd9ebe0e843dc2a99cc56cf2b3 lm_ots_common.c
    12530dd6dd63a397439e5edcf12b5f656c49ce64 lm_ots_common.h
    2f50a777fe03647afc27f98301baf9f1053fe63f lm_ots_sign.c
    9706edd07890938f328c430b180e944b8c3a02dd lm_ots_verify.c
    439f0f94a628c0f748796e4e6b675e3679fcbf84 lm_ots_verify.h
    adb134f3827ad1771c33dd7113c566cca4c03413 lm_verify.c
    7f48767fcb3badab8e3d30685e4d6dee994b28ab lm_verify.h
    2d324e372b6dd8e585e2780253292b09d414fee4 sha256.c
    afa5abed1306ddaf26bcc85fdb858fe90e86b33c sha256.h
