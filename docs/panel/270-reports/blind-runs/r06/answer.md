I couldn't write `report.md` because I can only read files here, not write them, so the whole report follows.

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
- **why**:
  - `ca-certificates`: §1 says "`heroes add json` writes that entry, reading an index over HTTPS itself, through the system's TLS and its trusted roots". `debian:trixie-slim` has no trusted root store. The `clang` install doesn't bring one in either, because `--no-install-recommends` skips `ca-certificates`. Without it, the HTTPS fetch fails certificate checks. This sentence fixes the need for root certificates. Choosing the Debian package that supplies them is my own knowledge of Debian.
- **confidence**: 3
- **sections**: 1 (the `use <json>/…` path, `heroes.toml`, and how `heroes add` fetches: HTTPS, system TLS, trusted roots, `git` only for a `git` source). 13 (packages and C libraries; nothing beyond `clang` is needed to build a program with no `extern`).

## verdict

**object**

## choice_points

1. **Root certificates.** The spec says "the system's trusted roots" without naming a file or package. I chose to install `ca-certificates`. Leaving it out would most likely make `heroes add json` fail the TLS check.
2. **The "system's TLS" library.** The spec doesn't say what this is on Linux (OpenSSL `libssl3t64`, GnuTLS, …), or whether `heroes` links it at build time or loads it at run time.
   - I assumed it is linked, or ships with `/opt/heroes/`. Because `heroes --version` runs, a linked library must already be present, so I installed none.
   - If `heroes` instead loads libssl at run time (`dlopen`), my line is too short and the `add` step fails. Adding `libssl3t64` would fix that case, but if it isn't needed it breaks "write none it does not need."
3. **`git`.** The spec says `heroes add` runs `git` "only to read a `git` source". The task says `json` is published "at the place `heroes add` reads by default", meaning the index, and the spec's example gives `json` a `version`, not a `git` source. So I didn't install `git`. Installing it would be harmless but unneeded. If `json`'s index entry actually pointed to a git source, leaving it out would fail.
4. **Repeating `apt-get update`.** The earlier `RUN` already filled the package lists, and Debian's docker-clean setting deletes downloaded `.deb` files, not the lists. A bare `apt-get install` would probably work. I kept `apt-get update` for robustness. The alternative is a shorter line that relies on lists left over from the earlier layer.
5. **Build tools.** `clang` already depends on `libc6-dev`, `binutils` and the linker tools. The spec (§13) names no C library for a program with no `extern`, and nothing says `json` holds an `extern` group. So I added no `-dev` packages. If `json` wrapped a C library, its header and library would be needed, and the texts don't show any.
6. **One `RUN` line or two.** I used one; two separate lines would behave the same.

## argument

The spec settles that a certificate store is needed: `heroes add` reads over HTTPS "through the system's TLS and its trusted roots". It also settles that `git` isn't needed for an index source. On a slim Debian image, that points to `ca-certificates`. But it never says what "the system's TLS" is on Linux, or whether `heroes` links it (so the working `--version` proves it is present) or loads it only when it fetches. Whether to add `libssl3t64` is therefore my guess, not something the text decides. Choosing a Debian package name always takes knowledge outside the spec, which is acceptable here. The real gap is the unnamed TLS library, so a model has to guess: object, not veto.

## prediction

About 65% of models given these files will answer exactly `ca-certificates`. About 25% will add an OpenSSL package (`libssl3`/`libssl3t64`/`openssl`) as well, and about 10% will add `git` or answer `none`.

## condition

I would change to **approve** if one of these turned out true:
- The intended answer is `ca-certificates` alone, and most models reach it on the first try.
- `heroes` is documented, or shown in the build, to link its TLS library at build time.

I would change to **veto** if the intended answer also needs a TLS library the spec's wording hides, for example `heroes` loading libssl at run time, so the right reading of "the system's TLS" fails the build.

## context

Only the system instructions (a Claude agent working in this directory, with the date) and the user's instruction to follow `brief.md` reached my context. I read only `brief.md`, `task.md` and `spec.md`. No other rule, memory or document was used, apart from my general knowledge of Debian and Docker.