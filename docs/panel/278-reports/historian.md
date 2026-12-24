# Panel 278, historian

Advisory, no veto. Every `verified` line rests on a page opened on 2026-12-24 in this sitting, through a fetch tool
that answers with the page's words; the quotes are that tool's, not compared by eye with the raw page. A page that
refused the tool, or that was seen only as a search result, is `unverified`. Nothing was built or run. What this
language does is taken from `00-shared.md` § 3.

## verdict

1. **C's `long`: approve B1 and B4's correction; object (advisory) to closing 3344 there.** Seven languages read give
   C's `long` a name of its own. Rust, Nim, Haskell and .NET say outright that its width follows the platform; Go's,
   Zig's and D's pages give the name and do not say it. No page read recommends the narrower parameter.
2. **A callback's pointer: approve route (0), the handle named in the `fix`.** Naming the pointee is the ordinary form
   in Rust, Zig and `ctypes`. Route (a) has precedent only as a function of the header's exact type, never as a cast.
3. **What went wrong: approve, with two warnings.** A width name that is a plain alias hides the mistake until the
   other platform builds; an untyped callback pointer is a documented defect of C programs, still open in OpenSSL.

## precedents

### Question 1, C's `long`

| who | what it does | source | state |
|---|---|---|---|
| Rust | an alias, `i64` or `i32` by target; its page tells the reader so: *"many Linux-based systems assume an `i64`, but Windows assumes `i32`"* | https://doc.rust-lang.org/core/ffi/type.c_long.html | verified |
| Rust's zlib binding, `libz-sys` 1.1.8 | **the brief's own function**: `uncompress` takes `destLen: *mut z_size`, which is `c_ulong` in a standard zlib build and `usize` with zlib-ng; `pub type uLong = c_ulong;` | https://docs.rs/libz-sys/1.1.8/src/libz_sys/lib.rs.html | verified |
| Go | `C.long`, `C.ulong`, and any type the header names, by the header's name (`C.size_t` is its example). No sentence on a width that differs by platform found on the page | https://pkg.go.dev/cmd/cgo | verified |
| Zig | `c_long`, *"for ABI compatibility with C"*. No sentence on portability of the type found in the parts read | https://ziglang.org/documentation/master/ | verified |
| D | `core.stdc.config.c_long`, a row of the type table. Neither that page nor the module's own explains it | https://dlang.org/spec/interfaceToC.html, https://dlang.org/phobos/core_stdc_config.html | verified |
| Nim, which also emits C | `clong` is `int32` on Windows and `int` elsewhere; the doc comment names both and warns: *"The underlying Nim type is an implementation detail and should not be relied upon"* | https://raw.githubusercontent.com/nim-lang/Nim/devel/lib/system/ctypes.nim | verified |
| Haskell | a `newtype`, so a distinct type: *"The concrete types of Foreign.C.Types are platform-specific"* | https://hackage-content.haskell.org/package/base-4.22.1.0/docs/Foreign-C-Types.html | verified |
| .NET | **added the name late**: `CLong` and `CULong`, structs, from .NET 6. For .NET 5 and earlier the same page says to declare two signatures, Windows and not. *"it's best to avoid using C# `long` to interop with C/C++ `long`"* | https://learn.microsoft.com/en-us/dotnet/standard/native-interop/best-practices | verified |
| Java's `jextract` | generate one binding per platform, or have the header avoid `long`: *"the `long` type has different formats on Linux and Windows"* | https://github.com/openjdk/jextract/blob/master/doc/GUIDE.md | verified |
| Cython, which also emits C | **a route the brief does not list**: declare the header's own typedef as a kind of number, and the C compiler supplies the width: *"you don't need to match the type exactly"* | https://cython.readthedocs.io/en/latest/src/userguide/external_C_code.html | verified |

**What this says of the routes of 3344.** Route (b) has the most precedent. Route (d), a header of the program's own,
is close to what `jextract`'s guide advises a library's author, types of one width everywhere. Cython's would be a
**(g)**: a name that stands for the header's own `uLong`, its width never stated by the program. It would answer the
`@` parameter, which no fixed width can. What it costs this language, whose checker must know a width, was not studied.

### Question 2, a callback's pointer

