# Panel 273, compiler-engineer's report (SOUNDNESS lane), defect 3324

Written as I go, from 16:31 CET (`date`, 2026-12-19). Every number carries the command that produced it, run in this
session in my copy unless it says otherwise. A sentence not run says so.

## 0. My copy and my compilers

- Copy: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/273-compiler-engineer/`, made 16:31:40 by
  `git worktree add --detach .claude/worktrees/273-compiler-engineer 4ff91abde`; `git log -1 --format=%h` read
  `4ff91abde`, `git status --short` printed nothing.
- Scratch: `<copy>/build/p273-ce/`, `TMPDIR` there on this Mac. The review's shapes and its `build.sh`, `runn.sh` and
  `shapes-run.sh` were copied from `panel-273/build/p273-prep/review-r3321/` into `<copy>/build/p273-ce/rv/` at 16:33
  (`cp -R`, the shapes `a-a64-lr a-a64-pac a-x86-leaf b-deep b-deep12 c-nocfi d-fnmatch e-null`); the two scripts
  that write under `/tmp` run only inside my containers.
- Containers: `273-compiler-engineer-arm64` (`heroes-linux-arm64:latest`, started 16:33:21) and
  `273-compiler-engineer-amd64` (below), my copy mounted at `/w`.

(the compilers' keys are filled in below as they are read)

### 0.1 The interruption, and what survived it (read 2026-12-20 20:42, `date`)

The session stopped with the coordinator's on 2026-12-19 at about 16:43; resumed 2026-12-20 20:41 on the
coordinator's message. Read at 20:42: my copy at `4ff91abde`, `git status --short` listing only the untracked
binaries; `heroes-from-seed` (Mac, `sources 6a6f271f7d98b0d9`) and `heroes-s2` (Mac, `sources 66d3f5af643abfd2`)
survived; the Mac's stage 3 had not been written. In the arm64 container the three stages had finished on 12-19
(`build/p273-ce/arm64/build.log`): `heroes-from-seed-linux-arm64` `6a6f271f7d98b0d9`, `heroes-s2-linux-arm64`
`66d3f5af643abfd2`, **`heroes-s3-linux-arm64` `sources 7054be7c6f54261f`, the tree's key**, exit 0, 15:43:35 UTC.
Docker's daemon had been down; `273-compiler-engineer-arm64` stood `Exited (137)` and was `docker start`ed at 20:42.
`273-compiler-engineer-amd64` was created at 20:43:06: **`docker run --platform linux/amd64 heroes-linux:latest`
is refused today**, *"image with reference heroes-linux:latest was found but does not provide the specified
platform (linux/amd64)"*, although `docker image inspect heroes-linux --format '{{.Architecture}}'` reads `amd64`; run
by its id instead, `sha256:886cb8ba81dd...`, as the ffi seat's container is (`docker inspect`), `uname -m` reads
`x86_64`, clang 22.1.8, `ulimit -s` 8192.

**A slip of mine, corrected, and why it did not reach a judging compiler.** On 12-19 at about 16:38 I wrote route
(c) into my copy's `runtime/` while the Mac's stage 3 and the arm64 container's stage 2 were building from the same
copy, then saved the change as `build/p273-ce/route-c-wip.patch` and restored the four files with `git checkout` at
16:38:41. The compiler's key covers the runtime it links (`.claude/rules/verification.md` § The compiler that
judges), so a stage that read the edited runtime would carry another key: the arm64 stage 2 reads
`66d3f5af643abfd2`, the Mac's stage 2's, built before the edit, and the arm64 stage 3 reads the tree's key. Since
then every control run uses a runtime extracted from the commit itself (`git archive 4ff91abde runtime` into
`build/p273-ce/rt-tree/`, `diff -rq` against the copy's printed nothing at 20:43:37), every route run a patched copy
of it (`build/p273-ce/rt-c/`), each passed to the review's `build.sh` as its runtime directory, and the copy's own
`runtime/` takes the route only after every control compiler is built.

## 1. Question 1, today, and route (c), on Linux arm64 (`build/p273-ce/arm64/shapes-control-and-c.txt`)

Compiler `heroes-s3-linux-arm64`, `sources 7054be7c6f54261f`. The review's `build.sh` (the compiler's level words,
the case's `--emit-c`, the chosen runtime compiled with the same words), plain build, `runn.sh` 5 runs each
(`timeout 30`, stderr cut at 4,000 bytes). `tree` is `4ff91abde`'s runtime, `c` is route (c)'s.

| shape | runtime | -O0 (5 runs) | -O2 (5 runs) |
|---|---|---|---|
| `c-nocfi` | tree | exit 134 `panic: stack exhausted in heroes_c` 5/5 | the same 5/5 |
| `c-nocfi` | c | exit 134 `panic: stack exhausted` 5/5 | the same 5/5 |
| `a-a64-lr` | tree, c | `... in main.leaf, inside the recursion of main.down` 5/5 each | `... in main.down` 5/5 each |
| `a-a64-pac` | tree, c | `... in main.leaf, inside the recursion of main.down` 5/5 each | `... in main.down` 5/5 each |
| `b-deep` | tree | `... in main.leaf, inside the recursion of main.down` 5/5 | `... in main.down` 5/5 |

So the defect's reading holds at `4ff91abde` on Linux arm64 (the brief's *"not read at this tree"* is now read), and
`b-deep`, which the review read as `heroes_c` under the climb's old 16-frame limit, names `main.leaf` at this tree.
(The table is completed below as the runs end.)
| `b-deep` | c | the same 5/5 | the same 5/5 |
| `d-fnmatch` | tree, c | `... in main.leaf, inside the recursion of main.down` 5/5 each | `... in main.down` 5/5 each |
| `e-null` (a table) | tree, c | `... at offset 0x10, called from main.leaf` 5/5 each | `... called from main.main` 5/5 each |
| `e-null-nocfi` (mine: `e-null` over `c-nocfi`'s function) | tree | `... at offset 0x10, called from heroes_c` 5/5 | the same 5/5 |
| `e-null-nocfi` | c | `panic: a null pointer was read through, at offset 0x10` 5/5 | the same 5/5 |

`a-x86-leaf` is x86-64's and runs in the amd64 container (§ 1.2). **Not moved, by any neighbour with a table**: route
(c) changes only the line where today's walk ends at `return first;`. `e-null-nocfi` is question 13's null arm over the
defect's function: today it says `called from heroes_c`, the function the fault stopped in presented as its caller,
the false sentence panel 156's spec-warden found in the comment at `stack.c:2031-2035`.

### 1.1 This Mac, Darwin arm64 (`build/p273-ce/mac-shapes-tree.txt`; compiler `<copy>/heroes`, `sources 7054be7c6f54261f`)

`shape.h`'s `.type`, `.size` and `.hidden` are ELF's, so I wrote three Mach-O forms of the same function
(`build/p273-ce/rv/shapes/m-nocfi-{exported,private,local}/shape.h`): a top-level `__asm__` block with no `.cfi_*`
directive (so the assembler writes no compact unwind entry for it), a 3,072-byte frame, `x29` and `x30` zeroed after
`stp`, the symbol `.globl` (exported), `.globl` plus `.private_extern`, or local (no `.globl`). Built by `heroes
build main.hero -O0|-O2` (the copy's runtime, the tree's), run 5 times each under `timeout 30`.

| form | -O0 | -O2 | after `strip -x` (local symbols gone), -O0 and -O2, 1 run each | after `strip` |
|---|---|---|---|---|
| exported | `stack exhausted in heroes_c` 5/5, exit 134 | the same 5/5 | `in heroes_c` | `panic: stack exhausted` |
| private | the same 5/5 | the same 5/5 | **`in hero_lock_drop`** | `panic: stack exhausted` |
| local | the same 5/5 | the same 5/5 | **`in hero_lock_drop`** | `panic: stack exhausted` |

And a two-module form (`m-strip-two`: the extern in a second module, `nm -n` placing `_heroes_c` right after C's
`_main` in both levels), `strip -x`: **`panic: stack exhausted in main`**, 5/5 at each level, exit 134. So on Darwin
the fault's own symbol, `dladdr`'s answer for a pc in a function whose symbol it cannot read, is **the nearest
exported symbol before it**: a runtime function (`hero_lock_drop`) or C's own `main`, which a reader takes for the
program's `main.main`. Question 15's *"whether it answers a nearer preceding symbol"* is answered yes, on this Mac,
today. Route (c) refuses both (neither is led by `h_`); **a preceding `h_` function** would be returned by
`hero_stack_blame_in`'s first line as the fault's own, which no route of the three repairs: I did not manage to place
one before the C function in two tries (both units put C's `main` before it), so that shape stays a question, unrun.
Route (c) on this Mac is read in § 5.1.

### 1.2 Linux x86-64, emulated (`build/p273-ce/amd64/shapes-control-and-c.txt`, 20:27:36 to 21:29:33 UTC)

Compiler `heroes-s3-linux-amd64`, **`sources 7054be7c6f54261f`**, the tree's key, built in `273-compiler-engineer-amd64`
(`uname -m` `x86_64`, clang 22.1.8) from its seed in two stages. The same scripts, 5 runs each, exit 134 every run:

| shape | tree -O0 / -O2 | route (c) -O0 / -O2 |
|---|---|---|
| `c-nocfi` | `stack exhausted in heroes_c` / same | **`panic: stack exhausted`** / same |
| `a-x86-leaf`, `b-deep`, `d-fnmatch` | `in main.leaf, inside the recursion of main.down` / `in main.down` | the same, each |
| `e-null` (a table) | `called from main.leaf` / `called from main.main` | the same |
| `e-null-nocfi` | `... at offset 0x10, called from heroes_c` / same | `... at offset 0x10` / same |
| `t-spawn` | `in heroes_c` / same | `panic: stack exhausted` / same |
| `co-two` | `in heroes_rec` / same | `panic: stack exhausted` / same |
| `j-jump` | `in heroes_rec` / same | `panic: stack exhausted` / same |
| `s-stale` | `in heroes_dig` / same | `panic: stack exhausted` / same |
| `s-stale`, route (b) `b1` and `b2` | **`in main.ghost` 5/5 at `-O0` and at `-O2`, both** (dead) | |

So x86-64 reads as arm64 for every shape with a table and for route (c), and **route (b) names the dead `ghost` at
both levels here**, its two proofs refusing nothing (arm64 named it at `-O2` alone, § 2).

## 2. Route (b), the scan: built as a prototype, and it names a dead frame (question 3)

**The prototype** (never for landing; `build/p273-ce/rt-b1/` and `rt-b2/`, route (c)'s runtime plus
`hero_stack_scan` in `stack.c`, 52 lines, called by `hero_stack_tell_exhausted` only where the walk answered NULL):
from the fault's `sp` (raised to `lo`, so the guard is never read) up to `hi`, word by word, the first word that is a
return address into a Heroes function (`hero_stack_symbol_asked(w - 1)` led by `h_`, AArch64's signature taken off).
`b1` takes the first such word. **`b2` asks both proofs the brief names** before it takes one: the instruction before
the word is a call (x86-64: `e8` at `w - 5` or an `ff /2` ending at `w`; AArch64: `bl`, `blr`, `blraa`-family at `w
- 4`), and a frame record chains from the word's slot (`at - 8`) strictly up, word-aligned, inside `[lo, hi)`, to
the root's zero.

**The shape the defect's own cannot give** (the critic's repair 16): `build/p273-ce/rv/shapes/s-stale/`. `main`
calls `ghost(20000)`, a recursion whose every level calls a C leaf after its self-call (so no `-O2` loop), which
returns; then `leaf` calls `heroes_dig`, assembly with no `.cfi_*` directive that zeroes the frame register, takes
3,072 bytes it never writes and recurses, so 16 bytes of every 3,088 are written and the words `ghost` left survive
between the frames. The live caller is `main.leaf`; `main.ghost`'s frames are all gone.

Linux arm64, `heroes-s3-linux-arm64` (`7054be7c6f54261f`), 5 runs each (`build/p273-ce/arm64/shapes-robust-1.txt`):

| runtime | -O0 | -O2 |
|---|---|---|
| tree | `stack exhausted in heroes_dig` 5/5 | the same 5/5 |
| c | `panic: stack exhausted` 5/5 | the same 5/5 |
| b1, first word | `in main.leaf` 5/5 (live) | **`in main.ghost` 5/5 (dead)** |
| b2, with both proofs | `in main.leaf` 5/5 (live) | **`in main.ghost` 5/5 (dead)** |

**The two proofs refuse nothing here**, and by construction they cannot: the stale word IS a return address that
follows a call, and the stale frame records chain upward through the other stale records into `main`'s live one and
on to the root. A word below the fault's live frames proves nothing about liveness that the frame above it does not
already prove, and that frame (the routine with no table and no record) is exactly what is missing. At `-O0` the scan
happened to meet `leaf`'s live word first; I did not take the time to read why (`ghost`'s `-O0` frames are larger and
its words may lie where `heroes_dig`'s writes fall), so that half is a reading, not an explanation.

Beside it, `j-jump` (§ 4) under b1 and b2 named `main.main` 5/5 at both levels, the live frame: the scan is right
where no stale word lies between the fault and the live caller, and wrong where one does, which a program does not
choose. **Route (b) names a dead frame in a shape where today's walk names none** (today: `heroes_dig`, C's own symbol,
live), so it fails the weaker bar as well as the stronger one.

## 3. Questions 7 and 8 under today's runtime and route (c), Linux arm64 (`build/p273-ce/arm64/shapes-robust-3.txt`)

Shapes in `build/p273-ce/rv/shapes/`, each over `common/nocfi.h` (`heroes_c`, one 3,072-byte frame, and
`heroes_rec`, the same calling itself, both with no `.cfi_*` directive, frame register zeroed). 5 runs each, exit 134
every run.

| shape | tree -O0 / -O2 | route (c) -O0 / -O2 | live Heroes frames on the stack that ran out |
|---|---|---|---|
| `t-spawn`: a thread `spawn` starts runs `down`, `leaf` calls `heroes_c` | `in heroes_c` / `in heroes_c` | `panic: stack exhausted` / same | `leaf`, `down`, `worker` |
| `cb-nest`: `main` calls C, which calls `inner` back; `inner`'s recursion calls `heroes_c` | `in main.leaf, inside the recursion of main.down` both levels | the same | (the fault is in Heroes frames, below) |
| `co-one`: a C coroutine runs `inner`, recursion calling `heroes_c` | as `cb-nest` | the same | (the same) |
| `co-two`: a coroutine's `inner` calls C that switches to a second coroutine, whose `heroes_rec` runs out | `in heroes_rec` / same | `panic: stack exhausted` / same | **none**: `inner` is live on the first coroutine's stack |

**`cb-nest` and `co-one` never fault inside the function with no table**, and the reason is panel 263's route (b''),
already in the tree: in a program that hands C a function every extern call goes through a door
(`compiler/emit/callback_door.hero`'s head: *"a callback's Heroes frames run on a stack the runtime owns, and every
call they make into a bound C function runs on the stack C entered the callback on"*; the emitted
`hero_cb_door_open` / `hero_cb_door_switch` / `hero_cb_door_close` read with `grep -n door` in
`build/p273-ce/arm64/shapes/cb-nest/bin-tree-O0.c`, lines 272-274 and 288-290). So `down`'s recursion runs out on the
runtime's stack, in a Heroes frame the walk names, and `heroes_c`'s frame comes and goes on C's. The defect's shape
exists, in such a program, only where C itself recurses on its own stack (`co-two`, and `j-jump` in § 4).

**`co-two` is the critic's repair 7 made a run**: a record kept per thread would name `main.inner`, a function whose
frame is live but not on the stack that ran out. Today's runtime names C's symbol there; route (c) names nothing.

## 4. Route (a), the bracket: built as a prototype (questions 2, 6, 7, 12)

**The prototype** (never for landing; `build/p273-ce/route-a/apply.py`, applied over route (c) in a scratch tree
`build/p273-ce/tree-a/`, a `git archive 4ff91abde` extraction): `compiler/emit/extern_call.hero` writes, around every
extern call of a function that is not the library's (`stop_place.in_library`, whose `hero_here` is a stack copy),
`const HeroPlace *hero_c_was = hero_c_place; uintptr_t hero_c_was_sp = hero_c_sp; hero_c_place = &hero_here; hero_c_sp
= (uintptr_t)__builtin_frame_address(0);` before the call and `hero_c_place = hero_c_was; hero_c_sp =
hero_c_was_sp;` after it (+11 lines of Heroes; every count here is `git apply --stat` of
`compiler-engineer-route-a.patch`); two `_Thread_local`s of its own beside `hero_entered` in
`parts/alloc.c` and `heroes_runtime.h` (+7 lines), so panel 271's `hero_entered` and its leak reports are untouched
(question 2's *byte for byte* clause holds by not widening it); and `hero_stack_tell_exhausted` names
`hero_c_place->name` where the walk answered NULL **and the record's frame lies on the stack that ran out above the
fault**, `hero_c_sp` in `[sp, hi)` (+3 lines): the strongest freshness proof the brief names that a handler can ask.
Compiler `heroes-a-linux-arm64`, built in a container-local copy `/w2a` by `heroes-s3-linux-arm64`: **`sources
272d102444d7c4ba`** (the Mac's, built the same way at 21:00:36, reads the same key). Its runs name
`HEROES_RUNTIME=/w2a/runtime`: without it the `--emit-c` pass compiled the unit against `./runtime`, the copy's, and
clang refused `hero_c_place` (the first attempt, `build/p273-ce/arm64/shapes/c-nocfi/bin-a-O0.log` of 20:00 UTC).

Linux arm64, 5 runs each, exit 134 every run (`build/p273-ce/arm64/shapes-route-a.txt`):

| shape | route (a) -O0 | route (a) -O2 | live? |
|---|---|---|---|
| `c-nocfi` | `in main.leaf` | **`in main.leaf`** | live; at `-O2` `leaf` is inlined into `down`, whose frame the walk names in every shape it climbs |
| `t-spawn` | `in main.leaf` | `in main.leaf` | live |
| `s-stale` | `in main.leaf` | `in main.leaf` | live (the bracket is not fooled by the stale words, as the scan is) |
| `j-jump` | `panic: stack exhausted` | the same | no name: `ghost`'s record lies on the runtime's callback stack, outside the range |
| **`co-two`** | **`in main.inner`** | **`in main.inner`** | **live, but not on the stack that ran out** |
| `a-a64-lr` (a table) | `in main.leaf, inside the recursion of main.down` | `in main.down` | unchanged |
| `e-null-nocfi` | `... at offset 0x10` | the same | (the prototype brackets the stack's report alone) |

**`co-two` is the run my veto rests on.** A debug copy of the prototype's runtime (`build/p273-ce/rt-ad/`, the
numbers written before the name) read, 3 runs: `sp=0xffff926acea0 lo=0xffff926fd000 hi=0xffff9273d000
rec=0xffff9273cf00` and the same pattern twice more: the record is `inner`'s frame 256 bytes under `hi`, the range is
the 256 KiB stack `inner` runs on, and the fault's `sp` is 0x50160 bytes **below** that range. The runtime attributes
the fault to the range *"whose lowest address lies nearest above it"* within `HERO_STACK_WINDOW`, 1 MiB
(`stack.c:681`, `hero_stack_coroutine_ran_out` :1874), and the second coroutine's stack is not that range; so a
freshness proof by *"a stack pointer recorded at the call and found inside that stack's `[lo, hi)`"* (question 7's own
example) is exactly as good as the handler's idea of which stack ran out, and here that idea is the first coroutine's.
Today's runtime hides the misattribution (it names `heroes_rec`, C's own symbol; route (c) names nothing); route (a)
turns it into a Heroes name. That misattribution is a finding of its own, beside this defect, unfiled (the
coordinator's): a C coroutine whose stack `makecontext` was handed from C running on another coroutine is read as the
first coroutine's within a mebibyte.

**`j-jump` did not show the stale record I built it for**, and why is worth the synthesis's line: in a program that
hands C a function, `ghost` runs on the runtime's callback stack (route (b'')), so the record the jump abandons lies
off the C stack that later ran out, and the range check refuses it. Under (b'') the abandoned record and the C that
runs out are on two stacks by construction; the residue is a record the handler cannot place, `co-two`'s. A jump
over a Heroes frame **on the same stack** as the C that then runs out needs a Heroes frame C can jump over that runs
on C's stack: a callback run in place (*"a spawned thread's body, or one entered where no switch is written, x86-64
and Windows"*, `stack.c:1807-1808`); not built here, a question. (Corrected at 22:34: that comment is stale.
`thread.c:163-168` says both x86-64 and Windows switch since step 221p, corrected 2026-11-29 by panel 263's R23 item
11, so on the three platforms a callback runs on the runtime's stack and what runs in place is a spawned thread's
body, an entry made while Heroes code already runs on a runtime stack, and any target outside AArch64, x86-64 and
Windows. A same-stack jump over a bracketed Heroes frame is then hard to build at all on these platforms, which is
the residue's size, not a proof.)

**The `-O2` name (question 2, brief item 4)**: the bracket names the source function of the call, `main.leaf`, at
both levels, where every shape the walk climbs names the machine frame at `-O2`, `main.down` (`a-a64-lr`, `b-deep`,
`d-fnmatch` above; defect 3323's case pins `.leaf` and, `!panic at -O2:`, `.down`). No case pins `c-nocfi`, so
nothing goes red; but one program then says `leaf` or `down` at `-O2` depending on whether the C it called kept a
table, and the recursion clause (question 12) is never said under the bracket: `hero_stack_names` climbs nothing from
a frame no table describes, so `inside the recursion of main.down` is lost in every route but one that walks.

**Spelling (question 2, repair 10), read in the code, unrun**: the bracket writes `HeroPlace.name`,
`stop_place.function_of` (`compiler/emit/stop_place.hero:129-138`), `module_names.binding_of(module) + "." + f.name`,
the name an abort's `at ...` line uses (panel 230's R1), while the walk spells the C symbol through
`hero_stack_say_heroes_name` (the program's spellings table, a thunk's marker dropped, a package's component kept).
Whether a generic instance's `f.name` carries its instance's suffix as the walk's symbol does is a question I did not
run.

(Measured at 21:05 with the debug runtime on `j-jump`, 2 runs: `sp=0xffffdeea1780 lo=0xffffdeea2000 hi=0xffffdf6a2000
rec=0xffffb17fd050`, the range the thread's own stack, the record far outside it; so *"ghost's record lies on the
runtime's callback stack, outside the range"* above is read, not inferred.)

## 5. Route (c), the route I build and adopt: one rule, written once

**What it changes** (the runtime alone; `build/p273-ce/route-c-wip.patch` until it is applied to the copy):

- `runtime/parts/stack.c`, `hero_stack_blame_in`: `return first;` becomes `return NULL;`, and its doc says the rule:
  **the walk answers a Heroes function or NULL, never another name**. Its six callers already handle NULL (each
  prints its name only under `who != NULL`), so the seven reports that name a function now answer one rule: the three
  that printed C's symbol (`stack exhausted in`, the dead handle's and the null pointer's `called from`) name nothing
  where no walk reaches a Heroes frame, and the four that dropped it by checks of their own lose the checks, which say
  nothing the walk does not (`stack.c`'s pass-on arm, `os.c`'s crash handler, whose comment is rewritten to say why it
  once needed one, and `stack_check.c`'s protector). `frame.c`'s room bound names by `hero_stack_symbol` with no walk
  and already asks `hero_stack_is_heroes`; it stands.
- `stack.c:2031-2035`'s comment, *"Nothing is printed when the walk finds no Heroes name"*, becomes true, with a
  dated sentence saying it was false from panel 156 to this defect. **Panel 156's R2 ordered the comment corrected to
  the code; this route corrects the code to the comment.** The record should say so in those words (question 4).
- `cfi.c`'s WHERE IT DOES NOT ANSWER, *"whose report still names the function of C (defect 3324)"*, says the report
  names no function.

**What it does not change**: the compiler (not one byte of any program's emitted C: § 6), the spec, any
diagnostic, Windows (whose guard and filters name no function already, `stack.c:2215-2219`), and every shape where a
walk reaches a Heroes frame (§ 1's neighbours, § 3's `cb-nest` and `co-one`).

### 5.1 Route (c) on this Mac (`build/p273-ce/mac-shapes-c.txt`)

The review's `build.sh` copied as `rv/mac-build.sh` with its scratch under the copy (`mktemp -d "$TMPDIR/..."`) and
bash 3.2's empty arrays guarded; compiler `<copy>/heroes` (`7054be7c6f54261f`); 5 runs each, exit 134 every run:
`m-nocfi-exported` and `m-nocfi-local`, tree `panic: stack exhausted in heroes_c` 5/5 at `-O0` and at `-O2`, route
(c) **`panic: stack exhausted`** 5/5 at each level. The stripped forms of § 1.1 (`in hero_lock_drop`, `in main`)
are names the walk hands back as `first`, and route (c) refuses them by the same line: `m-nocfi-local` under route (c),
`strip -x`, read `panic: stack exhausted` 5/5 at `-O0` and at `-O2` (21:18), where the tree's said `in hero_lock_drop`.

### 5.2 Route (c)'s compiler, its case, and the gates on this Mac (read 22:16, `date`)

The route applied to the copy (§ 5's four runtime files), the copy's `./heroes` built it: `heroes-c`, **`sources
0c1bdcc21d6dbf14`** (`build/p273-ce/mac-build-c.log`, 21:27:21 to 21:34:36, `real 434.33 user 247.01 sys 49.43`, load
91 to 127 from other sessions' builds, so no duration of mine is read from it). The arm64 container built the same
tree into `heroes-c-linux-arm64`, the same key `0c1bdcc21d6dbf14` (`build/p273-ce/arm64/build-c.log`, exit 0).

**The case** (`tests/golden/run/fixedbugs-3324-...-names-no-function.hero`, its `.expected` and the header
`fixedbugs-3324-no-table.h`, all three in the patch): the review's `c-nocfi` program, annotated, its header written
per platform (Linux x86-64 and AArch64 the review's ELF assembly; **Darwin arm64 a form of its own**, top-level
assembly with no `.type`, `.size` or `.hidden`, Mach-O's `_heroes_c`, no `.cfi_*`, `x29` and `x30` zeroed, a 3,072-byte
frame; Windows plain C, `volatile int64_t room[384]`, since that guard names no function either way; any other target
an `#error`). Its expectation is `before`, `!sanitizer: stack-overflow`, and **`!panic line: stack exhausted`**.

