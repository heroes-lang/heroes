# The keys that sign the Heroes index, on the author's Mac

For the author, by hand, one command at a time. It says how the two keys are made, how they sign, how
they are replaced, and what to do the day they are lost.

**No real key had been made when this was written, 2026-12-22.** Every step below was run that day on
throwaway keys of height 5 in a folder of this repository, the Secure Enclave's included, unless it says
*unrun*. The decision it rests on is the author's of that day (panel 274, decision 3342): no hardware
module is bought, the first LMS key is a file on this Mac, and the ML-DSA-87 key is made in its Secure
Enclave.

## What the keys are

The index serves, beside its packages, a log of every version it ever published. The log's **head** is
one small file, `_log/checkpoint`: the log's name, how many records it holds, one hash of them all, and
two signatures. `heroes add` and `heroes fetch` refuse a head that either signature is missing from. So
whoever holds both keys says what the index holds, and whoever has lost one publishes nothing more.

| key | its secret | what a copy of its file is worth |
|---|---|---|
| LMS, `LMS_SHA256_M24_H20` under `LMOTS_SHA256_N24_W8` | the file `lms-1/private` | the key itself |
| ML-DSA-87 | inside the Enclave, which never lets it out; `ml-dsa-87-1/private` is a handle to it | nothing on another Mac |

**The LMS file is never copied, not even for safety.** The key is 1,048,576 keys used once each, its
*leaves*, and the file counts how many are spent. Two different heads signed with one leaf can
give a stranger enough to sign a head of their own with it. A backup is a file whose count has stopped:
put it back, and the next head signs with a leaf already spent. So the file stays out of every backup,
every synchronised folder and every repository, and **a restored file is a lost key**, § 7.

The signer refuses the two mistakes it can see: a keys' folder inside a git work tree, and a count no
higher than the leaf that signed the head in place. It cannot see a copy used on another Mac, nor a file
put back together with an older copy of the log.

## 1. Make ready

From the root of this repository, on a clean `main`, with `./heroes` built.

1. `fdesetup status`
   prints `FileVault is On.` If it is off, turn it on in System Settings first: the LMS key is a file,
   and the disk's encryption is what keeps it from somebody who takes the Mac.
2. `git status --short`
   prints nothing. The signer is built from what is committed.
3. `./heroes run rebel/generators/package_index/signer/native.hero -- build/signer`
   prints `built build/signer/libheroes_signer_hss.a and build/signer/libheroes_signer_door.a; door.h
   held to swiftc's header`. A `refused:` naming `clang` or `swiftc` wants Apple's command line tools,
   `xcode-select --install`.
4. `./heroes build rebel/generators/package_index/signer/main.hero -o build/signer/signer --include
   rebel/generators/package_index/signer --include rebel/generators/package_index/signer/hash-sigs
   --library build/signer`
   (one line) prints `wrote build/signer/signer`.
5. `build/signer/signer check ./heroes build/signer`
   makes throwaway keys under `build/`, signs seven heads with them, each in a process of its own, and
   ends `check: eight processes, seven heads held, the LMS state counted at each; left in
   build/package_index/signer-check`. If it ends `refused:`, make no key: the signer is broken, and that
   is a defect to file.

## 2. Make the folder

1. `mkdir -m 700 ~/.heroes-index-keys`
   prints nothing. `File exists` means a key may be in it: stop, and read it with § 4 first.
2. `tmutil addexclusion ~/.heroes-index-keys`
   prints nothing. It marks the folder itself, so the mark follows it if it is moved.
3. `tmutil isexcluded ~/.heroes-index-keys`
   prints `[Excluded]` and the folder. If it prints `[Included]`, run the line before again, and make no
   key until this one says `[Excluded]`.
4. By hand, in the settings of every other program that copies your home folder (a backup service, a
   disk cloner, a dotfiles script), exclude `~/.heroes-index-keys`. Nothing can read this back for you:
   Time Machine's mark binds Time Machine alone. iCloud Drive can take the Desktop and Documents
   folders, and a hidden folder of the home stands outside both, which is why the keys are here.

## 3. Make the two keys, once