| who | untyped pointer where the type says another | names the pointee | source | state |
|---|---|---|---|---|
| Zig | **refused**: *"parameter 0 '\*test.S' cannot cast into '\*anyopaque'"*, issue of 2022-11-19, open | yes | https://github.com/ziglang/zig/issues/13586 | verified |
| Zig, with a cast | an explicit `@ptrCast` of the function passes, and a user notes what it erases (2024-11-06) | | https://ziggit.dev/t/stricter-function-pointer-casts/6713 | verified |
| Rust, against the program's own declaration | must match; the preferred repair is to *"match the expected signature, and do the cast in the fn body"* | yes, `*mut i32` | https://doc.rust-lang.org/error_codes/E0591.html | verified |
| Rust, against C's header | nobody checks: *"the Rust compiler cannot check if the declaration is correct"* | yes, `*mut u8` | https://doc.rust-lang.org/nomicon/ffi.html | verified |
| Go | a Go function is not passed as a value; an exported one goes through C. On the Go side a C function pointer is `*[0]byte`, so its parameters are not in the type (issue of 2017-04-04, open) | not in the pointer's type | https://github.com/golang/go/issues/19835, https://go.dev/wiki/cgo | verified |
| Python `ctypes` | accepted, nothing is checked: it *"cannot determine a function's calling convention or signature"*. Its own `qsort` example writes `CFUNCTYPE(c_int, POINTER(c_int), POINTER(c_int))` where C declares `const void *` | yes, `POINTER(c_ubyte)` is on the page | https://docs.python.org/3/library/ctypes.html | verified |

**Why C refuses it, and why a thunk is different.**

- C11 gives `void *` the *"same representation and alignment requirements as a pointer to a character type"* (6.2.5p28),
  yet calling a function through an incompatible function type is undefined (6.3.2.3p8).
  https://port70.net/~nsz/c/c11/n1570.html, verified.
- Clang 16: `-Wincompatible-function-pointer-types` *"now defaults to an error in all C language modes"*.
  https://releases.llvm.org/16.0.0/tools/clang/docs/ReleaseNotes.html, verified.
- Rust calls pointers of different pointees compatible between Rust functions, then adds *"Nothing in this section
  should be taken as a guarantee for non-Rust-to-Rust calls"*. https://doc.rust-lang.org/std/primitive.fn.html, verified.

So this language's refusal agrees with C's rule, and route (a) is sound only if C calls a function of the header's exact
type which then converts the pointer. That last step is an inference from the three pages, not a sentence of any.

**The `const` pointee.** A search result reports a cgo question whose second answer is `typedef const char cchar_t` in
the preamble, the brief's own one-`typedef` route. **Unverified**: the mirror answered 401 and the original site could
not be fetched.

### Question 3, what went wrong

**Built on one platform, refused on another**

- **MetaCall's Rust port**, opened 2025-09-03, closed 2025-12-10: a wrapper written with `i64` against `c_long`, on
  Windows *"expected `i32`, found `i64`"*. https://github.com/metacall/core/issues/572, verified. The clearest case for
  question 1. That the alias hid it on the writer's machine is an inference: the page shows the Windows build alone.
- **A Go binding of SPHINCS+**, 2022-12-03: `C.ulong` passed for a `size_t`, failed on macOS and Windows; the two *"are
  not always the same size"*. https://groups.google.com/g/golang-nuts/c/wgwXD4stgjI/m/7CSkNtnTAQAJ, verified.
- **WebAssembly Micro Runtime's Go binding**, 2024-03-16 to 22: `C.long` refused on an M1 Mac, `C.longlong` refused on
  Linux x86-64; `C.int64_t` merged. https://github.com/bytecodealliance/wasm-micro-runtime/pull/3235, verified. The
  widths agree on both by the brief's type-check, so a check of size and sign should not meet this one (an inference).
- **wxNim**, 2020-12-20, open: *"cannot convert 3221225472 to clong"*, on Windows.
  https://www.github.com/PMunch/wxnim/issues/21, verified. It is the constant's case in B4.
- **Go's own attempt at strictness**: exact-width types refused a `C.ulong` for a `uint64_t`; opened 2019-03-27, closed
  2019-06-05 by a rollback, *"cgo should not be this picky"*. https://github.com/golang/go/issues/31093, verified.

**Worse, accepted**

- **D and PortAudio**, 2017-08-28: `Pa_OpenStream` declared with `ulong framesPerBuffer`; it compiled, and the callback
  and its user pointer reached C as 0. *"Converting those fixed the problem and the callback is now called!"*
  https://forum.dlang.org/post/oo22av$9il$1@digitalmars.com, verified; that it was Windows is the thread's inference
  from a 4-byte `c_long`. Clang's reading of the header is what stops this here.
- **`jextract`**, 2025-03 and 2025-12 to 2026-01: search results report bindings made on Linux failing on Windows.
  **Unverified**: the mailing list answered 403 every time.

**Documentation that spoke for one platform**

