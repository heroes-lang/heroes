# Panel 267: the evidence kept (BIG BANG, 2026-12-04)

- `route-a-built.diff` and `route-a-built.stat.txt`: the compiler-engineer's final
  build of route (a), uncommitted in its copy `.claude/worktrees/p267-compiler-engineer`
  at `9f6359342` (`git diff`, 4 files, 229 insertions and 25 deletions): the starting
  point of the landing's lane, which owes R2's byte-identical `fetch` texts on top of it.
- `evidence.tar.xz`: that seat's `build/p267/` (147 entries: the fixture, the variants
  `argv.*.hero`, the runs' logs, the files `-x`, `=y.o` and `-dir` its runs wrote),
  packed with `COPYFILE_DISABLE=1 tar --no-mac-metadata --no-xattrs -cJf`; no key in it
  (`tar -xJOf | grep -c -E 'sk-ant-|ANTHROPIC_API_KEY='` reads 0).
