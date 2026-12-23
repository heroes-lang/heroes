# The image that holds `heroes`: the compiler, its runtime, and the clang a
# Heroes program is compiled with. It is not `docs/platforms/linux/`'s
# machines, which hold what the project's own suites need.
#
# Built from the repository's root, since Docker copies only from its context:
#
#     docker build -f channels/docker/Dockerfile -t heroes .
#     docker run --rm -v "$PWD:/work" heroes run hello.hero
#
# and pinned by the context a release's tag gives, so nothing here names a
# version, an address or a sum:
#
#     docker build -f channels/docker/Dockerfile https://github.com/heroes-lang/heroes.git#v<version>
#
# A release's tag and not `main`, whose seed is an earlier day's compiler
# between two releases (`seed/README.md`).
#
# `Dockerfile.dockerignore` beside this file is the context's list, which
# BuildKit reads by that name: the seed, the runtime and the licences, so a
# build sends Docker those alone.
#
# What the image holds, and why each:
#   - clang, with the assembler and the linker its package depends on, and the
#     C library's headers, `libc6-dev`: every build compiles and links C;
#   - `libssl3t64`, which the compiler loads when `heroes add` or `heroes
#     fetch` reads an index over `https://`, and `ca-certificates`, the roots
#     it trusts there;
#   - git, the one program those two commands start, for a git source, which
#     `heroes doctor` asks for.
FROM debian:trixie-slim AS toolchain
RUN apt-get update \
 && apt-get install -y --no-install-recommends ca-certificates clang git libc6-dev libssl3t64 \
 && rm -rf /var/lib/apt/lists/*

# `-Os`, the level Homebrew gives its own builds, since memory is what a
# Docker may be short of: over the seed of 2026-12-23, this image's clang 19
# built at `-Os` in 3 GB, where `-O2` was killed, and at 2 GB both were. The
# compiler it makes ran 2 instructions in 100 more than `-O2`'s (measured on
# macOS, over `heroes check`). So **give Docker 3 GB or more**: with less, this
# line ends in `Killed`, after minutes or after hours.
FROM toolchain AS build
WORKDIR /src
COPY seed/heroes.c seed/
COPY runtime runtime
RUN clang -Os -I runtime seed/heroes.c runtime/runtime.c -o heroes

FROM toolchain
COPY --from=build /src/heroes /usr/local/bin/heroes
COPY runtime /usr/local/share/heroes/runtime
COPY LICENSE LICENSE-RUNTIME-EXCEPTION NOTICE /usr/local/share/doc/heroes/
WORKDIR /work
# An image whose compiler cannot build a program is never made: `doctor` is
# red where clang, the linker, the runtime or git is missing.
RUN heroes doctor && rm -rf build
ENTRYPOINT ["heroes"]
CMD ["--help"]
