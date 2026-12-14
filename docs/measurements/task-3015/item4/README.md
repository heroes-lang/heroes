# Task 3015, item 4: C's jump footprint

The bytes a C jump's own work leaves below the frame the jump is made from.
Step 260a (89fa17a87) moved the runtime's hook work for such a jump onto the
thread's decision stack; its x86-64 switch was assembled for Linux and never
run. A fibre carved with less room than this under a jump is overwritten
there, and nothing tells it.

- `jf.h` fills the 32 KiB below the jump's stack pointer, jumps over a Heroes
  callback by `longjmp`, and counts at the landing what changed: the depth
  from the stack pointer to the lowest byte written, and how many bytes were.
- `jf.hero` is the program: `low`, called back by C, calls `jf_jump`. Built
  into it, `longjmp` is the runtime's hook.
- `jf_main.c` is the control: the same header with a C callback and no
  runtime, so `longjmp` is the C library's.

**The judge**: the room `tests/golden/run/fixedbugs-a-fibre-burnt-low.h`
leaves under such a jump, `FB_ABOVE`, 512 bytes, and 6 KiB under a sanitizer.
A footprint past it at any build is a `blocking` defect naming that case. The
CI's job `alternations` in `.github/workflows/owed-runs.yml` runs both
programs on native Linux x86-64 at its four builds.

## Read on this Mac, Darwin arm64, 2026-12-14

Depth below the jump, in bytes, three runs each, every run the same depth.
Every program printed `landed: 0` at exit 0.

| build | the tree at 6b5b9c187, the runtime of lane r-owed | step 260a's tree, 89fa17a87 |
|---|---|---|
| `-O0` | 272 | 304 |
| `-O2` | 336 | 240 |
| `--sanitize -O2` | 640 | 2,416 |
| `--sanitize -O0` | 1,840 | 3,312 |

**The C alone**: 8 bytes at `-O0` and at `-O2`, and 488 under
AddressSanitizer at both levels.

The two controls are the C-alone numbers step 260a's commit records, 8 and
488. Its 240 at `-O2` is the figure `fixedbugs-a-callback-jumped-out-of-low-
on-a-carved-fibre-leaves-the-frames-below-the-fibre-alone.hero` records,
*240 bytes at `-O2` on this Mac*. This instrument does not reproduce the
commit's own 160 and 192 bytes, and the commit does not say which frame
it counted from. On
this tree, lane r-owed's runtime differs from 6b5b9c187's only on x86-64, in
`parts/sigjump_make.c`, which this Mac does not compile.
