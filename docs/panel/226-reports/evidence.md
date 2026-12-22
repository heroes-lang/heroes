# Panel 226, the evidence beside the reports

`evidence.tar.xz`, made at the synthesis on 2026-10-20 by the coordinator's `evidence.sh` (kept in
`.claude/worktrees/thesis-drafts/coordinator-work/`, outside the tree), from the scratchpad folders the
reports cite: every text file under 2 MiB, read back byte for byte after the archive was written, and
scanned for a key-shaped string before it (none found; the script refuses the archive otherwise). The
seats' copies of the repository (`git archive` of `a0a8d1249`, 12,801 files each), every `build/` and
every binary are left out, as the sittings since 198 leave them (task 2135).

## Kept, 537 files

- `ce-orig/`: 11 files
- `ce-witness/`: 85 files
- `compiler-engineer/`: 11 files
- `critic/`: 86 files
- `ffi-pragmatist/`: 250 files
- `llm-ergonomist/`: 13 files
- `logs/`: 4 files
- `spec-warden/`: 77 files

The folders: `ce-witness/` the compiler-engineer's 28 witness programs with their build, run and
log texts; `ce-orig/` the originals of the eleven files its prototype touched; `compiler-engineer/`,
`ffi-pragmatist/` and `spec-warden/` the files each seat wrote beside its copy of the tree (the
copies themselves left out); `llm-ergonomist/` the blind seat's folder whole (brief, tasks,
feedback, report, the session's `run.json`); `logs/` the stage-2 and test logs of the seats.

## Left out, 3893 entries

- binary: 94
- binary/build: 3792
- over 2 MiB: 3
- repository copy left out: 4

A file `file --mime` calls binary is left out whatever its name, which takes the witnesses' empty
`.out` and `.err` captures with the binaries. Gone before the archive was made: nothing; every folder the reports cite stood.

The historian's seat kept no folder (it reads the web and writes its report alone), and the
critic's two passes read the lane's files and wrote their reports there; the coordinator's own
copy, where the instrument and R1 were built, is not evidence but work, and lands in the tree by
the milestone's commits.

## Repacked 2026-12-22 without the ffi-pragmatist's `claude-home/` (the author's answer *8a*)

Read on 2026-12-22, when panel 274's archive was repacked without its blind seat's home folders (the
author's *8a*) and every other `docs/panel/*-reports/evidence.tar.xz` was listed for the same files, this
archive held `ffi-pragmatist/.work/claude-home/`, which the `claude` CLI wrote as its home (the seat's one
`claude` run, by its report, being the paid `claude -p` probe of item 5): a `.claude.json`, 852 bytes, the
CLI's `userID` and `machineID` among its keys, and one backup of it, `.claude/backups/.claude.json.backup.<n>`,
84 bytes. **They are the CLI's account files, not evidence of the sitting**, and `evidence.tar.xz` was
repacked that day (`date` read 14:13:08 before the run) without them. **The earlier archive stays in the
history at `7983f3364`, public on GitHub, by the author's choice *8a*: the history is not rewritten.**

**Removed, 10 members, 7 files**: the 2 files above; the 5 AppleDouble entries macOS wrote beside them and
their folders (`._claude-home` in `.work/`, `._.claude`, `._.claude.json`, `._backups`,
`._.claude.json.backup.<n>`, 163 bytes each); and the 3 folder entries, `claude-home/`, `.claude/` and
`backups/`. No report of the sitting cites the folder (`grep -rn claude-home docs/panel/226*` prints nothing).

**The archive now**: 1,392,672 bytes, 1,248 members, 1,159 files, which are the 535 kept and their 624
AppleDouble entries, sha256 `e70ccd1433d0b1d5...`; *Kept, 537 files* above and `ffi-pragmatist/`'s 250
describe the archive at `7983f3364`, and the count is 535 and 248 since. Every kept member was copied as the
earlier archive's own tar blocks, its header, its pax records (the `com.apple.provenance` attributes
among them) and its bytes, in its order, and compressed with `xz` at preset 6 with a CRC64 check, the
options that give the earlier archive back byte for byte from its own tar (measured: the same program,
removing nothing, writes the earlier file byte for byte). **Read back** by extracting it into an empty folder
and comparing every file with `cmp` against the earlier archive's extraction less the folder: 535 compared, 0
differing; and every kept member's header fields, pax records, bytes and blocks against the earlier
archive's: 1,248 compared, 0 differing.

**Scanned**, every member before and after, AppleDouble entries included, with panel 253's pattern scan
(`253-pack/scan.py` in `docs/panel/253-reports/evidence.tar.xz`, run unchanged), printing a path, the pattern
and a length, never a value: the same 20 matches before and after, none in the removed folder. They are
the harness's own code in two copies of `tests/harness/thesis_wire.hero` and `spec-warden/work/count.sh`
(the header names and references to a variable, none longer than 23 bytes), and
`ffi-pragmatist/.work/req.log`, the loopback server's log of the seat's probes, whose two key-shaped values
(20 and 18 bytes, neither opening `sk-ant-`) are the placeholders the seat set for those probes, both written
in this sitting's `ffi-pragmatist.md` (its lines 116 to 122, `FAKE_KEY=` among them).
