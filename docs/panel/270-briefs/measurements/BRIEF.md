# Shared rules for the measurement agents of panel 270 (M-delivered-toolchain's opening sitting)

Read this first, then the plan section your prompt names in
`/Users/joseph/.claude/plans/comincia-a-pianficare-ik-elegant-starfish.md` (§ 1b; the plan is in
Italian, the measurement ids C1..V1 are its own). Every result you write is English.

## What you produce
- One file per measurement id under
  `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/toolchain-open-scratch/measure/<id>.md`,
  each holding: the question, every command exactly as run (copy-pasteable), its output (trimmed to
  what matters, the trim said), and a result line. A number with no command beside it is not allowed.
- A result you could not run is written `UNRUN: <why>`; an inference is written `INFERENCE:` and
  never as a measurement; a negative claim ("X does not exist") says what was searched and where.
- Your final message: under 500 words, the id, the one-line result each, and the file paths.

## Where things are
- The repository: `/Users/joseph/Temp/heroes/heroes-lang` (the main checkout: READ ONLY for you).
- The lane: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/toolchain-open` (READ ONLY for
  you too), with its compilers already built: `./heroes-seed` (clang on the seed) and `./heroes`
  (stage 2, `heroes --version` prints `sources 1b82ab8234c78c79`). Use the lane's `./heroes` by its
  absolute path.
- Your working folder: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/toolchain-open-scratch/`
  (make a subfolder named after your ids). Copies of the tree go there, made from `git ls-files`
  (never a `cp -r` of the checkout: it would carry `.claude/worktrees/`).
- Docker images on this Mac: `heroes-linux-arm64:latest` (clang 22, Linux arm64), `heroes-linux:latest`
  (amd64, emulated: slow, avoid unless asked). You may pull public images (`debian`, `ubuntu`,
  `alpine`, `fedora`, `nixos/nix`): the author's standing rule is never to ask for an image.

## What you must not do
- No edit, commit, branch, tag or push in any checkout; no `git stash`; no write to GitHub (no `gh`
  write, no issue); no file outside the scratch folder above and Docker's own storage.
- No paid run (no `claude -p`, no API call), no credential printed.
- No timing claims: the machine is under heavy load (load average above 100 from another session's
  gate), so a duration you read is recorded as `under load, not a measurement` with `uptime` beside it.
  Counts (processes, bytes, files, symbols, libraries, exit codes, messages) are fine.
- A program that may not end (a server, a loop) is built with `heroes build` or `clang` and its BINARY
  run under `timeout`, never `timeout heroes run`; its output goes to /dev/null or through
  `head -c 1000000`; after a timeout, `pgrep -f` for it and stop it.
- Do not run the net (`tests/harness/main.hero`) or any full suite.
- Network: reading public HTTPS endpoints is fine (`https://heroes-lang.org/`, `https://github.com/`);
  never create accounts, projects, DNS records or uploads anywhere.
