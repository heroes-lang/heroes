/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_layer_one_file.h — what stands before the first member of the
 * platform layer in a file that holds several.
 *
 * READ BY ONE FILE ALONE: the one `heroes build --emit-c` writes, which carries
 * the members its program reaches after the program's own text, so the line
 * `clang -I runtime <file>.c runtime/runtime.c` links it (panel 270's
 * condition 9; `compiler/cli/layer_carried.hero`). A build compiles each
 * member alone and never reads this.
 *
 * WHY IT IS NEEDED. A member compiled alone sets, before the first system
 * header it reads, what that header reads once: which half of the Windows
 * sockets `windows.h` brings, whether a COM table is constant. In one file the
 * first member to include a header decides for all of them. So every such
 * choice a member makes is made here first.
 *
 * AND IT IS HALF OF THE GUARANTEE: `runtime.c`'S ORDER IS THE OTHER HALF, and
 * the members are never put in another. Two of MinGW's headers cannot be read
 * in either order whatever stands before them: its `d2d1.h`, which
 * `hero_ui_canvas_win32.c` reads, writes `DECLARE_INTERFACE` its own way, and
 * its `shlobj.h`, which `hero_sys.c` and `hero_ui_win32.c` read, uses it.
 * Measured 2026-12-22, every member in one file after this header:
 *
 * - MinGW's headers (zig 0.15.2's), `x86_64-w64-windows-gnu`: in `runtime.c`'s
 *   order nothing is told, nor of any of the 946 pairs in it; in the reverse
 *   order it does not compile, and neither do two alone, the canvas before
 *   `hero_sys.c` or before `hero_ui_win32.c`, twenty-one errors each.
 * - Microsoft's SDK 10.0.26100, clang 23.1.1 and 20.1.8 for
 *   `x86_64-pc-windows-msvc`: nothing is told in either order, and in
 *   `runtime.c`'s it links with `runtime.c` alone. **Without this header** the
 *   reverse order does not compile, `IPropertyStore_GetValue` undeclared in
 *   `hero_audio_wasapi.c`, and `runtime.c`'s tells nine warnings of
 *   `hero_ui_parts_win32.c`'s constant tables.
 * - the macOS SDK: it compiles in both orders.
 *
 * WHAT A NEW MEMBER OWES: a macro it defines for a system header to read is
 * defined here too, spelled the same, or the second definition is told by
 * clang. The compiler's own test puts every C member in one file on each
 * platform the CI builds on (`compiler/cli/layer_carried.hero`).
 *
 * Conditionals are its subject, so it is not a header a member includes. */
#ifndef HERO_LAYER_ONE_FILE_H
#define HERO_LAYER_ONE_FILE_H

#if defined(_WIN32)
/* `hero_ui_parts_win32.c`: its COM tables are constant data. */
#define CONST_VTABLE
/* `hero_audio_wasapi.c`: COM's calls spelled as C macros. */
#define COBJMACROS
/* `hero_tls.c`: whose security interface `sspi.h` declares, and the
 * credentials `schannel.h` does. */
#define SECURITY_WIN32
#define SCHANNEL_USE_BLACKLISTS
/* The sockets before `windows.h`, which otherwise reads the older `winsock.h`,
 * whose names these define again; and `windows.h` whole, since one member's
 * `WIN32_LEAN_AND_MEAN` would take away what the next one reads. */
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#elif defined(__APPLE__)
/* `hero_net.c`: the IPv6 options of RFC 3542, which Darwin's `netinet6/in6.h`
 * declares only under this name. */
#define __APPLE_USE_RFC_3542 1
#include <netinet/in.h>
#endif

#endif
