# Written in the Heroes repository, https://github.com/heroes-lang/heroes, as
# `channels/homebrew/Formula/heroes.rb`, and copied into the tap at a release
# with that release's version and sum: change it there, never in the tap.
#
# It builds the archive's seed, the compiler as one C file, and lays the
# runtime in `share/heroes/runtime`, where an installed compiler looks beside
# its prefix.
class Heroes < Formula
  desc "Compiled language where every plausible LLM mistake is a compile error"
  homepage "https://heroes-lang.org/"
  url "https://github.com/heroes-lang/heroes/releases/download/v@HEROES_VERSION@/heroes-@HEROES_VERSION@-source.tar.gz"
  sha256 "@HEROES_SOURCE_SHA256@"
  license "Apache-2.0"

  # A Heroes program is compiled by clang where it is built, so clang is a
  # dependency of the installed compiler and not of its build alone. macOS
  # brings Apple's, with the Command Line Tools Homebrew itself asks for.
  on_macos do
    depends_on arch: :arm64
  end

  on_linux do
    depends_on "llvm"
    depends_on "openssl@3"
  end

  def install
    # Heroes is compiled by clang on every platform, where Homebrew's own
    # choice on Linux is gcc.
    ENV.llvm_clang if OS.linux?

    system ENV.cc, "-I", "runtime", "seed/heroes.c", "runtime/runtime.c", "-o", "heroes"
    bin.install "heroes"
    pkgshare.install "runtime"
  end

  test do
    (testpath/"hello.hero").write <<~HERO
      function main()
          names = ["Ziggy", "Aladdin"]

          for name in names
              print("hello, " + name)
    HERO
    assert_equal "hello, Ziggy\nhello, Aladdin\n", shell_output("#{bin}/heroes run hello.hero")

    system bin/"heroes", "build", "hello.hero", "-o", "hello"
    assert_equal "hello, Ziggy\nhello, Aladdin\n", shell_output("./hello")
    assert_match "heroes #{version}", shell_output("#{bin}/heroes --version")
  end
end
