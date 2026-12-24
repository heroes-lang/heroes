# edit.py <in> <out> [names...]: the pairs of panel 278's text, each old text standing exactly once; no name, all of them but `shown`
import sys
P = {
 'verbs': ("  takes nothing and produces nothing.\n",
  "  takes nothing and produces nothing. `heroes build f.hero` writes its binary,\n"
  "  and `heroes run f.hero` builds and runs it.\n"),
 'when': ("and one defining `_GNU_SOURCE` first. clang\nchecks every result type, constant and record field against that header, and",
  "and one defining `_GNU_SOURCE` first. When\n`heroes test`, `build` or `run` compiles a module, clang checks every result type,\nconstant and record field against that header, and"),
 'sign': ("and a result may be\nwider than C's.",
  "and a result or a\nconstant may be any integer type that holds every value of C's type."),
 'ptr': ("against int)\nand what a `ptr` points at.",
  "against int)\nand what a `ptr` parameter points at. Anywhere else, a callback included, `ptr` is\n`void *` alone, another pointer a `cstr` or a handle."),
 'platform': (" A C out-parameter is an `@` parameter, and C receives\n",
  " Where platforms differ on a C type\n(`long`, `wchar_t`), all accept a parameter whose type fits in each one's, and a result or\na constant whose type holds each one's: `i32` and `i64` for `long`, `u32` and `u64` for\n`unsigned long`; elsewhere, an `@` or a callback included, a header of your own converts\nit. A C out-parameter is an `@` parameter, and C receives\n"),
 'example': ("held\nto the same width and sign — `@n: u64` where it says `size_t *`:", "held\nto the same width and sign:"),
 'array': ("Where C writes several, `@md: [u8] counted_by N lent` hands C `N` elements, the",
  "Where C writes several, or only reads them, `@md: [u8] counted_by N lent`, `@` either\nway, hands C `N` elements, the"),
 'callback': ("its parameters follow the same rule,\nwith neither mark, and `()`",
  "its parameters and result\nhave exactly the header's width and sign and neither mark, and `()`"),
 'null': ("and a parameter or field C takes NULL at is a `ptr`.", "and a parameter C takes NULL at is a `ptr`, a field a `ptr` or a handle."),
 'tags': ("and two records may not name\none tag but `void`.",
  "and no two handles of your\nown modules may name one tag but `void`, nor two records with fields."),
 'shown': ("`record Db tag sqlite3` is `sqlite3 *`, and `tag void` is\n`void *`:",
  "`record Db tag sqlite3` is `sqlite3 *`, `tag uint8_t` is\n`unsigned char *`, and `tag void` is `void *`:"),
}
a = sys.argv[1:]; s = open(a[0], encoding='utf-8').read(); names = a[2:] or [n for n in P if n != 'shown']
for n in names:
    old, new = P[n]
    assert s.count(old) == 1, (n, s.count(old)); s = s.replace(old, new)
open(a[1], 'w', encoding='utf-8').write(s)