1. `caffeinate -i build/signer/signer keys ~/.heroes-index-keys index.heroes-lang.org/_log 20 enclave`
   prints nothing for 15 to 20 minutes, every core busy, then `keys made in` the folder and two lines,
   each `current index.heroes-lang.org/_log+` and a key. Leave the Mac plugged in, its lid open.

   **The time is an estimate; a key of height 20 has never been made here, *unrun*.** Height 15 took
   27.8 and 29.7 s, 98 s of the processor's time each (Apple M3, 8 cores, other work beside it, load 17
   to 25), and height 10 took 3.1 s of it: the cost follows the number of leaves, and height 20 has 32
   times height 15's. So about 15 minutes, 52 of the processor's. Panel 274's own run at height 15 gives
   17 the same way. A signature is estimated at under a second: 0.1 s at height 15.

   | it prints | do |
   |---|---|
   | `refused: unavailable: this Mac has no Secure Enclave` | nothing was made. The keys are made on another Mac |
   | `refused: invalid:` and `is inside the git work tree` | nothing was made. Your home folder, or one above the keys, is a repository: choose a folder outside it, and use it in every line below |
   | `refused: exists: ... holds a keyring already` | the keys are made. Go to step 2 |
   | `refused: exists: ... is there already, and a key is made once` | an earlier making was stopped halfway, § 6 |
   | any other `refused:` | no keyring was written, so no key was made that counts: § 6, `keys` |

2. `stat -f '%Sp %N' ~/.heroes-index-keys ~/.heroes-index-keys/*/private`
   prints `drwx------` for the folder and `-rw-------` for the two files. Anything wider: `chmod 700`
   the folder, `chmod 600` the file, and ask who changed it.
3. `cat ~/.heroes-index-keys/keyring`
   prints three lines: `origin index.heroes-lang.org/_log`, `key lms 1 software current`, `key ml-dsa-87
   1 enclave current`.
4. `cat ~/.heroes-index-keys/verifiers`
   prints the two public keys again, one a line. They go into the release: `SHIPPED`, in
   `compiler/fetch/index_keys.hero`, is these two lines and nothing else, each ended by `\n`, in place of
   the test keys.
5. `./heroes test compiler/main.hero --only "a release ships the index's keys"`
   after `VERSION` has moved, prints the test `ok`. It fails while the test keys stand, and where the
   keys are named for another log than the index's.

## 4. Sign a head

`build/index` below is the folder the generator's `write` fills, the copy the host is given.

1. `build/signer/signer sign build/index build/index/_log ~/.heroes-index-keys`
   prints `head 3 signed by 2 keys, 2 records appended`, with your numbers, or `nothing new: the head of
   3 records stands, no leaf spent`.

   | it prints | do |
   |---|---|
   | `refused: busy:` | another signer is running. Wait for it |
   | `refused: differs: ... counts 3 leaves spent, and the head in place was signed with leaf 3` | the LMS file is an older copy. The key is lost, § 7 |
   | `refused: invalid:` and `is inside the git work tree` | the folder became part of a repository. If `git log --all -- <folder>` shows it was ever committed, both keys are given away, § 7. If not, take the repository away from around it |
   | any other `refused:` | the index and its log disagree, and nothing was signed. Upload nothing, and read what it names |

2. Upload `build/index` to the host, **`_log/checkpoint` last**: a head served before the records it
   counts is refused by whoever reads it in between.

**How many leaves are spent**: `echo $((0x$(xxd -l 8 -p ~/.heroes-index-keys/lms-1/private)))` prints one
number, of 1,048,576. The folder is the one whose line in `keyring` says `lms` and `current`, so after a
rotation it is `lms-2`. Each head spends one, whatever it adds: at a head a minute, day and night,
the key lasts two years. Start § 5 at 900,000, since a key with no leaf left cannot sign the head that
hands over to the next.

## 5. Replace one key, the Mac and both keys still good

For a key running out of leaves, or for one moved into a hardware module one day. **Publish no version
between step 2 and step 5.**

