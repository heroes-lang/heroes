# Panel 268, completeness critic, second pass: the seats' reports before the synthesis

Read on 2026-12-07 at HEAD `6b1962506f2b63da42a59d1303e052550b22e2f4`. No
verdict on the proposal. Read: the three briefs, my first pass
(`critic-briefs.md`), `compiler-engineer.md` (CE) and `ffi-pragmatist.md`
(FFI). Line numbers are the reports' own, as `Read` prints them.

**My copy**: `.claude/worktrees/panel-268-critic/`, a detached worktree of the
HEAD above, `TMPDIR` its `tmp/`. Compiler: clang on the seed (`heroes 0.7.0`,
`sources 6a6f271f7d98b0d9`, 11.6 s real), then stage 2, `./heroes build
compiler/main.hero -o heroes-next`, as both seats did (159.6 s real; its
`--version` prints `sources 707cc79a163d36d5`, the tree's key). Every Heroes
run below is stage 2's. The seats' probes were copied into `probes/` of my copy and run
there; nothing was built or run inside a seat's folder (their files were only
read).

## A. The core results, re-run: they reproduce

1. **CE:107-121 and FFI:137-150, two copies, silent, under every linking
   verb.** Copied `probes/q2a` (CE) and `p268/q2a` (FFI) into my
   `probes/ce-q2a`, `probes/ffi-q2a`. CE's q2a: `build` exit 0, binary prints
   `0` `4`, exit 0; `build -O2` `0` `4`; `build --sanitize` `0` `4`, exit 0;
   `run` `0` `4`, exit 0; `test` exit **1**, *assert failed: rd.get() == 42 ...
   left: 0*. `build --emit-c -o q2a.c`, then `clang -std=gnu11 -w -I runtime
   -I . q2a.c runtime/runtime.c`: `42` `6`. FFI's `main.hero` (the label
   shape): build 0, run **134**, *panic: a null pointer was read through ...
   called from reader.length*; `counter_only.hero` prints `count read by the
   other module: 0`. **Reproduce.** *Synthesis*: stands.
2. **CE:123-134, 154-168 and FFI:187-199, the shapes and the routes.**
   `ce-q2b` build 0, `42 0 7`, one file `42 42 7`; `ce-q2tls` `0 4`, one file
   `42 6`; `ce-q2c`, `ce-q2d`, `ce-q2weak` exit 1 `ffi_defined_twice`;
   `ce-q2e` `42 42 7` from build and from the one file; `ce-q2f` exit 1
   `ffi_missing_link`, its note ending *or have one module's group, and no
   other's, name a header that defines it*. FFI's `q2r/split` build 0,
   `read by the other module: 3`; `split` with `main3.hero` (a third module
   spelling `writer.Tally`) exit 1 `ffi_defined_twice` *the units of `third`
   and `writer`*; `weakfn` exit 1, its note *write `bump_slot` `static inline`
   in the header, so each unit has its own*. **All reproduce.**
