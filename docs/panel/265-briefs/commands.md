# Panel 265, the commands behind the shared brief's counts

Each was run on 2026-12-03 from the tree's root, at the commit the shared
brief names, and run a second time that evening after the critic's first
reading, when this file was rewritten to hold the commands the repaired brief
rests on. A seat that doubts a number runs its command again.

```sh
# every passage of design.md the proposal touches (the first draft's grep had
# `wasm backend` and `future backend` where this one has the bare word `wasm`)
grep -n -i 'qbe\|second backend\|backend-agnostic\|third backend\|wasm' docs/design.md
sed -n 4208p docs/design.md; sed -n 4265p docs/design.md   # item 14 and item 15

# the specification: no backend named, clang named once, its length
grep -c -i 'backend' spec/heroes-spec.md
grep -n -i clang spec/heroes-spec.md
wc -l < spec/heroes-spec.md
./heroes-next measure spec/heroes-spec.md                 # the `real` row

# the sittings that name QBE or a second backend
git grep -l -i -E 'qbe|second backend' -- docs/panel

# the C-only words the emitter's source writes, occurrences
for w in '_Static_assert' '_Generic' '__builtin_classify_type' '__typeof__' \
         '__builtin_types_compatible_p' '#line' '__builtin_[a-z]*_overflow'; do
  printf "%-32s %s\n" "$w" "$(grep -rhoE -- "$w" compiler/emit | wc -l | tr -d ' ')"
done

# the two directories and their doors, files and lines
git ls-files 'compiler/ir/*.hero'   | wc -l;  git ls-files 'compiler/ir/*.hero'   | xargs cat | wc -l
wc -l < compiler/ir.hero
git ls-files 'compiler/emit/*.hero' | wc -l;  git ls-files 'compiler/emit/*.hero' | xargs cat | wc -l
wc -l < compiler/emit.hero

# `use` lines: the IR's modules naming the emitter directly, the IR's modules
# naming the checker, the checker's modules naming the emitter; and the closure
git ls-files 'compiler/ir/*.hero'    | xargs grep -hE '^use .*emit' | wc -l
git ls-files 'compiler/ir/*.hero'    | xargs grep -lxF 'use checker' | wc -l
git ls-files 'compiler/check/*.hero' | xargs grep -lE '^use emit/' | wc -l
python3 -I docs/panel/265-reports/critic-closure.py .

# the lines of the IR's modules that name clang, and the files holding one
git ls-files 'compiler/ir/*.hero' | xargs grep -hF clang | wc -l
git ls-files 'compiler/ir/*.hero' | xargs grep -lF clang | wc -l

# where the compiler's questions to clang about a header live, files by directory
for f in 'ast-dump' '-fsyntax-only' '-fdump-record-layouts'; do
  printf "%-24s" "$f"
  git grep -l -F -- "$f" -- 'compiler/*.hero' | awk -F/ '{print $2}' | sort | uniq -c | tr '\n' ' '; echo
done

# the program directories of examples/, and those holding an `extern`
total=0; ext=0
for d in $(git ls-files 'examples/**/main.hero' 'examples/**/whole.hero' | xargs -n1 dirname | sort -u); do
  total=$((total+1))
  if git ls-files "$d" | grep '\.hero$' | xargs grep -lE '^\s*extern\b' >/dev/null 2>&1; then ext=$((ext+1)); fi
done
echo "program dirs $total, with an extern $ext"

# the seed and the runtime
wc -l < seed/heroes.c
git ls-files 'runtime/*.c' 'runtime/*.h' 'runtime/**/*.c' 'runtime/**/*.h' | sort -u | xargs cat | wc -l
```

What each printed that day, in the order above: the grep, 19 lines at `:623`
`:625` `:626` `:632` `:633` `:700` `:859` `:866` `:867` `:873` `:880` `:884`
`:886` `:888` `:4265` `:4266` `:4268` `:4269` `:4804`; line 4208 opens *14.
Declaration visibility* and line 4265 *15. The QBE backend*; the
specification, 0 for `backend`, one line for clang, `:413`, and 526 lines;
the `real` row, 14,517 tokens, pinned 2026-11-30; the sittings, 12 files; the
seven words, 133, 44, 31, 57, 39, 193 and 16; `compiler/ir/` 36 files and
11,569 lines, `compiler/ir.hero` 380; `compiler/emit/` 191 files and 47,404
lines, `compiler/emit.hero` 435; the `use` lines, 0, 12 and 6, and the
closure *modules in closure 428*, *emit/ modules reached 4*; clang in the
IR's modules, 23 lines in 13 files; the three flags, 17 in `cli` and 1 in
`emit`, 39 and 5, 4 and 1; the examples, 55 and 23; the seed, 383,918; the
runtime, 155,137.

**Not re-run by the coordinator, and said so in the shared brief**: the
critic's 144 lines in 24 of 37 files, and its split of the 23 examples into
11, 7 and 5 (`docs/panel/265-reports/critic-briefs.md`, § 4 and § 9).
