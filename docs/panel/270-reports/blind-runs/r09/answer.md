I couldn't write `report.md` because I have no Write tool here (only Read), so the whole report follows as my answer.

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
  - `ca-certificates`: §1 says `heroes add json` "writes that entry, reading an index over HTTPS itself, through the system's TLS and its trusted roots". The fact that makes the line necessary is that `debian:trixie-slim` ships no CA bundle. `clang` doesn't pull one in under `--no-install-recommends`. Without `ca-certificates`, the HTTPS fetch of the index fails certificate verification and the last `RUN` fails at `heroes add`.
- **confidence**: 4
- **sections**: 1 (packages, `heroes add`, the catalogue `heroes.toml`); 13 (the platform layer is linked only where a group says `layer`, so a plain build needs nothing more).

## verdict

**approve**

## choice_points

1. **`git`.** §1 says `heroes add` runs `git` "only to read a `git` source". The task says `json` is published at the default index under that name, and §1's sample catalogue entry for `json` is a `version` + `sum` entry, not a `git` one. So I left `git` out.
   - Installing `git` as well would also work, but it's an extra line the task forbids ("write none it does not need").
   - If the index actually served `json` as a git source, leaving it out would fail. The text says nothing pointing that way.
2. **"the system's TLS": `libssl3t64` / `openssl`?** The task says `heroes --version` runs in the image and `/opt/heroes` holds "everything it ships with". A dynamically linked TLS library would therefore already resolve. Only the "trusted roots" are missing, so I installed just the CA bundle.
   - Adding `openssl` or `libssl3t64` would do no harm but isn't needed.
   - If `heroes` loads libssl lazily at run time, my answer would fail. The spec doesn't say.
3. **Separate `RUN` vs. editing the existing `apt-get` line.** The task asks for lines at the comment, so I wrote a new `RUN` and repeated `apt-get update`. That way it doesn't depend on package lists cached by the earlier layer. Dropping `update` would usually still work, because the lists from the first `RUN` stay in the layer, but it's more fragile.
4. **No `heroes.toml` beforehand.** §1 says `heroes add json` writes the entry. I assumed it also creates the catalogue when there isn't one, so I added no line for it. Writing a `heroes.toml` by hand would need a version and `sum` I don't know.
5. **A C library for `json`.** Nothing says the package uses `extern`. Under §13 a build links the layer only where a group says `layer`, so I added nothing.

## argument

§1 names exactly what `heroes add` needs from the system: TLS and its trusted roots, plus `git` only for git sources. Since the task says `heroes --version` already runs, only the roots can be missing. `debian:trixie-slim` with `--no-install-recommends clang` has no CA bundle, so `ca-certificates` is the single line needed. The spec decided which things are needed. I decided the Debian side: that slim lacks the bundle and what the package is called. The remaining small guesses are whether the index serves `json` as a git source and whether TLS is loaded lazily. The text points against both, so a model reading it should reach this answer on its first try.

## prediction

About 70% of models given these files write exactly one line that installs `ca-certificates`, with nothing else. About 20% also add `git` or `openssl`/`libssl`, and about 10% add nothing or something unrelated.

## condition

I would change my verdict to object if any of these turned out true:
- The build fails with only `ca-certificates`, for example because the default index serves `json` as a git source or `heroes` loads libssl lazily.
- Fewer than half of the models tested give this single-package answer.

## context

Only this directory's files reached my context: `brief.md`, `task.md` and `spec.md`. Beyond those I had only the standing system instructions for this agent environment (the tool list and working directory). No other project rule, contract, memory or document reached me.