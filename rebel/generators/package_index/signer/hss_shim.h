/* The signer's shim over hash-sigs (design.md section 4.19: what a program
 * needs beyond the runtime comes from C through the FFI). hash-sigs' private
 * key callbacks take `unsigned char *` and a `void *` context, which no
 * Heroes type spells inside a function-pointer type, and a Heroes callback
 * reaches no value of its caller's: so the program's callback, `bool (*)(void
 * *, size_t, const char *)`, rides in the context with the path of the key's
 * state, and a trampoline of the header's exact type calls it with that path.
 * Each callback takes one pointer to bytes, so no two of a type stand beside
 * each other to be swapped.
 *
 * Taken from panel 274's build-publish prototype (`p274-ref/signer/hss_shim.h`),
 * with the state's path carried where the prototype fixed it in a constant. */
#ifndef HEROES_SIGNER_HSS_SHIM_H
#define HEROES_SIGNER_HSS_SHIM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "hss.h"
#include "hss_verify.h"

typedef bool (*hss_shim_fn)(void *key, size_t len, const char *path);

typedef struct {
    hss_shim_fn fn;
    const char *path;
} hss_shim_carry;

static bool hss_shim_trampoline(unsigned char *key, size_t len, void *carried) {
    hss_shim_carry *c = (hss_shim_carry *)carried;
    return c->fn(key, len, c->path);
}

/* hash-sigs' `param_set_t` is `uint_fast32_t`, 32 bits on a Mac and 64 on a
 * Linux of glibc, so a binding that spelt it `u32` handed C the address of
 * four bytes where C reads eight there (panel 278's critic). No function here
 * takes one: a parameter set comes as two `uint32_t`, the width RFC 8554
 * gives it, and is widened to hash-sigs' own type on this side. And each
 * function is for one level, since hash-sigs reads as many sets as there are
 * levels, and one is what is handed. */
static inline size_t hss_shim_public_key_len(uint32_t lm, uint32_t ots) {
    const param_set_t l = lm, o = ots;
    return hss_get_public_key_len(1, &l, &o);
}

static inline size_t hss_shim_signature_len(uint32_t lm, uint32_t ots) {
    const param_set_t l = lm, o = ots;
    return hss_get_signature_len(1, &l, &o);
}

static inline bool hss_shim_generate_private_key(bool (*random)(void *, size_t), uint32_t lm,
                                                 uint32_t ots, hss_shim_fn save, const char *path,
                                                 unsigned char *public_key, size_t public_len,
                                                 unsigned char *aux, size_t aux_len) {
    const param_set_t l = lm, o = ots;
    hss_shim_carry c = {save, path};
    return hss_generate_private_key(random, 1, &l, &o, hss_shim_trampoline, &c, public_key,
                                    public_len, aux, aux_len, NULL);
}

static inline struct hss_working_key *hss_shim_load_private_key(hss_shim_fn read, const char *path,
                                                                const unsigned char *aux,
                                                                size_t aux_len) {
    hss_shim_carry c = {read, path};
    return hss_load_private_key(hss_shim_trampoline, &c, 0, aux, aux_len, NULL);
}

static inline bool hss_shim_generate_signature(struct hss_working_key *w, hss_shim_fn save,
                                               const char *path, const void *message,
                                               size_t message_len, unsigned char *signature,
                                               size_t signature_len) {
    hss_shim_carry c = {save, path};
    return hss_generate_signature(w, hss_shim_trampoline, &c, message, message_len, signature,
                                  signature_len, NULL);
}

static inline bool hss_shim_validate_signature(const unsigned char *public_key, const void *message,
                                               size_t message_len, const unsigned char *signature,
                                               size_t signature_len) {
    return hss_validate_signature(public_key, message, message_len, signature, signature_len, NULL);
}
#endif
