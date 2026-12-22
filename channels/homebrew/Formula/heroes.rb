# The Homebrew formula, as the tap `heroes-lang/homebrew-tap` holds it: its
# folder here is that repository's, so what is published is a copy of
# `channels/homebrew/` with the marks below filled.
#
# **The `@HEROES_...@` marks are the release's own facts**, its version and the
# sum of its source archive, which exist only once the release is made: the job
# `channels` of `.github/workflows/ci.yml` writes them from the files it has
# just packed, and is red while one still stands. Never typed by hand.
#
# It builds from the archive's seed with the one clang line of `seed/README.md`
# (panel 270's R4), and lays the runtime in `share/heroes/runtime`, where an
# installed compiler looks beside its prefix.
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
