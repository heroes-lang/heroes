# Panel 278's blind run (2026-12-24): variant Y of the specification, which is variant X (the specification as it
# stands) with the sitting's sentences in place, and nothing else. One pair for each change, (the words of X, the
# words of Y); each old text must stand exactly once. EVERY SENTENCE OF Y IS TRUE OF THE COMPILER AS IT IS: 3345's
# shows the handle that binds today and never says that `ptr` stands for any pointer in a callback, so the answers
# of both arms are judged by the same compiler and no route has to be built first.
# The sitting may word a sentence again until the first paid session: edit the pair here, then
# `bash runner/tools/make_sessions.sh --again`, which refuses once a paid session has run.
# usage: python3 -I variant_y.py <spec X> <spec Y>; or `--only <n>` before the two paths, one pair alone (for its price)
import sys
PAIRS = [
    # 1. defect 3346, build and run (spec section 1)
    ("  takes nothing and produces nothing.\n",
     "  takes nothing and produces nothing. `heroes build f.hero` writes its binary,\n"
     "  and `heroes run f.hero` builds and runs it.\n"),
    # 2. defect 3346, the command that checks a group (spec section 13)
    ("comes after it, and one defining `_GNU_SOURCE` first. clang\n"
     "checks every result type,",
     "comes after it, and one defining `_GNU_SOURCE` first. At\n"
     "`heroes build`, `run` and `test`, never at `heroes check`, clang\n"
     "checks every result type,"),
    # 3. defect 3347, the sign of a wider result
    ("and a result may be\nwider than C's.",
     "and a result or a constant may be\nany integer type that holds every value of C's type, and `f64` for a C float."),
    # 4. defect 3347, and 3344: C's `long` (the spec-warden's wording, 2026-12-24: the instruction first, the two
    # widths left out, since 12 of 12 of panel 274's readers stated them unprompted)
    ("and what a `ptr` points at. A C out-parameter",
     "and what a `ptr` points at. To build on every platform, C's `long` is `i32` as a parameter\n"
     "and `i64` as a result or a constant, and `unsigned long` is `u32` and `u64`; a field, an\n"
     "out-parameter, an array, or a callback's parameter or result of either has no one width, and a\n"
     "header of your own converts it. A C out-parameter"),
    # 5. defect 3345, in the callback's paragraph
    ("its parameters follow the same rule,\nwith neither mark, and `()` is `void`",
     "its parameters follow the same rule,\nwith neither mark, `ptr` being `void *` alone there and another pointer a `cstr` or a\n"
     "handle, and `()` is `void`"),
    # 6. defect 3345, in the handle's paragraph
    ("`record Db tag sqlite3` is `sqlite3 *`, and `tag void` is\n`void *`:",
     "`record Db tag sqlite3` is `sqlite3 *`, `tag uint8_t` is\n`unsigned char *`, and `tag void` is `void *`:"),
]
args = sys.argv[1:]
pairs = PAIRS
if args[:1] == ['--only']:
    pairs = [PAIRS[int(args[1]) - 1]]
    args = args[2:]
s = open(args[0]).read()
for old, new in pairs:
    assert s.count(old) == 1, f'{s.count(old)} times in the specification, not once: {old!r}'
    s = s.replace(old, new)
open(args[1], 'w').write(s)
