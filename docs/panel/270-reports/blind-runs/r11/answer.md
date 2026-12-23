I couldn't write `report.md` because I can only read files here, so the whole report follows.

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
- **why**: `ca-certificates`: The specification says nothing about this. My answer rests on outside facts.
  - The task says `json` comes "over the internet" from "the place `heroes add` reads by default". A default registry for package downloads almost certainly uses HTTPS.
  - `debian:trixie-slim` has no CA trust store.
  - The earlier `apt-get install ... --no-install-recommends clang` does not add one.
  - Without the trust store, any TLS client that relies on the system store fails, so `heroes add json` would fail before it writes `heroes.toml`.

  Two other packages looked necessary but aren't:
  - **`git`**: §1 puts a `git =` source only on git entries, and `heroes add json` makes a registry entry (`version` + `sum`).
  - **`libc6-dev` / `binutils`**: Debian's `clang` package already depends on these, so linking works without adding them.
- **confidence**: 2
- **sections**: 1 (packages, `heroes.toml`, `heroes add`, entries by registry `version`/`sum` versus `git`), 13 (FFI: a build needs C libraries only for `extern … link`/`pkgconfig` groups, and `main.hero` declares none of its own).

## verdict

**object**

## choice_points

1. **How `heroes add` fetches (HTTPS and whose trust store).** The specification is silent. I assumed HTTPS checked against the system trust store, so I install `ca-certificates`.
   - If `heroes` brings its own CA bundle ("everything it ships with"), or fetches over plain HTTP and relies on `sum`, the right answer is `none`, and my line is unneeded. That breaks the task's "write none it does not need".
2. **Whether `git` is needed.** §1 ties `git`/`tag`/`commit` only to git sources. The default `heroes add json` makes a `version`/`sum` entry, so I left `git` out.
   - If the default registry is itself served from a git index, git would be required and my answer would fail.
3. **Whether the `json` package needs C libraries.** §13 lets a package `link` or `pkgconfig` C libraries, and nothing says whether `json` does. I assumed it is pure Heroes.
   - If it links a C library, that library's `-dev` package (and maybe `pkg-config`) would also be needed.
4. **Whether to run `apt-get update` again.** The lists from the earlier `RUN` are still in the image layer, so `apt-get install` alone would work. I kept `update` for robustness.
   - Without it the build is one command shorter and the result is the same.
5. **Whether clang's dependencies are enough to link.** This is a fact about Debian, not the specification. I relied on `clang` depending on `libc6-dev` and `binutils`.
   - If it doesn't, `heroes build` would fail at the link step.

## argument

The specification fully explains what `heroes add json` writes (§1) and when a build needs C libraries (§13). It never says how `add` fetches: what protocol, what trust store, whether git is involved, or what `heroes` needs from the host. The answer turns entirely on that missing fact. A model must decide between `none` (trust "everything it ships with") and `ca-certificates` (trust what usually happens on slim images) using outside knowledge, not the text. I chose `ca-certificates` because TLS against an empty trust store is the usual failure on slim images. A careful model could reasonably choose `none`. The text doesn't mislead, but it leaves the decisive step to a guess.

## prediction

About 55% (±15%) of models given these files will answer with `ca-certificates` as the only package. About 30% will answer `none`. The rest will add `git`, `pkg-config` or `libc6-dev`.

## condition

- **Changes the verdict to approve**: the specification (or `heroes add`'s documented behaviour) says how packages are fetched and what host files it needs, such as "uses the system CA store", and models given that text then answer correctly on the first try at a high rate (above 85%).
- **Changes the verdict to veto**: the experiment shows the image builds with no added lines, and models are steered toward extra installs by something the text actually says (for example the `git` example in §1).

## context

Only the files in this directory reached my context: `brief.md`, `task.md` and `spec.md`. The only other input was the general agent instructions (tool-use format, working directory, date). I read no other file, and no project rules, memory or contracts were supplied.