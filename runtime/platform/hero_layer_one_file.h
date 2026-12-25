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
 * AFTER A HEADER OF THE PROGRAM'S OWN that is too late: it read the system's
 * headers before this. So there the file opens with
 * `platform/hero_layer_first.h`, which makes the members' choices at the top
 * (defect 3418), and what is left to this one is what the program's header
 * may have said otherwise since: each choice is written again as the members
 * write it, the sockets are read once `windows.h` stands, and the headers a
 * `WIN32_LEAN_AND_MEAN` of the program's kept out of it are read here.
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
 * clang; and in `platform/hero_layer_first.h`, under a name of its own that
 * `compiler/cli/layer_first.hero` gives the file a member making that choice
 * stands in. The compiler's own test puts every C member in one file on each
 * platform the CI builds on (`compiler/cli/layer_carried.hero`).
 * And it calls the C library's searches, `strchr`, `memchr` and the others C23
 * makes as const as what they are handed, by their functions,
 * `(strchr)(text, ':')`: glibc 2.43 writes the bare name as a macro where a
 * header of the program's defines `_GNU_SOURCE`, and a member would read one
 * line here and another compiled alone (defect 3451;
 * `tests/harness/search_calls.hero` holds every member to it).
 *
 * Conditionals are its subject, so it is not a header a member includes. */
#ifndef HERO_LAYER_ONE_FILE_H
#define HERO_LAYER_ONE_FILE_H

#if defined(_WIN32)
/* The members write these with no `#undef`, and a header of the program's may
 * have written them another way, `#define WIN32_LEAN_AND_MEAN 1`. */
#undef WIN32_LEAN_AND_MEAN
/* `hero_ui_parts_win32.c`: its COM tables are constant data. */
#undef CONST_VTABLE
#define CONST_VTABLE
/* `hero_audio_wasapi.c`: COM's calls spelled as C macros. */
#undef COBJMACROS
#define COBJMACROS
/* `hero_tls.c`: whose security interface `sspi.h` declares, and the
 * credentials `schannel.h` does. */
#undef SECURITY_WIN32
#define SECURITY_WIN32
#undef SCHANNEL_USE_BLACKLISTS
#define SCHANNEL_USE_BLACKLISTS
/* The sockets before `windows.h`, which otherwise reads the older `winsock.h`,
 * whose names these define again. Where the top of the file kept that one out,
 * its guard is given back first; where it did not, and the program's header
 * read it, no member here has a socket, and these are left out. */
#if defined(HERO_FIRST_SOCKETS) && !defined(_WINSOCK2API_)
#undef _WINSOCKAPI_
#endif
#if !defined(_WINSOCKAPI_) || defined(_WINSOCK2API_)
#include <winsock2.h>
#include <ws2tcpip.h>
#endif
/* And `windows.h` whole, since one member's `WIN32_LEAN_AND_MEAN` would take
 * away what the next one reads: the headers that word keeps out of it are
 * named, for a program whose header said it first. */
#include <windows.h>
#include <cderr.h>
#include <dde.h>
#include <ddeml.h>
#include <dlgs.h>
#include <lzexpand.h>
#include <mmsystem.h>
#include <nb30.h>
#include <rpc.h>
#include <shellapi.h>
#include <winperf.h>
#include <wincrypt.h>
#include <winefs.h>
#include <winscard.h>
#include <winspool.h>
#include <ole2.h>
#include <commdlg.h>
#elif defined(__APPLE__)
/* `hero_net.c`: the IPv6 options of RFC 3542, which Darwin's `netinet6/in6.h`
 * declares only under this name. */
#undef __APPLE_USE_RFC_3542
#define __APPLE_USE_RFC_3542 1
#include <netinet/in.h>
#endif

#endif
