/* Feature 3228's fixture: OpenSSL's two variables pointed where the case
 * asks, and a file of authorities the case hands, kept in the temporary
 * folder while the case runs.
 *
 * `on_linux` answers 1 on Linux, whose store is OpenSSL's files, 0 on macOS
 * and Windows, whose store is the system's own. `point_store` sets
 * `SSL_CERT_FILE` and `SSL_CERT_DIR` to `file` and `dir`; `point_store_at`
 * writes `text` into a file of the temporary folder and points
 * `SSL_CERT_FILE` at it, `SSL_CERT_DIR` at `dir`; `forget_store` removes that
 * file. Each answers 0, or -1 where the system refused. */
#ifndef FEATURE_3228_A_MACHINE_WITH_NO_STORE_OF_AUTHORITIES_IS_TOLD_APART_FROM_A_STORE_THAT_LACKS_THE_PEERS_H
#define FEATURE_3228_A_MACHINE_WITH_NO_STORE_OF_AUTHORITIES_IS_TOLD_APART_FROM_A_STORE_THAT_LACKS_THE_PEERS_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char store_file_path[1024];

static inline int64_t on_linux(void) {
#if defined(__linux__)
    return 1;
#else
    return 0;
#endif
}

static inline int store_set(const char *name, const char *value) {
#if defined(_WIN32)
    return _putenv_s(name, value);
#else
    return setenv(name, value, 1);
#endif
}

static inline int64_t point_store(const char *file, const char *dir) {
    return store_set("SSL_CERT_FILE", file) == 0 && store_set("SSL_CERT_DIR", dir) == 0 ? 0 : -1;
}

static inline int64_t point_store_at(const char *text, const char *dir) {
    const char *folder = getenv("TMPDIR");
    FILE *out;
    size_t length = strlen(text);

#if defined(_WIN32)
    if (folder == NULL) {
        folder = getenv("TEMP");
    }
#endif
    if (folder == NULL || folder[0] == '\0') {
        folder = "/tmp";
    }
    if (snprintf(store_file_path, sizeof store_file_path, "%s/feature-3228-%ld.pem", folder, (long)(uintptr_t)&store_file_path % 100000L) >= (int)sizeof store_file_path) {
        return -1;
    }
    out = fopen(store_file_path, "wb");
    if (out == NULL) {
        return -1;
    }
    if (fwrite(text, 1, length, out) != length) {
        (void)fclose(out);
        return -1;
    }
    if (fclose(out) != 0) {
        return -1;
    }
    return point_store(store_file_path, dir);
}

static inline int64_t forget_store(void) {
    return store_file_path[0] == '\0' || remove(store_file_path) == 0 ? 0 : -1;
}

#endif
