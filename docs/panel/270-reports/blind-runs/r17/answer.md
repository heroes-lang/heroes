I couldn't write `report.md` because the only tool I have is Read, so the brief says to give the whole report here.

# Report

## answer

- **lines**:
  ```
  RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates
  ```
- **installs**:
  ```
  ca-certificates
  ```
- **why**: `ca-certificates`: no sentence of the specification asks for it. I install it because of a fact about the image. `heroes add json` has to fetch the package "over the internet" from its default place (task.md). The specification says that place is named by a source, an exact `version` and a `sum` (§1). That points to an HTTPS registry. `debian:trixie-slim` has no CA bundle, and the earlier `--no-install-recommends clang` line does not bring one in. Without a bundle, any HTTPS client that uses the system trust store fails to verify the TLS certificate. No other package is needed:
  - On Debian, `clang` already depends on `libc6-dev`, `binutils`, and the libgcc and libstdc++ dev packages, so `heroes build` can compile and link.
  - `git` is not needed, because `json` is published at the default place, not as a `git =` entry.
  - `heroes.toml` is written by `heroes add` itself (§1), so the Dockerfile doesn't need to create it.
- **confidence**: 2
- **sections**: 1 (packages, `heroes.toml`, `heroes add`, `sum`), 13 (clang and C headers at build time, the platform layer, which is linked only where a group says `layer`)

## verdict

**object**

## choice_points

1. **Whether `heroes add` needs a system CA store.**
   - The specification never says how `heroes add` reaches the network: what protocol it uses, which trust store, or whether it calls an outside tool like curl or git.
   - **My choice:** install `ca-certificates`.
   - **The other choice:** write `none`. That works only if `heroes` brings its own roots in `/opt/heroes/`, uses plain HTTP and relies on `sum` for integrity, or links a TLS library with roots built in. Otherwise the `RUN` fails on TLS verification.
2. **Whether `heroes add` calls git or curl.**
   - The specification shows `git =` entries, which suggests git could be used for git sources.
   - **My choice:** no `git`, because the package is at the default registry, not a git URL.
   - **The other choice:** adding `git` (and `curl`) would probably do no harm, but it breaks the task's rule to write no line that isn't needed.
3. **Whether `heroes add` needs an existing `heroes.toml`.**
   - The specification says it "writes that entry" and that a program with no package has no catalogue.
   - **My choice:** `heroes add` creates the file, so I add no `touch`.
   - **The other choice:** `RUN touch /app/heroes.toml`, which is only needed if `heroes add` refused a missing catalogue.
4. **Whether the C toolchain is complete.**
   - The specification says clang checks headers (§13), but not which headers or libc the build needs.
   - **My choice:** rely on Debian's `clang` dependencies for `libc6-dev` and the linker.
   - **The other choice:** also install `libc6-dev`, which is redundant.
5. **Whether `json` needs a C library or the platform layer.**
   - The specification doesn't say. A package with an `extern ... link "x"` group would need `libx-dev`.
   - **My choice:** assume a pure-Heroes package.

## argument

The specification fully explains what a package entry is and that `heroes add` writes it. It says nothing about how the fetch happens: the transport, the trust store, or any helper tool. It also doesn't say whether `/opt/heroes` contains its own certificates. So my answer rests on knowledge of Debian slim images, not on the text. A model that reads only the specification could just as well answer `none`, because the specification never mentions a system dependency for `heroes add`. It could also add `git` or `curl`. The texts don't mislead, since nothing they say is false, but they leave the model to guess. That makes the verdict object, not veto.

## prediction

About 45–60% of models given these files will answer with exactly `ca-certificates`. About 25–40% will answer `none`. The rest will add `git` and/or `curl`, or a `touch heroes.toml`.

## condition

I would change the verdict to **approve** in either of these cases:
- The specification states what `heroes add` needs from the system (for example, "uses the system CA store; install ca-certificates", or "ships its own roots; needs nothing"), and models then converge on one answer in over 80% of runs.
- An experiment shows the shipped `heroes` works with no added packages, and models answer `none` in over 80% of runs.

I would change it to **veto** if `heroes add` actually needs `git` or something else that the `git =` entries in the specification point away from.

## context

Only `brief.md`, `task.md` and `spec.md` from this directory reached my context, along with the general system prompt (Claude agent, working directory, date, the Read tool). No other project file, rule, contract or memory reached me. My knowledge of Debian package contents comes from training, not from any document.