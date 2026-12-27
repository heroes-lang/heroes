# The keys that sign the Heroes index, on the author's Mac

For the author, by hand, one command at a time. It says how the keys are made, two that sign and a spare
of each, how they sign, how they are replaced, and what to do the day one is lost.

**No real key had been made when this was written, 2026-12-22.** Every step below was run that day or in
the first hours of the next, on throwaway keys of height 5 in a folder of this repository, unless it says
*unrun*. It rests on three answers of the author's of the 22nd: no hardware module is bought, the first
LMS key is a file on this Mac and the ML-DSA-87 key is made in its Secure Enclave (panel 274, decision
3342); **a spare key of each family is compiled in from the first real release**; and **each signature of
the Enclave asks for Touch ID or the Mac's password**. Neither of the last two can be added later to a
release or a key that lacks it.

## What the keys are

The index serves, beside its packages, a log of every version it ever published. The log's **head** is
one small file, `_log/checkpoint`: the log's name, how many records it holds, one hash of them all, and
two signatures, one of each kind of key. `heroes add` and `heroes fetch` refuse a head that either
signature is missing from. So whoever holds a key of each kind says what the index holds, and whoever has
none left of one kind publishes nothing more.

| key | its secret | where it stands | what a copy of its file is worth |
|---|---|---|---|
| LMS, `LMS_SHA256_M24_H20` under `LMOTS_SHA256_N24_W8` | the file `lms-1/private` | this Mac | the key itself |
| ML-DSA-87 | inside the Enclave, which never lets it out; `ml-dsa-87-1/private` is a handle to it | this Mac | nothing on another Mac |
| the LMS spare | the file `lms-2/private` | an encrypted USB stick, away from this Mac | the key itself |
| the ML-DSA-87 spare | the file `ml-dsa-87-2/private`, 32 bytes | another encrypted stick, in another place | the key itself |

A **spare** signs nothing until the key it stands for is lost. A release cannot learn a key it was not
built with, so each one carries the spares from the start: the day one is needed, the spare signs the
next head and every `heroes` already installed reads it, with no update.

**An LMS file is never copied, not even for safety, the spare's included.** The key is 1,048,576 keys
used once each, its *leaves*, and the file counts how many are spent. Two different heads signed with one
leaf can give a stranger enough to sign a head of their own with it. A backup is a file whose count has
stopped: put it back, and the next head signs with a leaf already spent. So the file stays out of every
backup, every synchronised folder and every repository, and **a restored file is a lost key**, § 7.

The signer refuses what it can see: a keys' folder inside a git work tree, a count no higher than the
leaf that signed the head in place, a log that is not the one these keys last signed, and a spare that
stands on the keys' own disk. It cannot see a copy used on another Mac.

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
   makes throwaway keys and spares under `build/`, signs nine heads with them, each in a process of its
   own, and ends `check: fourteen processes, nine heads held, the LMS state counted at each; left in
   build/package_index/signer-check`. If it ends `refused:`, make no key: the signer is broken, and that
   is a defect to file.
