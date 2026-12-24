# The runs behind § 13's new sentences, on four platforms

2026-12-24, one compiler everywhere, `heroes 0.7.0`, `sources 405ccdaa77590617`, built on each from `seed/heroes.c`
except on Windows and macOS, where the round's stage of the same sources stood. macOS arm64; Linux arm64 and x86-64 in
Debian containers with clang 22.1.8; Windows x86-64 with clang 23.1.1. The hours are inside each file.

- `macos-arm64.txt`, `linux-arm64.txt`, `linux-x86_64.txt`, `windows-x86_64.txt`: a row a program, `run.sh`'s output. The four
  agree on every row but those whose type the platform decides.
- `programs.tar.xz`: the programs, their headers and the scripts. `edit.py`: the pairs of the text, old and new, each old
  one standing once in the specification of `145d4c30a`.

| rows | macOS arm64 | Linux arm64 | Linux x86-64 | Windows x86-64 |
|---|---|---|---|---|
| the five positions at `u64`, a callback's `long` result at `i64` | build | build | build | **refused** |
| the same at `u32` and `i32` | refused | refused | refused | **build** |
| by value, `u64` for `unsigned long`, `i64` for `long` | build | build | build | **refused** |
| by value `u32` and `i32`, a result or a constant `u64` and `i64` (`values`) | build, right | the same | the same | the same |
| `wchar_t` as a result, `i32` / `u32` | build / refused | refused / build | build / refused | build / build |
| two handles, two records with fields, or two modules on one tag | `duplicate_tag` | the same | the same | the same |
| a wrong binding: `check` / `test`, `build`, `run` | 0 / 1 | the same | the same | the same |

**Two smaller groups**, printed and not kept as files, run on macOS, Linux arm64 and Windows and **not on Linux x86-64**:
`five/own5.hero`, one header of the program's own crossing all five positions, printed `5 10 12 2 8 4` on the three;
`uint_fast32_t` behind an `@` built at `u32` on macOS and Windows and at `u64` on Linux arm64, the other refused on each;
`near/`, a constant array of bytes, of records and of numbers read through `@`, a handle over a `typedef const`, and a
typedef for each role, whose swapped body is `type_mismatch`: the same on the three.

**macOS alone**: `null/` (a field C may leave NULL, as a `ptr` and as a handle), `ptrs/` (`ptr` over `void *` as a result, an `@`
cell and a field, `5 5 5`) and `cs/` (`cstr` at each position). `cs/f_u.hero` is a defect found on the way: a field `s: cstr`
over `unsigned char *` passes `check` and stops `build` with an internal error, exit 2.
