# The Nix channel: `nix run github:heroes-lang/heroes/v<version> -- run hello.hero`.
#
# It stands at the root because that is where `nix` looks when it is given a
# repository, and it builds from the tree it stands in, so the ref in the
# address is the whole pin: no version, address or sum is written here, and
# nothing waits for a release. `flake.lock` beside it pins nixpkgs, and with it
# the clang a program is compiled with. Name a release's tag: between two
# releases the seed is an earlier day's compiler (`seed/README.md`).
#
# The build takes the seed, the runtime and the licences alone (panel 270's
# R4), by the one clang line of `seed/README.md`; Nix still fetches the whole
# tag to read this file.
{
  description = "Heroes, a compiled language where every plausible LLM mistake is a compile error";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      inherit (nixpkgs) lib;

      # The platforms the CI judges on that Nix runs on.
      systems = [ "aarch64-darwin" "aarch64-linux" "x86_64-linux" ];

      # The release's number, from its one home, the line below its constant.
      after = lib.splitString "constant VERSION: str\n    \"" (builtins.readFile ./compiler/main.hero);
      version = builtins.head (lib.splitString "\"" (builtins.elemAt after 1));

      heroesFor = pkgs: pkgs.clangStdenv.mkDerivation {
        pname = "heroes";
        inherit version;

        src = lib.fileset.toSource {
          root = ./.;
          fileset = lib.fileset.unions [
            ./seed/heroes.c
            ./runtime
            ./LICENSE
            ./LICENSE-RUNTIME-EXCEPTION
            ./NOTICE
          ];
        };

        nativeBuildInputs = [ pkgs.makeWrapper ];

        # `-Os`, the image's level and for its reason: what clang holds in memory
        # over the seed (`channels/docker/Dockerfile`).
        buildPhase = ''
          runHook preBuild
          clang -Os -I runtime seed/heroes.c runtime/runtime.c -o heroes
          runHook postBuild
        '';

        # The runtime where an installed compiler looks beside its prefix.
        installPhase = ''
          runHook preInstall
          install -Dm755 heroes $out/bin/heroes
          mkdir -p $out/share/heroes
          cp -R runtime $out/share/heroes/runtime
          install -Dm644 -t $out/share/doc/heroes LICENSE LICENSE-RUNTIME-EXCEPTION NOTICE
          runHook postInstall
        '';

        # A Heroes program is compiled where it is built, so the clang that
        # finds this system's headers and linker goes with the compiler, and
        # git, which `heroes add` starts for a git source. OpenSSL is loaded by
        # name when an index is read over `https://`, so on Linux its folder
        # joins the binary's own search path, after `fixup` has shrunk it.
        postFixup = lib.optionalString pkgs.stdenv.hostPlatform.isLinux ''
          patchelf --add-rpath ${lib.getLib pkgs.openssl}/lib $out/bin/heroes
        '' + ''
          wrapProgram $out/bin/heroes --prefix PATH : ${lib.makeBinPath [ pkgs.clang pkgs.git ]}
        '';

        # The installed compiler compiles and runs a program, from a folder
        # that holds no runtime of its own.
        doInstallCheck = true;
        installCheckPhase = ''
          runHook preInstallCheck
          cd "$(mktemp -d)"
          printf 'function main()\n    print("hello")\n' > hello.hero
          test "$($out/bin/heroes run hello.hero)" = hello
          runHook postInstallCheck
        '';

        meta = {
          description = "Compiled language where every plausible LLM mistake is a compile error";
          homepage = "https://heroes-lang.org/";
          license = lib.licenses.asl20;
          mainProgram = "heroes";
          platforms = systems;
        };
      };
    in
    {
      packages = lib.genAttrs systems (system: rec {
        heroes = heroesFor nixpkgs.legacyPackages.${system};
        default = heroes;
      });
    };
}
