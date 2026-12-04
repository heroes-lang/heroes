# Panel 266, ffi-pragmatist (read 00-shared.md first; rewritten 21:20 after the critic's first pass)

Your copy: `.claude/worktrees/p266-ffi-pragmatist/`. Your ceiling is the C
boundary (design.md §1.11, §4.19); you veto on ABI breakage.

1. **Question 1, the class's real trigger**: in a Debian trixie arm64
   container (`heroes-linux-gtk:arm64` plus `apt-get install libcups2-dev`, or a
   fresh image you pull; name it and its size), with the round's compiler built
   inside from the seed, build the clock program
   (`tests/golden/run/the-platform-layer-clock-never-goes-back.hero`) and a
   program that prints: does the real `cups.h` trip `hero_printing.c`'s
   `_Static_assert`s (lines 1869-1875)? Also `libcups3-dev` if trixie has it.
   Remove the container when done.
2. **Route (e)**: write and compile the C that makes `hero_printing.c` never
   fail to compile on a machine's `cups.h`: the layouts held to `cups.h` only
   where the project's CI or the `runtime` suite asks (a `-D` of the suite's
   own), or a mismatch made a constant that answers
   `HERO_PRINTING_UNSUPPORTED`. Which is sound, and does either hide a real
   layout change from the CI?
3. The existing maps, `layer_bound.declared_names`, `layer_link.why_unbuilt`
   (by `c_words.used` over the member's text) and `link_report.references`
   (GNU ld and MSVC `LNK2019`, `link_report.hero:282`, `:306`): what do they
   miss for route (b)'s link-time telling, on macOS's `ld`, GNU `ld`/`lld` and
   MSVC's `link`/`lld-link`? A refused member another member calls; static
   initialisers; `-rdynamic`; weak symbols.
4. Other members that read a header whose presence varies (`linux/memfd.h`,
   `linux/stat.h`, `sys/random.h`, the shared brief's list) and whether any
   supported Linux lacks one (question 5's Swift member too: `swiftc` refusing
   `hero_audio_coreaudio`'s or another Swift part, if the layer has one).
5. Verdict, conditions, prediction.