6. `build/signer/signer keys build/touch-keys example.org/touch 5 enclave`, then `build/signer/signer sign
   build/package_index/signer-check/index build/touch-log build/touch-keys`
   (two lines). The first makes two throwaway keys and asks nothing. The second must **stop and ask for
   Touch ID or this Mac's password**, and once you answer print `head 9 signed by 2 keys, 9 records
   appended, on 2026-12-25`, with the day you do it. *Unrun: the sheet needs a person.* What was run: a
   key made this way signs nothing when nobody may be asked. If the head is signed and nobody asked, make
   no key: that is a defect to file.
   Then `rm -r build/touch-keys build/touch-log`.

## 2. Make the folder

1. `mkdir -m 700 ~/.heroes-index-keys`
   prints nothing. `File exists` means a key may be in it: stop, and look: `cat ~/.heroes-index-keys/keyring`.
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
   27.8 and 29.7 s, 98 s of the processor's time each (this Mac, 8 cores, other work beside it, load 17
   to 25), and height 10 took 3.1 s of it: the cost follows the number of leaves, and height 20 has 32
   times height 15's. So about 15 minutes, 52 of the processor's. Panel 274's own run at height 15 gives
   17 the same way. A signature is estimated at under a second: 0.1 s at height 15.

   | it prints | do |
   |---|---|
   | `refused: unavailable: this Mac has no Secure Enclave` | nothing was made. The keys are made on another Mac |
   | `refused: invalid:` and `is inside the git work tree` | nothing was made. Your home folder, or one above the keys, is a repository: choose a folder outside it, and use it in every line below |
   | `refused: exists: ... holds a keyring already` | the keys are made. Go to step 2 |
   | `refused: exists: ... is there already, and a key is made once` | an earlier making was stopped halfway, § 8 |
   | any other `refused:` | no keyring was written, so no key was made that counts: § 8, `keys` |

2. `stat -f '%Sp %N' ~/.heroes-index-keys ~/.heroes-index-keys/*/private`
   prints `drwx------` for the folder and `-rw-------` for the two files. Anything wider: `chmod 700`
   the folder, `chmod 600` the file, and ask who changed it.
3. `cat ~/.heroes-index-keys/keyring`
   prints three lines: `origin index.heroes-lang.org/_log`, `key lms 1 software current`, `key ml-dsa-87
   1 enclave current`.

## 4. Make the two spares, once, before the first release that carries the keys

A spare on this Mac is no spare: one theft, one fire or one dead disk would take it with its key. So each
stands on a USB stick of its own, encrypted, in a place of its own. **Which goes where**:

- the LMS stick in one place, the ML-DSA-87 stick in another, neither of them where this Mac lives or
  travels: a relative's house, an office, a bank's box. Not two drawers of one room;
- each stick with its own password, both written in a third place that is neither, and not kept on this
  Mac alone: its loss would lock both spares.

Then whoever finds one stick, or steals the Mac, cannot sign a head, and no single loss takes both keys of
one kind.

1. In Disk Utility, *View*, *Show All Devices*, choose the stick itself, *Erase*: name `HEROES-LMS`, format
   *APFS (Encrypted)*, scheme *GUID Partition Map*. It erases the stick. The same for the second one,
   named `HEROES-MLDSA`. When macOS offers to remember a password, leave it off. *Unrun: no stick was
   here, and an encrypted disk image stood for each.*
2. `tmutil isexcluded /Volumes/HEROES-LMS /Volumes/HEROES-MLDSA`
   prints `[Excluded]` for both. If not, `tmutil addexclusion` and the same names, then again.
3. `caffeinate -i build/signer/signer spare ~/.heroes-index-keys /Volumes/HEROES-LMS lms 20`
   takes as long as § 3 step 1, then prints `spare lms key made in /Volumes/HEROES-LMS/lms-2` and the
   keys so far, the new one as `spare`. A later spare takes the next number, `lms-3`: use the one printed
   in the lines below.
4. `build/signer/signer spare ~/.heroes-index-keys /Volumes/HEROES-MLDSA ml-dsa-87 software`
   prints the same for the other, at once. It is a software key because an Enclave's dies with its Mac.

   | it prints | do |
   |---|---|
   | `refused: invalid: ... stand on one volume` | the stick is not where the line says: `ls /Volumes` |
   | `refused: exists: ... is the spare already` | it is made. Go on |
   | `refused: exists: ... is there already, and a key is made once` | an earlier making was stopped halfway, § 8 |

5. `cat ~/.heroes-index-keys/keyring`
   prints five lines, the last two `key lms 2 absent spare` and `key ml-dsa-87 2 absent spare`. *Absent*
   is right: this folder holds a spare's public half alone.
6. `shasum -a 256 /Volumes/HEROES-LMS/lms-2/private > ~/.heroes-index-keys/lms-2/spare.sum`, and the
   same for `/Volumes/HEROES-MLDSA/ml-dsa-87-2/private` and `ml-dsa-87-2/spare.sum`
   print nothing. They let you ask, years later, whether a stick still holds what it held.
7. `diskutil eject /Volumes/HEROES-LMS`, the same for the other, and take each to its place.
8. `awk '{printf "%s\\n", $0}' ~/.heroes-index-keys/verifiers`
   prints the four public keys on one long line, two `current` and two `spare`. That line, whole, goes
   between the quotes of `SHIPPED` in `compiler/fetch/index_keys.hero`, in place of `TEST_KEYS`.
9. `./heroes test compiler/main.hero --only "a release ships the index's keys"`
   after `VERSION` has moved, prints the test `ok`. It fails while the test keys stand, where the keys are
   named for another log than the index's, and where a spare of either kind is missing.

**A second copy** may be made of the ML-DSA-87 stick, on a third stick in a third place, since that key
counts nothing: `cp -R /Volumes/HEROES-MLDSA/ml-dsa-87-2 /Volumes/<the third>`. **Never of the LMS one**:
two copies are two counts. If that stick dies, only a spare is lost: § 7, *A spare lost*.

**Once a year**, each stick: plug it in, `shasum -a 256 -c ~/.heroes-index-keys/lms-2/spare.sum` (or
`ml-dsa-87-2`), which prints `/Volumes/HEROES-LMS/lms-2/private: OK`, and eject it. Anything else, for the
LMS one, is a stick that has failed or a key that has signed somewhere: § 7, *A spare lost*.

## 5. Sign a head

`build/index` below is the folder the generator's `write` fills, the copy the host is given.

1. `build/signer/signer sign build/index build/index/_log ~/.heroes-index-keys`
   asks once for Touch ID or this Mac's password, then prints `head 3 signed by 2 keys, 3 records
   appended, on 2026-12-25`, with your numbers and today's day in UTC, which is a record too, once a day;
   or, asking nothing, `nothing new: the head of 3 records stands, no leaf spent`. **Answer only a sheet
   you caused**: one that appears when you typed no such line is a program asking for your signature. Say
   no.

   | it prints | do |
   |---|---|
   | `refused: busy:` | another signer is running. Wait for it |
   | `refused: declined:` | the sheet was told no, or left alone. Nothing was signed and no leaf spent: run it again |
   | `refused: unattended:` | this run has no screen to ask on: a remote login, or a job. Nothing was signed: type the line in a terminal on the Mac itself |
   | `refused: absent:` | a private half is not in the folder, § 7 |
   | `refused: differs: ... is not the log these keys last signed` | `build/index/_log` is an older copy. Take the one the host serves, § 7 step 4, and write the index over it again |
   | `refused: differs: ... counts 3 leaves spent, and the head in place was signed with leaf 3` | the LMS file is an older copy. The key is lost, § 7 |
   | `refused: invalid:` and `is inside the git work tree` | the folder became part of a repository. If `git log --all -- <folder>` shows it was ever committed, both keys are given away, § 7. If not, take the repository away from around it |
   | any other `refused:` | the index and its log disagree, and nothing was signed. Upload nothing, and read what it names |

2. `./heroes build rebel/generators/package_index/uploader/main.hero -o build/uploader`
   prints `wrote build/uploader`. Once on each machine, before the first upload:
   `git push --dry-run https://github.com/heroes-lang/index HEAD:refs/heads/none`
   sends nothing, and prints a line that ends in `[new branch]` and `HEAD -> none` where your `git` may write
   the mirror. Anybody reads it, and writing it asks who you are: a `git` that reaches GitHub by ssh is told
   to push that way by `git config --global url.git@github.com:.pushInsteadOf https://github.com/`, and any
   other is given `gh`'s own credential by `gh auth setup-git`.

3. `read -rs T && HEROES_INDEX_TOKEN=$T build/uploader upload build/index ./heroes <account>; unset T`
   waits for the host's token, shows nothing as you paste it, and gives it to this one program. **Make it for
   this one publication**, on Cloudflare's dashboard: Manage account, Account API tokens, Create token, Start
   from scratch, Entire Account, the one permission `Workers Scripts`, `Edit`, and under Token expiration
   `7 days`, since a token with no end date has no end. That permission is not the index's alone: with it
   anybody may change or delete every Worker of the account, and give or take away their addresses. Never
   write it in a command or a file, and delete it on the same page when the upload has ended. `<account>` is
   the account's id, 32 digits on the same dashboard.
   It reads everything first, and says what it found and what it will do: how much of each limit is left,
   what the mirror lacks, what the address lacks. **Nothing is sent until you type `publish`.** Then it
   pushes the mirror, `https://github.com/heroes-lang/index`, by your own `git`, reads it back, and only then
   deploys the folder, which every client sees in one instant, and reads each file back. The first time, it
   also has the host serve the Worker at the index's address, and waits for that name to answer: some
   minutes, and forty at most. It ends
   `https://index.heroes-lang.org serves each of the 2155 files`, with your number, or, where there is nothing
   to do, `the mirror and https://index.heroes-lang.org hold this index already`. **Never push to the mirror or
   deploy by hand.** If it stops, whatever stopped it, type the same line again.

   | it prints | do |
   |---|---|
   | `refused: missing:`, `refused: behind:` or `refused: differs:` | `build/index` lacks, or changes, what was published: an older copy, most often. § 7 step 4's line, into another folder, and the generator's `write` again over it |
   | `refused: unwritable:` | your `git` may read the mirror and not write it. Nothing was sent: step 2's last lines, and then the same line again |
   | `refused: taken:` | another machine is publishing. When it has ended, § 7 step 4 as above |
   | `refused: limit:` | the folder is past what a free place holds. Nothing was sent, and it says which |
   | `refused: unstamped:` or `refused: unsigned:` | the folder is not one `write` wrote, or its head is not signed by the index's own keys: a rehearsal's, most often |
   | `refused: unread:` | the `heroes` you named does not take the index, and says why |
   | `refused: unserved:` and `public` | the mirror is private: open it in its settings on GitHub |
   | `refused: unserved:` and `custom domain` | the address does not reach the Worker. Where a line above says `the host did not give`, it says why, and the address is given by hand: on the dashboard, the Worker `heroes-index`, Settings, Domains & Routes, Add, Custom Domain, `index.heroes-lang.org`. Then the same line again |
   | `refused: unserved:` and `does not serve the index yet` | the name was given and does not answer from here. The same line again, later |
   | `refused: refused:` and `is served by the Worker` | the address is another Worker's. Nothing was sent, and nothing takes it from there but a person, on the dashboard |
   | `refused: unserved:` and `its type` or `the coding` | the files are there byte for byte, and something between the host and a client changes what is said of them: a rule of the zone `heroes-lang.org`, most often. Take it off, and the same line again |
   | `refused: costly:` | the Worker was given something that is counted, and could be charged. Nothing was deployed: take away on the dashboard what it names |
   | `error: credentials:` | the token is not set, was cut in the paste, or is not one of this account's |
   | `error: unanswered:` | one of the two places did not answer. The same line again, later |

**How many leaves are spent**: `echo $((0x$(xxd -l 8 -p ~/.heroes-index-keys/lms-1/private)))` prints one
number, of 1,048,576. The folder is the one whose line in `keyring` says `lms` and `current`: once the
spare has taken over, `lms-2`. Each head spends one, whatever it adds: at a head a minute, day and night,
the key lasts two years. Start § 6 at 900,000.

## 6. Replace a key that is still good

For an LMS key running out of leaves, or for any key you want to stop using.

1. Sign and upload, § 5, until it prints `nothing new`.
2. Do § 7 from step 4 for that key. The spare takes its place, the old key signs nothing more, and no
   `heroes` that carries the spare notices.
3. `rm ~/.heroes-index-keys/lms-1/private`
   for a retired LMS key, its other files kept: the folder still needs its public half.

**Back into the Enclave.** Once the ML-DSA-87 spare has taken over, both keys are files on this Mac and
nothing asks for a finger. `build/signer/signer rotate ~/.heroes-index-keys build/index/_log ml-dsa-87
enclave` makes a new key in the Enclave, asks for Touch ID or the password since the new key signs at
once, and prints `bridge head 3 signed by 3 keys; the old ml-dsa-87 key retired at 3 records`. (*Unrun
with the Enclave: it needs a person, and a software key stood for it.*) Upload it, § 5 step 3: every
`heroes` reads that head. Publish a release that carries the new `SHIPPED`, § 4 steps 8 and 9, and only
then sign the next head. **From that head on, no `heroes` released before that one can add a package**,
since no release carried this key as a spare. It exits 1, and says:

```
error[head_refused]: the index `https://index.heroes-lang.org`'s head of its log does not verify by the keys this `heroes` holds (the head carries no ML-DSA-87 signature by a key this client holds, and both are required): nothing was placed; a newer `heroes` may hold the index's new keys, so update `heroes`; what is already placed still builds with no network
```

That message says the way on. So do this at a release where you are ready to leave the older ones behind,
and not the day after a loss.

## 7. A key is lost: its spare signs

| what happened | the spares to take |
|---|---|
| `lms-1/private` deleted, damaged, or put back from any copy | the LMS one |
| `ml-dsa-87-1` deleted, or the Enclave no longer opens it | the ML-DSA-87 one |
| the Mac lost, stolen, erased, repaired with another board, or replaced; its disk restored from a backup or brought over by Migration Assistant | both |

**Nothing breaks while you do this.** The host goes on serving the last head you signed. What stops is
publishing, until step 6.

If this Mac still has `~/.heroes-index-keys` and is the one the keys were made on, go to step 4.
Otherwise, on the Mac that will sign:

1. §§ 1 and 2, first `rm -r ~/.heroes-index-keys` if a restored or migrated folder stands there: it is of
   no use, and its LMS file is an older copy. Where the Mac was lost or stolen, make a new token at
   Cloudflare and take the old one away there, and do the same on GitHub with what its `git` pushed by.
2. `printf '%b' "$(git show v0.8.0:compiler/fetch/index_keys.hero | sed -n '/^constant SHIPPED/{n;s/^ *"//;s/"$//;p;}')" > build/release-keys`
   with the newest release's tag for `v0.8.0`. `cut -c1-60 build/release-keys` prints four lines or more,
   two of them `current` and two `spare`.
3. `build/signer/signer restore ~/.heroes-index-keys build/release-keys`
   prints `keys' folder ... restored for index.heroes-lang.org/_log: 4 keys, their public halves alone;
   take each spare into it`.

Then, on either:

4. `build/uploader download build/index ./heroes mirror`, `build/uploader` built as in § 5 step 2,
   takes the whole index from the mirror, `_log` with it, into a folder that must not be there, and ends
   ``build/index holds the index the mirror serves, a head of 3 records of `index.heroes-lang.org/_log` ``.
   It needs no token. With `address` for `mirror` it takes it from the address, where the mirror is lost.
   Everything in it is held to the head, and the head to the release's keys. The size of that head is what
   retires the lost key, so an older copy of it is not good enough, and on a new Mac the signer cannot
   tell. If the Mac was lost while an upload was under way, the mirror is whole all the same, and never
   behind the address: go on from it. If this line itself stops, type it again: a folder named `build/index`
   is whole or is not there.
5. Bring the stick, plug it in, and
   `build/signer/signer take ~/.heroes-index-keys build/index/_log /Volumes/HEROES-LMS/lms-2`
   prints `lms 2 signs from the next head; lms 1 is retired at 3 records and signs nothing more`. The LMS
   file has moved: the stick no longer holds it, and **it never goes back there**. For the other,
   `/Volumes/HEROES-MLDSA/ml-dsa-87-2`, whose stick keeps its file. Give the folder that is on the stick,
   whatever its number: a restored folder counts its keys from 1 again, so what it prints may name
   another, and it knows the key by its public half.

   | it prints | do |
   |---|---|
   | `refused: differs: ... counts 2 leaves spent, and a spare has signed nothing` | somebody signed with it, so it is as good as stolen: *A spare lost*, below, and then § 9 |
   | `refused: differs: ... carries a line of lms 2, the spare: it has signed` | this file is an older copy of a key in use. Delete it, and find the Mac that holds the key |
   | `refused: differs: ... is the current key already: a private half still in ...` | the same: an older copy. Delete it |
   | `refused: differs: ... is not a head lms 1 signed` | `build/index/_log` is not the log the host serves: step 4 |
   | `refused: unknown:` | the stick's key is not in this ring: another stick, or a spare a later release dropped |

6. Sign and upload, § 5. Every `heroes` that carries the spare reads this head, with no update. Where
   nothing new is published it adds `lost keys' signatures kept from the head before, over the same
   records: 1`: the old signature still stands on them.
7. **Make a new spare soon, § 4, and publish a release with it.** The releases already out carry this
   spare and no other, so until the new release is the one people use, a second loss of the same kind is
   § 9.

**If the key may be in somebody's hands** and not only lost, do the same the same day, and take away
the host's token and GitHub's first. The releases already out still take the old key's signature, so the
new release is what ends it. A thief needs one key of each kind and the host to show anybody a false index.

**A spare lost, stolen, or on a stick that failed**: `build/signer/signer forget ~/.heroes-index-keys lms`
(or `ml-dsa-87`) prints `lms 2 is no spare any more; make another`. Then § 4 for that one, and a release. If
it was stolen, the releases already out take its signature until they are updated, as above.

**What stands against an LMS spare put back from an older copy**: there is one file in one place, and
`take` moves it instead of copying it; `take` refuses a file that counts any leaf, a spare whose signature
is already on the head in place, and a second file of the key in use; and from its first head on, each
`sign` refuses a count no higher than the leaf that signed the head before. What none of it sees is a copy
made before the spare was taken, used on a second Mac over a log downloaded before its first head. So the
stick is never copied, never backed up, and step 4 is never skipped.

## 8. Something stopped halfway

A crash, a flat battery, Control-C. Ask what the last command printed: if it printed its line, it
finished.

- **`sign`**: run the same line again. The count reaches the disk before a signature exists, and the
  head is written whole or not at all, so the worst case is one leaf spent on a head nobody saw.
- **`keys`** and **`restore`**: `ls ~/.heroes-index-keys` shows no `keyring`. Those keys signed nothing, so
  `rm -r ~/.heroes-index-keys`, make the folder again, § 2, and run the line again. **Never where a
  `keyring` is there.**
- **`spare`**: `cat ~/.heroes-index-keys/keyring` shows no `spare` line for it. That key is in no release and
  signed nothing: `rm -r` its folder on the stick, `/Volumes/HEROES-LMS/lms-2`, and run the line again.
- **`take`**: run the same line again. It finishes what was left, or says `is the current key already, and
  nothing is left to take`.
- **`forget`**: run the same line again. `the keyring has no spare lms key` means it had finished.
- **`rotate`**: `cat ~/.heroes-index-keys/keyring` shows no `until` for the key you were replacing. The
  old key is still the current one. Do not upload the head, and run the same line again: the new key
  takes the next number, and the folder of the unfinished one stays, unused.

## 9. A key and its spare both lost

The last resort, when one kind of key has nothing left. **What goes on working**: everything but
publishing, since the host serves the last head you signed. **What stops**: from the first new version
on, no `heroes` released before today can add a package, as in § 6.

1. § 7 steps 1 to 4: a folder that knows the old public keys, and the whole index from the host.
2. § 7 step 5 for the other kind of key, where its key is lost and its spare is not.
3. `build/signer/signer forget ~/.heroes-index-keys lms`
   then § 4 for a new one, and take it at once, § 7 step 5: `lms 3 signs from the next head; lms 1 is
   retired at 3 records and signs nothing more`. The same with `ml-dsa-87` if that kind is gone too.
4. `build/signer/signer sign build/index build/index/_log ~/.heroes-index-keys`
   prints `head 3 signed by 2 keys, 0 records appended, on 2026-12-25; lost keys' signatures kept from the
   head before, over the same records: 1`, with the day you do it. The lost key's signature is on the last
   head it signed, which is public; this head says the same, so it keeps it. If it appended any record, the
   index in `build/index` was newer than its log: begin again from the host's.
5. Only where the ML-DSA-87 key is now a file: put it back into the Enclave, § 6's `rotate` line. This is
   the release for it, since the older ones are being left behind already.
6. Upload it, § 5 steps 2 and 3: the head alone goes. Every `heroes` reads this head, the released ones and the next.
7. Make the new spares, § 4, publish the release with its `SHIPPED`, and only then sign the next head. The
   `until` lines matter in it: each program keeps the last head it saw, and without the key that signed
   it `heroes` tells its user that the kept head *was changed on disk, or signed by a key this `heroes`
   no longer holds*.

**If the keys may be in somebody's hands**, do not wait between the release and the next head, and take
away the host's token and GitHub's first.

## 10. Who holds what

One person, one account, one Mac, two sticks. Any program that runs as you can read the LMS file, a coding
assistant's session included, so **no assistant is asked to read, list or run anything on
`~/.heroes-index-keys` or on a stick**: you type these lines. The Enclave's half waits for your finger or
your password at each signature, which is what keeps such a program from signing a head.

| file | mode | may it be public |
|---|---|---|
| the folder, and each key's | 700 | |
| `lms-<n>/private`, here or on a stick | 600 | never: it is the key |
| `ml-dsa-87-<n>/private`, the Enclave's | 600 | no reason to: a handle this Mac alone can use, and only after you answer |
| `ml-dsa-87-<n>/private`, a spare's | 600 | never: it is the key |
| `lms-<n>/public`, `ml-dsa-87-<n>/public`, `verifiers` | 644 | yes: every release carries them |
| `keyring`, `last-head`, `lms-<n>/aux`, `spare.sum`, `lock` | 644, and 600 for `lock` | no secret, and no reason to |

`_log` is public, all of it.
