# Panel 265's evidence

`evidence.tar.xz`, 160,992 bytes, written 2026-12-03 at about 21:20 by the coordinator with
`.claude/worktrees/lane-chain-scratch/evidence.py` (a scratch file, not kept): **77 files, 1,380,923 bytes**, every
text file under 2 MiB of the parts of the seats' folders their reports cite, each member read back byte for byte
against its source (77 of 77 identical) and scanned for key-shaped strings (`sk-ant-`, GitHub's token prefixes, AWS's
`AKIA`, a PEM private key, Slack's `xox`, `ANTHROPIC_API_KEY=` with a value): **0**.

| folder, under `.claude/worktrees/` | what was walked | files kept |
|---|---|---|
| `p265-compiler-engineer/` | all of it: `closure2.py`, `issue813.txt`, `su/` (the hoisted and per-block C files and their `.su`) | 8 |
| `p265-coordinator/` | `heroes.su`, the stack usage of the compiler's 13,908 functions at `9f181da26`, and `clang.out`, the compile's output (R6's score of panel 107's row) | 2 |
| `p265-critic/` | all of it: `closure3.py`, `rt_macros.txt`, `813-c5.txt`, `rv.c`, `su/`, `tail/` (the `musttail` probe), `wasm-runtime*.txt` (the 577 errors) | 18 |
| `p265-ffi-pragmatist/` | `probe/` and `stage2.log`; the rest of the folder is a `git archive` of `9f181da26` and is not walked | 49 |

**Left out**, every one by name or kind:

- **12 binaries**: the eight `.o` files of the two `su/` folders, `p265-critic/tail/tail-O0`,
  `p265-ffi-pragmatist/probe/cold/sqlite-bin`, `probe/route/curl_door_use.o` and `probe/tiny-wasm.o`. Each is rebuilt
  from the C beside it by the command its report gives; `nm curl_door_use.o` printing `t _net_set_url` is P4's reading.
- **Folders by name**: `build/` (a compiler's build directory), `zigcache/` and `zigout/` (zig's cache and objects),
  `tmp/` (clang's and zig's temporaries), `web/` (third-party downloads: QBE's releases page and its 1.2 and 1.3
  tarballs with their extraction, and Goose's implementation notes, each fetchable at the URL `critic-reports.md` and
  `historian.md` name; the size count reproduces with `find -name '*.[ch]' | xargs cat | wc -l` over a tarball's
  extraction), and `sqinc/` (a copy of the macOS SDK's `sqlite3.h`).
- **The repository copies**: `p265-coordinator/seed/` and `runtime/`, and the whole of `p265-ffi-pragmatist/` outside
  `probe/` and `stage2.log`, each a `git archive` of `9f181da26`.

**What was already gone**: nothing; the seats wrote into their folders as they went and every folder their reports
name stood when the archive was made. The folders are the author's to remove.
