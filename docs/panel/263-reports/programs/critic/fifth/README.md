# The completeness critic's fifth reading of panel 263: its programs and scripts

Rewritten on 2026-11-29 by the critic from its own context, after the repository's sweep hook removed
`.claude/worktrees/263-critic5-scratch/` with every file the reading wrote there (its report is
`docs/panel/263-reports/critic-win.md`, rewritten the same way). The folders mirror the scratch's, so each file stands
under the name the report cites (`p/`, `g/`, `bin/`, `out/`); the scripts still name the scratch's absolute paths and
the container's `/s/`, as they did, and nothing here was run again.

## Word for word

Written by the critic as literal text (the Write tool, or a quoted heredoc) and held whole in its context:

- `p/xe/xe.h`, `p/xe/xe.hero`
- `p/hmc/hmc.h`, `p/hmc/hmc.hero`
- `p/csy/csy.h`, `p/csy/csy.hero`
- `g/gw.c`, `g/run.sh`
- `bin/mac-build5.sh`, `bin/mac-run5.sh`, `bin/lx-build5.sh`, `bin/lx-prog5.sh`, `bin/lx-run5.sh`, `bin/lx-w5.sh`,
  `bin/lx-sig5.sh`

Printed whole by a command before the sweep, and held as printed:

- `p/hjc/hjc.hero` (`cat`)
- `g/g.c`, lane bpp-win's program, copied unchanged from `lane-bpp-land-scratch/win/lx/g/g.c` (`cat`)
- `out/rt-proto.diff`, the prototype's two-hook change (`diff -r` of the lane's runtime and the copy)

## Rebuilt by the rule that made them, not held as text

- `p/hjc/hjc.h`: made from `hmc.h` by one `sed` of five substitutions (the comment's first line, `<setjmp.h>` added,
  `hmc_back` a `jmp_buf`, `setcontext` → `longjmp(hjc_back, 1)`, `getcontext(&hmc_back)` → `setjmp(hjc_back)`, then
  `hmc` → `hjc` throughout); rewritten by applying them to `hmc.h`'s text and held against the `diff hmc/hmc.h
  hjc/hjc.h` printed at the time, which it matches line for line. As in the original, its comment's third line still
  says `setcontext`s and it reads `HMC_KB`, which the `sed` did not touch.
- `bin/build2.sh`: written by an unquoted heredoc, its two folders expanded when written; rewritten expanded.
- `bin/mac-sig5.sh`: made by `sed 's|/s/|<scratch>/|g'` of `lx-sig5.sh`, whose text holds no `/s/`, so the same bytes;
  its comment still names `lx-sig5.sh` and `c5`, as the original's did.

## Not rewritten here, standing elsewhere

- `bin/b4.sh`, `bin/depth.sh`, `bin/leave.sh`, `bin/costrun.sh`, `bin/r1.sh` (which the scripts call) and `bin/lx-49.sh`
  (cited as the method): copies of `docs/panel/263-reports/programs/critic/fourth/bin/`'s, which stand there; the
  `sed` that pointed the copies at `263-critic5` had nothing to change in `b4.sh` and `costrun.sh`, whose text names no
  folder.
- The fourth reading's programs (`alt`, `csh`, `cshv`, `xr`, `xr2`, `hm`, `hj`, `uwx`, `cost`, and the rest): in
  `docs/panel/263-reports/evidence-fourth.tar.xz`.
- `p/room/` and `p/w2873/`: copies of the tree's own cases at `aa97c6b3b`, `room.hero` being
  `tests/golden/run/fixedbugs-2752-nested-callbacks-holding-room-jumped-to-either-level-give-it-back.hero` with
  `fixedbugs-2752-levels.h`, and `w2873.hero` being
  `tests/golden/run/fixedbugs-2873-a-watchdog-jumping-out-of-the-allocator-is-stopped-in-words-naming-the-jump.hero`
  with `fixedbugs-2873-a-watchdog-installed-by-a-raw-system-call.h` and `fixedbugs-2522-a-raw-install.h`;
  `git show aa97c6b3b:tests/golden/run/<name>` gives each back byte for byte. Not held whole, so not rewritten.

## Cited and not restored

- `p/wcb/`: lane sig4's `newcase/` case (`wcb.hero`, copied from
  `fixedbugs-a-watchdog-jumping-out-of-callbacks-under-the-sanitizer-never-leaves-a-switch-of-stacks-open.hero`), its
  header `fixedbugs-a-watchdog-jumping-out-of-callbacks.h`, and `fixedbugs-2522-a-raw-install.h`: the critic held the
  case's first lines and the header's lines 1 to 15 and 22 to 80, not whole. Their source was
  `.claude/worktrees/lane-sig4-scratch/newcase/`; whether the sweep left it is unchecked (nothing run).
- `winobj/dis-lane.txt`, `winobj/dis-base.txt` and the two compile logs: not held whole. They are remade by `zig cc
  -target x86_64-windows-gnu -O2 -c -I <runtime> <runtime>/runtime.c` of each tree's runtime (`aa97c6b3b`, `798281fc8`)
  and `llvm-objdump -d --no-show-raw-insn` of each object.
- Every run file under `out/` but `rt-proto.diff`: outputs, not sources, each held only as far as it was displayed
  (many lines cut at display); listed at the end of the report.

## Two things the rewrite found in the report as committed

- **§ 2 says the lane's flags are "`g/run.sh`'s head"; they are not there.** `g/run.sh` runs the binaries and holds no
  flags. The two programs were built by a command typed in `c5`, for `l` in `O0` and `O2`: `clang
  --target=x86_64-linux-gnu --sysroot=/s/sysroot -fuse-ld=lld -$l -fno-optimize-sibling-calls -fno-omit-frame-pointer
  -fstack-clash-protection g.c -o g-$l` (the flags of lane bpp-win's `win/lx/g/build.sh`), and `clang
  --target=x86_64-linux-gnu --sysroot=/s/sysroot -fuse-ld=lld -$l -fno-omit-frame-pointer gw.c -o gw-$l`.
- **`g/gw.c`'s head comment promises an `argv[2]`** (the thread's own stack) that the code never reads, and its `body`
  is never called: every mode ran on the `mmap`'d stack, which is what § 2 reports.
