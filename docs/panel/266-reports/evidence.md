# Panel 266: the evidence kept (2026-12-04, about 01:24)

`evidence.tar.xz` (3,327,428 bytes, 1,041 files) holds every file under 2 MiB of the
three building seats' own work folders, `p266-compiler-engineer/build/p266-ce`,
`p266-ffi-pragmatist/build/p266` and `p266-spec-warden/build/p266-warden`, read back
by `tar -t` (1,041 entries) and scanned for keys before packing (`grep -E
'sk-ant-|ghp_|github_pat_'`: 0 files). Left out: the copies of `runtime/`,
`compiler/` and `seed/` those folders hold, every compiler cache (`build/tu-*`,
`build/init-*`) and every binary. The historian built nothing. The seats' detached
worktrees, `.claude/worktrees/p266-*`, are the author's to remove once this sitting
is committed.
