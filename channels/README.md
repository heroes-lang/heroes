# The channels: how Heroes is installed

Each folder here is what one channel is given, and `flake.nix` at the root is
Nix's. Every channel but winget builds `heroes` on the machine it is installed
on, from `seed/heroes.c` and `runtime/`, by the one clang line of
`seed/README.md` (panel 270's R4); winget ships what is already built, so a
release carries one binary, Windows' (decision 3218). An installed compiler
finds its runtime in `share/heroes/runtime` beside its prefix.

| Channel | The file, and why it stands there | Where a user gets it |
|---|---|---|
| Homebrew | `homebrew/Formula/heroes.rb`: a tap is a repository named `homebrew-<name>` with its formulas under `Formula/`, and this folder is that repository | a tap, `heroes-lang/homebrew-tap` |
| Nix | `flake.nix` and `flake.lock`, at the root: `nix` looks there in the repository an address names | this repository, at a release's tag |
| Docker | `docker/Dockerfile`, with the list of what it is sent beside it, `Dockerfile.dockerignore` | this repository, at a release's tag |
| winget | `winget/`, the three files a manifest is made of | `microsoft/winget-pkgs`, `manifests/h/HeroesLang/Heroes/<version>/` |
| Claude Code | `claude-code/heroes/`, the plugin, and `claude-code/.claude-plugin/marketplace.json`, the list Claude Code installs it from | the list from heroes-lang.org, the plugin from the release |

## What a release fills in

A version, and the sum of an archive only a release makes, stand in these files
as marks:

| Mark | What it becomes | Where it stands |
|---|---|---|
| `@HEROES_VERSION@` | the version `heroes --version` prints | the formula, winget's three files, the marketplace |
| `@HEROES_SOURCE_SHA256@` | the sum of `heroes-<version>-source.tar.gz` | the formula |
| `@HEROES_WINDOWS_SHA256@` | the sum of `heroes-<version>-windows-x86_64.zip` | winget's installer file |
| `@HEROES_PLUGIN_SHA256@` | the sum of `heroes-<version>-claude-code.zip` | the marketplace |

**Nobody writes one by hand.** The job `channels` of `.github/workflows/ci.yml`
packs the three archives, tries each, and writes the marks from them, at every
push; it is red where a mark still stands after that or where a number was
typed in a mark's place, and `release` waits for it, so no release goes out
with either. Nix and Docker have no mark: the tag in the address is their
version.

The formula's archive holds what the tag holds and nothing else, which anyone
can ask, since a release's file could differ from the source it is named after:

```sh
tar -xzOf heroes-<version>-source.tar.gz heroes-<version>/seed/heroes.c | git hash-object --stdin
git rev-parse v<version>:seed/heroes.c
```

## After a release

The run of the tag leaves an artifact, `channel-files`, with the files filled
in. Each step below writes to a place outside this repository, so each is the
author's to take:

1. **Homebrew**: `homebrew-tap/` is the tap's whole content, this folder with
   the repository's licence, committed and pushed there. Then `brew install heroes-lang/tap/heroes`.
2. **winget**: on Windows, `winget validate --manifest winget`, then a pull
   request to `microsoft/winget-pkgs` with the three files.
3. **Claude Code**: `marketplace.json`, committed under `site/public/` in a
   folder `claude-code/`, which the site serves at
   `https://heroes-lang.org/claude-code/marketplace.json` (the author's answer
   of 2026-12-22). **Only after the release**: until then nothing stands at that
   path, and the address answers 404, since a list written sooner would name an
   archive nobody can download. A release's own address will not do: Claude Code
   reads an address on `github.com` as a repository to clone (tried 2026-12-22,
   a 403 from git). Once the site serves it, `claude plugin marketplace add`
   with that address and `claude plugin install heroes@heroes-lang` are the
   check, since the plugin's download over `https://` is what no trial before a
   release can reach.
4. Nix needs nothing, and Docker nothing for who builds the image: the tag is
   enough. Whether an image is published is decided at a release.

## Trying one before a release

Between two releases `seed/heroes.c` is an earlier day's compiler
(`seed/README.md` § When this file must be regenerated), so a trial first
writes the one a release would carry, `heroes build compiler/main.hero --emit-c`
with this tree's own compiler. The job does the same.

```sh
docker build -f channels/docker/Dockerfile -t heroes .
docker run --rm -v "$PWD:/work" heroes run hello.hero

nix run path:. -- run hello.hero

claude --plugin-dir channels/claude-code/heroes
```

**What a build needs is memory**, for the one clang line over the seed, and one
given less ends in `Killed`, after minutes or after hours (measured on Linux
arm64, 2026-12-23, each held to a limit and no swap):

| Channel | What built | What did not |
|---|---|---|
| Homebrew, its clang 23 at `-Os` | 2 GB | |
| Docker, Debian's clang 19 at `-Os` | 3 GB | 2 GB; at `-O2`, 3 GB |
| Nix, its clang 21 at `-Os` | 3 GB, the derivation evaluated first and then built alone, `nix-store --realise` | `nix run` in one go stood at 3 GB and was stopped: Nix's evaluator keeps its memory beside clang's. 4 GB is unrun |

A formula is tried from a tap with no remote, `brew tap-new --no-git`, its
`url` a `file://` archive: Homebrew installs a formula from a tap alone, and
`brew install` by the full name, `<user>/<tap>/heroes`, trusts that formula by
itself, where Homebrew 7 loads nothing else from a tap nobody has trusted.
**`brew test` writes into the Homebrew it runs in**: eleven gems of its own
under `Library/Homebrew/vendor/bundle`, and entries in `~/.bundle/cache` (seen
2026-12-23), and uninstalling the formula takes none of them back. So a formula
is tested in Homebrew's own image, `ghcr.io/homebrew/brew`, never in a Homebrew
somebody works with. No step of the job `channels` runs it.

winget installs from the three files on one's own disk, `winget install
--manifest <folder>`, once an administrator has run `winget settings --enable
LocalManifestFiles`, with the marks filled in and `InstallerUrl` an address the
machine reaches, its own `http://127.0.0.1` included (tried on Windows,
2026-12-23: install, upgrade, uninstall, with `--skip-dependencies`, so what
winget does about LLVM is unrun). Two things to know first:

- **`Archive scan detected malware` can mean a zip with `\` in its names**,
  which PowerShell 5.1's `Compress-Archive` writes. Windows' own `tar.exe -a -c
  -f` writes `/`, and winget installed that zip. The job packs with `7z`, which
  writes `/` too: winget's zip checker, built alone from its source, accepts
  one made so on Linux, and an install of the job's own zip is unrun.
- **An uninstall leaves the package's entry on the user's PATH**, naming a
  folder that is gone. Whoever tried it takes the entry off by hand, and turns
  the setting off with `winget settings --disable LocalManifestFiles`.
