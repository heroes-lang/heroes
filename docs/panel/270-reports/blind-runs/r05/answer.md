I couldn't write `report.md` because I only have a Read tool, so the whole report is below.

# report.md

## answer

- **lines**:
  ```
  RUN apt-get install -y --no-install-recommends ca-certificates
  ```
- **installs**:
  ```
  ca-certificates
  ```
- **why**:
  - `ca-certificates`: this rests on facts about the image, not on any sentence of the specification. The task says `heroes add` fetches `json` "at the place `heroes add reads by default, over the internet`". A default registry for published packages is almost certainly HTTPS. `debian:trixie-slim` has no CA bundle. `clang` installed with `--no-install-recommends` doesn't bring one in either: none of its Depends need it, and `--no-install-recommends` skips any Recommends. Without trusted roots, a TLS fetch fails unless the `heroes` toolchain ships its own, and nothing says it does. The C side of the build is already covered: the Debian `clang` package depends on `libc6-dev`, `binutils` and the libgcc/libstdc++ dev packages, so `heroes build` can compile and link.
- **confidence**: 2
- **sections**: 1 (`use <json>/parse`, `heroes.toml`, "`heroes add json` writes that entry"), 13 (clang checks headers; the build links C)

## verdict

**object**

## choice_points

1. **Does `heroes add` need system CA certificates?** The specification never says how `heroes add` reaches the registry, or what it needs from the host (TLS roots, `git`, `curl`). I chose to install `ca-certificates`. If I'm wrong about the facts:
   - If `heroes` bundles its own roots or uses plain HTTP, my line is unneeded. That breaks the "write none it does not need" rule, though the build still succeeds.
   - If I had written `none` and `heroes` relies on the system store, the last `RUN` fails with a TLS or certificate error.
2. **Is `git` needed?** Section 1 shows `git` sources (`[dependencies.yaml]`) next to registry `version` entries. `json` is "published, under that name", which matches the `version`/`sum` form, so I left `git` out. Installing it would add a package the build doesn't need.
3. **Is a fetcher like `curl` or `wget` needed?** Nothing says `heroes` shells out to one. "a working `heroes` and everything it ships with" suggests it fetches by itself, so I left both out. If it does shell out, the build fails without them.
4. **Does `heroes add` need an existing `heroes.toml`?** Section 1 says "`heroes add json` writes that entry" and "a program that uses no package has no catalogue". I read that as `heroes add` creating the file, so I wrote no `touch` line. If it only edits an existing file, the build would need `RUN touch /app/heroes.toml` or an `init` step.
5. **Does `json` need C libraries?** If the package holds an `extern` group with `link` or `pkgconfig` (section 13), the build would need that library's `-dev` package. Nothing tells me which, and a JSON parser is plausibly pure Heroes, so I added none.
6. **Do I need to run `apt-get update` again?** The earlier `RUN` already refreshed the lists in the same layer chain and didn't clean them, so I didn't repeat it. Adding `apt-get update &&` would be harmless but redundant.

## argument

The specification decides the build side: section 13 makes clang the C toolchain, and the given Dockerfile already installs it with its libc and binutils dependencies. It also decides that `heroes add` writes the catalogue entry (section 1). It says nothing about what `heroes add` needs from the host to fetch "over the internet": TLS trust roots, `git`, or an external downloader. The decisive question is whether a slim Debian image can complete an HTTPS fetch, and that came from my knowledge of Debian, not from the text. A model has to guess whether the toolchain bundles its roots. That is a guess, not a misleading text, so the verdict is object rather than veto.

## prediction

About 45% of models given these files will answer exactly `ca-certificates` and nothing else. About 30% will answer `none`. About 25% will add `git`, `curl`, or something else as well.

## condition

I would change to approve if the specification stated what `heroes add` needs from the host (for example "uses the system's CA store" or "ships its own roots"), and models then converged on one answer at a rate of 80% or more. If an actual build showed that `none` succeeds (bundled roots), my answer is wrong. My verdict would stay object, because nothing in the text could have told a model that.

## context

The only instructions that reached my context were the files in this directory (`brief.md`, `task.md`, `spec.md`) and the system prompt. That prompt identifies me as a Claude agent, gives the working directory and date, and lists the Read tool. No other rule, contract, memory or document reached it.