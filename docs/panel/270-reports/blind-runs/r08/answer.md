I couldn't save `report.md` because I only have a Read tool here, not Write. The brief says to give the whole report as the final answer in that case, so here it is.

# report.md

## answer

- **lines**:
  ```
  RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates
  ```
- **installs**:
  ```
  ca-certificates
  ```
- **why**: `ca-certificates` — §1: "`heroes add json` writes that entry, reading an index over HTTPS itself, through the system's TLS and its trusted roots". The other part comes from Debian, not the spec: `debian:trixie-slim` has no CA bundle, and installing `clang` with `--no-install-recommends` doesn't add one. Without it, the HTTPS read of the index fails certificate checks. The package also pulls in `openssl`. I install no `git`, because §1 says `heroes add` runs "`git` only to read a `git` source", and the task says `json` is published at the default index. I install nothing for TLS libraries or for the build: "heroes --version runs in this image", and `/opt/heroes/` brings "everything it ships with". `clang` is already installed, and the program uses no `layer` or `extern` group.
- **confidence**: 4
- **sections**: 1 (with 13 only to confirm that nothing in this build needs the platform layer or a C library)

## verdict

approve

## choice_points

1. **Trusted roots → `ca-certificates`.** The spec says "the system's TLS and its trusted roots" but names no package. I decided that this means Debian's `ca-certificates`. If I left it out, the image would have no root store, the HTTPS index read would fail, and `heroes add json` would fail.
2. **`git` or not.** The spec decided this ("`git` only to read a `git` source") together with the task's statement that `json` is published at the default index. I left `git` out. Adding it would also work, but it breaks "write none it does not need". There is one leftover doubt: an index entry could itself point to a git source. Neither text says it can't, but the sample catalogue shows registry entries (`version` + `sum`) as separate from `git` entries.
3. **TLS library (libssl or similar).** I installed none, on the grounds that "a working heroes and everything it ships with" and "`heroes --version` runs" mean its shared libraries are already there. If the library were only loaded when needed, the network call would fail without it. The texts don't settle that, so this was my assumption.
4. **`apt-get update` again.** The package lists from the earlier `RUN` are still in the image layer, so a plain `apt-get install` would probably work. I kept `update` so the line doesn't depend on those lists still being there. It's one line either way.
5. **Adding to the existing `apt-get` line instead.** The task only lets me write where the comment is, so I added a new `RUN`.

## argument

§1 states the dependency that matters: `heroes add` reads its index over HTTPS "through the system's TLS and its trusted roots". It also limits `git` to git sources. A model still has to supply one fact from outside the spec: Debian slim ships no root certificates. Even so, the phrase "trusted roots" points straight at `ca-certificates`. The rest of the build is covered: `clang` is already installed, the `heroes` toolchain is present, and the program uses no `layer`. The spec settled which package matters and which doesn't; I only filled in Debian's package name. A careful model gets this right the first time.

## prediction

About 75% of models given these files will answer with `ca-certificates` alone. About 15% will add `git` as well, and about 10% will add something else, such as `libssl3` or `curl`, or leave it out entirely.

## condition

I would change my verdict to **object** if more than about 30% of model runs install `git` or a TLS library, or leave out `ca-certificates`. That would show that "trusted roots" and "only to read a `git` source" don't lead models to the right step on the first try. I would change it to **veto** if the real build fails with only `ca-certificates`, for example because the default index lists `json` as a git source.

## context

Nothing reached my context besides `brief.md`, `task.md` and `spec.md` in this directory, apart from the harness's general instructions: the working directory, the date, and the tool-use format.