/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_first.h — what a file that holds members of the platform
 * layer after a program reads before the program's own headers.
 *
 * READ BY ONE FILE ALONE, as `platform/hero_layer_one_file.h` is: the one
 * `heroes build --emit-c` writes, which opens with this and carries the members
 * at its end, after the other (`compiler/cli/layer_first.hero`). A build
 * compiles each member alone, and each makes these choices for itself.
 *
 * WHY IT IS NEEDED (defect 3418, 2026-12-23). A system header reads a choice
 * once, the first time it is included. In one file that is the program's
 * header, which makes no choice for the members: `<windows.h>` brought the
 * older `winsock.h`, whose names the members' `winsock2.h` declares again, and
 * 22 programs `heroes build` builds had no one file on Windows; and on macOS
 * `<netinet/in.h>` was read without RFC 3542's names, so `hero_net.c` compiled
 * there with no hop limit, and nothing was told.
 *
 * EACH CHOICE ONLY WHERE A MEMBER OF THIS FILE MAKES IT. The compiler defines
 * `HERO_FIRST_<choice>` for each, read from the members' own text, so a
 * program that reaches no socket of the layer's keeps the `winsock.h` its
 * header asks for. What a choice changes of the program's own header the
 * compiler asks clang, and it writes no file where that header would mean
 * something else.
 *
 * A HEADER THAT MAKES THE SAME CHOICE ANOTHER WAY, `#define SECURITY_WIN32 1`,
 * is let: `push_macro` and `pop_macro` around nothing tell clang the
 * definition that stands may be written again (`compiler/emit/platform_macro.hero`),
 * and `hero_layer_one_file.h` writes the members' own after it.
 *
 * Conditionals are its subject, so it is not a header a member includes. */
#ifndef HERO_LAYER_FIRST_H
#define HERO_LAYER_FIRST_H

#if defined(_WIN32)
#if defined(HERO_FIRST_SOCKETS)
/* The members' sockets are `winsock2.h`'s. It is not included here: it reads
 * `windows.h`, before the program's header has said `UNICODE` or
 * `WIN32_LEAN_AND_MEAN`. This is the older `winsock.h`'s own guard, so
 * `windows.h` leaves it out, and `hero_layer_one_file.h` takes it back. */
#define _WINSOCKAPI_
#pragma push_macro("_WINSOCKAPI_")
#pragma pop_macro("_WINSOCKAPI_")
#endif
#if defined(HERO_FIRST_CONST_VTABLE)
/* `hero_ui_parts_win32.c`: its COM tables are constant data. */
#define CONST_VTABLE
#pragma push_macro("CONST_VTABLE")
#pragma pop_macro("CONST_VTABLE")
#endif
#if defined(HERO_FIRST_COBJMACROS)
/* `hero_audio_wasapi.c`: COM's calls spelled as C macros. */
#define COBJMACROS
#pragma push_macro("COBJMACROS")
#pragma pop_macro("COBJMACROS")
#endif
#if defined(HERO_FIRST_SECURITY_WIN32)
/* `hero_tls.c`: whose security interface `sspi.h` declares. */
#define SECURITY_WIN32
#pragma push_macro("SECURITY_WIN32")
#pragma pop_macro("SECURITY_WIN32")
#endif
#if defined(HERO_FIRST_SCHANNEL_USE_BLACKLISTS)
/* `hero_tls.c`: the credentials `schannel.h` declares. */
#define SCHANNEL_USE_BLACKLISTS
#pragma push_macro("SCHANNEL_USE_BLACKLISTS")
#pragma pop_macro("SCHANNEL_USE_BLACKLISTS")
#endif
#elif defined(__APPLE__)
#if defined(HERO_FIRST_APPLE_USE_RFC_3542)
/* `hero_net.c`: the IPv6 options of RFC 3542, which Darwin's `netinet6/in6.h`
 * declares only under this name. */
#define __APPLE_USE_RFC_3542 1
#pragma push_macro("__APPLE_USE_RFC_3542")
#pragma pop_macro("__APPLE_USE_RFC_3542")
#endif
#endif

#endif