**Why a new ending, `!panic line:`** (`tests/harness/expectation.hero`, +36): `!panic: <text>` is a containment
check (`strings.contains`), so `!panic: stack exhausted` is met by today's `panic: stack exhausted in heroes_c` and
pins nothing; the case would pass on the tree it is meant to refuse. `!panic line: <text>` asks for the line
`panic: <text>\n` whole. Its test, `"!panic line asks for the report's line whole"`, asserts it met on `panic: stack
exhausted\n`, unmet on `panic: stack exhausted in heroes_c\n`, `!panic:` met by the second, and an empty text refused.
`./heroes fmt --in-place` and `./heroes check tests/harness/main.hero` exit 0. This is a form of the harness, not of
the language (the `tests/harness/**` row: the net's own tests and `canonical` owe it).

**Its emission** blessed with `UPDATE_EMISSION=1 ./heroes-c run tests/harness/main.hero -- ./heroes-c emission
fixedbugs-3324` (21:35 to 21:37): `emission (only fixedbugs-3324): 2 passed, 0 failed`, one new file,
`tests/emission/run-fixedbugs-3324-...-names-no-function.c`, 367 lines; nothing else under `tests/emission/` moved
(`git status --short`).

**The gates, `heroes-c` judging itself** (`build/p273-ce/mac/gates/<name>.txt`, `rv/mac-gates.sh`, one after another):

| command (`./heroes-c run tests/harness/main.hero -- ./heroes-c ...`) | count line | exit |
|---|---|---|
| `run fixedbugs-332` (3321's nine programs, 3322, 3323, **3324**) | `run (only fixedbugs-332): 12 passed, 0 failed` | 0 |
| `run fixedbugs-3244` | `run (only fixedbugs-3244): 7 passed, 0 failed` | 0 |
| `emission fixedbugs-332` | `emission (only fixedbugs-332): 36 passed, 0 failed` | 0 |
| `emission fixedbugs-3244` | `emission (only fixedbugs-3244): 21 passed, 0 failed` | 0 |

(`runtime` and the net's own tests are in § 5.3.)

**The control for the case**: the tree's compiler and runtime print `panic: stack exhausted in heroes_c` on every
platform measured (§ 1, § 1.1, § 1.2), which `!panic line: stack exhausted` refuses by its own test above; the case
run under the tree's runtime is the falsifier, and its line is § 1's.

**The compiler's own C does not move.** `./heroes-c build compiler/main.hero --emit-c` (21:37:53 to 22:15:34, under the
same load) wrote 45,787,347 bytes, the bytes of `build/p273-ce/self-tree.c`, the tree compiler's emission at
`4ff91abde`, and `cmp` of the two with the line `hero_program_sources(void) {` taken out of each printed nothing
(`.claude/rules/verification.md`'s exception, panel 222's R4). The one line differs by the key alone,
`7054be7c6f54261f` against `0c1bdcc21d6dbf14`. So route (c) moves no program's emitted C but its provenance key:
it is the runtime's change alone.

### 5.3 Route (c)'s gates on Linux arm64, and the rest on this Mac (read 22:35, `date`)

**Linux arm64**, `273-compiler-engineer-arm64`, in its own tree `/w2c` (a `git ls-files -c -o --exclude-standard`
archive of my copy, the blessed emission copied in and every route file compared with `cmp` against the copy, 22:16),
compiler `heroes-c-linux-arm64` (`0c1bdcc21d6dbf14`), `rv/ce-gates.sh`, files `build/p273-ce/arm64/gates/`:

| command | count line | exit |
|---|---|---|
| `run fixedbugs-332` (with **3324**) | `run (only fixedbugs-332): 12 passed, 0 failed` | 0 |
| `run fixedbugs-3244` | `run (only fixedbugs-3244): 7 passed, 0 failed` | 0 |
| `emission fixedbugs-332` | `emission (only fixedbugs-332): 36 passed, 0 failed` | 0 |
| `emission fixedbugs-3244` | `emission (only fixedbugs-3244): 21 passed, 0 failed` | 0 |
| `runtime` | `runtime: 20 passed, 2 failed` | 1 |
| `tests/harness/msan.hero -- <compiler> fixedbugs-332` | `msan: 12 passed, 0 failed`, its four controls firing and clean as they should, `0 cases skipped` | 0 |

**The two `runtime` reds are the container's, not the route's**: both `runtime/slots`, *"this machine has no header for
tests/runtime/hero_odbc_sql.c"* (`sql.h`) and *"pkg-config does not know `libsecret-1`"*; `ls /usr/include/sql.h` and
`pkg-config --exists libsecret-1` fail in both my containers (22:30). **The control**: the tree's compiler
`heroes-s3-linux-arm64` (`7054be7c6f54261f`) in a pristine extraction of `4ff91abde` (`/w2t`, 55 runtime files) reads
the same `runtime: 20 passed, 2 failed`, the same two `runtime/slots` (`build/p273-ce/arm64/gates/control-runtime-tree.txt`).

**Linux x86-64, emulated**, `273-compiler-engineer-amd64`, the same script in its own `/w2c`, compiler
`heroes-c-linux-amd64` (**`sources 0c1bdcc21d6dbf14`**, built 20:30:04 to 21:35:16 UTC, exit 0): `run fixedbugs-332`
(with **3324**) **`run (only fixedbugs-332): 12 passed, 0 failed`**, exit 0 (21:35:26 to 21:47:24 UTC,
`build/p273-ce/amd64/gates/run-332.txt`). Its other five gates are **unrun**: `run fixedbugs-3244` was
four minutes in when I stopped the script and its children by PID at 22:52 (`date`), the Mac on battery at 16%,
*"0:30 remaining"*, so as not to take the machine down under the other sessions; the arm64 leg ran all six; a first start of the script at 21:31 UTC, before the compiler existed, wrote `exit 127`
files, moved aside to `amd64/gates-started-too-early/` and judged nothing.

**This Mac**: `runtime` (`./heroes-c ... runtime`): `runtime: 22 passed, 0 failed`, `SKIP runtime/slots` (Darwin
opens none of those libraries with `dlopen`, task 2593), exit 0. The net's own tests: the first run, with no compiler
named, read `843 tests, 58 failed`, every red `not_this_tree` (*"no compiler standing here was built from this tree's
sources, `0c1bdcc21d6dbf14`: `./heroes` says sources 7054be7c6f54261f"*): my copy's `./heroes` is the tree's stage 3,
not the route's. Run again with `HEROES_COMPILER=<copy>/heroes-c` (22:20:41 to 22:42:13): **`843 tests, all passed`**,
exit 0. Then what the `tests/golden/run/**` and `tests/harness/**` rows owe besides (`rv/mac-gates-2.sh`, the same
compiler named): `determinism (only fixedbugs-3324): 1 passed, 0 failed`, `lines (only fixedbugs-3324): 1 passed, 0
failed`, `warnings (only fixedbugs-3324): 1 passed, 0 failed`, `canonical: 2 passed, 0 failed` (whole), `records: 37
passed, 0 failed` (whole), each exit 0. **Left unrun, and why**: `run` and `emission` whole (the landing round's gate
owns them, the rule of a repair gated by its own cases); `spec` and `probe` (my files cite no `spec §`, `grep`, and
`probe`'s `multi` family is the round's); every `compiler/**` and `compiler/emit/**` suite, since route (c) touches
neither; the watchdog cases (§ 7, question 6); Windows (§ 7, question 1).

## 6. The price, per route (question 14)

**Route (c)** (`git diff --numstat 4ff91abde`, the copy at 22:16):

| file | pass | + | - | lines, tree to route |
|---|---|---|---|---|
| `runtime/parts/stack.c` | the runtime's stack reports | 24 | 4 | 2,388 to 2,408 |
| `runtime/parts/os.c` | the crash handler | 5 | 5 | 1,419 to 1,419 |
| `runtime/parts/stack_check.c` | the protector | 1 | 1 | 97 to 97 |
| `runtime/parts/cfi.c` | a comment | 2 | 1 | 665 to 666 |
| `tests/harness/expectation.hero` | the harness's `!panic line:` | 36 | 0 | 824 to 860 |
| the case, its header, its `.expected`, its emission | `tests/golden/run/`, `tests/emission/` | 25 + 47 + 3 + 367 | 0 | new |

Of the runtime's 32 added and 11 removed lines, **code is six**: four lines removed (two `if (who != NULL &&
!hero_stack_is_heroes(who)) who = NULL;`, the protector's `&& hero_stack_is_heroes(who)`, `return first;`) and two
written (`return NULL;`, `if (who != NULL) {`); the rest is the doc that states the rule and three comments made
true (`git diff 4ff91abde -- runtime | grep -E '^[-+]' | grep -vE '^[-+][[:space:]]*(/?\*|//)'`). **The compiler: zero
lines**, `compiler/` untouched, and its own emitted C the same bytes but the key (§ 5.2). Blessed emissions moved: **none**
but the new case's own (`git status --short` after the bless). A program pays nothing per call into C, extern or
not: the change runs only after a fault, inside the report. The patch: `git apply --stat` 9 files, 510 insertions,
11 deletions (367 of them the blessed emission). Fits one person: it is a rule a reader checks in one function.

**Route (a)** (the prototype, `compiler-engineer-route-a.patch`, on top of (c); `git apply --stat`: 4 files, 21
insertions): `compiler/emit/extern_call.hero` +11 (198 lines today), `runtime/heroes_runtime.h` +5, `alloc.c` +2,
`stack.c` +3. That is the floor, not the cost: it brackets the program's own extern calls alone, and question 2's
other doors (a call through a `ptr`, the runtime's own C calls, the platform layer's doors, a callback's return) are
unbracketed; § 4 shows what it still names wrongly. The emitted C of one extern call, `main.hero`'s `thread_join` in
the compiler's own C (`build/p273-ce/self-a.c:44067` against `self-tree.c`), today:

```c
{ HERO_NODEBUG __attribute__((__unused__)) static const HeroPlace hero_here = {"main.hero", "main.main", 116, 21};
  t20 = hero_ccd_h_main_hero_thread_join(t19); if (hero_c_watched != 0) hero_c_returned(&hero_here, "hero_thread_join"); }
```

and under (a), around the same call, `const HeroPlace *hero_c_was = hero_c_place; uintptr_t hero_c_was_sp =
hero_c_sp; hero_c_place = &hero_here; hero_c_sp = (uintptr_t)__builtin_frame_address(0);` before it and `hero_c_place
= hero_c_was; hero_c_sp = hero_c_was_sp;` after: four statements, two thread-local reads and two writes before, two
writes after. **Counted**: in the compiler's own C, `hero_c_returned(&hero_here` occurs 166 times (`grep -o | wc -l`,
none inside a string constant) and the bracket 160 times outside string constants (`self-a.c`); the file grows
from 45,787,347 to 45,822,394 bytes (+35,047) and `diff` writes 14,333 lines on its right side, the `#line`s
shifting. **Instructions**, this Mac, `clang -S` of `m-nocfi-exported`'s emission (`build/p273-ce/insn/`), the function
`h_main_leaf` (one extern call, nothing else): **26 to 56 at `-O0`, 19 to 43 at `-O2`**, and at `-O2` the four
thread-local accesses are **two calls through Darwin's TLV descriptors** (`adrp x0, _hero_c_place@TLVPPAGE ... blr
x9`, and the same for `hero_c_sp`) on every call into C, where today the call is one `bl _heroes_c` and one `ldar` of
`hero_c_watched`. **Blessed emissions that move**: 1,132 of `tests/emission/`'s 1,614 files hold
`hero_c_returned(&hero_here` (`grep -l -r ... | wc -l`, 22:16); every one whose call is the program's own moves: **1,084 files** hold a
program call site, read at 22:19 as a block `static const HeroPlace hero_here = {...};` followed with no brace by
`hero_c_returned(&hero_here` (`perl` over `git show 4ff91abde:<file>` for each `.c` of `tests/emission`; the
library's calls copy `*hero_caller` instead and the prototype leaves them out by `stop_place.in_library`; a lower
bound, a block holding a brace before its call not counted). A program with no extern still pays nothing in its own code; one with any pays at
every call.

**Route (b)** (the prototype, `compiler-engineer-route-b.patch`, on top of (c); 1 file, 54 insertions in
`stack.c`): no compiler change and no cost per call; its price is a scan of every word between the fault and the
stack's top inside the handler, bounded by the thread's stack (8 MiB, a million words on 64 bits) on a 256 KiB
alternate stack that holds nothing of the scan. Its price is in truth, not in lines: § 2.

**The self-build clock**: owed, and § 7 says whether it ran.

## 7. The seventeen questions: answered by a run, read in the code, or left unrun

1. **Today, per platform**: run. Linux arm64 and x86-64 `in heroes_c` 5/5 at both levels (§ 1, § 1.2); this Mac, a
   Darwin form of my own, the same (§ 1.1). **Windows: unrun**, the box not started; read in the code: the vectored
   handler writes `panic: stack exhausted\n` and nothing else (`stack.c:2238`), and every line route (c) changes lies
   in POSIX code (`stack.c:603-1078` is `#if !defined(_WIN32)`, `stack_check.c:60`, `os.c`'s change inside the `#else`
   of `:195`'s `#if defined(_WIN32)`; read with `awk` over the preprocessor lines), so Windows compiles none of it.
2. **Route (a)'s reach and record**: built for the program's own extern calls alone (§ 4); it records the source
   function, `main.leaf` at `-O2` too, against the walk's `main.down`; spelling read in the code, the generic
   instance's suffix unrun; the other doors (a `ptr`, the runtime's C calls, the platform layer, a callback's return)
   not built. `hero_entered` not widened, so panel 271's leak reports are untouched by construction.
3. **Route (b)'s soundness**: run on a shape built for it, `s-stale`: the dead `main.ghost` 5/5 with both proofs, at
   `-O2` on arm64 and at both levels on x86-64 (§ 2, § 1.2). The bound of the scan: read, not timed.
4. **Route (c)'s cost in truth**: § 5 and § 8. The seven reports answer one rule after it; `:2034`'s comment is the
   rule and `:550`'s *"written as it is"* still holds for every caller that hands it a known address (`signest.c:225`'s
   handler, `spawn.c:846`'s thread start), which route (c) does not touch.
5. **Routes nobody listed**: § 8, with what I built and rejected.
6. **A jump over the bracket**: `j-jump` built (assembly save and jump, `__builtin_longjmp` being refused on AArch64):
   tree `in heroes_rec`, (c) no name, (b) `main.main` (live), (a) no name, the abandoned record lying on the runtime's
   callback stack (§ 4, read with a debug runtime). The 16 watchdog cases: not run under any route (their form is
   `run`; `run fixedbugs-332` and `fixedbugs-3244` were the narrowed gates); route (c) changes no path they take except
   the fallback name, a question for the landing round's whole `run`.
7. **Threads and the three stacks**: `t-spawn` (tree `heroes_c`, (c) none, (a) `main.leaf`), `co-one`, `co-two` run on
   arm64; `co-two` under (a) names a live frame not on the stack that ran out (§ 4). A thread C starts that calls back:
   not built.
8. **A callback inside the bracket**: `cb-nest` run; the fault lands in Heroes frames on the runtime's stack under
   panel 263's doors, named by the walk under every route (§ 3). The outer C after the callback returned: not built.
9. **Reading the state from the handler**: route (c) reads nothing new. Route (a)'s two thread-locals are read on this
   Mac through TLV descriptor calls (`blr x9`, § 6's assembly, in the program; the handler's own object not
   disassembled), whose first touch on a thread may allocate: an inference, unrun, and the reason I would not put
   them in a handler without panel 263's P4 slot.
10. **A shared library**: defect 3323's two cases pass under route (c) on this Mac and Linux arm64 (in `run
    fixedbugs-332`'s 12); a `dlopen`ed object: unrun.
11. **macOS and Windows**: this Mac run (§ 1.1, § 5.1); Windows as in 1.
12. **The recursion clause**: under (c) it is said wherever the walk climbs (every neighbour, unchanged) and never in
    the defect's shape, today or after; under (a) never in the defect's shape either (§ 4).
13. **The other reports**: all seven read; route (c) reaches the three that printed the C symbol and removes the
    filters of three that dropped it; `frame.c`'s room bound stands; `e-null-nocfi` is the null arm made a run, tree
    `called from heroes_c`, (c) no name, both platforms.
14. **The price**: § 6. The clock: § 9.
15. **Shapes beside**: run: `e-null-nocfi`, `s-stale`, `j-jump`, `t-spawn`, `cb-nest`, `co-one`, `co-two`, three Darwin
    symbol forms and their stripped forms, `m-strip-two`. **The Darwin fault's own symbol** is answered: after `strip
    -x` `dladdr` names the nearest exported symbol before the pc, `hero_lock_drop` or C's `main` (§ 1.1). Not built: a
    recursion of such functions under one Heroes call beyond `heroes_rec`, one calling another with a table, a frame
    record but no table (the 3321/3322 cases hold it), the start before `main`, a generic instance's and a package's
    name under (a), a preceding `h_` symbol on Darwin (two tries failed to place one).
16. **What the lane gives up**: the spec holds no sentence about the report: `grep -c 'stack exhausted'
    spec/heroes-spec.md` reads 0, and `called from`, `exhaust` and `best effort` find nothing about it; no diagnostic
    class moves (the runtime prints these, the checker none). Route (c) moves no sentence of the spec.
17. **Panel 156's R1**: binds, and route (c) needs no amendment: R1 made the name best effort and pinned no symbol;
    route (c) narrows *best effort* to *a Heroes name or none*, which R1 permits. R2's comment is made true by the
    code rather than corrected to it, which the record should say in those words.

## 8. Verdict

**Route (c): approve; adopt.** design.md §1.12 (a program's report must not lie: today's fallback is measured false
twice, `called from heroes_c` naming the function the fault stopped in as its caller on both Linux legs, and on
Darwin after `strip -x` `in hero_lock_drop` and `in main`, functions that never ran out of anything, § 1.1), §4.17
(the message carries what is needed to act and nothing that sends the reader to the wrong function), §1.1 and §1.7
(the ceiling: six lines of runtime code, zero of the compiler, no core construct, no emitted byte but the key, § 6).
**Bar: the weaker**, *names no dead frame in a shape where today's walk names none*, met by construction, since route
(c) adds no name anywhere and removes only names the walk did not prove; it meets the stronger bar exactly as far as
today's walk does, which I did not re-prove. Fits one person: a rule checked in one function. Needed for
self-hosting: **no** (Principle 0: no form enters; it removes a fallback). **The defect's objection to (c)**, *what it
changes of every frame no walk climbs*: measured, it changes the three reports that printed the fault's own C symbol
(stack exhausted, null, dead handle) to print none there, and nothing where a walk climbs (every neighbour with a
table, both Linux legs and this Mac, § 1, § 1.2, § 5.1); `:550`'s rule, a symbol that is not a Heroes function written
as it is, still holds for the callers that hand it a known address (`signest.c:225`, `spawn.c:846`), which do not ask
the walk. **What it gives up, said plainly**: on Linux the fault's own symbol is proven (`hero_own_symbol` answers only
an `STT_FUNC` of nonzero size covering the pc, `symbols.c:205-206`, read), so `in heroes_c` is true there and route (c)
drops a true name. The conservative alternative that keeps it is (c') below, and I do not adopt it.

**Route (b): veto** (CLAUDE.md § 4, soundness; design.md §1.12). **Bar: the weaker, failed**: on `s-stale` it names the
dead `main.ghost` 5/5 where today's walk names `heroes_dig`, live: arm64 at `-O2`, x86-64 at `-O0` and `-O2`, **with
both of question 3's proofs**, which by construction cannot tell a stale return address from a live one (§ 2). **The
defect's objection to (b)**, *the stale word*: that run is its answer. No condition lifts this veto short of a proof a
handler can ask that a word below the fault belongs to a live frame; I know of none, and the two I built refuse nothing.

**Route (a): veto as it stands** (CLAUDE.md § 4, soundness), **held to a bar the brief does not state**: *names only a
frame on the stack that ran out*, question 7's own requirement. Under the brief's two bars it passes every shape I
built: it never named a dead frame. On `co-two` it names `main.inner` 5/5 at both levels, live but on another stack;
the record's range proof is only as good as the handler's attribution of the fault to a stack, and the runtime
attributes `co-two`'s fault to the first coroutine's range within its 1 MiB window (§ 4, read with a debug runtime).
Beside the veto, an **objection on the ceiling** (design.md §1.1, §1.7, not a veto: no core construct): every call into
C pays, 19 to 43 instructions at `-O2` on this Mac with two TLV calls, 160 sites in the compiler's own C, at least
1,084 blessed emissions to rebless, the `-O2` name diverging from the walk's, and the other doors still unbracketed
(§ 6).

**Routes nobody listed (question 5)**, what would have to be true, and what I did with each:

- **(a) with the stack pointer recorded and proven inside the range**: built (it is my prototype); refused by
  `co-two`. It becomes sound if the runtime places a fault on a C coroutine's stack correctly or refuses to place it.
- **(b) with proofs**: built (`b2`); refused by `s-stale`.
- **(c') the C function named as C's, only where its symbol is proven to cover the pc**: true on Linux
  (`symbols.c:205-206`), unprovable on Darwin by `dladdr` alone (no size; § 1.1 measured its wrong answers), so it would
  say `heroes_c` on Linux and nothing on Darwin, in words of its own (the way `signest.c:226-229` writes a C handler in
  backticks) and never as if it were a Heroes function. Not built. A new message shape and a platform-split answer, so
  the sitting's to rule; the conservative choice where (c) is the robust one.
- **A door around every extern call**, panel 263's (b'') machinery made universal, so C always runs on a stack whose
  range and Heroes caller the runtime knows at entry: the one route whose record is provably the stack's. Not built;
  its price is a stack switch per call into C, every program with an extern.
- **Knowing before any fault which functions lack an FDE** (`cfi.c` reads the tables at start): would let a bracket be
  written only around calls whose target has none, but an extern's target in a shared object is resolved at load, so
  the compiler cannot know it; rejected on that reading, not built.

**Conditions on (c)**: (1) the harness's `!panic line:` lands with the case, or the case pins nothing (`!panic:` is a
containment check, § 5.2); (2) the landing round's whole `run`, `emission` and `runtime` judge it, and Windows' leg
runs the case (unrun here); (3) the comment at `stack.c:2031-2035` and `cfi.c`'s WHERE IT DOES NOT ANSWER move in the
same commit; (4) the record says panel 156's R2 was satisfied by correcting the code to the comment. **Unfiled
findings for the coordinator**: the coroutine misattribution of § 4; and `stack.c:1807` (at `4ff91abde`) still names *"x86-64 and
Windows"* as targets where a callback runs in place, which `thread.c:163-168` corrected on 2026-11-29 (panel 263's R23
item 11) and this comment kept.

**Prediction** (falsifiable, checkable at the round that lands defect 3324, inside M-delivered-toolchain): with route
(c) as in `compiler-engineer-route.patch`, the round's closing commit adds exactly one file under `tests/emission/` and
modifies none (`git diff --stat <base> <head> -- tests/emission`), and its gate reads `emission` and `run` whole at 0
failed on this Mac. A moved emission or a red `run` case outside 3324's falsifies it.

**What would change my verdict**: on (c), a measured program whose reader needs the C function's name to act and has
no other way to get it (then (c') on Linux); on (a), `co-two` naming nothing under the bracket once the attribution is
repaired, and a per-call cost measured acceptable by `compare`; on (b), nothing I can name.

## 9. The self-build clock: unrun, and why

Owed by the brief (`latency.hero compare`, its noise floor first, and `/usr/bin/time -p` best of N) and **not taken**.
Read at 22:33 to 22:37: `pmset -g batt` *"25%; discharging; 0:41 remaining"*, then 0:43; `pmset -g therm` no warning
recorded; `uptime` load 14.90 / 17.11 / 34.10 (91 to 127 at 21:33, other sessions' stage builds, `ps`); the clock lock
free. Two `compare` sittings over three clocks need about half an hour of a still machine, which the battery does not
hold and the load does not give, and a reading taken across a power change would be rerun anyway. What stands instead,
measured: route (c) leaves every module of `compiler/` as it was and the compiler's emitted C the same bytes but the
key (§ 5.2), so stage 3 and `heroes-c` compile the same C with the same clang words; they differ in the runtime each
links, by six lines that run after a fault. That they therefore build at the same speed is **an inference, unrun**; the
landing round's `latency record` at the milestone's close is where it is measured.

## 10. What I leave, and the patches

- `compiler-engineer-route.patch`, route (c): `git apply --stat` **9 files, 510 insertions, 11 deletions**; it applies
  with `git apply --check` to a pristine `4ff91abde` (`/w2t`, arm64 container) and to `main`'s `ffb661b84` (22:39).
  Stage built from it: **`sources 0c1bdcc21d6dbf14`** on this Mac, Linux arm64 and Linux x86-64 alike.
- `compiler-engineer-route-a.patch` and `compiler-engineer-route-b.patch`, the two prototypes, each on top of route
  (c) and marked **never for landing** in their first lines: 4 files 21 insertions, and 1 file 54 insertions
  (`HERO_ROUTE_B` 1 or 2). Route (a)'s stage: `sources 272d102444d7c4ba`.
- Left running, the author's to remove: containers `273-compiler-engineer-arm64` and `273-compiler-engineer-amd64`
  (their trees `/w2a`, `/w2c`, `/w2t` inside them); my copy `.claude/worktrees/273-compiler-engineer/` with the
  route applied and uncommitted, its binaries and `build/p273-ce/`. No commit, no issue, nothing outside the
  repository's root.