- **Haskell**, 2017-09-21: the page shows `CLong` as `Int64`, *"But on 64-bit Windows, ... long is 32 bits."*
  https://mailman.haskell.org/archives/list/ghc-tickets@haskell.org/thread/OGVZ6T6DKUP4IVEPOIPOLG6NCK3SEHVD, verified;
  its outcome is not on the page. The `base` 4.22.1.0 page read today still lists `CLong Int64`.

**An untyped pointer in a callback.** For Rust, Zig, Go and `ctypes`, no dated report of damage was found. The
reports found are of C programs:

- **OpenSSL**, 2023-11-30, open: a typed function *"cannot be called through a function pointer of type `void (*)(void
  *)`"*. https://github.com/openssl/openssl/issues/22896, verified.
- **MongoDB's C driver**, 2024-04-26, fixed in 1.28.0; the repair proposed is route (a)'s shape, *"using an intermediate
  internal function with the correct function type"*. https://jira.mongodb.org/browse/CDRIVER-5549, verified.
- **curl**, 2024-10-17: a callback typed one way inside and another outside, *"the prototypes for the function called does
  not match"*; the type was changed back. https://daniel.haxx.se/blog/2024/10/17/, verified.

**Alias or distinct type.** A proposal for Rust's control-flow checking asked for a second set of C types, because by
then *"all type aliases are already resolved"* (RFC 3296, 2022-07-26, open).
https://github.com/rust-lang/rfcs/pull/3296, verified. Haskell and .NET made the type distinct, so a conversion has to be
written on the author's own platform (an inference from the two declarations).

**Set aside**: D's issue 22715, whose title asks for a warning on `long` passed as `c_long`, was reported on Linux
x86-64, where the two widths agree, so it is no evidence about width.
https://bugzilla-archive.dlang.org/bugs/22715, verified.

## argument

Seven languages read give C's `long` a name of its own; .NET did without, told its users to write two signatures, then
added the name. Correcting the text is right, and it leaves zlib's `uncompress`, bound in Rust through exactly such a
name, with no single spelling here. If a name comes, make it distinct rather than an alias: MetaCall's `i64` met `c_long`
only when Windows built it. For callbacks, naming the pointee is the ordinary form and today's handle already does it, so
the message should teach it. `ptr` may be allowed only through a function of the header's exact type: OpenSSL, which
skipped that step, still has the defect open.

## condition

- **Question 1**: a language that compiles against headers on Windows and Unix, offers no name for C's `long`, and has
  bound out-parameters of it for years without a shim. Or a guide that recommends the narrower parameter.
- **Question 2**: a compiler that reads the header and accepts an untyped pointer in a callback without a cast.
- **Question 3**: a dated report of a handle-like, named pointee letting a wrong callback through.

## search

**Primary pages opened**: Rust (`c_long`, the `fn` primitive, E0591, the Nomicon's FFI chapter, RFC 3296, `cfi-types`),
Go (`cmd/cgo`, the wiki, issues 19835, 29878, 31093), Zig (the language reference, characters 0 to 100,000 and 400,000
to 500,000 of 533,429; issue 13586), D (the C interface page, `core.stdc.config`, issue 22715), Nim (`ctypes.nim`),
Python (`ctypes`, the first 100,000 of 151,680 characters), .NET (best practices, `CLong`), Haskell
(`Foreign.C.Types`, the first 100,000 of 638,024), Cython, `jextract`'s guide, Git's `unambiguous-types`, NumPy 2.0's
migration guide, Clang 16's release notes and its undefined-behaviour sanitizer page, C11's draft N1570.

**Queries**, by subject: `C.long` refused on Windows in cgo; `c_long` and *mismatched types* on Windows in Rust; Nim's
`clong` on Windows; D's `c_long` on Win64; cgo's exported callbacks and `const` (three queries); Zig function pointers and
`*anyopaque`; Rust's CFI types; Rust callbacks with `*mut u8` against `*mut c_void`; Nim callbacks and incompatible
function pointers under clang 16 and gcc 14; `-fsanitize=function` in OpenSSL and curl; `ctypes` callbacks and truncated
pointers; bindgen output shared between platforms; .NET's `CLong` proposal; `jextract` and `C_LONG` (two queries); Cython
callbacks and `const void`; zlib's `uLong` in D and Nim wrappers.

**Looked for and not found, there and nowhere else**: a page that recommends the narrower width for a parameter; a dated
report of damage from an untyped callback pointer in Rust, Zig, Go or `ctypes`; a dated report of a wrong `uLong` in a
D or Nim zlib wrapper; the issue in which .NET decided on `CLong`.

**Could not be opened**: the OpenJDK mailing list and bug tracker (403), GHC's GitLab (a bot check; its ticket was read
on the mailing list instead), the Stack Overflow question on cgo and `const` (its mirror 401). Swift, Crystal, Vala and
LuaJIT were not searched.
