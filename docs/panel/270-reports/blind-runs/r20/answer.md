I couldn't save `report.md` because I can only read files here, not write them. As the brief allows, the whole report follows.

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
  Debian installs `openssl` and `libssl3t64` with it as its own dependencies. My line doesn't name them.
- **why**: `ca-certificates`: §1 says "`heroes add json` writes that entry, reading an index over HTTPS itself, through the system's TLS and its trusted roots". The other fact is that `debian:trixie-slim` comes without a trusted-root store. Installing `clang` with `--no-install-recommends` doesn't add one either, so the HTTPS fetch would fail certificate checks. Because `ca-certificates` depends on `openssl`, which depends on `libssl3t64`, the system's TLS library is also present after this line.
- **confidence**: 4
- **sections**: 1 (also 13, which places processes and files in `hero_os.h` and adds no other runtime needs for this build)

## verdict

**approve**

## choice_points

1. **Install `git` or not.** §1 says `heroes add` runs `git` "only to read a `git` source". The task says `json` is published at the default index, so it isn't a git source. I left `git` out. Installing it would add an unneeded package, which the task forbids.
2. **Name the TLS library (`libssl3t64` / `openssl`) explicitly or not.** "The system's TLS" could mean a library that `heroes` loads only when it needs it, so `--version` would run even without it. I rely on `ca-certificates` pulling in `openssl` and `libssl3t64` as dependencies, so I didn't name them. Naming them would give the same image with a redundant line. Leaving out `ca-certificates` and adding only libssl would fail the TLS certificate check.
3. **Repeat `apt-get update` or not.** The package lists from the earlier `RUN` stay in the image, so `apt-get install` alone would probably work. I kept `update` to be safe. It adds a command, not a package. Leaving it out would only fail if the lists had been cleaned.
4. **Write a `heroes.toml` by hand or not.** §1 says `heroes add json` writes the entry. A catalogue file that already exists isn't needed, and writing one by hand would need a `sum` I can't know. So I wrote none.
5. **Install a C toolchain beyond `clang`.** §13 involves clang, but the image already has `clang` with its dependencies (`libc6-dev`, `binutils`, `libgcc`). I added nothing.

## argument

The specification names exactly what `heroes add` needs from the system: HTTPS through "the system's TLS and its trusted roots", and `git` only for git sources. Here the index is not git, so the only thing missing from a slim Debian image is the root store, `ca-certificates`. The spec decided the requirement. I decided which Debian package meets it, using outside knowledge that slim images lack CA roots and that `ca-certificates` brings in `openssl`. That gap is fair: the spec names the system concept rather than a distribution's package. A model that knows Debian gets there on its first try. One that misses the phrase might add `git` or nothing.

## prediction

About 70% of models given these files will answer with a line that installs `ca-certificates`, with or without `openssl`/libssl, and no `git`. About 15% will add `git` as well, and about 15% will answer `none` or something else.

## condition

I'd change to **object** if fewer than about 50% of models install `ca-certificates`, or if most add `git`. That would show the phrase "system's TLS and its trusted roots" doesn't lead them. I'd change to **veto** if the real `heroes` needs something else, such as a bundled root store or a different TLS library that the spec's words don't cover.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`), only the harness's system prompt reached my context: Claude Agent SDK, working directory, date, and the tool list. No other rule, contract, memory or project document did. My Debian packaging facts come from general training knowledge, not from any file.