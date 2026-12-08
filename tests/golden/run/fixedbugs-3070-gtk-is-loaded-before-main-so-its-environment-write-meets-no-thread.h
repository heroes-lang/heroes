/* Defect 3070 (lane b-platform, round 268): the C the case calls. GDK's
 * library constructor takes `DESKTOP_STARTUP_ID` and `XDG_ACTIVATION_TOKEN`
 * out of the environment when GTK is loaded, so the GTK arm loads it before
 * `main`, while the process runs no thread of the program's. Here `main` asks
 * whether GTK is loaded already, before any question of `ui`, and then asks
 * the arm one, which is what links the arm into the program. On Linux each
 * answers 1 where it held; where GTK is not installed there is nothing to
 * load, and the first answers 1 as well. Darwin and Windows have no GTK arm:
 * each answers 1 and asks nothing. */
#ifndef FIXEDBUGS_3070_H
#define FIXEDBUGS_3070_H

#include <stdint.h>

#if defined(__linux__)
#include "hero_ui.h"

#include <dlfcn.h>
#endif

#define GTK_LOADED_LIBRARY "libgtk-4.so.1"

/* 1 where GTK was loaded before `main` asked anything of `ui`, or is not
 * installed; 0 where it is installed and was not loaded yet. */
static inline int64_t gtk_loaded_before_main(void) {
#if defined(__linux__)
    void *already = dlopen(GTK_LOADED_LIBRARY, RTLD_NOW | RTLD_LOCAL | RTLD_NOLOAD);

    if (already != NULL) {
        (void)dlclose(already);
        return 1;
    }
    void *installed = dlopen(GTK_LOADED_LIBRARY, RTLD_LAZY | RTLD_LOCAL);

    if (installed == NULL) {
        return 1;
    }
    (void)dlclose(installed);
    return 0;
#else
    return 1;
#endif
}

/* The arm's one question, whether a native interface is here: 1 where it
 * answered 0 or 1, as it does with or without a display. */
static inline int64_t gtk_arm_asked(void) {
#if defined(__linux__)
    int64_t here = hero_ui_native_here();

    return here == 0 || here == 1 ? 1 : 0;
#else
    return 1;
#endif
}

#endif