1. Sign and upload, § 4, until it prints `nothing new`.
2. `caffeinate -i build/signer/signer rotate ~/.heroes-index-keys build/index/_log lms 20`
   for the LMS key, or the same line ending `ml-dsa-87 enclave` for the other. It prints `bridge head 3
   signed by 3 keys; the old lms key retired at 3 records`. An LMS key takes as long to make as the
   first did. To replace both, run both lines, one after the other: the second prints `4 keys`.
3. Upload `_log/checkpoint`. This head carries the old signature and the new one, so every `heroes`
   reads it, the ones already released and the next.
4. `cat ~/.heroes-index-keys/verifiers`
   prints the old key as `until 3` and the new one as `current`. All its lines go into `SHIPPED`, § 3
   steps 4 and 5, and the release is published.
5. Sign the next head when you are ready to leave the older releases behind. From that head on, a
   `heroes` released before step 4 cannot add a package. It exits 1, and says:

   ```
   error[head_refused]: the index `https://index.heroes-lang.org`'s head of its log does not verify by the keys this `heroes` holds (the head carries no LMS SHA-256/192 signature by a key this client holds, and both are required): nothing was placed
   ```

   What it placed before still builds, with no network. The way on is to update `heroes`, which that
   message does not say: say it in the release's notes.
6. `rm ~/.heroes-index-keys/lms-1/private`
   once step 5's head is out, for a retired LMS key alone, its other files kept. Leave a retired
   ML-DSA-87 key whole: the signer asks the Enclave for its public half at every run, and refuses to
   sign without it.

## 6. Something stopped halfway

A crash, a flat battery, Control-C. Ask what the last command printed: if it printed its line, it
finished.

- **`sign`**: run the same line again. The count reaches the disk before a signature exists, and the
  head is written whole or not at all, so the worst case is one leaf spent on a head nobody saw.
- **`keys`**: `ls ~/.heroes-index-keys` shows no `keyring`. Those keys signed nothing, so `rm -r
  ~/.heroes-index-keys` and begin again from § 2. **Never where a `keyring` is there.**
- **`rotate`**: `cat ~/.heroes-index-keys/keyring` shows no `until` for the key you were replacing. The
  old key is still the current one. Do not upload the head, and run the same line again: the new key
  takes the next number, and the folder of the unfinished one stays, unused.

## 7. New keys without the old ones

For a Mac lost, stolen, erased, repaired with another board, or replaced by a new one; for an LMS file
deleted or put back from a copy; for a disk restored from a backup or brought over by Migration
Assistant; for keys somebody else may have read. The Enclave's key does not leave its Mac, so a new Mac
always means two new keys.

**What goes on working**: everything but publishing. The host serves the last head you signed, and every
`heroes` reads it. **What stops**: no version is published and none withdrawn until a release of `heroes`
carries the new keys. The old keys need sign nothing: their last head is public, and its two signatures
are all this uses.

1. If the old keys are good and only the Mac changes, publish what is waiting from the old Mac, § 4.
   Otherwise sign nothing more with them.
2. `rm -r ~/.heroes-index-keys`
   on the Mac that will sign, if an old folder stands there: a restored or migrated copy is of no use.
3. §§ 1 to 3 on that Mac, stopping after § 3 step 3: two new keys, in no release yet.
4. Download the whole index from the host into `build/index`, `_log` with it.
5. `cp build/index/_log/checkpoint build/old-head`
6. `sed -n 2p build/old-head`
   prints how many records the old keys signed for, `3` below.
7. `build/signer/signer sign build/index build/index/_log ~/.heroes-index-keys`
   prints `head 3 signed by 2 keys, 0 records appended`. If it appended any, the index was newer than
   its log: begin again from step 4.
8. `tail -n 2 build/old-head >> build/index/_log/checkpoint`
   puts the old keys' two signatures under the new ones, all four over the same text. An old head that
   was a bridge, § 5, has 3 or 4: use that number.
9. Run step 7's line again. It prints `nothing new: the head of 3 records stands, no leaf spent`: the
   file reads, and the new signatures hold.
10. Upload `_log/checkpoint`. Every `heroes` reads this head, the released ones and the next.
11. Put the keys into `SHIPPED`: every line the last release had, each `current` changed to `until 3`,
    then the two lines `cat ~/.heroes-index-keys/verifiers` prints. The old lines matter: each program
    keeps the last head it saw, and without the key that signed it `heroes` tells its user that the kept
    head *was changed on disk, or signed by a key this `heroes` no longer holds*.
12. § 3 step 5, then publish the release.
13. Sign the next head, § 4. From then on the older releases answer as in § 5 step 5.
14. On the old Mac, if you still have it: step 2's line.

**If the keys may be in somebody's hands**, do not wait between 12 and 13, and change the host's
credentials first. A thief with both keys and the host can show a false index to every `heroes` not yet
updated; the release is what ends it, since an `until` key vouches for no new head.

## 8. Who holds what

One person, one account, one Mac. Any program that runs as you can read the folder and ask the Enclave
to sign, a coding assistant's session included, so **no assistant is asked to read, list or run anything
on `~/.heroes-index-keys`**: you type these lines.

| file | mode | may it be public |
|---|---|---|
| the folder, and each key's | 700 | |
| `lms-<n>/private` | 600 | never: it is the key |
| `ml-dsa-87-<n>/private` | 600 | never: any program running as you on this Mac signs with it |
| `lms-<n>/public`, `ml-dsa-87-<n>/public`, `verifiers` | 644 | yes: every release carries them |
| `keyring`, `lms-<n>/aux`, `lock` | 644, 644, 600 | no secret, and no reason to |

`_log` is public, all of it.

## Two questions for the author, both before the first real key

Neither can be added later to a key or a release that lacks it.

### A spare key of each family, compiled in from the first release

**The question**: at § 3, make two more keys that sign nothing, keep them away from this Mac, and let
every release from the first accept a head signed by the current key *or* the spare.

**What it buys.** Without spares, §§ 5 and 7 both end at the same place: from the first head a new key
signs, no `heroes` released before it can add a package, and after a loss nothing is published until a
release is out. With them, the spare signs the next head the same day, every release that carries it
goes on reading the index, and the next release carries a new spare. The web's key pinning refused a
site that pinned no such key (RFC 7469 § 4.3: *"UAs MUST require that hosts set a Backup Pin"*), and
DNSSEC calls them stand-by keys (RFC 6781 § 4.2.4). Both read 2026-12-22.

**On what terms.** The spare has to outlive this Mac, so neither half can live in its Enclave.

- *The LMS spare* is made like the first and never used here. It is the one LMS file that may exist
  twice, because its count is 0, and only until the day it signs: that day every other copy is destroyed
  first, then it is used.
- *The ML-DSA-87 spare* is a software key, 32 bytes, or a key in a second Mac's Enclave.
- They live on two encrypted USB sticks in two places, one family's key on each, so that whoever finds
  one stick cannot sign. A second copy of each stick, in two other places, covers one that fails.
- A stolen spare is as good as a stolen key, and only a release ends it.

**What it costs.** Once: a word for the spare in the ring and in the signer, a check in the client, and
about 3.6 KB in every `heroes`; panel 274's R9 says *one current key per family*, so it is amended, not
only extended. At the making: a second key as long as the first. After: two objects to keep safe for as
long as the releases that name them are used.

**Recommendation: yes**, before the first release that carries real keys. A release cannot learn a key
it was not built with, so the first release without a spare is a release the first loss cuts off, and one
Mac is one theft or one coffee away from that. The conservative answer is no spare: nothing more to
guard, and every key change, planned or not, ends `heroes add` for whoever has not updated.

### A finger on the sensor for every signature

**The question**: make the Enclave's key so that each use asks for Touch ID or the Mac's password.

Today's signer makes it with CryptoKit's default, read from the SDK's own interface: usable by any
program of this account once the Mac has been unlocked since it started, nobody asked. With it, a program
that copies the LMS file still cannot sign a head, because the second signature waits for a person. It
is a word given when the key is made, `userPresence`, and never afterwards. It costs one touch for each
signature the Enclave makes, and rules out a signer that runs by itself.

**Recommendation: yes.** The LMS half is a file, so the Enclave's half is the one a thief inside the
account cannot copy, and today it can simply be asked. Unrun: whether the sheet appears for a program
run from the terminal, which one throwaway key settles.