3. **CE:260 and 273-274, the capture.** `ce-q3c`: build 0, prints `666` and
   `2` at `-O0` and at `-O2`, exit 0, no word from the compiler; `--emit-c`
   exit 0, and `clang -fsyntax-only` of the one file: *other.hero:2:9: error:
   redefinition of 'h_other_f'*. The unit holds the header's `static inline
   h_other_f` and then the emitter's `int64_t h_other_f(int64_t h0_a);`
   (`grep -n h_other_f build/tu-*/unit-*.c`, line 174 of `main`'s unit).
   **Reproduces.** Its class: finding 10.

## B. The census: two definitions, one answer once both are built

4. **CE:170-204 (0 live duplicates, 2 programs with one live copy) against
   FFI:174-185 (6 programs).** The two seats counted different things over
   different trees.
   - **FFI's definition** (its own words at :174-185 and `p268/census/out2.txt`):
     every tracked `.hero` holding `function main()` (4,808 roots, `docs/`
     included), `use` lines followed (364 programs of two or more modules),
     a (program, header) pair counted where two or more modules' `extern`
     lines reach the header directly or through `#include`, the header holding
     a static object **of any kind, `const` included**, by regex. Nothing
     built; the record reach not followed. **The script that printed
     `out2.txt` is not on disk**: `p268/census/census.py` prints the other
     file, `out.txt`, which groups by FOLDER (70 rows, every single-file
     `run` program naming one shared header counted as a "module"); `grep -rl
     "program roots"` over the seat's copy finds no script. So the 6 rest on
     a command nobody can re-run.
   - **CE's definition** (:181-198, `tmp/census_all.sh`): 51 builds by
     stage 2 at the default `-O0`, under `tests/golden` alone; per unit the
     headers its C reads (`clang -H`, so the record reach counts) and the
     local data symbols of its object (`nm`); "live duplicate" a symbol two
     objects hold. Its root list (`tmp/census_roots.txt`) is the 38 `run`
     `.case` folders holding a header, 12 flat folders (11 surface fixtures
     and one `fixedbugs/` folder), **and no flat root inside
     `tests/golden/run/` or `tests/golden/unsupported/` themselves**, so it
     missed panel 202's own C1 case,
     `run/fixedbugs-555-two-static-definitions-of-one-name-stay-each-module-s.hero`,
     and 56 others. No `docs/` program either.
   - **The six, built** (my `census/census.sh`, below): the four
     `docs/panel/175-briefs` and `176-briefs` programs exit 1, refused for
     causes of their own (`contract_differs` for `175-briefs/xacquires`,
     `176-briefs/xmod-owned` and `xmod-xacquires`; `old_cell_symbol` for
     `176-briefs/xmod-lent`, which predates panel 209's `@=`);
     `surface-fixtures/handlearming/main.hero` exit 1,
     `unmarked_handle_producer` (the CE's census read it exit 1 too and
     dropped it); `releaser108/contract.hero` exit 0 with **one** live copy
     (`nm` of its three objects: `_pool _next_one` in one, nothing in the
     other two). Four of the six pairs are two header files (`175-briefs/i2.h`
     once, `176-briefs/i2.h` three times). CE's second program,
     `structtag/main.hero`, is absent from the FFI's list because its second
     unit reads `probe.h` through a record (`net` names it; `main` spells
     `net.Probe`), which the FFI's census does not follow.
   - **My census**: `census/roots.py` lists every tracked root with `function
     main(` whose `use` lines reach two or more tracked modules, one of them
     with an `extern "<file>"` naming a tracked file: **76 roots, 60 under
     `tests/golden`, 16 under `docs/panel`, 0 under `examples/` or
     `rebel/examples/`**. `census/census.sh` built each by stage 2 at `-O0`
     (153.8 s real) and read each unit as the CE's script does: **37 exit 0,
     39 exit 1; a header's local data symbol in two objects: 0 programs; a
     header holding an object of static or thread storage (the CE's
     `statics.py`) read by two or more units: 2, `releaser108/contract.hero`
     and `structtag/main.hero`**, the CE's two. 57 of my roots are not in the
     CE's list (14 flat `run` roots, all exit 0: defects 555, 559, 582, 643,
     2515, 2516; 27 flat `unsupported` roots, all exit 1; 16 `docs/panel`
     roots, 8 exit 0 and 8 exit 1), and 32 of
     the CE's are not in mine (fetched packages, which my `use` resolution does
     not follow). **Over the union, 108 root builds, no program holds two live
     copies of a header's object.**

   *Synthesis*: the census is **0 tracked programs with two live copies, 2
   programs (releaser108, structtag) whose header holding a static object is
   read by two units, each with one live copy**. The FFI's "6" is a count of
   pairs named by `extern` lines in source, 5 of whose programs do not build
   today; it is not what a refusal would refuse (finding 6), and the FFI's
   prediction (FFI:468-471, *at most 6*) rests on it. The CE's "41 tracked
   multi-module programs ... that build at exit 0" (CE:472-473) is the count
   of its 51-root list; the tree holds more (its list missed the 14 flat
   `run` roots above and 8 `docs/panel` programs that build), so its prediction should be scored on the union, or on
   `census/roots.py` plus the CE's package roots.

## C. The two refusals, held to the shapes and to the tree

