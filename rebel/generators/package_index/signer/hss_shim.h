/* The signer's shim over hash-sigs (design.md section 4.19: what a program
 * needs beyond the runtime comes from C through the FFI). hash-sigs' private
 * key callbacks take `unsigned char *` and a `void *` context, which no
 * Heroes type spells inside a function-pointer type, and a Heroes callback
 * reaches no value of its caller's: so the program's callback, `bool (*)(void
 * *, size_t, const char *)`, rides in the context with the path of the key's
 * state, and a trampoline of the header's exact type calls it with that path.
 *
 * Taken from panel 274's build-publish prototype (`p274-ref/signer/hss_shim.h`),
 * with the state's path carried where the prototype fixed it in a constant. */
#ifndef HEROES_SIGNER_HSS_SHIM_H
#define HEROES_SIGNER_HSS_SHIM_H
#include <stdbool.h>
#include <stddef.h>
#include "hss.h"

typedef bool (*hss_shim_fn)(void *key, size_t len, const char *path);

typedef struct {
    hss_shim_fn fn;
    const char *path;
} hss_shim_carry;

static bool hss_shim_trampoline(unsigned char *key, size_t len, void *carried) {
    hss_shim_carry *c = (hss_shim_carry *)carried;
    return c->fn(key, len, c->path);
}

static inline bool hss_shim_generate_private_key(bool (*random)(void *, size_t), unsigned levels,
                                                 const param_set_t *lm, const param_set_t *ots,
                                                 hss_shim_fn save, const char *path,
                                                 unsigned char *public_key, size_t public_len,
                                                 unsigned char *aux, size_t aux_len) {
    hss_shim_carry c = {save, path};
    return hss_generate_private_key(random, levels, lm, ots, hss_shim_trampoline, &c, public_key,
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
#endif
