I couldn't write `report.md` because the only tool I have here is Read, so the full report is below as the brief allows.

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
  - `ca-certificates`: this rests on outside facts, not on the specification. The task says `heroes add` reads the published package "over the internet". A registry like that is almost always reached over HTTPS. `debian:trixie-slim` ships no CA root certificates, and the existing `--no-install-recommends clang` line does not add them. So the TLS check inside `heroes add json` would fail unless `heroes` carries its own root certificates, and the specification never says it does.
- **confidence**: 2
- **sections**: 1 (`use <json>/parse` needs `heroes.toml`, which `heroes add json` writes from a published version and a `sum`, and not from git); 13 (the build links the platform layer only where a compiled module has a group saying `layer`, so I add no layer dependencies); none of them names what the `heroes` tool needs at runtime.

## verdict

**object**

## choice_points

1. **Whether `heroes add` needs system CA certificates.** The specification says nothing about this. I chose to install `ca-certificates`. If `heroes` bundles its own root certificates or fetches over plain HTTP, that line is unneeded and breaks "write none it does not need". The other choice (`none`) makes the final `RUN` fail with a TLS verification error whenever `heroes` uses the system trust store.
2. **Whether `git` is needed.** I decided it isn't. In section 1, `git` and `tag` appear only for git-sourced entries. The registry entry (`json`, `version`, `sum`) has no git source, and the task says `json` is published under that name at the default place. Installing `git` would add a package that probably isn't needed.
3. **Whether `libc6-dev`, a linker, or other toolchain parts are needed.** I decided they aren't. Debian's `clang` package depends on `libc6-dev`, `binutils` and `libgcc`/`libstdc++` dev packages, and `--no-install-recommends` drops recommends, not dependencies. This is an outside fact; the specification only says "clang checks…". The other choice adds redundant lines.
4. **Platform-layer dependencies (section 13).** I added none. `main.hero` holds only a `use`, and nothing says `json` has an `extern … layer` group. If `json` did call C libraries, their `-dev` packages would be needed, and the specification gives me no way to know.
5. **Running `apt-get update` again.** I chose to repeat it. The earlier layer's lists probably still exist, so a bare `apt-get install` might work, but repeating the update is the safe form. Leaving it out would be one command shorter and could fail if the lists had been cleaned.
6. **Creating `heroes.toml` by hand or setting `HOME`/a cache directory.** I did neither. Section 1 says `heroes add json` writes the entry, and the specification names no cache or home requirement. The other choice adds lines the specification doesn't call for.

## argument

The specification describes the language and the catalogue fully. Section 1 says `heroes add json` writes the `heroes.toml` entry, and that the entry needs a source, an exact version and a `sum`. It never says what the `heroes` tool needs from the system to fetch that entry: a protocol, a trust store, `git`, or a cache directory. Nothing in the text settles the one real question in this task, whether a slim Debian image is missing something for network fetches. I answered from general knowledge of HTTPS tools on slim images, not from the specification. A model reading only these files has to guess. That makes this an objection rather than a veto: nothing in the text misleads, it is just silent.

## prediction

About 55% (±15) of models given these same files answer exactly `ca-certificates` alone. About 30% answer `none`. The rest add `git`, `curl`, or toolchain packages.

## condition

I would change the verdict to **approve** if the specification (or the tool's printed output) stated what `heroes add` needs, for example "fetches over HTTPS using the system's CA certificates" or "bundles its own roots". I would also change it if a run showed that most models reach the correct answer from these files on their first try. I would change it to **veto** if running the image showed that the needed lines are something the text points away from, such as `git` being required for registry packages.

## context

No instruction, rule, contract, memory or document reached my context besides `brief.md`, `task.md` and `spec.md` in this directory, apart from the standard agent system prompt that gave me the tools and working directory. The outside facts I used (Debian package dependencies, slim images having no CA certificates) come from general training knowledge, not from any file.