5. **CE:211-229 (a modifiable object of static storage duration, internal or
   no linkage, `_Thread_local` included, that two or more units' `-O0` code
   holds, read from each gated unit's `-O0` IR) against FFI:358-381 (an
   object of static storage duration, not `const` all the way down, defined in
   a header at any depth, whose name the bodies of functions bound by the
   groups of two or more modules reach, directly or through the functions they
   call, refused before any unit compiles).** Each shape below is a program in
   my `probes/`, built by stage 2; "IR" is `clang -std=gnu11 -O0 -S -emit-llvm
   -I runtime -I .` of each unit, grepping `^@<name> = internal`.

   | shape | measured | CE's rule | FFI's rule |
   |---|---|---|---|
   | file scope, two modules' doors (CE q2a, FFI q2a) | `0` `4`; label read null, exit 134 | refuses | refuses |
   | inside a function (`st_bump.n`, FFI `q2b`'s `bump_slot`) | two copies | refuses (`@st_bump.n` in both units' IR) | refuses |
   | `static _Thread_local` (CE q2tls) | `0` `4` | refuses | **misses as written**: an object declared `_Thread_local` has *thread* storage duration (C11 6.2.4p4), not static |
   | `static const char *label` (13-lease.h's object) | null read, exit 134 | refuses (the CE's `statics.py` reads `const char *p` as modifiable, `char *const p` as const) | refuses |
   | `static char *const p` | not built; two copies differ only by address | passes | refuses (not `const` "all the way down") |
   | `static const` object compared by address (`k-ident`) | prints `false` for "one object", exit 0 | passes (the CE's residue, CE:248-249, now built) | passes |
   | `const` object written through a cast (`k-constcast`) | plain: **exit 138, nothing printed**; `--sanitize`: *AddressSanitizer: BUS ... #0 limit_set k.h:5*, exit 134 | passes (IR: `@limit = internal constant`) | passes |
   | object reached only through `const` tables of function pointers (`k-indirect`) | prints `0` for `3` | refuses (`@hits = internal global` in both units' IR) | misses unless "the functions they call" includes every function whose address a reached initialiser takes |
   | header reached by `#include` from another group's header (CE q2b) | `42 0 7` | refuses | refuses ("at any depth") |
   | header reached by a record only (FFI q2c; CE q2b's `main`) | the reached unit's copy is dead (`nm`) | passes | passes |
   | a door bound by a second module and never called there (`k-uncalled`) | `42 1`, correct; `rd`'s object holds no `_counter` (`nm`) | passes | **refuses a correct program** |
   | **`releaser108/contract.hero`**: `commented` binds `h_open`, whose body writes `pool` and `next_one`, and never calls it; `contract` binds and calls it | builds today, prints `7` `one contract`, exit 0; `_pool _next_one` in one object of three | passes | **refuses a program that builds today**: this settles the FFI's *the reach rule refuses a subset of them (unrun: which)*, FFI:376-377 |
   | two headers, each its own `static int64_t n`, each named by one module (`k-samename`) | `1 10 2 20`, correct | IR of the two units: `@n = internal global i64 0` in each: **a name two units hold**, so the rule as CE:227-228 words it ("A name two units hold is refused") refuses it | "whose name ... reach" refuses it the same way |

   *Synthesis*: neither predicate can be adopted as worded. **What both
   must say**: the object is identified by its declaration, never by its
   name (clang's dump gives the file and line; so does the `-O0` IR, but only
   under `-g`: `k-samename`'s unit compiled `-O0 -S -emit-llvm` holds no
   `DIGlobalVariable` for `n`, and with `-g` it holds `!DIGlobalVariable(name:
   "n", ... file: !19, line: 4, ... isLocal: true)`; the build's `-O0` words
   already carry `-g`, `cli/flags.hero:174-177`, so an `-O0` compile "under
   their own words", CE:223, has them); and "static" means static **or
   thread** storage. **What divides
   them**: the CE's rule asks liveness of the `-O0` code, so a door bound and
   not called, `releaser108`'s shape, passes, and a function pointer in a
   `const` table is followed for free; the FFI's rule asks reach by bound
   bodies, which refuses `releaser108` and `k-uncalled` (correct programs,
   which the FFI's own condition calls `blocking`) and needs a call graph that
   follows addresses taken. **Computable**: both, from what the compiler
   already has. The CE's needs one more `-O0` compile per gated unit (CE:243,
   0.02 s real for one unit, indicative) and a reader of the dump below its
   top level (`cli/dump_tops.hero:28-50` records a top-level declaration's
   direct children alone, read); the FFI's needs a reader of `CallExpr` and
   `DeclRefExpr` through the dump, unbuilt by either seat. **What both miss**:
   `const` objects (identity, `k-ident`), and code a header runs at load
   (finding 11). Over the tracked tree, the census of finding 4: the CE's rule,
   keyed by declaration, refuses 0 programs; the FFI's refuses `releaser108`
   (and would meet the five programs refused today for other causes first).

6. **FFI:468-471, the prediction "refuses at most 6".** The 6 are pairs of
   finding 4, five of whose programs do not build today; the FFI's rule
   refuses `releaser108`, which does, and which its own condition 1 says must
   not be refused. *Synthesis*: the prediction cannot be scored as written;
   if kept, restate it on built programs.

## D. One object without a `.c` file: route (i), and what the second header owes

7. **CE:156-162 and :97-99 (q2e), against FFI:198-206 (`q2r/split` and
   `q2c`).** Re-run (finding 2), and under the two verbs neither seat ran on
   it: my `k-q2e-test` (q2e plus `test "one counter"`): `heroes run` prints
   `42 42 7`, exit 0; `heroes test` *1 test, all passed*, exit 0. **The two
   seats reached the same answer**, a definition header one module's group
   names and an `extern` declaration in the header the others name; the FFI
   adds a second route, bind the stateful header from one module and call its
   doors through that module's Heroes functions (`q2c`, `3 3`). **They differ
   on what the definition header owes**: the FFI built a third module that
   only spells a record of the defining header's group (`split/main3.hero`),
   and the build is `ffi_defined_twice`, *the units of `third` and `writer`*;
   the CE's q2e never meets it because its record `Box` lives in the declaring
   header. So *a second header ... which one module's group alone names*
   (CE:97-98) is not enough: **the defining header must be read by one unit
   alone** (it declares no record another module spells, and no header another
   group names includes it). The failure is loud, as the CE says (CE:159), but
   its note says *declare `bumps` `extern` in the header and define it once,
   or bind the header from one module*, and the header is already bound from
   one module: a fix that leads nowhere (design.md §4.17). *Synthesis*: the
   state rule's text says "read by one unit", and finding 8 is filed.

8. **C2's note, three faces of one defect.** CE:429-436 (the reached shape:
   *bind the header from one module*, already so, and one file named twice,
   *`st.h` line 5* and *`./st.h` line 5*: reproduced, `ce-q2c`); FFI:195 and
   :382-384 (`weakfn`: the note drafts *write `bump_slot` `static inline`*,
   the silent two-copy program: reproduced); and finding 7 (`split/main3`).
   All three are `cli/defined_twice.hero:140-147`. *Synthesis*: one defect
   with three cases, not two filings.

9. **Route (i) exports a symbol, and no seat asked which names it may
   take.** The CE's sentence prescribes an external definition in a header.
   `probes/k-putchar`: one module names `door.h`, which includes `<stdio.h>`
   and defines `int putchar(int c) { (void)c; return c; }` beside a door.
   `heroes build` exit 0, no word; the binary prints `12` with no newline,
   exit 0 (`od -c`): the runtime's `hero_print_end` calls `putchar('\n')`
   (`runtime/parts/panic.c:499-501`) and the link resolves it to the program's
   definition. No refusal reads a header's external definition against the C
   library's or the runtime's external names; C2 asks only whether two units
   define one name. *Synthesis*: a shape of the route the sentence would
   prescribe; file by class (a wrong program accepted reads `blocking` under
   `.claude/rules/verification.md` § Bounded discovery), or say in the state
   rule that the shared object's name is the program's own.

## E. The capture: a new class, the linkage twin of defect 2056

10. **CE:260, 268-283.** Reproduced (finding 3). The same mechanism reaches a
    name a later group of the same module binds: `probes/k-sqrt`, one module,
    `extern "door.h"` (whose `static inline double sqrt(double x)` returns
    666 and which never includes `<math.h>`) and then `extern "math.h"`
    binding `sqrt`: build exit 0, prints `666.0` for `sqrt(4.0)`, exit 0. Its
    C reduction (`probes/k-reduce/sqrt.c`: the static definition, then `double
    sqrt(double);`, then a call) is exit 0 under `-Weverything -Werror` for
    `arm64-apple-macos`, `aarch64-linux-gnu` and `x86_64-pc-windows-msvc`.
    design.md:2831-2832 says *no header of the C library is read before the
    groups*, which is what leaves every later declaration open.

    **The order the other way round is refused, and its repair writes the
    silent program.** `probes/k-sqrt2` (the `math.h` group first, then
    `door.h`): build exit 1, `error[ffi_header_refused]`, *door.h and math.h,
    the headers two groups name, compile in one unit only in another order:
    ... static declaration of 'sqrt' follows non-static declaration*, and its
    last note: *these compile when `door.h` is included before `math.h` ...
    so write this group above that one*. Doing so is `k-sqrt`, which builds
    and prints `666.0`. The repair is a note, not a `Fix` (`heroes check`
    passes the program at exit 0, so `--apply` has nothing; `build` takes no
    `--json`), so it is not the *`certain` fix* of the `blocking` list
    word for word; it is a fix that leads to a wrong value (design.md
    §4.17). The note is panel 204's R3 (defect 563,
    `cli/header_order.hero:225`), whose move asks only whether the unit's
    opening compiles in the other order; it belongs to this defect's cases.

    **Its class.** Not panel 202's: C1 compares external declarations across
    two units and passes a `static` definition by ruling
    (`cli/two_ways.hero:12-14`), and here both declarations are in one unit.
    Not panel 214's R3: `cli/own_names.hero:7-10` acts *only once clang has
    refused*. Its nearest precedent is panel 214's critic finding 7, defect
    2056 (*a macro one group's header defines takes over a function another
    group binds*, `class:blocking`, closed 2026-10-14, `gh issue view 2056`):
    its repair asks each **bound** name after each group's header about
    **macros**; `k-sqrt` is the linkage form of that takeover, which it does
    not see, and `q3c`'s name is the emitter's, bound by no group. So: **a
    new class, one mechanism (C11 6.2.2p4: a later declaration with no
    storage class takes the linkage of a visible `static` one), two victims**,
    the emitter's declarations of other modules' functions and a later
    group's binding. The CE's proposed closure (CE:278-283, a definition of
    every name the unit only declares, unbuilt) must cover the later groups'
    bound names too. *Synthesis*: one `blocking` defect with `q3c`,
    `k-sqrt` and `k-sqrt2` (the note that leads into it) as its cases.

## F. Shapes beside the findings that no seat attacked

11. **A header's code that runs at load runs once per unit that reads it,
    record-reached units included.** `probes/k-ctor`: `st.h` holds
    `__attribute__((constructor)) static void st_init(void)` printing
    `st_init ran` and a record `Box`; `wr` names it, `rd` and `main` only
    spell `wr.Box`. Build exit 0; the binary prints `st_init ran` **three
    times**, then `7`. This falsifies the FFI's *the reached shape is
    harmless* (FFI:165-173) for code, and neither refusal (both are about
    objects) sees it. A real door that calls a library's global
    initialisation, or registers a handler or an `atexit` function, from a
    constructor runs it once per reading unit. *Synthesis*: the sentence
    says what reaches a unit; the class is filed or the state rule names
    load-time code too.

12. **`--emit-c`: "by construction" is not the only branch that passes the
    wrong program.** CE's condition 3 (CE:450-452) asks `cli/one_file.hero`
    to stop saying *by construction*. But q2b's units read different header
    lists (`rd` names `rd.h`, `wr` names `st.h`), so by `one_file.refused`
    (`cli/one_file.hero:58-71`, the `differing` loop) it is the **asked**
    branch, and that branch compares each bound name's canonical type and
    definition text (`:105-130`, `two_ways_ask`, `header_meaning`), never the
    object a body reaches; q2b's one file prints `42 42 7` and its build
    `42 0 7`. That the asked branch ran for q2b is read from the code, not
    observed (both verbs leave `agreed-*` folders in q2b's `build/` and none
    in q2a's, so the folders do not tell the branches apart). *Synthesis*:
    condition 3 is necessary, not sufficient; the refusal of finding 5 is
    what closes `--emit-c` too (`--emit-c` runs the build's rounds, CE:237-239).

13. **Smaller shapes, run once each, for the record.** A door bound by a
    second module and never called there (`k-uncalled`) and two same-named
    statics (`k-samename`) are in finding 5's table. A plain build that dies
    of a write into read-only memory (`k-constcast`) prints **nothing** at
    exit 138, where the runtime names a null read and a SIGTRAP; `gh issue
    list --search "SIGBUS in:title,body"` finds no defect of that silence
    (it names 2558, 2915 and others about handlers). Outside this sitting;
    the synthesis files it by class beside the FFI's stack-protector silence
    (FFI:483-484).

## G. Claims without their command, numbers that do not reproduce

14. **FFI:174-185**, the census's `out2.txt`: its script is not on disk
    (finding 4).
15. **FFI:210, "about 330 packages"**: `pkg-config --list-all | wc -l`
    prints **507** here. Does not reproduce. FFI:219-221 (`nm -gU` of
    `libsnappy.dylib`: 6 `_snappy_`, 72 `__ZN6snappy`; `otool -L` names
    libc++): reproduce.
16. **CE:408-414, route (b)'s counts.** "27 files" naming `layer`: the grep
    as described (`grep -rlE 'fd\.layer|\.value\.layer|layer: '` plus `grep
    -rl '"layer"'`, sorted unique) prints **28**, and the CE's own list names
    20 of them. "39 files", the `.link`/`.pkgconfig` readers: no command is
    given; `grep -rlE '\.link\b|\.pkgconfig\b' compiler | wc -l` prints 36.
    Inferences either way (the CE says so); *synthesis*: write them as
    "about 30 and about 40" or with the command.
17. **CE:164-166 "ld64 would merge it", FFI:192 "false of ld64 and ELF for a
    weak one, which coalesce"**: unrun in both. Run here (`probes/k-weak`, two
    objects each `__attribute__((weak)) int64_t bumps = 0;`, linked by this
    Mac's clang): link exit 0, prints `3`, `nm -m` *weak external* in both.
    So `ffi_defined_twice`'s words *the link would find more* are false of a
    weak definition on this Mac, as the FFI says. **Unrun on Linux and on
    Windows.**
18. **Reproduce, checked here**: CE:199-200 (72 `unsupported` and 1 `fetch`
    `.case` folders holding a header: 72 of 83 and 1 of 119); CE:201-204
    (no static object in the compiler's own header list: clang's `-ast-dump`
    of a unit reading `heroes_unit.h`, `hero_os.h`, `hero_compiler.h`,
    `<stdio.h>`, `<stdlib.h>` and `<errno.h>`, the compiler's real groups by
    `grep -rhn '^extern "' compiler`, holds no non-`const` internal
    `VarDecl`); CE:234 (`dump_tops.hero` 307 lines); CE:103
    (`cli/needs_told.hero`); CE:390-396 (the warning census, **re-tallied from
    the seat's `wall_census.tsv` and `lib_census.tsv`, not re-run**: 1,027
    compile, 103 rows with a warning, none of the four; 150 and 0); CE:370-373
    (four of the doors re-run: `assign_cond`, `misleading`, `self_assign`,
    `unused_cmp`, each build exit 0 with no warning); FFI:93-95 (the typed
    callbacks: `cb point: 7 cb five: 15 cb union: 4.5`, exit 0) and :99 (the
    `_Generic` macro, `ffi_macro_name`, its note drafting `hero_describe`);
    FFI:118-122 (the `hero_` drafts: also `compiler/emit/ffi_call.hero:213`
    and `emit/shadowed.hero:146`); FFI:249-259 (`extern "shim.c"`: one module
    build 0, `shim.c, one module: 2`, `#include <shim.c>` in its unit, `nm -m`
    *external* `_shim_bump`, `_shim_count`, `_shim_bumps`; two modules exit 1,
    three `ffi_defined_twice`); CE:31-33 (`13-lease.hero` names one group and
    `use`s nothing).
19. **Still unrun, in both reports, and they say so**: `q2a` on Linux and on
    Windows (CE:493-495); a `va_list` door (FFI:394, :408, :475-479); the
    static-object hole in **a package's** two modules (CE:327-332 asserts it
    *the same there*, and builds only the record reach of `2357`).

## H. Each seat's draft sentence, against what was run

20. **CE:86-99.**
    - *compiled into every unit whose C reads it: the unit of each module
      whose `extern` group names it, or names a header that includes it, and
      each unit whose C names one of its group's records, including a module
      that only passes such a record along*: **true** of what the CE ran
      (q2b: three of four units include `st.h`, `main` among them).
    - *under its own words (a fetched package's unit under the package's)*:
      **half true**. `of_package` (`cli/compiling.hero:151-161`) keeps the
      program's level, sanitizers, pkg-config words and runtime and takes
      only an empty `search_include` and the package's root, as the CE's own
      CE:72-74 says; "under the package's" reads as the package's flags.
    - *A door holds no state of its own: a `static` object, at file scope or
      inside a function, is one object in each unit that uses it*: true at
      `-O0`, and it holds for `_Thread_local` (q2tls) only if "static" is read
      as "static or thread storage"; it says nothing of a `const` object's
      identity (`k-ident`) or of load-time code (`k-ctor`, finding 11).
    - *or in one object the header declares `extern` and a second header
      defines, which one module's group alone names*: **not enough**
      (finding 7: "read by one unit alone"), and the shared object's name is
      unguarded (finding 9).
    - *No `.c` file*: a convention the compiler does not hold (finding 18,
      `extern "shim.c"` builds); the FFI's wording (FFI:416, *Nothing is
      compiled apart from a unit, whatever the file's suffix*) is what the
      compiler does.
21. **FFI:405-420.**
    - *for what no group can bind: an argument past a `...`, a function-like
      or `_Generic` macro, a `va_list`*: the first two run (`direct.hero`,
      `generic.hero`); **`a va_list` is unrun**, and design.md:4693-4695 says
      raylib's `SetTraceLogCallback` *stays unbindable whatever this row grows
      into* (said of a pointer vocabulary, not of a door; a door for it would
      need a static object holding the Heroes callback, Q2's shape, as the
      FFI says at FFI:475-479). *Synthesis*: drop it or run it.
    - *compiled into every unit that reads it (the unit of each module whose
      groups name it, and each unit that spells one of their records, `sed -n
      2833,2836p docs/design.md`)*: **incomplete**: no include reach (CE q2b,
      `rd.h` including `st.h`), and "spells" must mean the unit's C (CE: `main`
      only passes `Box` along). It copies design.md:2834-2836, which says the
      same and is incomplete the same way.
    - *under that unit's flags and checks, so `--sanitize` and `leaks` judge
      it as the program's own C, at `-O0`*: **true** of FFI:270-279 (not
      re-run here).
    - *every object of static storage it defines, at file scope or inside a
      function, is one per unit*: true, "per unit that uses it" by the FFI's
      own `nm` of `q2c`'s reader; thread storage left out.
    - *a door that keeps state between calls is named by one module's groups
      and called by the others through that module's functions*: **true as a
      route** (`q2c`, `3 3`), and silent on load-time code (`k-ctor`: named
      by one module, run in three units).
    - *Nothing is compiled apart from a unit, whatever the file's suffix*:
      **true** (finding 18).
    - *A C++ library is reachable through a C API it ships, bound like any C
      library*: true of snappy (FFI:226-235), built with `--include
      /opt/homebrew/include --library /opt/homebrew/lib` (FFI:223-224) since
      snappy ships no `.pc`; not re-run here.
22. **Neither sentence states the capture** (findings 3 and 10), the one
    shape where a door's *name* rather than its state gives a wrong value at
    exit 0. If the synthesis writes a rule a door's names follow, it is
    "a door names nothing the unit declares after it: no other module's
    function, no function a later group binds"; better, the refusal of
    finding 10 executes it.

## What the synthesis should carry

- The census of finding 4 (0 programs with two live copies; 2 programs read
  a static-holding header from two units, each with one live copy; 108 root
  builds over the union of the two root lists), and the FFI's 6 corrected.
- One refusal for the per-unit class, keyed by **declaration**, over
  **static and thread** storage, asking **liveness at `-O0`** (the CE's
  instrument), not reach by bound bodies (which refuses `releaser108`).
- The state rule's route (i) worded "read by one unit alone", with the
  object's name the program's own (findings 7, 9).
- Three filings beside it: C2's note (finding 8, three cases); the capture
  (finding 10, `q3c` and `k-sqrt`); load-time code per reading unit
  (finding 11). And the two runtime silences by class (finding 13).
- The draft sentence assembled from the CE's reach clause and the FFI's
  suffix clause, with the corrections of findings 20-22.

## Settled (checked here, with the answer)

- Two copies, silent, under `build`, `run`, `-O2`, `--sanitize`; `test` fails
  its assert; `--emit-c`'s one file holds one copy: **reproduces** (both
  seats' probes).
- The census: **0 tracked programs with two live copies** over 108 root
  builds (my 76 roots, 60 golden and 16 `docs/panel`, 0 `examples/`, plus the
  CE's 32 package roots); **2 programs**, `releaser108` and `structtag`, read
  a static-holding header from two units, each with one live copy. The FFI's
  6 are pairs in source, 5 of them programs refused today for causes of their
  own; its script is not on disk.
- The FFI's reach rule **refuses `releaser108`** (builds today) and
  `k-uncalled`; the CE's `-O0` rule passes both. Both rules, if keyed by
  name, refuse the correct `k-samename`; the FFI's misses `_Thread_local` as
  worded; both pass `const` identity (`k-ident`: two objects).
- Route (i), q2e: **reproduces** under `build`, `--emit-c`, `run`, `test`.
  The FFI reached the same answer (`q2r/split`) plus a second route; it
  differs only in having built the third module that breaks the CE's wording
  (`split/main3`, `ffi_defined_twice` with a note that leads nowhere).
- The capture q3c: **reproduces** (666 at `-O0` and `-O2`; the one file
  refused by clang at exit 0). **A new class**, not panel 202's (C1 is across
  units and skips `static`), the linkage twin of defect 2056; a second victim
  built (`k-sqrt`, 666.0), its C reduction silent on all three targets; the
  reversed order is refused with a note telling the programmer to write the
  silent order (`k-sqrt2`).
- `extern "shim.c"` builds (one module, `#include <shim.c>`, external
  definitions); two modules are refused.
- ld64 merges two weak definitions (prints 3).
- Shapes no seat attacked, each built: a header's constructor runs once per
  reading unit (3 times, record-reached units included); an external
  `putchar` in a door header silently replaces the C library's (`12`, no
  newline); a static reached only through `const` function-pointer tables
  (two copies); a `const` written through a cast (exit 138, nothing printed).
- Numbers: FFI's "about 330 packages" is 507; CE's "27 files" is 28 by its
  described grep and "39" carries no command (36 by mine); every other number
  checked reproduces (finding 18).

## Open (still a question)

- Every Linux and Windows run of `q2a`, `q3c`, `k-sqrt`, `k-putchar` and
  `k-ctor`; the weak merge on ELF and lld-link. C reductions only, for
  `k-sqrt`.
- Whether the asked branch of `one_file.refused` ran for q2b (read from the
  code; both verbs leave the same folders).
- A `va_list` door, and whether it can hold its Heroes callback without the
  per-unit class.
- The per-unit class in a package's two modules (asserted, unbuilt).
- The CE's refusal and the capture probe: their cost (250 and 60-100 lines)
  is an estimate; neither is built.
- Whether `static char *const` and `__attribute__((used))` objects belong in
  or out of the refusal (unbuilt here).
- Whether the runtime should name a SIGBUS from a door's write into read-only
  memory, and C's stack protector (FFI's question).
